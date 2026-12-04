#ifndef LC_PALETTE_H
#define LC_PALETTE_H

/* COLORREF channel order, also usable by the portable tests. */
static inline unsigned lc_rgb(unsigned r,unsigned g,unsigned b){return r|(g<<8)|(b<<16);}
static inline double lc_unit(double x){return x<0?0:x>1?1:x;}
static inline unsigned lc_hsv(double h,double s,double v){
    h=lc_unit(h);s=lc_unit(s);v=lc_unit(v);
    double f=h*6;
    int k=(int)f;
    f-=k;
    double p=v*(1-s),q=v*(1-s*f),t=v*(1-s*(1-f)),r,g,b;
    switch(k%6){
    case 0:r=v;g=t;b=p;break;
    case 1:r=q;g=v;b=p;break;
    case 2:r=p;g=v;b=t;break;
    case 3:r=p;g=q;b=v;break;
    case 4:r=t;g=p;b=v;break;
    default:r=v;g=p;b=q;break;
    }
    return lc_rgb((unsigned)(r*255+.5),(unsigned)(g*255+.5),(unsigned)(b*255+.5));
}
#endif
