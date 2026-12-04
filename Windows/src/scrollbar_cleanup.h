#ifndef LC_SCROLLBAR_CLEANUP_H
#define LC_SCROLLBAR_CLEANUP_H
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
static inline int lc_px_dist(const uint8_t *a,const uint8_t *b){
    int best=0;
    for(int c=0;c<3;c++){int d=abs(a[c]-b[c]);if(d>best)best=d;}
    return best;
}
static inline int lc_flat_flank(const uint8_t *row,int l,int r,const uint8_t *bg,int tolerance){
    for(int x=l;x<r;x++)if(lc_px_dist(row+x*4,bg)>tolerance)return 0;
    return 1;
}
static inline int lc_scrollbar_span(const uint8_t *row,int width,int *first,int *last){
    const int l0=width-32,r0=width-2;
    const uint8_t *bg=row+(width-36)*4;
    if(!lc_flat_flank(row,width-44,l0,bg,5))return 0;
    int l=-1,r=-1,n=0;
    for(int x=l0;x<r0;x++){
        const uint8_t *p=row+x*4;
        int lo=p[0],hi=p[0];
        for(int c=1;c<3;c++){if(p[c]<lo)lo=p[c];if(p[c]>hi)hi=p[c];}
        if(hi-lo<=24&&lo>=35&&hi<=226&&lc_px_dist(p,bg)>=16){
            if(l<0)l=x;
            r=x;n++;
        }
    }
    if(n<4||n>19||r-l+1!=n||l<=l0+1||r>=r0-1||
       !lc_flat_flank(row,l0,l,bg,12)||!lc_flat_flank(row,r+1,r0,bg,12))return 0;
    *first=l;*last=r;return 1;
}
static inline int lc_remove_overlay_thumb(uint8_t *pixels,int w,int h){
    if(!pixels||w<320||h<320||w>32768||h>32768||(size_t)w*h>24000000u)return 0;
    int cleaned=0,y=60;
    while(y<h-3){
        int first,last;
        if(!lc_scrollbar_span(pixels+(size_t)y*w*4,w,&first,&last)){y++;continue;}
        int end=y+1;
        for(;end<h-3;end++){
            int l,r;
            if(!lc_scrollbar_span(pixels+(size_t)end*w*4,w,&l,&r)||abs(l+r-first-last)>5)break;
        }
        if(end-y>=22)for(int k=y;k<end;k++){
            uint8_t *row=pixels+(size_t)k*w*4;
            const uint8_t *bg=row+(w-36)*4;
            int l,r;
            if(lc_scrollbar_span(row,w,&l,&r))for(int x=l;x<=r;x++){
                uint8_t *p=row+x*4;for(int c=0;c<3;c++)p[c]=bg[c];
            }
            cleaned++;
        }
        y=end;
    }
    return cleaned;
}
#endif
