#pragma once
#include <algorithm>
#include <cmath>

// Three Goertzel probes per semitone, C1 through B6. Fixed storage on the audio thread.
struct Hybrid {
    static constexpr int N=216;
    double a[N]{},b[N]{},coef[N]{},bass[12]{},mass=0,tuning=0;
    void setup(double rate){
        for(int i=0;i<N;++i)
            coef[i]=2*cos(6.283185307179586*440*exp2((i-136)/36.)/rate);
    }
    void clear(){
        for(int i=0;i<N;++i)a[i]=b[i]=0;
        for(auto& x:bass)x=0;
        mass=tuning=0;
    }
    void push(double x){
        for(int i=0;i<N;++i){
            double y=x+coef[i]*a[i]-b[i];b[i]=a[i];a[i]=y;
        }
    }
    double chroma(double* c,double scale){
        double p[N],peak=0,avg=0;
        for(int i=0;i<N;++i){
            p[i]=std::max(0.,a[i]*a[i]+b[i]*b[i]-coef[i]*a[i]*b[i]);
            a[i]=b[i]=0;
            peak=std::max(peak,p[i]);avg+=p[i]/N;
        }
        // Reject broadband frames and weak attacks. Estimate tuning from resolved peaks.
        if(scale<=0 || peak<scale*.0008 || peak<5*avg)return 0;
        double off=0,norm=0;
        for(int i=72;i<N-1;++i)if(p[i]>peak*.04&&p[i]>p[i-1]&&p[i]>=p[i+1]){
            double w=sqrt(p[i]);
            off+=w*(i%3-1);norm+=w;
        }
        if(norm>0)tuning=.75*tuning+.25*off/norm;
        double bins[72]{},total=0,low[12]{},lowSum=0;
        for(int i=0;i<72;++i){
            double t=i<24?0:tuning;
            bins[i]=(1-std::abs(t))*p[3*i+1]+std::abs(t)*p[3*i+(t<0?0:2)];
        }
        // Harmonic pitch class profile with octave folding and a separate bass histogram.
        for(int i=0;i<72;++i){
            double e=bins[i];
            if(e<std::max(.00065*scale,.009*peak)||(i&&e<=bins[i-1])||(i<71&&e<bins[i+1]))continue;
            double w=sqrt(e);
            if(i<24){low[i%12]+=w;lowSum+=w;}
            if(i<12)w*=.65;
            c[i%12]+=w;total+=w;
        }
        if(lowSum>0){for(int i=0;i<12;i++)bass[i]+=low[i]/lowSum;++mass;}
        return total;
    }
    // Pearson correlation with major and minor Krumhansl-Schmuckler profiles.
    double correlation(int k,const double* h,double sum)const{
        static constexpr double profiles[][12]={
            {6.35,2.23,3.48,2.33,4.38,4.09,2.52,5.19,2.39,3.66,2.29,2.88},
            {6.33,2.68,3.52,5.38,2.60,3.53,2.54,4.75,3.98,2.69,3.34,3.17}};
        auto p=profiles[k/12];double mean=0,xy=0,xx=0,yy=0;
        for(int i=0;i<12;++i)mean+=p[i]/12;
        for(int i=0;i<12;++i){
            double x=h[(k+i)%12]-sum/12,y=p[i]-mean;
            xy+=x*y;xx+=x*x;yy+=y*y;
        }
        return xy/std::sqrt(xx*yy+1e-16);
    }
};
