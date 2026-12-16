#pragma once
#include "Report.h"

// BLE player indicators: lower four bits are steady, upper four blink.
static const uint8_t playerOneLight[16]={0x09,0x91,0x01,0x07,0,8,0,0,0x01};
static int needsPlayerLight(int model,int packets){
 return (model==RIGHT2||model==LEFT2)&&packets==6;
}
