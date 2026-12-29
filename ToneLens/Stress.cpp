#include "Detector.hpp"
#include <cstdio>
int main(){
    int ok=0,wrong=0,sent=0,bad=0;
    for(int k=0;k<24;k++)for(int variant=0;variant<2;variant++){
        Detector d;d.setup(48000);
        unsigned seed=13;
        for(int block=0;block<10;block++){
            int major[]={0,7,9,5},minor[]={0,8,3,10};
            int root=(k<12?major:minor)[block%4];
            bool m=k<12?root==9:root==0;
            double f=130.81278*exp2((k%12+root+(variant?.31:-.31))/12.);
            double w[4],a[4]{},b[4]{};
            int notes[]={-12,12,m?15:16,19};
            for(int j=0;j<4;j++){
                double r=6.283185307*f*exp2(notes[j]/12.)/48000;
                w[j]=2*cos(r);b[j]=sin(r);
            }
            for(int i=0;i<72000;i++){
                double x=0;
                for(int j=0;j<4;j++){
                    double y=w[j]*b[j]-a[j];a[j]=b[j];b[j]=y;
                    x+=y*(j?.12:.14);
                }
                seed=1664525*seed+1013904223;
                if(i%24000<1600)x+=.42*(seed/2147483648.-1.);
                d.push(x);
                if(d.ready&&d.key[0]!=k+1)bad++;
            }
        }
        ok+=d.key[0]==k+1;wrong+=d.key[0]&&d.key[0]!=k+1;sent+=d.ready;
    }
    printf("15s correct %d/48 wrong %d auto-ready %d wrong-ready samples %d\n",ok,wrong,sent,bad);
    return bad||ok!=48;
}
