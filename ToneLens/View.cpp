#include "DistrhoUI.hpp"
#include <string>
#include <cstdio>
#include <cstdlib>
#include <chrono>
START_NAMESPACE_DISTRHO
class Panel: public UI {
    using Clock=std::chrono::steady_clock;
    Clock::time_point start;
    int v[6]{},chosen=0;
    std::string status="Ableton Live   /   ToneLensBridge",path,nonce;
    std::string title(int k){
        const char* note[]={"C","C#","D","Eb","E","F","F#","G","Ab","A","Bb","B"};
        return k?std::string(note[(k-1)%12])+(k>12?" menor":" mayor"):"---";
    }
    void box(int x,int y,int w,int h,int color){
        beginPath();roundedRect(x,y,w,h,9);ink(color);fill();
    }
    void ink(int c){fillColor(c>>16,(c>>8)&255,c&255);}
    void label(int x,int y,int size,std::string s,int color=0xf4f6fe){
        ink(color);fontSize(size);text(x,y,s.c_str(),nullptr);
    }
    void control(int i,int value){
        editParameter(i,true);setParameterValue(i,value);editParameter(i,false);
        v[i]=value;
    }
    void transmit(){
        int k=manual?manual:v[2+chosen]; if(!k)return;
        start=Clock::now();
        nonce=std::to_string(start.time_since_epoch().count());
        std::string tmp=path+nonce;
        FILE* f=fopen(tmp.c_str(),"w");
        bool ok=false;
        if(f){fprintf(f,"%s %d\n",nonce.c_str(),k);ok=fclose(f)==0&&rename(tmp.c_str(),path.c_str())==0;}
        status=ok?"Esperando a Live...":"Error de escritura";
        if(!ok)nonce.clear();
    }
public:
    Panel():UI(560,350){
        loadSharedResources();
        const char* home=getenv("HOME");
        path=std::string(home?home:"")+"/Library/Caches/ToneLens.request";
    }
    void parameterChanged(uint32_t i,float x)override{
        if(i<6){v[i]=int(x+.5);repaint();}
    }
    void uiIdle()override{
        if(nonce.empty())return;
        FILE* f=fopen((path+".ack").c_str(),"r");
        if(f){
            char id[64],msg[128];
            if(fscanf(f,"%63s %127[^\n]",id,msg)==2&&id==nonce){status=msg;nonce.clear();}
            fclose(f);
        }
        if(!nonce.empty()&&Clock::now()-start>std::chrono::seconds(4)){
            status="Sin respuesta de ToneLensBridge";nonce.clear();
        }
        if(nonce.empty())repaint();
    }
    bool flats=true,options=false;
    int manual=0;
    int current(){return manual?manual:v[2+chosen];}
    std::string root(int k){
        const char *notes[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B",
                             "C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
        return k?notes[(flats?12:0)+(k-1)%12]:"--";
    }
    bool onMouse(const MouseEvent& e)override{
        if(!e.press||e.button!=1)return false;
        int x=e.pos.getX(),y=e.pos.getY();
        if(y<46&&x<80){control(0,0);control(1,1);chosen=manual=0;v[2]=v[3]=v[4]=0;options=false;}
        else if(y<46&&x>456){control(0,!v[0]);chosen=manual=0;options=false;}
        else if(y>282&&y<326&&x>=135&&x<205)flats=x<170;
        else if(y>282&&y<326&&x>=210&&x<=350&&current()&&nonce.empty()){control(0,1);transmit();}
        else if(y>202&&y<251&&v[2]){
            if(options&&x>75&&x<485){chosen=(x-75)/137;manual=0;control(0,1);}
            options=!options;
        }else if(y>=95&&y<=197){
            int k=current()?current():1;
            if(x>295&&x<440)manual=k>12?k-12:k+12;
            else manual=((k-1+(x<135?11:1))%12)+1+(k>12?12:0);
            control(0,1);options=false;
        }
        repaint();return true;
    }
    void onNanoDisplay()override{
#include "Face.inc"
    }
};
UI* createUI(){return new Panel;}
END_NAMESPACE_DISTRHO
