#include "Detector.hpp"
#include <cstdio>
int main(){
    int passed=0;
    for(int sr:{44100,48000,96000})for(int k=0;k<24;k++){
        Detector d;d.setup(sr);
        for(int i=0;i<sr;i++)d.push(0);
        if(d.key[0])return 2;
        int major[]={0,5,7,0},minor[]={0,5,7,0};
        for(int ch=0;ch<4;ch++)for(int i=0;i<sr;i++){
            double x=0;
            for(int j:{0,k>=12?3:4,7}){
                double phase=6.283185307*130.81278*exp2(((k%12)+(k>=12?minor:major)[ch]+j)/12.)*i/sr;
                x+=.19*sin(phase)+.05*sin(2*phase);
            }
            d.push(x);
        }
        if(d.key[0]==k+1)passed++;else printf("FAIL %d %d %d\n",sr,k+1,d.key[0]);
    }
    printf("%d/72\n",passed);return passed==72?0:1;
}
