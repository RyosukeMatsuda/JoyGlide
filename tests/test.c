#include "Controls.h"
#include <assert.h>
#include <stdio.h>
#include "Report.h"
#include "PlayerLight.h"
#include "Battery.h"
#include <string.h>
static void verifyReports(void){
 JGBattery battery={0};
 uint8_t power[63]={[31]=0xcf,[32]=0x0c,[33]=0x34};
 assert(estimateJoyBattery(0)==-1&&estimateJoyBattery(65535)==-1);
 assert(estimateJoyBattery(3685)==100&&estimateJoyBattery(2800)==5);
 updateJoyBattery(&battery,power,62);assert(!battery.samples);
 for(int i=0;i<31;i++)updateJoyBattery(&battery,power,63);
 assert(!battery.percent);
 updateJoyBattery(&battery,power,63);
 assert(battery.percent==50&&battery.charging);
 power[33]=0;
 for(int i=0;i<32;i++)updateJoyBattery(&battery,power,63);
 assert(!battery.charging&&battery.percent==50);
 power[32]=0;updateJoyBattery(&battery,power,63);assert(!battery.percent);
 const uint8_t steady[]={9,145,1,7,0,8,0,0,1,0,0,0,0,0,0,0};
 assert(sizeof playerOneLight==sizeof steady&&!memcmp(playerOneLight,steady,sizeof steady));
 for(int count=0;count<100;count++){
    assert(needsPlayerLight(RIGHT2,count)==(count==6));
    assert(needsPlayerLight(LEFT2,count)==(count==6));
    assert(!needsPlayerLight(PRO2,count));
 }
 uint8_t ad[]={0x53,5,1,0,3,0x7e,5,0x66,0x20};
 assert(modelAd(ad,sizeof ad)==RIGHT2);
 for(int i=0;i<9;i++)assert(!modelAd(ad,i));
 ad[7]=0x67;assert(modelAd(ad,9)==LEFT2);ad[7]=0x69;assert(modelAd(ad,9)==PRO2);
 uint8_t data[64]={0}; JGFrame f;
 for(int i=0;i<=64;i++)assert(parseFrame(data,i,&f)==(i==63));
 for(int x=0;x<4096;x++){
   int y=4095-x;
   data[13]=x;data[14]=(x>>8)|(y<<4);data[15]=y>>4;
   data[4]=x;
   assert(parseFrame(data,63,&f));
   assert(f.x==x&&f.y==y&&!!(f.keys&8)==((x>>3)&1)&&!!(f.keys&128)==((x>>7)&1));
 }
 uint8_t right[49]={0x30,0,0,0x88,0,0,0,0,0,0x6f,0xd8,0x77};
 assert(parseOriginal(right,sizeof right,&f));
 assert(f.x==2159 && f.y==1917 && f.keys==0x88);
 assert(!parseOriginal(right,48,&f));
 right[4]=0x29;right[5]=0xc4;right[6]=0x34;right[7]=0x12;right[8]=0xab;
 assert(parseOriginal(right,49,&f)&&f.lx==0x234&&f.ly==0xab1);
 assert((f.keys&activeMask(7))==0xc42900 && (f.keys&activeMask(5))==0x88);
 assert(activeMask(8)==(activeMask(7)|activeMask(5)));
 right[0]=0x3f;assert(!parseOriginal(right,49,&f));
 puts("BLE and original Joy-Con report tests passed");
}
static void verifyControls(void){
 assert(!(activeMask(0)&activeMask(1)));
 assert(activeMask(2)==0x7fff+(0xffu<<16));
 assert(activeMask(3)==((activeMask(2)&~0x300030u)|0x3000000u));
 assert(activeMask(4)==0xcf3fcfu);
 int map[26]={0},roles[]={JG_SCROLL,JG_CURSOR};
 Motion s[2]={0};JGAxis axes[]={{0,1},{1,0}};
 Output o=combine(s,axes,roles,0,20,12);
 assert(o.dx==20&&o.dy==0&&o.scroll==12);
 for(int i=0;i<26;i++){
    uint8_t p[63]={0};JGFrame f;
    p[4+i/8]=1<<(i%8);
    assert(parseFrame(p,63,&f)&&f.keys==(1u<<i));
    map[i]=JG_SHIFT_SCROLL;
    assert(scrollHeld(f.keys,map)&&!scrollHeld(~f.keys,map));
    o=combine(s,axes,roles,scrollHeld(f.keys,map),20,12);
    assert(o.dx==0&&o.dy==0&&o.scroll==12);
    map[i]=JG_CLICK;assert(!scrollHeld(f.keys,map));
 }
 for(int i=7;i<=23;i+=16){
    JGScrollLock lock={0};
    uint32_t trigger=1u<<i;
    map[i]=JG_SCROLL_LOCK;
    assert(scrollLockStep(&lock,0,trigger,map));
    assert(scrollLockStep(&lock,.12,0,map)&&lock.locked);
    assert(scrollLockStep(&lock,1,trigger,map));
    assert(scrollLockStep(&lock,2,0,map)&&lock.locked);
    assert(scrollLockStep(&lock,3,trigger,map));
    assert(!scrollLockStep(&lock,3.1,0,map));
    assert(scrollLockStep(&lock,4,trigger,map));
    assert(scrollLockStep(&lock,5,trigger,map));
    assert(!scrollLockStep(&lock,5.1,0,map));
    assert(!scrollLockStep(&lock,6,1u<<6,map));
    map[i]=JG_OFF;
 }
 roles[0]=JG_CURSOR;roles[1]=JG_DISABLED;
 o=combine(s,axes,roles,0,20,12);assert(!o.dx&&o.dy==-20&&!o.scroll);
 o=combine(s,axes,roles,1,20,12);assert(!o.dx&&!o.dy&&o.scroll==12);
 uint8_t p[63]={0};JGFrame f;
 for(int i=0;i<4096;i++){
    p[10]=i;p[11]=(i>>8)|((4095-i)<<4);p[12]=(4095-i)>>4;
    assert(parseFrame(p,63,&f)&&f.lx==i&&f.ly==4095-i&&!f.x&&!f.y);
 }
 puts("Control profiles, button masks and dual stick tests passed");
}
int main(void){
 JGPress g={0};
 assert(gestureJG(&g,0,1,0,0,0,0)==JG_TAP);
 assert(gestureJG(&g,1,1,0,1,1,0)==JG_NONE);
 assert(gestureJG(&g,1.5,1,1,1,1,0)==JG_HOLD);
 assert(gestureJG(&g,1.6,0,1,1,1,0)==JG_NONE);
 assert(gestureJG(&g,2,1,0,0,1,0)==JG_NONE);
 assert(gestureJG(&g,2.1,0,1,0,1,0)==JG_NONE);
 assert(gestureJG(&g,2.2,1,0,0,1,0)==JG_DOUBLE);
 assert(gestureJG(&g,3,1,0,1,1,1)==JG_CHORD);
 assert(gestureJG(&g,4,1,0,1,1,0)==JG_NONE);
 assert(gestureJG(&g,4.1,0,1,1,1,0)==JG_NONE);
 assert(gestureJG(&g,4.4,0,0,1,1,0)==JG_TAP);
 assert(JG_SPEED_MIN==2&&JG_SPEED_MAX==92);
 for(int rate=46;rate<=JG_SPEED_MAX;rate+=46){
    Motion m={0};
    assert(step(&m,1,0,0,1,0,rate,rate).dx==rate);
    assert(step(&m,0,1,0,1,1,rate,rate).scroll==rate);
 }
 verifyControls();
 verifyReports();
 for(int i=0;i<4;i++){
 int x=(int[]){0,1,0,-1}[i], y=(int[]){1,0,-1,0}[i];
 Motion m={0};
 #define run(a,b,z) step(&m,a,b,x,y,z,14,9)
 Output o=run(x,y,0);assert(o.dy==-14&&!o.scroll);
 o=run(x,y,1);assert(o.scroll==9&&!o.dx&&!o.dy);
 o=run(-x,-y,1);assert(o.scroll==-9);
 o=run(y,-x,1);assert(!o.dx&&!o.dy&&!o.scroll);
 o=run(y,-x,0);assert(o.dx==14&&!o.scroll);
 o=run(.1*x,.1*y,0);assert(!o.dx&&!o.dy&&!o.scroll);
 for(int j=0;j<10000;j++){
 o=run(sin(j),cos(j),j%2);
 assert(j%2?(!o.dx&&!o.dy):!o.scroll);
 }
 }
 puts("Motion tests passed");
}
