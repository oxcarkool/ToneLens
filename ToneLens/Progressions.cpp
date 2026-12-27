#include "Detector.hpp"
#include <cstdio>
int main(){
    int pass=0;
    for(int k=0;k<24;k++){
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
                if(d.frames==46 && d.changes>0 && !d.key[0])exit(8);
                if(d.key[0] && d.key[0]!=k+1){printf("incorrect %d got %d at %f\n",k+1,d.key[0],d.seconds);exit(5);}
            }
        };
        play(0,k>=12?3:4,36);
        if(d.key[0])return 2;
        d.reset(); d.reset();
        for(int i=0;i<6;i++){
            if(i<1&&d.key[0])return 4;
            if(k<12){play(0,4,2);play(7,4,2);play(9,3,2);play(5,4,2);}
            else{play(0,3,2);play(8,4,2);play(3,4,2);play(10,4,2);}
        }
        int result=d.key[0];
        play(6,4,15);
        if(result==k+1&&d.key[0]==result)pass++;
        else printf("expected %d got %d\n",k+1,result);
    }
    printf("%d/24\n",pass);
    return pass!=24;
}
