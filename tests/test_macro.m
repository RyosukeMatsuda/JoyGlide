#import "Macro.h"
#import "Defaults.h"
#import "LocalPage.h"
#include <assert.h>
int main(void){@autoreleasepool{
 for(int m=0;m<=8;m++){
   for(int i=8;i<=9;i++){
      assert([defaultAction(m,JG_TAP,i) intValue]==((activeMask(m)&(1u<<i))?JG_FOCUS_NEXT:JG_OFF));
      assert([defaultAction(m,JG_CHORD,i) intValue]==((activeMask(m)&(1u<<i))?JG_NEXT:JG_OFF));
      assert([defaultAction(m,JG_HOLD,i) intValue]==JG_OFF);
   }
   int left=leftOnly(m);
   for(int i=0;i<=2;i++)assert([defaultAction(m,JG_TAP,i) intValue]==JG_OFF);
   for(int i=16;i<=19;i++)if(i!=18)assert([defaultAction(m,JG_TAP,i) intValue]==JG_OFF);
   assert(defaultModifier(m)==(left?22:6));
   assert([defaultAction(m,JG_CHORD,left?17:1) intValue]==JG_VOLUME_UP);
   assert([defaultAction(m,JG_CHORD,left?16:2) intValue]==JG_VOLUME_DOWN);
   assert([defaultAction(m,JG_TAP,left?23:7) intValue]==JG_SCROLL_LOCK);
   for(int stick=10;stick<=11;stick++){
      id tap=defaultAction(m,JG_TAP,stick);
      if(activeMask(m)&(1u<<stick)){
         assert([tap isEqual:(@[@48,@0,@"Tab"])]&&validAction(tap));
      }else assert([tap isEqual:@0]);
      assert([defaultAction(m,JG_CHORD,stick) isEqual:@0]);
   }
   assert([defaultAction(m,JG_TAP,left?18:3) intValue]==JG_CLICK);
 }
 assert(validAction(@29)&&validAction(@30)&&!validAction(@28)&&!validAction(@31));
 JGPress press={0};
 for(int n=0;n<4;n++){
    assert(gestureJG(&press,n,1,0,0,0,1)==JG_CHORD);
    assert(gestureJG(&press,n+.01,1,1,0,0,1)==JG_NONE);
    assert(gestureJG(&press,n+.02,0,1,0,0,1)==JG_NONE);
 }
 assert(!localPageURL(nil)&&!localPageURL(@{@"url":@"file:///tmp/example"}));
 assert(!localPageURL(@{@"url":@"https://name@example.com/"}));
 assert(localPageURL(@{@"url":@"https://example.com/"}));
 for(int i=0;i<26;i++){
    assert(!localPageButton(i,0,NO));
    assert(localPageButton(i,0,YES)==(i==12||i==13));
 }
 for(int m=0;m<=8;m++)for(int i=12;i<=13;i++)assert([defaultAction(m,0,i) intValue]==JG_OFF);
 const uint32_t r=1u<<6,home=1u<<12,capture=1u<<13;
 assert(localPageTarget(r|home,r,YES,YES)==PageAlternate);
 assert(localPageTarget(r|home,r|home,YES,YES)==PageNone);
 assert(localPageTarget(home,r|home,YES,YES)==PageNone);
 assert(localPageTarget(r|home,home,YES,YES)==PageNone);
 assert(localPageTarget(home,0,YES,YES)==PagePrimary);
 const uint32_t leftShoulder=1u<<22;
 assert(localPageTarget(leftShoulder|capture,leftShoulder,YES,YES)==PageAlternate);
 assert(localPageTarget(leftShoulder|capture,leftShoulder|capture,YES,YES)==PageNone);
 assert(localPageTarget(capture,leftShoulder|capture,YES,YES)==PageNone);
 assert(localPageTarget(leftShoulder|capture,capture,YES,YES)==PageNone);
 assert(localPageTarget(leftShoulder|capture,leftShoulder,NO,YES)==PageNone);
 assert(localPageTarget(leftShoulder|capture,leftShoulder,YES,NO)==PagePrimary);
 assert(localPageTarget(leftShoulder|home,leftShoulder,YES,YES)==PagePrimary);
 assert(localPageTarget(r|capture,r,YES,YES)==PagePrimary);
 assert(localPageTarget(capture,0,YES,YES)==PagePrimary);
 assert(localPageTarget(r|home,r,NO,YES)==PageNone);
 assert(localPageTarget(r|home,r,YES,NO)==PagePrimary);
 JGPlayback *player=[JGPlayback new];
 NSArray *key=@[@49,@1048576,@"⌘Space"];
 NSDictionary *m=@{@"macro":@[@[@22,@0],@[key,@250],@[@23,@100]]};
 [player start:m at:1];
 assert([[player nextAt:1] isEqual:@22]);
 [player start:m at:1.1];
 assert(![player nextAt:1.24]);
 assert([[player nextAt:1.25] isEqual:key]);
 assert([[player nextAt:1.36] isEqual:@23]);
 assert(![player nextAt:2]);
 [player start:m at:2];player.steps=nil;assert(![player nextAt:3]);
 for(id bad in @[@[],@[@[m,@0]],@[@[@4,@10]],@[@[@1,@5001]],@[@[@1,@(-1)]],@[@[@[@128,@0,@"x"],@0]]]){
    assert(!validMacro(@{@"macro":bad}));
 }
 puts("Macro timing, cancellation and validation passed");
}}
