-(void)openBluetooth:(id)sender{
 [NSWorkspace.sharedWorkspace openURL:[NSURL URLWithString:@"x-apple.systempreferences:com.apple.BluetoothSettings"]];
}
-(void)tickOriginal{
 if(original.needsNeutral||originalLeft.needsNeutral){
    original.needsNeutral=NO;originalLeft.needsNeutral=NO;pad=nil;[self reset:nil];
 }
 if(mode!=5||original.last){
    JGAxis axes[2]={0};
    uint32_t keys=0;
    BOOL ok=YES;
    for(int i=0;i<2;i++){
       JGOriginal *link=i?original:originalLeft;
       if(!link)continue;
       BOOL fresh=link.last&&nowJG()-link.last<=.2;
       NSTextField *line=(mode==8&&i)?detail:device;
       line.stringValue=[NSString stringWithFormat:@"Joy-Con (%@)  /  %@",i?@"R":@"L",
           fresh?JGText(@"接続済み",@"Connected"):JGText(@"Bluetooth 設定で接続してください",@"Pair in Bluetooth settings")];
       if(!fresh){ok=NO;continue;}
       JGFrame f=link.frame;
       keys|=f.keys&(i?RIGHT_MASK:LEFT_MASK);
       axes[i]=i?(JGAxis){f.x,f.y}:(JGAxis){f.lx,f.ly};
    }
    if(mode!=8)detail.stringValue=JGText(@"初代 ・ Bluetooth HID",@"Original · Bluetooth HID");
    if(ok)for(int i=0;i<2;i++){
       if(role[i]==JG_DISABLED){axes[i]=(JGAxis){0};continue;}
       if(!ready){
          if(fabs(axes[i].x-2048)>450||fabs(axes[i].y-2048)>450){
             hint.stringValue=JGText(@"スティックを中央に戻してください",@"Center the stick");return;
          }
          center[i]=axes[i];
       }
       axes[i]=(JGAxis){(axes[i].x-center[i].x)/1450.,(axes[i].y-center[i].y)/1450.};
    }
    [self dispatchAxes:axes buttons:keys online:ok];return;
 }
 // Fallback for macOS devices that only expose calibrated A and ZR.
 NSArray<GCController*> *list=GCController.controllers;
 if(!pad||![list containsObject:pad]){
    [self disarm];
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
 if(!d[stick]||!b[trigger]||!b[action]){[self disarm];hint.stringValue=JGText(@"入力を再登録してください",@"Please recalibrate");return;}
 BOOL zr=b[trigger].isPressed,a=b[action].isPressed;
 if(!ready){ready=!zr&&!a&&hypot(x,y)<.25;hint.stringValue=JGText(@"ボタンとスティックを離してください",@"Release all buttons and sticks");return;}
 JGAxis axes[2]={0};
 if(role[1]!=JG_DISABLED)axes[1]=(JGAxis){x*uy-y*ux,x*ux+y*uy};
 [self dispatchAxes:axes buttons:(zr?128:0)|(a?8:0) online:YES];
}
