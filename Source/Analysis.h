#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
namespace spectra {
// SPSC FIFO: one audio producer, one UI consumer. Full queue drops new samples.
// Atomic read index prevents producer overwriting unread samples.
template<size_t N> class Ring {
 static_assert((N&(N-1))==0,"power of two required");
 std::array<float,N> buf{};
 std::atomic<size_t> wr{0},rd{0};
public:
 bool push(float v) noexcept {
  auto w=wr.load(std::memory_order_relaxed);
  if(w-rd.load(std::memory_order_acquire)>=N)return false;
  buf[w&(N-1)]=v;wr.store(w+1,std::memory_order_release);return true;
 }
 size_t pop(float* dst,size_t count) noexcept {
  auto r=rd.load(std::memory_order_relaxed);
  auto n=std::min(count,wr.load(std::memory_order_acquire)-r);
  for(size_t i=0;i<n;++i)dst[i]=buf[(r+i)&(N-1)];
  rd.store(r+n,std::memory_order_release);return n;
 }
};
inline double rms(const float* a,size_t n){double sum=0;for(size_t i=0;i<n;++i)sum+=double(a[i])*a[i];return n?std::sqrt(sum/n):0;}
inline double corr(const float* a,const float* b,size_t n){double ab=0,aa=0,bb=0;for(size_t i=0;i<n;++i){ab+=double(a[i])*b[i];aa+=double(a[i])*a[i];bb+=double(b[i])*b[i];}return aa*bb>1e-24?std::clamp(ab/std::sqrt(aa*bb),-1.,1.):0.;}
inline float approach(float current,float target,float dt,float fallDbPerSec){return target>=current?target:std::max(target,current-fallDbPerSec*dt);}
}
