-(void)openBluetooth:(id)sender{
 [NSWorkspace.sharedWorkspace openURL:[NSURL URLWithString:@"x-apple.systempreferences:com.apple.BluetoothSettings"]];
}
-(void)tickOriginal{
 if(original.needsNeutral){
    original.needsNeutral=NO;pad=nil;[self reset:nil];
 }
 if(original.last){
    if(nowJG()-original.last>.2){
       [self disarm];device.stringValue=JGText(@"Joy-Con (R)  /  入力停止",@"Joy-Con (R)  /  Input stopped");
       detail.stringValue=JGText(@"再接続してから「再検索」を押してください",@"Reconnect, then click Rescan");
       hint.stringValue=JGText(@"入力待ち",@"Waiting for input");live.stringValue=@"";retry.title=JGText(@"再検索",@"Rescan");return;
    }
    JGFrame f=original.frame;
    BOOL zr=(f.keys&128)!=0,a=(f.keys&8)!=0;
    device.stringValue=JGText(@"Joy-Con (R)  /  接続済み",@"Joy-Con (R)  /  Connected");
    detail.stringValue=JGText(@"初代 ・ Bluetooth HID",@"Original · Bluetooth HID");
    retry.title=JGText(@"再検索",@"Rescan");
    live.stringValue=zr?(a?@"ZR + A":@"ZR"):(a?@"A":JGText(@"スティック入力待ち",@"Waiting for stick input"));
    if([pause.title isEqual:JGText(@"再開",@"Resume")]||!trusted){
       [self disarm];hint.stringValue=trusted?JGText(@"一時停止中",@"Paused"):JGText(@"アクセシビリティを許可してください",@"Allow Accessibility access");return;
    }
    if(!ready){
       if(f.keys||abs(f.x-2048)>420||abs(f.y-2048)>420){
          hint.stringValue=JGText(@"ボタンとスティックを離してください",@"Release all buttons and sticks");return;
       }
       center[1]=(JGAxis){f.x,f.y};ready=YES;held=NO;
    }
    double x=(f.x-center[1].x)/1450.,y=(f.y-center[1].y)/1450.;
    if(!f.keys)live.stringValue=[NSString stringWithFormat:@"X %+.2f    Y %+.2f",x,y];
    [self originalOutputX:x y:y upX:0 upY:1 scroll:zr button:a];
    return;
 }
 NSArray<GCController*> *list=GCController.controllers;
 if(!pad||![list containsObject:pad]){
    pad=nil;
    for(GCController *c in list){
       NSString *name=[NSString stringWithFormat:@"%@ %@",c.vendorName,c.productCategory];
       if([name localizedCaseInsensitiveContainsString:@"Joy-Con"]&&
          ([name containsString:@"(R)"]||[name localizedCaseInsensitiveContainsString:@"Right"])&&
          ![name containsString:@"(L)"]){pad=c;break;}
    }
    [self reset:nil];item.button.title=@"JG";
    if(!pad){
       if(ticks%30==1||![retry.title isEqual:JGText(@"再検索",@"Rescan")]){
          BOOL busy=original.status==kIOReturnExclusiveAccess||[NSRunningApplication runningApplicationsWithBundleIdentifier:@"jp.0spec.JoyKeyMapper"].count;
          device.stringValue=original.present?JGText(@"Joy-Con (R)  /  入力待ち",@"Joy-Con (R)  /  Waiting for input"):JGText(@"Joy-Con (R)  /  接続待ち",@"Joy-Con (R)  /  Waiting for connection");
          detail.stringValue=busy?JGText(@"他の入力アプリを終了して再検索",@"Quit other input apps and rescan"):JGText(@"Bluetooth 設定で接続してください",@"Pair in Bluetooth settings");
          hint.stringValue=busy?JGText(@"入力の競合を確認してください",@"Check for other input apps"):JGText(@"接続待ち",@"Waiting for connection");
          retry.title=JGText(@"再検索",@"Rescan");live.stringValue=@"";
       }
       return;
    }
    retry.title=JGText(@"入力を再登録",@"Recalibrate");detail.stringValue=JGText(@"初代 ・ GameController",@"Original · GameController");
    device.stringValue=pad.vendorName?:JGText(@"コントローラー",@"Controller");
    NSArray *a=[prefs arrayForKey:@"mapping"];
    if(a.count==6&&[a[0] isEqual:device.stringValue]){
       stick=a[1];trigger=a[2];action=a[3];ux=[a[4] intValue];uy=[a[5] intValue];stage=3;
    }
 }
 if([pause.title isEqual:JGText(@"再開",@"Resume")]){hint.stringValue=JGText(@"一時停止中",@"Paused");item.button.title=@"JG Ⅱ";return;}
 GCPhysicalInputProfile *legacyProfile=pad.physicalInputProfile;
 NSDictionary<NSString*,GCControllerDirectionPad*> *d=legacyProfile.dpads;
 NSDictionary<NSString*,GCControllerButtonInput*> *b=legacyProfile.buttons;
 if(stage==0){
   hint.stringValue=JGText(@"1 / 3    縦持ちでスティックを真上に倒す",@"1 / 3    Hold upright and push the stick up");
   for(NSString *k in d){
      double x=d[k].xAxis.value,y=d[k].yAxis.value;
      if(fmax(fabs(x),fabs(y))>.72){
        stick=k;ux=fabs(x)>fabs(y)?(x>0?1:-1):0;uy=ux?0:(y>0?1:-1);stage=1;break;
      }
   }return;
 }
 double x=d[stick].xAxis.value,y=d[stick].yAxis.value;
 if(stage<3){
    hint.stringValue=stage==1?JGText(@"2 / 3    スティックを戻して ZR を押す",@"2 / 3    Release the stick and press ZR"):JGText(@"3 / 3    ZR を離して A を押す",@"3 / 3    Release ZR and press A");
    if(hypot(x,y)>.3)return;
    NSString *key=nil;for(NSString *k in b)if(b[k].isPressed){key=k;break;}
    if(!ready){ready=!key;return;}
    if(!key)return;
    if(stage==1){trigger=key;stage=2;ready=NO;return;}
    if([key isEqual:trigger])return;
    action=key;stage=3;ready=NO;
    [prefs setObject:@[device.stringValue,stick,trigger,action,@(ux),@(uy)] forKey:@"mapping"];return;
 }
 if(!d[stick]||!b[trigger]||!b[action]){hint.stringValue=JGText(@"入力を再登録してください",@"Please recalibrate");return;}
 BOOL zr=b[trigger].isPressed,a=b[action].isPressed;
 if(!ready){ready=!zr&&!a&&hypot(x,y)<.25;hint.stringValue=JGText(@"ボタンとスティックを離してください",@"Release all buttons and sticks");return;}
 [self originalOutputX:x y:y upX:ux upY:uy scroll:zr button:a];
}
-(void)originalOutputX:(double)x y:(double)y upX:(int)upX upY:(int)upY scroll:(BOOL)zr button:(BOOL)a{
 BOOL click=a&&!held;held=a;
 hint.stringValue=zr?JGText(@"ZR   •   縦スクロール",@"ZR   •   Scroll vertically"):JGText(@"カーソル移動    /    ZR でスクロール    /    A でクリック",@"Move pointer    /    ZR to scroll    /    A to click");
 NSString *title=zr?@"JG ↕":@"JG";
 if(![item.button.title isEqual:title])item.button.title=title;
 if(!trusted)return;
 Output o=step(&motion,x,y,upX,upY,zr,speed.doubleValue,wheel.doubleValue);
 if(reverse.state==NSControlStateValueOn)o.scroll=-o.scroll;
 sendOutput(o,click);
}
