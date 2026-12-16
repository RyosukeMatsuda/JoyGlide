#pragma once
#import <Cocoa/Cocoa.h>
#import <ApplicationServices/ApplicationServices.h>

// Only explicit Session menu commands are eligible. Never send a key to the
// frontmost app, infer voice state from window visibility, or stop Skydive.
typedef NS_ENUM(NSInteger,JGVoiceState){JGVoiceUnknown,JGVoiceIdle,JGVoiceActive};
static id voiceAttr(id element,NSString *name){
 if(!element)return nil;
 CFTypeRef value=NULL;
 AXUIElementCopyAttributeValue((__bridge AXUIElementRef)element,(__bridge CFStringRef)name,&value);
 return CFBridgingRelease(value);
}
static BOOL voicePress(id item,NSString *expected){
 if(![voiceAttr(item,@"AXTitle") isEqual:expected]||![voiceAttr(item,@"AXEnabled") boolValue])return NO;
 return AXUIElementPerformAction((__bridge AXUIElementRef)item,kAXPressAction)==kAXErrorSuccess;
}
@interface JGVoiceSession:NSObject
@property(nonatomic,strong) NSRunningApplication *app;
@property(nonatomic,strong) id ax;
-(JGVoiceState)state;
-(BOOL)changeFrom:(JGVoiceState)state;
-(BOOL)hideComposer;
@end
@implementation JGVoiceSession
-(instancetype)init{
 if((self=[super init])){
    NSArray *apps=[NSRunningApplication runningApplicationsWithBundleIdentifier:@"com.openai.sky.dive"];
    if(apps.count==1){
       _app=apps.firstObject;
       AXUIElementRef ref=AXUIElementCreateApplication(_app.processIdentifier);
       AXUIElementSetMessagingTimeout(ref,.15);
       _ax=CFBridgingRelease(ref);
    }
 }
 return self;
}
-(NSDictionary*)commands{
 if(!self.app||self.app.terminated)return @{};
 id bar=voiceAttr(self.ax,@"AXMenuBar");
 for(id group in voiceAttr(bar,@"AXChildren")){
    if(![voiceAttr(group,@"AXTitle") isEqual:@"Session"])continue;
    NSMutableDictionary *items=[NSMutableDictionary dictionary];
    for(id menu in voiceAttr(group,@"AXChildren"))for(id item in voiceAttr(menu,@"AXChildren")){
       NSString *name=voiceAttr(item,@"AXTitle");
       if(name&&[voiceAttr(item,@"AXEnabled") boolValue])items[name]=item;
    }
    return items;
 }
 return @{};
}
-(JGVoiceState)state{
 NSDictionary *items=self.commands;
 BOOL start=items[@"Start Voice"]!=nil,stop=items[@"Stop Voice"]!=nil;
 if(start==stop)return JGVoiceUnknown;
 return stop?JGVoiceActive:JGVoiceIdle;
}
-(BOOL)changeFrom:(JGVoiceState)state{
 if(state==JGVoiceUnknown||self.state!=state)return NO;
 NSString *name=state==JGVoiceActive?@"Stop Voice":@"Start Voice";
 if(!voicePress(self.commands[name],name))return NO;
 if(state==JGVoiceIdle&&self.app.hidden)[self.app unhide];
 return YES;
}
-(BOOL)hideComposer{
 if(self.state!=JGVoiceIdle)return NO;
 if(self.app.hidden)return YES;
 id hide=self.commands[@"Hide Composer"];
 if(hide)return voicePress(hide,@"Hide Composer");
 // Skydive's floating panels are AXSystemDialog windows. Avoid hiding
 // normal settings or document windows if another one is open.
 NSArray *windows=voiceAttr(self.ax,@"AXWindows");
 if(!windows)return NO;
 if(!windows.count)return YES;
 for(id window in windows)if(![voiceAttr(window,@"AXSubrole") isEqual:@"AXSystemDialog"])return NO;
 return self.state==JGVoiceIdle&&[self.app hide];
}
@end

@interface JGVoiceToggle:NSObject
@property(nonatomic,strong) JGVoiceSession *session;
@property(nonatomic) BOOL stopping;
@property(nonatomic) NSUInteger attempts;
@property(nonatomic,copy) void (^failure)(void);
@end
@implementation JGVoiceToggle
-(void)cancel{self.session=nil;}
-(void)finish:(BOOL)ok{
 self.session=nil;
 if(!ok&&self.failure)self.failure();
}
-(void)poll:(JGVoiceSession*)session{
 if(self.session!=session)return;
 JGVoiceState state=session.state;
 if(self.stopping&&state==JGVoiceIdle){[self finish:session.hideComposer];return;}
 if(!self.stopping&&state==JGVoiceActive){[self finish:YES];return;}
 if(++self.attempts>=24){[self finish:NO];return;}
 dispatch_after(dispatch_time(DISPATCH_TIME_NOW,200*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
    [self poll:session];
 });
}
-(void)toggle:(JGVoiceSession*)session{
 if(self.session)return;
 JGVoiceState state=session.state;
 if(state==JGVoiceUnknown||![session changeFrom:state]){[self finish:NO];return;}
 self.session=session;self.stopping=state==JGVoiceActive;self.attempts=0;
 dispatch_after(dispatch_time(DISPATCH_TIME_NOW,200*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
    [self poll:session];
 });
}
@end
