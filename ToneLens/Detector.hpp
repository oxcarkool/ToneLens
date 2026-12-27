#pragma once
#include <cmath>
#include <algorithm>
struct Detector {
    // Goertzel bank from C2 through B6, after boxcar decimation.
    double a[60]{}, b[60]{}, coeff[60], hist[12]{}, window[4096];
    int n=0, count=0, stride, size, frames=0, key[3]{};
    double sum=0, energy=0, margin=0;
    double votes[24]{},cadence[24]{},seconds=0,period=0; int previous=-1,changes=0;
    int first=-1,last=-1,run=0,leader=-1,stable=0;
    void setup(double sr){
        stride=std::max(1,int(sr/8000));
        size=std::min(4096,int(.32*sr/stride));
        for(int i=0;i<size;i++) window[i]=.5-.5*cos(6.283185307*i/size);
        for(int j=0;j<60;j++) coeff[j]=2*cos(6.283185307*440*exp2((j-33)/12.)*stride/sr);
        period=double(size)*stride/sr;reset();
    }
    bool ready=false;
    void reset(){
        ready=false;
        for(int i=0;i<60;i++) a[i]=b[i]=0;
        for(auto& h:hist) h=0;
        for(auto& k:key) k=0;
        for(auto& w:votes) w=0;
        for(auto& h:cadence)h=0;seconds=0;changes=0;previous=-1;
        first=last=leader=-1;run=stable=0;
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
        if(seconds>0||power>=1e-8)seconds+=period;
        if(power<1e-8)return;
        for(int j=0;j<60;j++) if((!j||p[j]>p[j-1])&&(j==59||p[j]>=p[j+1])&&p[j]>power*size*size*.001){
            double w=sqrt(p[j]); c[j%12]+=w; total+=w;
        }
        if(total<=0)return;
        // Accumulate distinct harmonies. Cap the influence of a sustained chord.
        int chord=-1; double quality=0;
        for(int i=0;i<24;i++){
            double root=c[i%12]/total,third=c[(i+(i>=12?3:4))%12]/total,fifth=c[(i+7)%12]/total;
            double q=root+third+fifth+.12*root;
            if(std::min(root,std::min(third,fifth))>.066&&q>.49&&q>quality){chord=i;quality=q;}
        }
        if(chord!=last){last=chord;run=0;}
        ++run;
        if(chord>=0&&run>=2){
            if(first<0)first=chord;
            if(run==2&&previous!=chord){
                if(previous>=0){
                    ++changes;
                    int rel=(previous%12-chord%12+12)%12;
                    if(rel==7)cadence[chord]+=previous<12?1.:.65;
                    if(rel==5)cadence[chord]+=.38;
                    if(rel==10&&chord>=12)cadence[chord]+=.32;
                }
                previous=chord;
            }
            votes[chord]+=run==2?1.0:run<=5?.16:0;
        }
        if(chord<0||run<=5)
            for(int j=0;j<12;j++)hist[j]+=c[j]/total;
        ++frames;

        if(seconds<8)return;
        double totalVotes=0;
        for(double v:votes)totalVotes+=v;
        int diverse=0,notes=0;
        double sumHist=0;
        for(double h:hist)sumHist+=h;
        for(double h:hist)notes+=h>.052*sumHist;
        for(double w:votes)diverse+=w>=1;
        bool sparse=diverse<2||changes<2;
        if(notes<5 || (sparse && (notes<6 || frames<30)))return;
        const double profile[2][12]={{6,-4,2,-4,4,2,-4,5,-4,2,-4,1.5},{6,-4,2,4,-4,2,-4,5,2,-4,1.5,-2}};
        double incumbent=-100; double best[3]={-100,-100,-100}; int ids[3]={};
        for(int k=0;k<24;k++){
            double score=0;
            for(int i=0;i<12;i++)score+=hist[(k+i)%12]*profile[k/12][i]/sumHist;
            for(int i=0;i<24;i++)if(votes[i]){
                int delta=(i%12-k%12+12)%12;
                int degree=(delta+(k>=12?9:0))%12;
                bool fits=i<12?(degree==0||degree==5||degree==7):(degree==2||degree==4||degree==9);
                double weight=i==k?1.7:(k>=12&&delta==7&&i<12)?1.35:fits?.56:-.92;
                score+=weight*7*votes[i]/std::max(5.,totalVotes);
            }
            score+=6*cadence[k]/std::max(5.,totalVotes);
            if(k==first)score+=.52*std::min(1.,18./seconds);
            if(key[0]==k+1)incumbent=score;
            int id=k+1;
            for(int r=0;r<3;r++)if(score>best[r]){
                std::swap(score,best[r]);std::swap(id,ids[r]);
            }
        }
        if(leader!=ids[0]){leader=ids[0];stable=0;}
        ++stable;
        double gap=best[0]-best[1];
        bool strong=diverse>=3 && changes>=5 && stable>=8 && gap>.31 && votes[ids[0]-1]>=1.8 && best[0]>0;
        bool early=diverse>=3 && changes>=4 && stable>=5 && gap>.65 && votes[ids[0]-1]>=1.8 &&
            (diverse>=4 || cadence[ids[0]-1]>=1.);
        if(seconds<9.5 || (seconds<14.68 && !early && !(strong && seconds>=11.5)))return;
        if(sparse && (stable<5 || gap<.18 || best[0]<1.35))return;
        if(key[0] && key[0]!=ids[0]){
            if(stable*period<(ready?10:3) || best[0]-incumbent<(ready?.52:.22))return;
            ready=false;
        }
        if(strong && (changes>=5 || cadence[ids[0]-1]>=.65))ready=true;
        for(int i=0;i<3;i++)key[i]=ids[i];
        margin=ready?std::max(1.,std::min(100.,100*gap/best[0])):0;
    }
};
