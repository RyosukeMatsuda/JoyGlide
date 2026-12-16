#import "SkydiveVoice.h"
#include <assert.h>

// No AX actions, key events or real application state changes in these tests.
@interface FakeVoice:JGVoiceSession
@property(nonatomic) JGVoiceState actual;
@property(nonatomic) int starts,stops,hides;
@end
@implementation FakeVoice
-(JGVoiceState)state{return self.actual;}
-(BOOL)changeFrom:(JGVoiceState)state{
 if(state==JGVoiceActive)self.stops++;
 else if(state==JGVoiceIdle)self.starts++;
 else assert(0);
 return YES;
}
-(BOOL)hideComposer{assert(self.actual==JGVoiceIdle);self.hides++;return YES;}
@end

int main(void){@autoreleasepool{
 JGVoiceToggle *toggle=[JGVoiceToggle new];
 FakeVoice *s=[FakeVoice new];
 __block int failures=0;toggle.failure=^{failures++;};
 [toggle toggle:s];assert(failures==1&&!s.starts&&!s.stops);
 s.actual=JGVoiceIdle;
 [toggle toggle:s];[toggle toggle:s];assert(s.starts==1&&!s.stops);
 s.actual=JGVoiceActive;[toggle poll:s];assert(!toggle.session);
 [toggle toggle:s];assert(s.stops==1);
 [toggle poll:s];assert(!s.hides);
 s.actual=JGVoiceIdle;[toggle poll:s];assert(s.hides==1&&!toggle.session);
 [toggle toggle:s];s.actual=JGVoiceActive;[toggle poll:s];
 // Voice ended independently. Next press must start, never blindly stop.
 s.actual=JGVoiceIdle;[toggle toggle:s];assert(s.starts==3&&s.stops==1);
 s.actual=JGVoiceActive;[toggle poll:s];[toggle toggle:s];
 [toggle cancel];s.actual=JGVoiceIdle;[toggle poll:s];assert(s.hides==1);
 s.actual=JGVoiceActive;[toggle toggle:s];toggle.attempts=23;
 [toggle poll:s];assert(failures==2&&s.hides==1&&!toggle.session);
 puts("Voice state, independent stop, duplicate press, timeout and cancellation passed");
}return 0;}
