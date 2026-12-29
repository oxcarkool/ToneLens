        fontFace(NANOVG_DEJAVU_SANS_TTF);textAlign(ALIGN_CENTER|ALIGN_MIDDLE);
        auto plate=[&](int x,int y,int w,int h,int r,Color top,Color bottom){
            beginPath();roundedRect(x,y,w,h,r);
            fillPaint(linearGradient(x,y,x,y+h,top,bottom));fill();
        };
        plate(-1,-1,562,352,0,Color(22,22,23),Color(52,52,55));
        box(90,9,100,32,v[7]&&!v[0]?0x12604d:0x333c49);
        label(140,25,14,v[7]?(v[0]?"AUTO II":"AUTO ON"):"AUTO OFF",v[7]?0x89ffe1:0xd2deef);
        box(6,9,76,32,flash?0x168659:0x333c49);label(44,25,12,"RESET",0xcad1da);
        label(254,24,22,"Key",0xf2f6ff);label(322,24,22,"Detector",0xa7d6ff);
        label(507,25,12,v[0]?"HOLD":current()?"GLOBAL":"LISTEN",v[0]?0xd6bcff:0x96d9ff);
        plate(35,59,490,216,105,Color(3,6,16),Color(57,48,94));
        plate(28,50,504,216,108,Color(198,241,255),Color(160,133,255));
        plate(31,55,498,204,102,Color(121,201,247),Color(206,215,255));
        plate(38,63,484,192,96,Color(3,14,28),Color(34,61,99));
        beginPath();roundedRect(41,66,478,186,93);
        fillPaint(boxGradient(50,77,460,164,82,80,Color(41,108,181),Color(6,21,39)));fill();
        beginPath();roundedRect(42,67,476,184,92);
        fillPaint(radialGradient(260,150,8,174,Color(142,224,255),Color(42,146,244,0.f)));fill();
        int px[84],py[84]; unsigned seed=84329;
        for(int i=0;i<84;i++){
            px[i]=90+((seed=seed*1664525u+1013904223u)>>12)%380;
            py[i]=86+((seed=seed*1664525u+1013904223u)>>12)%141;
            for(int j=0;j<i;j++){
                int dx=px[i]-px[j],dy=py[i]-py[j];
                if(dx*dx+dy*dy<2320){
                    beginPath();moveTo(px[j],py[j]);lineTo(px[i],py[i]);
                    strokeColor(6,37,72,92);strokeWidth(.9);stroke();
                }
            }
            beginPath();circle(px[i],py[i],1+i%4);fillColor(6,37,72,103);fill();
        }
        int k=current();
        char progress[48];
        snprintf(progress,sizeof(progress),"%02d:%02d  /  %s",v[6]/60,v[6]%60,v[0]?"HOLD":k?(v[5]?"SONG KEY":"ESTIMATE"):v[6]<15?"SONG ANALYSIS":"INSUFFICIENT DATA");
        label(280,84,13,progress);
        label(87,153,27,"<",0xa6d6ff);label(473,153,27,">",0xa6d6ff);
        if(k){
            for(int dx=0;dx<3;dx++)label(215+dx,145,99,root(k));
            label(357,168,35,k>12?"Minor":"Major");
        }else label(280,152,23,v[6]<15?"Analyzing song...":"Need more harmony");
        if(options){
            for(int i=0;i<3;i++){
                int t=v[2+i];box(77+i*137,210,132,31,0x102848);
                label(143+i*137,225,15,root(t)+(t>12?" Minor":" Major"));
            }
        }else{
            box(192,211,176,27,0x102744);
            label(280,224,15,"+ Alternative Scales");
        }
        plate(142,290,56,26,13,Color(6,7,8),Color(21,22,24));
        beginPath();circle(flats?155:185,303,13);ink(0x307abb);fill();
        label(155,303,16,"b");label(185,303,16,"#");
        plate(211,284,138,38,19,Color(194,234,255),Color(179,160,255));
        plate(215,288,130,30,15,Color(23,60,106),Color(42,127,200));
        label(280,303,14,"TRANSMIT KEY",k?0xffffff:0xaabed8);
        label(420,303,12,v[0]?"HOLD":!k?"TUNING AUTO":!v[5]?"CONF LOW":v[5]<12?"CONF MED":"CONF HIGH",0xd8dcdf);
        label(68,337,11,"ToneLens 0.4.0",0xc1cbdf);
        label(155,337,11,online?"LIVE OK":"OFFLINE",online?0x76f1b0:0xffb468);
        const char* states[]={"Esperando tonalidad","Bridge sin conexion","Enviando a Live...","Live confirmo nota y modo","Revisa Root y Scale en Waves","Error de envio","Sin respuesta de Live"};
        std::string line=online?"Bridge conectado":"Activa ToneLensBridge en Control Surface";
        if(v[7]&&online)line=v[0]?"AUTO pausado":states[v[8]>=0&&v[8]<=6?v[8]:5];
        label(370,337,11,status.empty()?line:status,0xeaf2ff);
