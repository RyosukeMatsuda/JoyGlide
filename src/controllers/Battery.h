#pragma once
#include <stdint.h>
#include <stddef.h>

// Joy-Con 2 common BLE reports carry a voltage, not a percentage.
// Approximate remaining play time in broad steps. See NOTICE.md.
typedef struct { int samples,sum,chargeSamples,percent,charging; } JGBattery;
static int estimateJoyBattery(int mv){
 if(mv<2300||mv>4100)return -1;
 static const int thresholds[]={3090,3155,3195,3227,3260,3312,3384,3463,3548,3639};
 int i=0;
 while(i<10&&mv>=thresholds[i])i++;
 return i?10*i:5;
}
static void updateJoyBattery(JGBattery *g,const uint8_t *p,size_t n){
 if(n!=63)return;
 int mv=p[31]|(p[32]<<8);
 if(estimateJoyBattery(mv)<0){*g=(JGBattery){0};return;}
 g->sum+=mv;
 g->chargeSamples+=p[33]==0x34;
 if(++g->samples<32)return;
 int mean=g->sum/32;
 int next=estimateJoyBattery(mean);
 // Keep the prior estimate if noise alone could cross a threshold.
 if(!g->percent || (next>g->percent&&estimateJoyBattery(mean-6)>g->percent) ||
    (next<g->percent&&estimateJoyBattery(mean+6)<g->percent))g->percent=next;
 g->charging=g->chargeSamples>=28;
 g->sum=g->samples=g->chargeSamples=0;
}
