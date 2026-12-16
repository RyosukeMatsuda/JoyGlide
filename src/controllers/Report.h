#pragma once
#include <stddef.h>
#include <stdint.h>
enum {RIGHT2=0x66, LEFT2=0x67, PRO2=0x69};
#define RIGHT_MASK 0x0056ffu
#define LEFT_MASK  0xff2900u
#define PRO_MASK   0x3cf7fcfu
typedef struct {int x,y,lx,ly;uint32_t keys;} JGFrame;
static int modelAd(const uint8_t *p,size_t n){
 if(n<9||p[1]!=5||(p[0]!=0x53&&p[0]!=0x7e)||p[5]!=0x7e||p[6]!=5||p[8]!=0x20)return 0;
 return p[7];
}
static int parseFrame(const uint8_t *p,size_t n,JGFrame *out){
 if(n!=63)return 0;
 *out=(JGFrame){p[13]|((p[14]&15)<<8),(p[14]>>4)|(p[15]<<4),
                p[10]|((p[11]&15)<<8),(p[11]>>4)|(p[12]<<4),
                p[4]|(p[5]<<8)|(p[6]<<16)|((p[7]&3)<<24)};
 return 1;
}

// Original Joy-Con, Bluetooth standard full report (includes report ID).
static int parseOriginal(const uint8_t *p,size_t n,JGFrame *out){
 if(n!=49||p[0]!=0x30)return 0;
 *out=(JGFrame){.x=p[9]|((p[10]&15)<<8),.y=(p[10]>>4)|(p[11]<<4),
    .lx=p[6]|((p[7]&15)<<8),.ly=(p[7]>>4)|(p[8]<<4),
    .keys=p[3]|(p[4]<<8)|(p[5]<<16)};
 return 1;
}
