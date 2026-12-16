-(NSDictionary*)currentConfigFor:(NSString*)target{
 NSDictionary *targets=[prefs dictionaryForKey:[self targetsKey]]?:@{};
 if(![target isKindOfClass:NSString.class]||(target.length&&!targets[target]))return nil;
 NSString *storage=target.length?[[self baseStorage] stringByAppendingFormat:@".%@",target]:[self baseStorage];
 NSDictionary *shared=[prefs dictionaryForKey:storage]?:@{};
 NSMutableArray *values=[NSMutableArray array];
 for(int i=0;i<26;i++)[values addObject:(activeMask(mode)&(1u<<i))?(shared[names[i]]?:defaultAction(mode,JG_TAP,i)):@0];
 NSMutableArray *layers=[NSMutableArray array];
 for(int j=1;j<=3;j++){
    NSMutableArray *row=[NSMutableArray array];
    for(int i=0;i<26;i++)[row addObject:shared[[self binding:i layer:j]]?:defaultAction(mode,j,i)];
    [layers addObject:row];
 }
 return @{@"mode":@(mode),@"targets":targets,@"scope":target,@"gestures":layers,@"modifier":shared[@"modifier"]?:@(defaultModifier(mode)),@"buttons":values,@"sticks":@[@(rightOnly(mode)?JG_DISABLED:[shared[@"leftStick"]?:@(!leftOnly(mode)?JG_SCROLL:JG_CURSOR) intValue]),@(leftOnly(mode)?JG_DISABLED:[shared[@"rightStick"]?:@(JG_CURSOR) intValue])],@"speed":@(speed.integerValue),@"wheel":@(wheel.integerValue),@"reverse":@(reverse.state==NSControlStateValueOn)};
}
-(BOOL)loadConfig:(NSDictionary*)c{
 if(![c isKindOfClass:NSDictionary.class]||!validNum(c[@"mode"],0,8)||!validNum(c[@"speed"],JG_SPEED_MIN,JG_SPEED_MAX)||!validNum(c[@"wheel"],JG_SPEED_MIN,JG_SPEED_MAX)||!validNum(c[@"reverse"],0,1))return NO;
 NSArray *bs=c[@"buttons"],*ss=c[@"sticks"];
 if(![bs isKindOfClass:NSArray.class]||bs.count!=26||![ss isKindOfClass:NSArray.class]||ss.count!=2||!validNum(ss[0],0,2)||!validNum(ss[1],0,2))return NO;
 int m=[c[@"mode"] intValue];
 NSMutableDictionary *dict=[NSMutableDictionary dictionary];
 NSString *base=[NSString stringWithFormat:@"controls.v3.%d",m];
 NSString *target=c[@"scope"]?:@"";
 if(![target isKindOfClass:NSString.class])return NO;
 if(target.length&&![prefs dictionaryForKey:[base stringByAppendingString:@".targets"]][target])return NO;
 NSString *storage=target.length?[base stringByAppendingFormat:@".%@",target]:base;
 NSArray *layers=c[@"gestures"];
 if(layers){
   if(![layers isKindOfClass:NSArray.class]||layers.count!=3||!validNum(c[@"modifier"],0,25)||!(activeMask(m)&(1u<<[c[@"modifier"] intValue])))return NO;
   dict[@"modifier"]=c[@"modifier"];
 }else{
   NSDictionary *old=[prefs dictionaryForKey:storage];
   for(NSString *key in old)if([key hasPrefix:@"gesture."]||[key isEqual:@"modifier"])dict[key]=old[key];
 }
 for(int j=0;j<=(layers?3:0);j++){
   NSArray *row=j?layers[j-1]:bs;
   if(![row isKindOfClass:NSArray.class]||row.count!=26)return NO;
   for(int i=0;i<26;i++){
    if(!(activeMask(m)&(1u<<i)))continue;
    id val=row[i];
    if(j&&([val isEqual:@(JG_SHIFT_SCROLL)]||[val isEqual:@(JG_SCROLL_LOCK)]))return NO;
    if(!validNum(val,JG_FOCUS_NEXT,JG_SCROLL_LOCK)&&!validAction(val)&&!validMacro(val))return NO;
    dict[[self binding:i layer:j]]=val;
   }
 }
 dict[@"leftStick"]=ss[0];dict[@"rightStick"]=ss[1];
 if(reviewing||recording>=0)return NO;
 double reviewStart=nowJG();
 reviewing=YES;[self disarm];
 NSAlert *prompt=[NSAlert new];
 prompt.messageText=JGText(@"JoyGlide の設定を上書きしますか？",@"Overwrite JoyGlide settings?");
 NSUInteger macros=0;
 for(id binding in dict.allValues)if([binding isKindOfClass:NSDictionary.class])macros++;
 prompt.informativeText=[NSString stringWithFormat:JGText(@"%@  /  %@\nマクロ %lu 件。速度と反転は全配置で変わります。自分で作成した設定だけを適用してください。",@"%@  /  %@\nMacros: %lu. Speed and direction change for all layouts. Only apply settings you created yourself."), [modeMenu itemAtIndex:m].title,target.length?target:JGText(@"共通の配置",@"Default layout"),(unsigned long)macros];
 [prompt addButtonWithTitle:JGText(@"キャンセル",@"Cancel")];[prompt addButtonWithTitle:JGText(@"適用",@"Apply")];
 [NSApp activateIgnoringOtherApps:YES];
 NSModalResponse response=[prompt runModal];reviewing=NO;
 if(nowJG()-reviewStart>110)return NO;
 if(response!=NSAlertSecondButtonReturn)return NO;
 if(m!=mode){[modeMenu selectItemAtIndex:m];[self choose:nil];}
 [prefs setObject:dict forKey:storage];
 if([storage isEqual:[self storage]])profile=dict;
 recording=-1;
 speed.integerValue=[c[@"speed"] intValue];wheel.integerValue=[c[@"wheel"] intValue];
 reverse.state=[c[@"reverse"] boolValue];[self save:nil];[self render];
 return YES;
}
-(NSDictionary*)webRequest:(NSDictionary*)q{
 if(![q isKindOfClass:NSDictionary.class])return nil;
 id op=q[@"op"];
 if([op isEqual:@"live"]){
    NSMutableArray *power=[NSMutableArray array];
    for(int i=0;i<2;i++){
        NSString *level=links[i].batteryText;
        if(level.length)[power addObject:[NSString stringWithFormat:@"%@ %@",i?JGText(@"右",@"Right"):JGText(@"左",@"Left"),level]];
    }
    return @{@"battery":[power componentsJoinedByString:@"  /  "],@"mode":@(mode),@"keys":@(webKeys),@"connected":@(webOnline),@"trusted":@(trusted),@"info":live.stringValue,@"paused":@([pause.title isEqual:JGText(@"再開",@"Resume")])};
 }
 if([op isEqual:@"apply"]||[op isEqual:@"apply2"]){
   if(![self loadConfig:q[@"config"]])return nil;
 }else if(![op isEqual:@"read"])return nil;
 return [self currentConfigFor:[op isEqual:@"read"]?(q[@"scope"]?:@""):(q[@"config"][@"scope"]?:@"")];
}
-(void)startWeb{
 int server=openLocal();webAvailable=server>=0;
 if(!webAvailable)return;

 dispatch_async(dispatch_get_global_queue(QOS_CLASS_UTILITY,0),^{
    while(1){@autoreleasepool{
      int fd=accept(server,NULL,NULL);if(fd<0){usleep(100000);continue;}
      __block NSString *secret=nil;
      dispatch_sync(dispatch_get_main_queue(),^{secret=self->webSecret;});
      NSMutableData *buffer=[NSMutableData dataWithLength:JG_BODY_LIMIT+1];
      char *body=buffer.mutableBytes;
      int rc=requestJG(fd,secret.UTF8String,body);
      if(rc==1){
         NSData *data=[NSData dataWithBytes:body length:strlen(body)];
         id req=[NSJSONSerialization JSONObjectWithData:data options:0 error:NULL];
         __block NSDictionary *reply=nil;
         dispatch_sync(dispatch_get_main_queue(),^{
             if(!secret||secret!=self->webSecret||nowJG()>=self->webDeadline)return;
             if([req isKindOfClass:NSDictionary.class]&&[req[@"op"] isEqual:@"disconnect"]){
                self->webSecret=nil;reply=@{};return;
             }
             reply=[self webRequest:req];
         });
         if(reply){
            NSData *json=[NSJSONSerialization dataWithJSONObject:reply options:0 error:NULL];
            NSString *str=[[NSString alloc]initWithData:json encoding:NSUTF8StringEncoding];
            answerJG(fd,200,str.UTF8String?:"{}");
         }else answerJG(fd,400,"{}");
      }else if(rc<0)answerJG(fd,403,"{}");
      close(fd);
    }}
 });
}
-(void)website:(id)sender{
 NSURL *u=[NSURL URLWithString:[NSString stringWithUTF8String:JG_ORIGIN "/JoyGlide/"]];
 if(webAvailable){
   webSecret=[NSUUID.UUID.UUIDString stringByReplacingOccurrencesOfString:@"-" withString:@""];
   webDeadline=nowJG()+1800;
   NSPasteboard *pb=NSPasteboard.generalPasteboard;[pb clearContents];[pb setString:webSecret forType:NSPasteboardTypeString];
   NSInteger revision=pb.changeCount;
   dispatch_after(dispatch_time(DISPATCH_TIME_NOW,60*NSEC_PER_SEC),dispatch_get_main_queue(),^{
       if(pb.changeCount==revision)[pb clearContents];
   });
   recordText.stringValue=JGText(@"接続コードをコピーしました。サイトの接続欄に貼り付けてください。",@"Code copied. Paste it into the connection dialog in Studio.");
 }else recordText.stringValue=JGText(@"ポート使用中です。Webの設定コピーから取り込んでください。",@"Port in use. Copy settings from Studio and import them here.");
 [NSWorkspace.sharedWorkspace openURL:u];
}
-(void)importWeb:(id)sender{
 NSString *str=[NSPasteboard.generalPasteboard stringForType:NSPasteboardTypeString];
 if(str.length>0&&[str lengthOfBytesUsingEncoding:NSUTF8StringEncoding]<=JG_BODY_LIMIT){
    id obj=[NSJSONSerialization JSONObjectWithData:[str dataUsingEncoding:NSUTF8StringEncoding] options:0 error:NULL];
    if([obj isKindOfClass:NSDictionary.class]&&([obj[@"op"] isEqual:@"apply"]||[obj[@"op"] isEqual:@"apply2"])&&[self loadConfig:obj[@"config"]]){
       recordText.stringValue=JGText(@"コピーされた設定を適用しました。",@"Copied settings applied.");return;
    }
 }
 recordText.stringValue=JGText(@"サイトの「設定をコピー」を押してから取り込んでください。",@"Choose Copy settings in Studio before importing.");
}
