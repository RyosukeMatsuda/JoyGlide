-(void)buildRecorder{
 recorder=[[NSPanel alloc] initWithContentRect:NSMakeRect(0,0,440,232) styleMask:NSWindowStyleMaskTitled backing:NSBackingStoreBuffered defer:NO];
 keyTitle=[NSTextField labelWithString:@""];
 keyTitle.frame=NSMakeRect(22,192,396,22);keyTitle.font=[NSFont boldSystemFontOfSize:16];
 [recorder.contentView addSubview:keyTitle];
 keyPreview=[[NSStackView alloc] initWithFrame:NSMakeRect(16,124,408,56)];
 keyPreview.orientation=NSUserInterfaceLayoutOrientationHorizontal;
 keyPreview.distribution=NSStackViewDistributionGravityAreas;
 [recorder.contentView addSubview:keyPreview];
 NSTextField *help=[NSTextField labelWithString:JGText(@"Macが先に反応するときは、下の修飾キーを選んで入力できます。",@"If macOS intercepts the shortcut, select modifiers below.")];
 help.font=[NSFont systemFontOfSize:12];help.textColor=NSColor.secondaryLabelColor;
 help.frame=NSMakeRect(22,99,400,20);[recorder.contentView addSubview:help];
 NSInteger flags[]={NSEventModifierFlagCommand,NSEventModifierFlagControl,NSEventModifierFlagOption,NSEventModifierFlagShift};
 for(int j=0;j<4;j++){
    keyMods[j]=[NSButton checkboxWithTitle:(@[@"⌘ Cmd",@"⌃ Ctrl",@"⌥ Opt",@"⇧ Shift"])[j] target:self action:@selector(changeMods:)];
    keyMods[j].tag=flags[j];keyMods[j].frame=NSMakeRect(22+j*78,69,78,22);
    [recorder.contentView addSubview:keyMods[j]];
 }
 NSArray *titles=@[@"Space",JGText(@"キャンセル",@"Cancel"),JGText(@"登録",@"Save")];
 SEL actions[]={@selector(recordSpace:),@selector(cancelKey:),@selector(saveKey:)};
 for(int j=0;j<3;j++){
    NSButton *b=[NSButton buttonWithTitle:titles[j] target:self action:actions[j]];
    b.frame=NSMakeRect(j==0?329:j==1?214:326,j==0?64:15,j==1?112:94,30);
    [recorder.contentView addSubview:b];
    if(j==2){saveKeyButton=b;b.keyEquivalent=@"\r";}
 }
}
-(void)previewFlags:(NSUInteger)flags key:(NSString*)key code:(NSUInteger)code{
 for(int j=0;j<4;j++)if(keyMods[j].state==NSControlStateValueOn)flags|=keyMods[j].tag;
 NSMutableArray *caps=[NSMutableArray array];
 if(flags&NSEventModifierFlagControl)[caps addObject:@"⌃"];
 if(flags&NSEventModifierFlagOption)[caps addObject:@"⌥"];
 if(flags&NSEventModifierFlagShift)[caps addObject:@"⇧"];
 if(flags&NSEventModifierFlagCommand)[caps addObject:@"⌘"];
 if(key)[caps addObject:key];
 pendingKey=key?@[@(code),@(flags),[caps componentsJoinedByString:@""]]:nil;
 saveKeyButton.enabled=pendingKey!=nil;
 for(NSView *v in keyPreview.views.copy)[keyPreview removeView:v];
 if(!caps.count)[caps addObject:JGText(@"キーを押してください",@"Press keys")];
 for(NSString *label in caps){
    NSTextField *cap=[NSTextField labelWithString:[NSString stringWithFormat:@"  %@  ",label]];
    cap.font=[NSFont systemFontOfSize:label.length>8?15:23 weight:NSFontWeightMedium];
    cap.textColor=NSColor.controlAccentColor;cap.drawsBackground=YES;cap.backgroundColor=NSColor.controlBackgroundColor;
    cap.wantsLayer=YES;cap.layer.cornerRadius=6;cap.layer.masksToBounds=YES;
    [cap sizeToFit];[keyPreview addView:cap inGravity:NSStackViewGravityCenter];
 }
}
-(void)changeMods:(id)sender{[self previewFlags:0 key:nil code:0];}
-(void)recordSpace:(id)sender{[self previewFlags:0 key:@"Space" code:49];}
-(void)cancelKey:(id)sender{[self render];}
-(void)saveKey:(id)sender{
 if(recording<0||!pendingKey)return;
 profile[[self binding:recording layer:layer.indexOfSelectedItem]]=pendingKey;
 [self persist];[self render];
}
-(NSEvent*)capture:(NSEvent*)e{
 if(recording<0||!recorder.isKeyWindow)return e;
 NSUInteger f=e.modifierFlags&(NSEventModifierFlagCommand|NSEventModifierFlagOption|NSEventModifierFlagShift|NSEventModifierFlagControl);
 if(e.type==NSEventTypeFlagsChanged){
   if(!pendingKey||f&~heldFlags)[self previewFlags:f key:nil code:0];
   heldFlags=f;return e;
 }
 if(e.isARepeat)return nil;
 if(e.keyCode==53){[self render];return nil;}
 if(e.keyCode==36&&pendingKey&&!f){[self saveKey:nil];return nil;}
 NSString *key=(@{@49:@"Space",@36:@"Return",@48:@"Tab",@51:@"Delete",@123:@"←",@124:@"→",@125:@"↓",@126:@"↑"})[@(e.keyCode)]?:[e charactersByApplyingModifiers:0].uppercaseString;
 if(!key.length||[key characterAtIndex:0]<33||[key characterAtIndex:0]>=0xf700)key=[NSString stringWithFormat:@"Key %d",e.keyCode];
 [self previewFlags:f key:key code:e.keyCode];return nil;
}
