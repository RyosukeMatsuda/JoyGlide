#import "Controls.h"
static void performJG(int op,NSArray *custom){
 if(op==JG_OFF||op==JG_SHIFT_SCROLL)return;
 if(op>=JG_CLICK&&op<=JG_MIDDLE){
    CGEventRef event=CGEventCreate(NULL);if(!event)return;
    CGPoint pt=CGEventGetLocation(event);CFRelease(event);
    CGEventType down[]={kCGEventLeftMouseDown,kCGEventRightMouseDown,kCGEventOtherMouseDown};
    CGEventType up[]={kCGEventLeftMouseUp,kCGEventRightMouseUp,kCGEventOtherMouseUp};
    int b=op-1;
    post(CGEventCreateMouseEvent(NULL,down[b],pt,(CGMouseButton)b));
    post(CGEventCreateMouseEvent(NULL,up[b],pt,(CGMouseButton)b));return;
 }
 CGKeyCode code=0;CGEventFlags flags=0;
 if(op==JG_CUSTOM){
    if(custom.count!=3)return;
    code=[custom[0] unsignedShortValue];flags=[custom[1] unsignedLongLongValue];
 }else{
    static const CGKeyCode codes[]={48,48,33,30,13,17,36,49,53,126,125,123,124,116,121,24,27,8,9,6};
    if(op<JG_PREVIOUS||op>JG_UNDO)return;
    code=codes[op-JG_PREVIOUS];
    if(op==JG_PREVIOUS||op==JG_NEXT)flags=kCGEventFlagMaskControl|(op==JG_PREVIOUS?kCGEventFlagMaskShift:0);
    else if(op<=JG_NEW_TAB||op>=JG_ZOOMIN)flags=kCGEventFlagMaskCommand;
 }
 for(int i=0;i<2;i++){
   CGEventRef e=CGEventCreateKeyboardEvent(NULL,code,i==0);
   if(e){CGEventSetFlags(e,flags);post(e);}
 }
}
// Nintendo physical positions: A east, B south, X north, Y west.
static uint32_t readPro(GCExtendedGamepad *g,JGAxis *axes){
 axes[0]=(JGAxis){g.leftThumbstick.xAxis.value,g.leftThumbstick.yAxis.value};
 axes[1]=(JGAxis){g.rightThumbstick.xAxis.value,g.rightThumbstick.yAxis.value};
 uint32_t k=0;
 #define CHECK(i,b) if(g.b.isPressed)k|=1u<<(i)
 CHECK(0,buttonX);CHECK(1,buttonY);CHECK(2,buttonA);CHECK(3,buttonB);
 CHECK(6,rightShoulder);CHECK(7,rightTrigger);CHECK(8,buttonOptions);CHECK(9,buttonMenu);
 CHECK(10,rightThumbstickButton);CHECK(11,leftThumbstickButton);CHECK(12,buttonHome);
 CHECK(16,dpad.down);CHECK(17,dpad.up);CHECK(18,dpad.right);CHECK(19,dpad.left);
 CHECK(22,leftShoulder);CHECK(23,leftTrigger);
 #undef CHECK
 return k;
}
