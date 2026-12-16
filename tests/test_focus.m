#import "FocusCycle.h"
#include <assert.h>
static JGFocusTarget *target(NSString *identity){
 JGFocusTarget *t=[JGFocusTarget new];
 t.app=NSRunningApplication.currentApplication;t.window=identity;
 return t;
}
int main(){@autoreleasepool{
 JGFocusTarget *a=target(@"a"),*b=target(@"b"),*c=target(@"c"),*d=target(@"d");
 NSArray *first=@[a,b,c];
 assert([focusOrder(nil,first) isEqual:first]);
 assert([focusOrder(first,@[b,a,c]) isEqual:first]);
 assert([focusOrder(first,@[d,b,c]) isEqual:(@[b,d,c])]);
 assert([focusOrder(first,@[c]) isEqual:@[c]]);
 assert(!focusOrder(first,@[]).count);
 JGFocusCycle *cycle=[JGFocusCycle new];
 cycle.targets=first;cycle.busy=YES;[cycle next];[cycle cancel];
 assert(!cycle.pending&&!cycle.targets&&!cycle.busy);
 puts("Window order, membership changes and cancellation passed");
}return 0;}
