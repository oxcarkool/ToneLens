#pragma once
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <unistd.h>
#include <pthread.h>
#include <sys/stat.h>
struct AutoSender {
    std::atomic<int> target{0},state{0};
    std::atomic<bool> stop{false};
    pthread_t thread{};
    bool started=false;
    static void* entry(void* ptr){static_cast<AutoSender*>(ptr)->loop();return nullptr;}
    AutoSender(){started=pthread_create(&thread,nullptr,entry,this)==0;if(!started)state=5;}
    ~AutoSender(){stop=true;if(started)pthread_join(thread,nullptr);}
    void loop(){
        const char* home=getenv("HOME");if(!home){state=5;return;}
        char path[2048],beat[2060],ack[2060],tmp[2112],id[64]={};
        snprintf(path,sizeof path,"%s/Library/Caches/ToneLens.request",home);
        snprintf(beat,sizeof beat,"%s.live",path);snprintf(ack,sizeof ack,"%s.ack",path);
        snprintf(tmp,sizeof tmp,"%s.%p",path,(void*)this);
        int sent=0,ticks=0;
        while(!stop){
            usleep(100000);
            int k=target.load();
            if(!k||stop){sent=0;state=0;continue;}
            struct stat info{};
            if(stat(beat,&info)||std::abs(difftime(time(nullptr),info.st_mtime))>=4){
                sent=0;state=1;continue;
            }
            if(sent!=k){
                timespec ts{};clock_gettime(CLOCK_REALTIME,&ts);
                snprintf(id,sizeof id,"auto%ld-%ld-%p",long(ts.tv_sec),long(ts.tv_nsec),(void*)this);
                FILE* f=fopen(tmp,"w");
                if(!f){state=5;sent=k;continue;}
                fprintf(f,"%s %d\n",id,k);
                if(fclose(f)||target!=k||stop||rename(tmp,path)){unlink(tmp);state=5;sent=k;continue;}
                state=2;sent=k;ticks=0;
            }
            if(state!=2)continue;
            FILE* f=fopen(ack,"r");
            if(f){
                char token[64],msg[128];
                if(fscanf(f,"%63s %127[^\n]",token,msg)==2&&!strcmp(token,id))
                    state=strncmp(msg,"Aplicado en Live",16)==0?3:4;
                fclose(f);
            }
            if(++ticks>=40&&state==2){state=6;sent=0;}
        }
    }
};
