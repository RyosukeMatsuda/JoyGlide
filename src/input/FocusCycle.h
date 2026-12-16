#pragma once
#import <Cocoa/Cocoa.h>
#import <ApplicationServices/ApplicationServices.h>

// Keep only window references. Do not inspect document titles, tabs or URLs.
static id focusAttr(id element,NSString *name){
 if(!element)return nil;
 CFTypeRef value=NULL;
 AXUIElementCopyAttributeValue((__bridge AXUIElementRef)element,(__bridge CFStringRef)name,&value);
 return CFBridgingRelease(value);
}
@interface JGFocusTarget:NSObject
@property(nonatomic,strong) NSRunningApplication *app;
@property(nonatomic,strong) id ax,window;
@end
@implementation JGFocusTarget
-(BOOL)current{
 if(![self.app isEqual:NSWorkspace.sharedWorkspace.frontmostApplication])return NO;
 return !self.window||[self.window isEqual:focusAttr(self.ax,@"AXFocusedWindow")];
}
-(BOOL)raiseWindow{
 if(self.app.terminated||self.app.hidden)return NO;
 if(!self.window){
    [NSApp activateIgnoringOtherApps:YES];
    [NSApp.mainWindow makeKeyAndOrderFront:nil];
    return YES;
 }
 if(![focusAttr(self.window,@"AXRole") isEqual:@"AXWindow"]||
    [focusAttr(self.window,@"AXMinimized") boolValue])return NO;
 AXUIElementRef app=(__bridge AXUIElementRef)self.ax;
 AXUIElementRef window=(__bridge AXUIElementRef)self.window;
 AXUIElementSetAttributeValue(app,kAXFrontmostAttribute,kCFBooleanTrue);
 AXUIElementSetAttributeValue(window,kAXMainAttribute,kCFBooleanTrue);
 AXUIElementPerformAction(window,kAXRaiseAction);
 return YES;
}
@end

// CG gives the stacking order across displays. AX distinguishes separate
// windows of the same process (e.g. a browser window playing a video).
static NSArray<JGFocusTarget*> *focusSnapshot(NSRunningApplication *front,NSArray *running){
 NSMutableDictionary *apps=[NSMutableDictionary dictionary];
 for(NSRunningApplication *app in running){
    if(app.activationPolicy!=NSApplicationActivationPolicyRegular||app.terminated||app.hidden)continue;
    if(app.processIdentifier==getpid()&&![app isEqual:front])continue;
    apps[@(app.processIdentifier)]=app;
 }
 NSMutableArray *result=[NSMutableArray array];
 NSMutableDictionary *byPID=[NSMutableDictionary dictionary];
 NSArray *windows=CFBridgingRelease(CGWindowListCopyWindowInfo(kCGWindowListOptionOnScreenOnly|kCGWindowListExcludeDesktopElements,kCGNullWindowID));
 for(NSDictionary *info in windows){
    if([info[(id)kCGWindowLayer] intValue]!=0||[info[(id)kCGWindowAlpha] doubleValue]<=0)continue;
    NSNumber *pid=info[(id)kCGWindowOwnerPID];
    NSRunningApplication *app=apps[pid];if(!app)continue;
    NSMutableArray *available=byPID[pid];
    if(!available){
       available=[NSMutableArray array];byPID[pid]=available;
       if(app.processIdentifier==getpid()){
          JGFocusTarget *target=[JGFocusTarget new];target.app=app;[available addObject:target];
       }else{
          AXUIElementRef ref=AXUIElementCreateApplication(app.processIdentifier);
          AXUIElementSetMessagingTimeout(ref,.12);
          id ax=CFBridgingRelease(ref);
          for(id window in focusAttr(ax,@"AXWindows")){
             if(![focusAttr(window,@"AXSubrole") isEqual:@"AXStandardWindow"]||
                [focusAttr(window,@"AXMinimized") boolValue])continue;
             JGFocusTarget *target=[JGFocusTarget new];target.app=app;target.ax=ax;target.window=window;
             [available addObject:target];
          }
       }
    }
    if(!available.count)continue;
    JGFocusTarget *target=available.firstObject;
    [available removeObjectAtIndex:0];
    if([app isEqual:front]&&target.current)[result insertObject:target atIndex:0];
    else [result addObject:target];
 }
 return result.reverseObjectEnumerator.allObjects;
}

// Preserve survivors across laps even if macOS reordered windows when raising
// one of several windows belonging to the same application.
static NSArray *focusOrder(NSArray *previous,NSArray *fresh){
 if(!previous.count||!fresh.count)return fresh;
 NSMutableArray *remaining=[fresh mutableCopy],*ordered=[NSMutableArray array];
 JGFocusTarget *origin=remaining.lastObject;
 [remaining removeLastObject];
 for(JGFocusTarget *old in previous){
    NSUInteger i=[remaining indexOfObjectPassingTest:^BOOL(JGFocusTarget *item,NSUInteger idx,BOOL *stop){
       return [old.app isEqual:item.app]&&(item.window==old.window||[item.window isEqual:old.window]);
    }];
    if(i!=NSNotFound){[ordered addObject:remaining[i]];[remaining removeObjectAtIndex:i];}
 }
 [ordered addObjectsFromArray:remaining];[ordered addObject:origin];
 return ordered;
}

@interface JGFocusCycle:NSObject
@property(nonatomic,copy) NSArray<JGFocusTarget*> *targets;
@property(nonatomic) NSUInteger index,pending,generation;
@property(nonatomic) BOOL busy;
@property(nonatomic,copy) void (^failure)(void);
@end
@implementation JGFocusCycle
-(void)cancel{
 self.generation++;self.pending=0;self.targets=nil;self.busy=NO;
}
-(void)finish{
 self.busy=NO;
 if(self.pending)[self nextPending];
}
-(void)verify:(JGFocusTarget*)target retry:(BOOL)retry{
 NSUInteger generation=self.generation;
 dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(retry?120:220)*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
    if(generation!=self.generation)return;
    if(target.current){[self finish];return;}
    if(retry&&[target raiseWindow]){[self verify:target retry:NO];return;}
    [self tryNext];
 });
}
-(void)tryNext{
 while(self.index<self.targets.count){
    JGFocusTarget *target=self.targets[self.index++];
    if(!target.current&&[target raiseWindow]){
       [self verify:target retry:YES];return;
    }
 }
 self.targets=nil;
 if(self.failure)self.failure();
 [self finish];
}
-(void)nextPending{
 if(self.busy||!self.pending)return;
 self.pending--;self.busy=YES;
 if(self.index&&self.index<self.targets.count&&[self.targets[self.index-1] current]){
    [self tryNext];return;
 }
 NSWorkspace *workspace=NSWorkspace.sharedWorkspace;
 NSRunningApplication *front=workspace.frontmostApplication;
 NSArray *running=workspace.runningApplications;
 NSArray *previous=self.targets.lastObject.current?self.targets:nil;
 NSUInteger generation=self.generation;
 dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),^{
    NSArray *list=focusOrder(previous,focusSnapshot(front,running));
    dispatch_async(dispatch_get_main_queue(),^{
       if(generation!=self.generation)return;
       if(![workspace.frontmostApplication isEqual:front]){[self cancel];return;}
       self.targets=list;self.index=0;
       [self tryNext];
    });
 });
}
-(void)next{self.pending++;[self nextPending];}
@end
