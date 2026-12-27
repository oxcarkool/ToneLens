#include "Detector.hpp"
#include <cstdio>
int main(){
    int pass=0;
    for(int k=0;k<12;k++){
        Detector d;d.setup(48000);
        auto play=[&](int rel,int third,int sec){
            double w[3],t[3]={},v[3]={};
            for(int i=0;i<3;i++){
                double f=6.283185307*130.81278*exp2((k%12+rel+(i==0?0:i==1?third:7))/12.)/48000;
                w[i]=2*cos(f);v[i]=sin(f);
            }
            for(int i=0;i<48000*sec;i++){
                double x=0;
                for(int j=0;j<3;j++){
                    double z=w[j]*v[j]-t[j];t[j]=v[j];v[j]=z;x+=.17*z;
                }
                d.push(x);
                if(d.frames==46 && d.key[0]!=k+1)exit(8);
            }
        };
        play(5,4,3);play(0,4,3);play(2,3,3);play(5,4,3);
        int intro=d.key[0];
        for(int i=0;i<10;i++){
            play(0,4,2);play(7,4,2);play(9,3,2);play(5,4,2);
        }
        printf("target %d intro %d final %d\n",k+1,intro,d.key[0]);
        pass+=d.key[0]==k+1;
    }
    return pass!=12;
}
