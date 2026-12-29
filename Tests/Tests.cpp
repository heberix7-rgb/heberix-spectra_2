#include "Analysis.h"
#include <cassert>
#include <cmath>
int main(){
 const float a[]={1,-1,1,-1},b[]={-1,1,-1,1};
 assert(std::abs(spectra::rms(a,4)-1)<1e-6);
 assert(std::abs(spectra::corr(a,a,4)-1)<1e-6);
 assert(std::abs(spectra::corr(a,b,4)+1)<1e-6);
 assert(spectra::approach(-30,-40,0.1f,20.f)>-33.f);
 spectra::Ring<8> q;for(int i=0;i<8;++i)assert(q.push(float(i)));
 assert(!q.push(9));float out[8]{};assert(q.pop(out,8)==8);for(int i=0;i<8;++i)assert(out[i]==float(i));
}
