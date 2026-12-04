#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <stdint.h>
#include <math.h>
#include <string.h>
#include "feedback.h"
#define FRAMES 2160
#define RATE 24000
#define TAU 6.28318530717958647692
static unsigned char wav[3][44+FRAMES*2];
static BOOL ready;
static void le(unsigned char *b,uint32_t v,unsigned bytes){
    for(unsigned i=0;i<bytes;i++)b[i]=(unsigned char)(v>>(8*i));
}
static double click(double x,double strength,double freq,double edge){
    return x<0?0:fmin(x/.001,1)*strength*(.48*edge*exp(-x/.0045)+.22*sin(TAU*freq*x)*exp(-x/.006));
}
static void init_waves(void){
    for(int j=0;j<3;j++){
        unsigned char *b=wav[j];
        unsigned frames=j==LC_SHUTTER?2160:j==LC_COPY?1230:1040;
        memcpy(b,"RIFF",4);le(b+4,36+2*frames,4);memcpy(b+8,"WAVEfmt ",8);
        le(b+16,16,4);le(b+20,1,2);le(b+22,1,2);le(b+24,RATE,4);le(b+28,RATE*2,4);
        le(b+32,2,2);le(b+34,16,2);memcpy(b+36,"data",4);le(b+40,frames*2,4);
        uint32_t seed=0xa67b32d1;
        double previous=0;
        for(unsigned i=0;i<frames;i++){
            const double t=(double)i/RATE,release=1.0-(double)i/(frames-1);
            double s;
            if(j==LC_SHUTTER){
                seed=1664525u*seed+1013904223u;
                const double noise=(seed>>16)/32768.0-1;
                const double edge=noise-.68*previous;
                previous=noise;
                s=click(t,.78,1030,edge)+click(t-.034,.52,690,edge);
            }else{
                const double phase=j==LC_COPY?880*t+1900*t*t:670*t-820*t*t;
                s=sin(TAU*phase)*fmin(t/.006,1)*release*release*.24;
            }
            le(b+44+2*i,(uint16_t)(int16_t)round(fmin(1,fmax(-1,s))*32767.0),2);
        }
    }
    ready=TRUE;
}
void lc_sound_play(enum LcSound sound){
    if(!ready)init_waves();
    PlaySoundA((const char *)wav[sound],NULL,SND_MEMORY|SND_ASYNC|SND_NODEFAULT);
}
void lc_sound_stop(void){PlaySoundA(NULL,NULL,0);}
