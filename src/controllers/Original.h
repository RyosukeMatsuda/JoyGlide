#pragma once
#import <Foundation/Foundation.h>
#import <IOKit/hid/IOHIDManager.h>
#import "Report.h"

// Listen only to Nintendo's original Joy-Con controllers. No exclusive access or writes.
@interface JGOriginal : NSObject {
 IOHIDManagerRef manager;
}
@property(nonatomic) JGFrame frame;
@property(nonatomic) double last;
@property(nonatomic) IOReturn status;
@property(nonatomic) BOOL present;
@property(nonatomic) BOOL needsNeutral;
@end

@implementation JGOriginal
static void originalReport(void *context,IOReturn result,void *sender,IOHIDReportType type,
                           uint32_t reportID,uint8_t *data,CFIndex length){
 JGOriginal *link=(__bridge JGOriginal*)context;
 JGFrame frame;
 if(result!=kIOReturnSuccess||type!=kIOHIDReportTypeInput||reportID!=0x30||
    !parseOriginal(data,length,&frame))return;
 double t=NSProcessInfo.processInfo.systemUptime;
 if(!link.last||t-link.last>.2)link.needsNeutral=YES;
 link.frame=frame;link.last=t;link.status=kIOReturnSuccess;link.present=YES;
}
static void originalDevice(void *context,IOReturn result,void *sender,IOHIDDeviceRef device){
 JGOriginal *link=(__bridge JGOriginal*)context;
 link.present=YES;link.status=result;link.needsNeutral=YES;
}
static void originalRemoved(void *context,IOReturn result,void *sender,IOHIDDeviceRef device){
 JGOriginal *link=(__bridge JGOriginal*)context;
 link.last=0;link.present=NO;link.status=0;link.needsNeutral=YES;
}
-(instancetype)initLeft:(BOOL)left{
 if((self=[super init])){
    manager=IOHIDManagerCreate(NULL,0);
    if(!manager)return nil;
    IOHIDManagerSetDeviceMatching(manager,(__bridge CFDictionaryRef)@{@"VendorID":@0x057e,@"ProductID":@(left?0x2006:0x2007),@"Transport":@"Bluetooth"});
    IOHIDManagerRegisterDeviceMatchingCallback(manager,originalDevice,(__bridge void*)self);
    IOHIDManagerRegisterDeviceRemovalCallback(manager,originalRemoved,(__bridge void*)self);
    IOHIDManagerRegisterInputReportCallback(manager,originalReport,(__bridge void*)self);
    IOHIDManagerScheduleWithRunLoop(manager,CFRunLoopGetMain(),kCFRunLoopCommonModes);
    _status=IOHIDManagerOpen(manager,0);
 }
 return self;
}
-(void)dealloc{
 if(manager){
    IOHIDManagerUnscheduleFromRunLoop(manager,CFRunLoopGetMain(),kCFRunLoopCommonModes);
    IOHIDManagerClose(manager,0);CFRelease(manager);
 }
}
@end
