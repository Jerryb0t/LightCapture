#include <assert.h>
#include <stdio.h>
#include "lc_palette.h"
int main(void){
    assert(lc_hsv(0,1,1)==lc_rgb(255,0,0));
    assert(lc_hsv(1,1,1)==lc_rgb(255,0,0));
    assert(lc_hsv(1.0/3,1,1)==lc_rgb(0,255,0));
    assert(lc_hsv(2.0/3,1,1)==lc_rgb(0,0,255));
    assert(lc_hsv(1.0/6,1,1)==lc_rgb(255,255,0));
    assert(lc_hsv(.39,0,1)==lc_rgb(255,255,255));
    assert(lc_hsv(.39,1,0)==0);
    assert(lc_hsv(.60,.70,.24)==lc_rgb(18,35,61));
    puts("Screenshot palette HSV: hues, grayscale, brightness, and mixed color passed.");
}
