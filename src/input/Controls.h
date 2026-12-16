#pragma once
#include "Report.h"
#include "Motion.h"
enum { JG_OFF,JG_CLICK,JG_SECONDARY,JG_MIDDLE,JG_SHIFT_SCROLL,JG_PREVIOUS,JG_NEXT,JG_BACK,JG_FORWARD,JG_CLOSE_TAB,JG_NEW_TAB,JG_ENTER,JG_SPACE,JG_ESC,JG_UP,JG_DOWN,JG_LEFT,JG_RIGHT,JG_PGUP,JG_PGDOWN,JG_ZOOMIN,JG_ZOOMOUT,JG_COPY,JG_PASTE,JG_UNDO,JG_CUSTOM,JG_VOLUME_UP=29,JG_VOLUME_DOWN,JG_FOCUS_NEXT,JG_SCROLL_LOCK };
enum { JG_CURSOR, JG_SCROLL, JG_DISABLED };
typedef struct {double x,y;} JGAxis;
static Output combine(Motion *states,JGAxis *axes,int *roles,int shift,double speed,double wheel){
 Output result={0};
 for(int i=0;i<2;i++){
    if(roles[i]==JG_DISABLED){states[i]=(Motion){0};continue;}
    Output o=step(states+i,axes[i].x,axes[i].y,0,1,roles[i]==JG_SCROLL||shift,speed,wheel);
    result.dx+=o.dx;result.dy+=o.dy;result.scroll+=o.scroll;
 }
 return result;
}
static uint32_t activeMask(int mode){
 switch(mode){
 case 0:return RIGHT_MASK;
 case 1:return LEFT_MASK;
 case 2:return RIGHT_MASK|LEFT_MASK;
 case 3:return PRO_MASK;
 case 5:return RIGHT_MASK&~(1u<<14);
 case 7:return LEFT_MASK;
 case 8:return (LEFT_MASK|RIGHT_MASK)&~(1u<<14);
 case 6:
 case 4:return PRO_MASK&~((3u<<24)|(1u<<14));
 default:return 0;
 }
}
static int originalMode(int m){return m==5||m==7||m==8;}
static int leftOnly(int m){return m==1||m==7;}
static int rightOnly(int m){return m==0||m==5;}
static int defaultModifier(int m){return leftOnly(m)?22:6;}
// A short press latches scrolling. A hold borrows it until release.
typedef struct {uint32_t down;double since;int locked;} JGScrollLock;
static int scrollLockStep(JGScrollLock *state,double now,uint32_t keys,const int *mapping){
 uint32_t down=0;
 for(int i=0;i<26;i++)if((keys&(1u<<i))&&mapping[i]==JG_SCROLL_LOCK)down|=1u<<i;
 if(down&&!state->down)state->since=now;
 if(!down&&state->down&&now-state->since<.45)state->locked=!state->locked;
 state->down=down;
 return state->locked||down;
}
static int scrollHeld(uint32_t keys,const int *mapping){
 for(int i=0;i<26;i++)if((keys&(1u<<i))&&mapping[i]==JG_SHIFT_SCROLL)return 1;
 return 0;
}

// Only defer a single press when another gesture needs its release or timeout.
typedef struct { double start, deadline; int pending, consumed; } JGPress;
enum { JG_NONE=-1, JG_TAP, JG_HOLD, JG_DOUBLE, JG_CHORD };
static int gestureJG(JGPress *s,double t,int down,int was,int hold,int twice,int chord){
 if(down&&!was){
    s->start=t;s->consumed=0;
    if(chord){s->pending=0;s->consumed=1;return JG_CHORD;}
    if(s->pending && t<=s->deadline){s->pending=0;s->consumed=1;return JG_DOUBLE;}
    if(!hold&&!twice)return JG_TAP;
 }
 if(s->pending && t>s->deadline){s->pending=0;return JG_TAP;}
 if(was&&!s->consumed){
    if(hold&&t-s->start>=.45){s->consumed=1;return JG_HOLD;}
    if(!down){
       if(twice){s->pending=1;s->deadline=t+.26;}
       else if(hold)return JG_TAP;
    }
 }
 return JG_NONE;
}
