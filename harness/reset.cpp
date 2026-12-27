#include <cassert>
#include <vector>
#include "../ToneLens/Plugin.cpp"
int main(){
 Lens p; p.setParameterValue(7,1);
 std::vector<float> audio(48000*8),out(48000*8);
 int r[]={0,7,9,5};
 for(int i=0;i<48000*8;i++){
 int j=i/96000;
 for(int n:{0,j==2?3:4,7})audio[i]+=.15*sin(6.283185307*130.81278*exp2((4+r[j]+n)/12.)*i/48000);
 }
 for(int a=0;a<16;a++){
 p.setParameterValue(0,1);
 p.setParameterValue(1,1);assert(p.getParameterValue(1)==1);
 p.setParameterValue(1,0);assert(!p.getParameterValue(1)&&!p.getParameterValue(0)&&p.getParameterValue(7)&&!p.getParameterValue(2)&&!p.getParameterValue(6));
 int first=0;
 for(int i=0;i<48000*16;i+=256){
 const float* in[]={audio.data()+i%384000,audio.data()+i%384000};float* o[]={out.data(),out.data()};
 p.run(in,o,256);
 if(p.getParameterValue(2)){assert(p.getParameterValue(2)==5);if(!first)first=i+256;}
 }
 assert(first&&first<=720000); printf("%d %.3f\n",a+1,first/48000.);
 }
}
