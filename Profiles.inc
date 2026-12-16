// Only registered application profiles can be addressed by the browser.
-(NSString*)baseStorage{return [NSString stringWithFormat:@"controls.v3.%d",mode];}
-(NSString*)storage{
 return scope.length?[[self baseStorage] stringByAppendingFormat:@".%@",scope]:[self baseStorage];
}
-(NSString*)targetsKey{return [[self baseStorage] stringByAppendingString:@".targets"];}
-(void)selectScope:(NSString*)bundle{
 scope=[bundle copy];recording=-1;
 profile=[[prefs dictionaryForKey:[self storage]] mutableCopy]?:[NSMutableDictionary dictionary];
 [self render];
}
-(void)refreshScopes{
 NSDictionary *targets=[prefs dictionaryForKey:[self targetsKey]];
 [scopes removeAllItems];[scopes addItemWithTitle:@"共通の配置"];
 for(NSString *key in [targets.allKeys sortedArrayUsingSelector:@selector(compare:)]){
   [scopes addItemWithTitle:[NSString stringWithFormat:@"%@  ·  %@",targets[key],key]];
   scopes.lastItem.representedObject=key;
   if([scope isEqual:key])[scopes selectItem:scopes.lastItem];
 }
 [scopes.menu addItem:NSMenuItem.separatorItem];
 [scopes addItemWithTitle:@"アプリ別の配置を追加…"];scopes.lastItem.tag=1;
 if(scope.length){[scopes addItemWithTitle:@"このアプリの配置を削除…"];scopes.lastItem.tag=2;}
 scopes.hidden=mode==5;
}
-(void)scopeChanged:(NSPopUpButton*)sender{
 NSMutableDictionary *targets=[[prefs dictionaryForKey:[self targetsKey]] mutableCopy]?:[NSMutableDictionary dictionary];
 NSString *next=sender.selectedItem.representedObject;
 if(sender.selectedTag==1){
    NSOpenPanel *p=NSOpenPanel.openPanel;
    p.directoryURL=[NSURL fileURLWithPath:@"/Applications"];
    p.allowedContentTypes=@[UTTypeApplicationBundle];p.prompt=@"配置を追加";
    if(p.runModal!=NSModalResponseOK){[self refreshScopes];return;}
    next=[NSBundle bundleWithURL:p.URL].bundleIdentifier;
    if(!next.length||[next isEqual:NSBundle.mainBundle.bundleIdentifier]){NSBeep();[self refreshScopes];return;}
    if(!targets[next]){
       targets[next]=p.URL.lastPathComponent.stringByDeletingPathExtension;
       [prefs setObject:profile forKey:[[self baseStorage] stringByAppendingFormat:@".%@",next]];
    }
 }else if(sender.selectedTag==2){
    NSAlert *a=[NSAlert new];a.messageText=[targets[scope] stringByAppendingString:@" の配置を削除しますか？"];
    [a addButtonWithTitle:@"キャンセル"];[a addButtonWithTitle:@"削除"];
    if(a.runModal!=NSAlertSecondButtonReturn){[self refreshScopes];return;}
    [targets removeObjectForKey:scope];[prefs removeObjectForKey:[self storage]];next=nil;
 }
 [prefs setObject:targets forKey:[self targetsKey]];
 [self selectScope:next];
}
-(void)followApp:(NSNotification*)note{
 NSRunningApplication *app=note.userInfo[NSWorkspaceApplicationKey];
 NSString *key=app.bundleIdentifier;
 if(mode==5||!key||[key isEqual:NSBundle.mainBundle.bundleIdentifier])return;
 NSString *next=[prefs dictionaryForKey:[self targetsKey]][key]?key:nil;
 if(next!=scope&&![next isEqual:scope])[self selectScope:next];
}
