#include "DistrhoPlugin.hpp"
#include "Detector.hpp"
START_NAMESPACE_DISTRHO
class Lens : public Plugin {
    Detector d;
    bool hold=false;
public:
    Lens():Plugin(6,0,0){d.setup(getSampleRate());}
    const char* getLabel()const override{return "ToneLens";}
    const char* getMaker()const override{return "ToneLens";}
    const char* getLicense()const override{return "ISC";}
    uint32_t getVersion()const override{return d_version(0,1,1);}
    int64_t getUniqueId()const override{return d_cconst('T','l','K','1');}
    void sampleRateChanged(double r)override{d.setup(r);}
    void initParameter(uint32_t i,Parameter& p)override{
        const char* names[]={"Hold","Reset","Key","AlternativeA","AlternativeB","Margin"};
        p.name=p.symbol=names[i];
        p.hints=kParameterIsInteger|(i>1?kParameterIsOutput:kParameterIsAutomatable|(i?kParameterIsTrigger:kParameterIsBoolean));
        p.ranges.max=i<2?1:i==5?100:24;
    }
    float getParameterValue(uint32_t i)const override{
        return i==0?hold:i==1?0:i==5?int(d.margin+.5):d.key[i-2];
    }
    void setParameterValue(uint32_t i,float v)override{
        if(i==0)hold=v>.5;
        if(i==1&&v>.5)d.reset();
    }
    void run(const float** in,float** out,uint32_t len)override{
        for(uint32_t i=0;i<len;i++){
            float l=in[0][i],r=in[1][i];
            if(!hold)d.push(.5*(l+r));
            out[0][i]=l;out[1][i]=r;
        }
    }
};
Plugin* createPlugin(){return new Lens;}
END_NAMESPACE_DISTRHO
