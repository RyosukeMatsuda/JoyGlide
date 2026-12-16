#import "Macro.h"
#include <assert.h>
int main(void){@autoreleasepool{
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
