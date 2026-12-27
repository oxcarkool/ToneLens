#include "Viewport.hpp"
#include <cassert>
#include <cstdio>
int main(){
  assert(!Viewport(0,0).valid());
  for(int m=4;m<=12;m++){
    Viewport v(140*m,(350*m+2)/4);
    assert(v.valid());
    for(int x=0;x<560;x++)assert(v.x((x+.5)*v.sx)==x);
    for(int y=0;y<350;y++)assert(v.y((y+.5)*v.sy)==y);
  }
  Viewport retina(1120,700);
  assert(retina.x(560)==280 && retina.y(606)==303);
  assert(retina.sx*560==1120 && retina.sy*350==700);
  puts("9 scales OK");
}
