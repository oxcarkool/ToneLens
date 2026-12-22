#pragma once
#include <cmath>
#include <algorithm>
struct Detector {
    // Goertzel bank from C2 through B6, after boxcar decimation.
    double a[60]{}, b[60]{}, coeff[60], hist[12]{}, window[4096];
    int n=0, count=0, stride, size, frames=0, key[3]{};
    double sum=0, energy=0, margin=0;
    void setup(double sr){
        stride=std::max(1,int(sr/8000));
        size=std::min(4096,int(.32*sr/stride));
        for(int i=0;i<size;i++) window[i]=.5-.5*cos(6.283185307*i/size);
        for(int j=0;j<60;j++) coeff[j]=2*cos(6.283185307*440*exp2((j-33)/12.)*stride/sr);
        reset();
    }
    void reset(){
        for(int i=0;i<60;i++) a[i]=b[i]=0;
        for(auto& h:hist) h=0;
        for(auto& k:key) k=0;
        frames=count=n=0; sum=energy=margin=0;
    }
    void push(double x){
        sum+=x;
        if(++count<stride)return;
        x=sum/stride; count=0; sum=0; energy+=x*x;
        x*=window[n++];
        for(int j=0;j<60;j++){
            double v=x+coeff[j]*a[j]-b[j]; b[j]=a[j]; a[j]=v;
        }
        if(n<size)return;
        double p[60], c[12]{}, total=0;
        for(int j=0;j<60;j++){
            p[j]=a[j]*a[j]+b[j]*b[j]-coeff[j]*a[j]*b[j];
            a[j]=b[j]=0;
        }
        n=0; double power=energy/size; energy=0;
        if(power<1e-8)return;
        for(int j=0;j<60;j++) if((!j||p[j]>p[j-1])&&(j==59||p[j]>=p[j+1])&&p[j]>power*size*size*.001){
            double w=sqrt(p[j]); c[j%12]+=w; total+=w;
        }
        if(total<=0)return;
        frames=std::min(1000,frames+1);
        for(int j=0;j<12;j++)hist[j]=.94*hist[j]+c[j]/total;
        if(frames<3)return;
        // Major and minor pitch-class templates. Rank normalized dot products.
        const double profile[2][12]={{6,0,2,0,4,2,0,5,0,2,0,1.5},{6,0,2,4,0,2,0,5,2,0,1.5,0}};
        double best[3]={-1,-1,-1};
        for(int k=0;k<24;k++){
            double score=0;
            for(int i=0;i<12;i++)score+=hist[(k+i)%12]*profile[k/12][i];
            int id=k+1;
            for(int r=0;r<3;r++) if(score>best[r]){
                std::swap(score,best[r]); std::swap(id,key[r]);
            }
        }
        margin=100*(best[0]-best[1])/best[0];
    }
};
