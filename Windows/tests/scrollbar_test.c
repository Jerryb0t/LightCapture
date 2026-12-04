#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "scrollbar_cleanup.h"
int main(void){
    enum {W=400,H=380};
    unsigned char *p=malloc(W*H*4);
    assert(p);
    memset(p,250,W*H*4);
    for(int y=90;y<145;y++)for(int x=W-16;x<W-9;x++)memset(p+(y*W+x)*4,128,3);
    for(int y=180;y<190;y++)for(int x=W-16;x<W-9;x++)memset(p+(y*W+x)*4,128,3);
    for(int y=220;y<255;y++)for(int x=W-16;x<W-9;x++){unsigned char *q=p+(y*W+x)*4;q[0]=145;q[1]=60;q[2]=50;}
    p[(100*W+20)*4]=80;
    assert(lc_remove_overlay_thumb(p,W,H)==55);
    assert(p[(120*W+W-14)*4]==250 && p[(185*W+W-14)*4]==128);
    assert(p[(231*W+W-14)*4]==145 && p[(100*W+20)*4]==80);
    free(p);
    puts("Long screenshot thumb cleanup preserves short, colored and off-edge content.");
}
