#pragma once
#import <Foundation/Foundation.h>
#import "Controls.h"
static BOOL validNum(id x,int low,int high){
 return [x isKindOfClass:NSNumber.class]&&[x doubleValue]==[x intValue]&&[x intValue]>=low&&[x intValue]<=high;
}
static BOOL validAction(id a){
 if(validNum(a,0,JG_CUSTOM-1)||validNum(a,JG_VOLUME_UP,JG_VOLUME_DOWN))return YES;
 if(![a isKindOfClass:NSArray.class])return NO;
 NSArray *v=a;
 return v.count==3&&validNum(v[0],0,127)&&validNum(v[1],0,0x1e0000)&&!([v[1] intValue]&~0x1e0000)&&[v[2] isKindOfClass:NSString.class]&&[v[2] length]<=48;
}
static BOOL validMacro(id value){
 if(![value isKindOfClass:NSDictionary.class]||[value count]!=1)return NO;
 NSArray *steps=value[@"macro"];
 if(![steps isKindOfClass:NSArray.class]||!steps.count||steps.count>16)return NO;
 for(NSArray *step in steps){
    if(![step isKindOfClass:NSArray.class]||step.count!=2||!validNum(step[1],0,5000))return NO;
    if(!validAction(step[0])||[step[0] isEqual:@0]||[step[0] isEqual:@(JG_SHIFT_SCROLL)])return NO;
 }
 return YES;
}
// Each delay precedes its action. Advance once per input tick, never block the UI.
@interface JGPlayback:NSObject
@property(nonatomic,copy) NSArray *steps;
@property(nonatomic) NSUInteger index;
@property(nonatomic) double due;
@end
@implementation JGPlayback
-(void)start:(NSDictionary*)value at:(double)t{
 if(self.steps||!validMacro(value))return;
 self.steps=value[@"macro"];self.index=0;
 self.due=t+[self.steps[0][1] doubleValue]/1000.;
}
-(id)nextAt:(double)t{
 if(!self.steps||t<self.due)return nil;
 id action=self.steps[self.index][0];
 self.index++;
 if(self.index==self.steps.count)self.steps=nil;
 else self.due=t+[self.steps[self.index][1] doubleValue]/1000.;
 return action;
}
@end
