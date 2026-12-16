#pragma once
#import <Foundation/Foundation.h>
#import "Controls.h"

// The direction cluster mirrors the face buttons only in single-left mode.
static id defaultAction(int mode,int layer,int button){
 if(!(activeMask(mode)&(1u<<button)))return @0;
 if(leftOnly(mode)){
    if(button>=16&&button<=19){
       const int face[]={2,1,3,0};
       button=face[button-16];
    }else if(button==23)button=7;
 }
 if(layer==JG_CHORD){
    if(button==8||button==9)return @(JG_NEXT);
    if(button==1)return @(JG_VOLUME_UP);
    if(button==2)return @(JG_VOLUME_DOWN);
 }
 if(layer!=JG_TAP)return @0;
 switch(button){
    case 3:return @(JG_CLICK);
    case 7:return @(JG_SCROLL_LOCK);
    case 10:case 11:return @[@48,@0,@"Tab"];
    case 8:case 9:return @(JG_FOCUS_NEXT);
    default:return @0;
 }
}
