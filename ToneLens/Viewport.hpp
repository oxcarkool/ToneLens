#pragma once
struct Viewport {
    const float sx,sy;
    Viewport(unsigned w,unsigned h):sx(w/560.f),sy(h/350.f){}
    bool valid()const{return sx>0 && sy>0;}
    int x(double pixel)const{return int(pixel/sx);}
    int y(double pixel)const{return int(pixel/sy);}
};
