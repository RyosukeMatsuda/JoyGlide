#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#import <Cocoa/Cocoa.h>
#import <GameController/GameController.h>
#import <ApplicationServices/ApplicationServices.h>

#import "Controls.h"
#import "Language.h"
#import "Link.h"
#import "Original.h"
static void post(CGEventRef e){
 if(e){CGEventPost(kCGHIDEventTap,e);CFRelease(e);}
}
static void sendOutput(Output o,BOOL click){
 if(o.scroll) post(CGEventCreateScrollWheelEvent(NULL,kCGScrollEventUnitPixel,1,o.scroll));
 if(!o.dx&&!o.dy&&!click)return;
 CGEventRef current=CGEventCreate(NULL);if(!current)return;
 CGPoint p=CGEventGetLocation(current);CFRelease(current);
 if(o.dx||o.dy){
    p.x+=o.dx;p.y+=o.dy;
    CGEventRef e=CGEventCreateMouseEvent(NULL,kCGEventMouseMoved,p,kCGMouseButtonLeft);
    if(e){CGEventSetIntegerValueField(e,kCGMouseEventDeltaX,o.dx);
          CGEventSetIntegerValueField(e,kCGMouseEventDeltaY,o.dy);post(e);}
 }
 if(click){
    post(CGEventCreateMouseEvent(NULL,kCGEventLeftMouseDown,p,kCGMouseButtonLeft));
    post(CGEventCreateMouseEvent(NULL,kCGEventLeftMouseUp,p,kCGMouseButtonLeft));
 }
}
#import "Actions.h"
#import "LocalPage.h"
#import "FocusCycle.h"
#import "SkydiveVoice.h"
#import "Macro.h"
#import "Local.h"
@interface App:NSObject<NSApplicationDelegate>{
 BOOL webAvailable,webOnline,reviewing; double webDeadline; NSString *webSecret; uint32_t webKeys;
 NSWindow *win;NSStatusItem *item;NSTextField *device,*hint,*access,*detail,*live,*recordText;
 NSTextField *speedValue,*wheelValue; NSSlider *speed,*wheel; NSButton *pause,*reverse,*retry,*defaultsButton;
 JGOriginal *original,*originalLeft;
 GCController *pad; NSString *stick,*trigger,*action;
 int stage,ux,uy,ticks; BOOL ready,held,trusted; Motion motion;
 NSURL *localPage,*alternatePage;
 NSString *localPageTitle,*alternatePageTitle;
 BOOL localPageEnabled;
 JGFocusCycle *focusCycle;
 JGVoiceToggle *voiceToggle;BOOL voiceEnabled;
 NSUserDefaults *prefs;
 JGLink *links[2]; Motion states[2]; JGAxis center[2];
 NSPopUpButton *modeMenu,*roles[2],*rows[26];
 NSTextField *labels[26]; NSArray *names,*displayNames,*options;
 NSButton *keyMods[4],*saveKeyButton;
 NSPanel *recorder; NSStackView *keyPreview; NSTextField *keyTitle;
 NSArray *pendingKey; NSUInteger heldFlags;
 int mode,mapping[26],role[2],recording;uint32_t previous;
 NSMutableDictionary *profile;
 NSString *scope; NSPopUpButton *scopes;
 NSPopUpButton *layer,*modifier;
 JGScrollLock scrollLock;
 JGPress presses[26];
 int extra[4][26]; id shortcuts[4][26]; JGPlayback *playback;
 NSMenuItem *pauseMenu;

}
@end
@implementation App
-(NSTextField*)label:(NSString*)s y:(int)y size:(int)n{
 NSTextField *f=[NSTextField labelWithString:s];f.frame=NSMakeRect(24,y,418,26);
 f.font=[NSFont systemFontOfSize:n weight:(n>=18?NSFontWeightSemibold:NSFontWeightRegular)];
 [win.contentView addSubview:f];return f;
}
-(NSButton*)button:(NSString*)s x:(int)x y:(int)y width:(int)w sel:(SEL)sel{
 NSButton *b=[NSButton buttonWithTitle:s target:self action:sel];b.frame=NSMakeRect(x,y,w,32);
 [win.contentView addSubview:b];return b;
}
-(NSSlider*)slider:(NSString*)key y:(int)y{
 NSSlider *s=[NSSlider sliderWithValue:[prefs doubleForKey:key] minValue:JG_SPEED_MIN maxValue:JG_SPEED_MAX target:self action:@selector(save:)];
 s.frame=NSMakeRect(139,y,148,26);[win.contentView addSubview:s];return s;
}
-(void)refreshSpeeds{
 speedValue.stringValue=[NSString stringWithFormat:@"%.0f",speed.doubleValue];
 wheelValue.stringValue=[NSString stringWithFormat:@"%.0f",wheel.doubleValue];
}
-(void)save:(id)sender{
 [self refreshSpeeds];
 [prefs setDouble:speed.doubleValue forKey:@"speed"];[prefs setDouble:wheel.doubleValue forKey:@"wheel"];
 [prefs setBool:reverse.state==NSControlStateValueOn forKey:@"reverse"];
}
-(BOOL)applicationShouldHandleReopen:(NSApplication*)app hasVisibleWindows:(BOOL)visible{[self show:nil];return YES;}
-(void)show:(id)sender{if(win.isMiniaturized)[win deminiaturize:nil];[NSApp activateIgnoringOtherApps:YES];[win makeKeyAndOrderFront:nil];}
-(void)grant:(id)sender{
 AXIsProcessTrustedWithOptions((__bridge CFDictionaryRef)@{(__bridge NSString*)kAXTrustedCheckOptionPrompt:@YES});
 [[NSWorkspace sharedWorkspace] openURL:[NSURL URLWithString:@"x-apple.systempreferences:com.apple.preference.security?Privacy_Accessibility"]];
}
-(NSTextField*)text:(NSString*)s x:(int)x y:(int)y w:(int)w size:(int)n{
 NSTextField *l=[self label:s y:y size:n];l.frame=NSMakeRect(x,y,w,25);return l;
}
-(NSPopUpButton*)menu:(NSArray*)a x:(int)x y:(int)y w:(int)w sel:(SEL)sel{
 NSPopUpButton *p=[[NSPopUpButton alloc]initWithFrame:NSMakeRect(x,y,w,27) pullsDown:NO];
 [p addItemsWithTitles:a];p.target=self;p.action=sel;[win.contentView addSubview:p];return p;
}
#include "Profiles.inc"
-(void)persist{[prefs setObject:profile forKey:[self storage]];}
-(void)disarm{
 scrollLock=(JGScrollLock){0};
 [focusCycle cancel];
 [voiceToggle cancel];
 playback.steps=nil;
 memset(presses,0,sizeof presses);ready=NO;previous=0;motion=(Motion){0};states[0]=states[1]=(Motion){0};item.button.title=[pause.title isEqual:JGText(@"再開",@"Resume")]?@"JG Ⅱ":@"JG";
}
-(void)toggle:(id)sender{
 pause.title=[pause.title isEqual:JGText(@"一時停止",@"Pause")]?JGText(@"再開",@"Resume"):JGText(@"一時停止",@"Pause");pauseMenu.title=pause.title;[NSApp.mainMenu.itemArray.firstObject.submenu itemAtIndex:1].title=pause.title;[self disarm];
}
-(void)reset:(id)sender{
 stage=0;held=NO;[self disarm];if(sender)[prefs removeObjectForKey:@"mapping"];
}
-(NSString*)binding:(int)i layer:(NSInteger)l{
 return l?[NSString stringWithFormat:@"gesture.%ld.%d",(long)l,i]:names[i];
}
-(void)editLayer:(id)sender{
 recording=-1;
 if(sender==modifier){profile[@"modifier"]=@(modifier.selectedTag);[self persist];}
 [self render];
}
-(void)render{
 if(recorder.sheetParent)[win endSheet:recorder];
 recording=-1;
 [self refreshScopes];
 NSInteger l=layer.indexOfSelectedItem;
 modifier.hidden=l!=JG_CHORD;
 [modifier removeAllItems];
 for(int j=0;j<26;j++)if(activeMask(mode)&(1u<<j)){
    [modifier addItemWithTitle:[displayNames[j] stringByAppendingString:@" ＋"]];modifier.lastItem.tag=j;
 }
 [modifier selectItemWithTag:[profile[@"modifier"]?:@(defaultModifier(mode)) integerValue]];

 int count[2]={0};uint32_t mask=activeMask(mode);
 const int order[]={3,2,6,7,22,23,17,16,1,0,19,18,10,11,9,8,12,14,13,4,5,20,21,24,25,15};
 for(int n=0;n<26;n++){
   int i=order[n];
   NSPopUpButton *p=rows[i];NSTextField *caption=labels[i];
   BOOL hidden=!(mask&(1u<<i));p.hidden=hidden;caption.hidden=hidden;if(hidden)continue;
   int col=(rightOnly(mode)||leftOnly(mode))?0:!!(RIGHT_MASK&(1u<<i)||i==24);
   int x=346+col*218,y=452-32*count[col]++;
   caption.frame=NSMakeRect(x,y,68,22);p.frame=NSMakeRect(x+63,y,152,27);
   id value=profile[[self binding:i layer:l]]?:defaultAction(mode,(int)l,i);
   for(int j=0;j<4;j++){
     id a=profile[[self binding:i layer:j]]?:defaultAction(mode,j,i);
     shortcuts[j][i]=([a isKindOfClass:NSArray.class]||[a isKindOfClass:NSDictionary.class])?a:nil;
     extra[j][i]=shortcuts[j][i]?JG_CUSTOM:[a intValue];
   }
   mapping[i]=((i==0&&voiceEnabled)||localPageButton(i,0,localPageEnabled))?JG_OFF:extra[0][i];

   int op=extra[l][i];
   p.enabled=l!=JG_CHORD||i!=modifier.selectedTag;
   [p removeAllItems];[p addItemsWithTitles:options];
   if(i==0&&voiceEnabled&&l==JG_TAP){
      [p removeAllItems];[p addItemWithTitle:JGText(@"Skydive 音声",@"Skydive voice")];p.enabled=NO;
      p.toolTip=JGText(@"JGメニューで元の割り当てに戻せます",@"Restore the saved assignment from the JG menu");
      continue;
   }
   if(localPageButton(i,0,localPageEnabled)){
      NSString *shoulder=i==12?@"R":@"L";
      BOOL chord=alternatePage&&l==JG_CHORD;
      NSString *title=chord?[NSString stringWithFormat:@"%@ + %@",shoulder,alternatePageTitle]:localPageTitle;
      [p removeAllItems];[p addItemWithTitle:title];p.enabled=NO;
      p.toolTip=alternatePage?[NSString stringWithFormat:@"%@ → %@  /  %@ + %@ → %@",displayNames[i],localPageTitle,shoulder,displayNames[i],alternatePageTitle]:
         JGText(@"JGメニューからローカル設定を解除できます",@"Turn off the personal override in the JG menu");
      continue;
   }
   p.toolTip=nil;
   p.autoenablesItems=NO;[p itemAtIndex:JG_SHIFT_SCROLL].enabled=!l;[p itemAtIndex:JG_SCROLL_LOCK-JG_VOLUME_UP+26].enabled=!l;
   if([value isKindOfClass:NSDictionary.class]){
     [p addItemWithTitle:[NSString stringWithFormat:JGText(@"マクロ · %lu 操作",@"Macro · %lu steps"),(unsigned long)[value[@"macro"] count]]];
     [p selectItemAtIndex:options.count];
   }else if(op==JG_CUSTOM){[p addItemWithTitle:[@"⌨ " stringByAppendingString:value[2]]];[p selectItemAtIndex:options.count];}
   else [p selectItemAtIndex:op>=JG_VOLUME_UP?op-JG_VOLUME_UP+26:op];
 }
 for(int i=0;i<2;i++){
    NSString *key=i?@"rightStick":@"leftStick";
    role[i]=profile[key]?[profile[key] intValue]:((i==0&&!leftOnly(mode))?JG_SCROLL:JG_CURSOR);
    roles[i].enabled=i?!leftOnly(mode):!rightOnly(mode);
    [roles[i] selectItemAtIndex:roles[i].enabled?role[i]:JG_DISABLED];
    if(!roles[i].enabled)role[i]=JG_DISABLED;
 }

 recordText.stringValue=JGText(@"変更は自動保存されます。キーを指定するには「キーを記録…」を選択。",@"Changes save automatically. Choose Record keys… to set a shortcut.");
 if(l)recordText.stringValue=(@[@"",JGText(@"0.45 秒で実行。短く押すと通常の操作。",@"Hold for 0.45 s. A shorter press triggers the tap action."),JGText(@"0.26 秒以内にもう一度押すと実行。",@"Press again within 0.26 s."),JGText(@"左上で選んだボタンを押しながら入力。修飾側の通常操作も有効。",@"Hold the selected button first. Its tap action is also active.")])[l];
 [self disarm];
}
-(void)changeRole:(NSPopUpButton*)p{
 profile[p.tag?@"rightStick":@"leftStick"]=@(p.indexOfSelectedItem);[self persist];[self render];
}
-(void)restore:(id)sender{
 NSAlert *a=[NSAlert new];a.messageText=JGText(@"この機種のボタンとスティック設定を戻しますか？",@"Reset buttons and sticks for this controller?");
 a.informativeText=JGText(@"長押し・二度押し・同時押しの設定も消去されます。",@"This also clears holds, double presses and chords.");
 [a addButtonWithTitle:JGText(@"キャンセル",@"Cancel")];[a addButtonWithTitle:JGText(@"初期化",@"Reset")];
 if(a.runModal!=NSAlertSecondButtonReturn)return;
 recording=-1;profile=[NSMutableDictionary dictionary];[self persist];[self render];
}
-(void)assign:(NSPopUpButton*)p{
 int i=(int)p.tag,op=(int)p.indexOfSelectedItem;
 if(op<0||op>=options.count)return;
 if(op==JG_CUSTOM){
    recording=i;[self disarm];
    for(int j=0;j<4;j++)keyMods[j].state=NSControlStateValueOff;
    keyTitle.stringValue=[NSString stringWithFormat:JGText(@"%@ ・ %@ のショートカット",@"%@ · %@ shortcut"),displayNames[i],layer.titleOfSelectedItem];
    heldFlags=0;[self changeMods:nil];
    [win beginSheet:recorder completionHandler:nil];return;
 }
 recording=-1;
 if(op>=26&&op<options.count)op+=JG_VOLUME_UP-26;
 if(op<JG_CUSTOM||op==JG_VOLUME_UP||op==JG_VOLUME_DOWN||op==JG_FOCUS_NEXT||op==JG_SCROLL_LOCK)profile[[self binding:i layer:layer.indexOfSelectedItem]]=@(op);
 [self persist];[self render];
}
#include "Recorder.inc"
-(void)choose:(id)sender{
 for(int i=0;i<2;i++){[links[i] stop];links[i]=nil;}
 scope=nil;recording=-1;mode=(int)modeMenu.indexOfSelectedItem;pad=nil;[self reset:nil];
 [prefs setInteger:mode forKey:@"model.v3"];
 profile=[[prefs dictionaryForKey:[self storage]] mutableCopy]?:[NSMutableDictionary dictionary];
 [self render];device.stringValue=@"";detail.stringValue=@"";live.stringValue=@"";hint.stringValue=JGText(@"接続待ち",@"Waiting for connection");
 original=nil;originalLeft=nil;

 if(mode==5||mode==8)original=[[JGOriginal alloc] initLeft:NO];
 if(mode==7||mode==8)originalLeft=[[JGOriginal alloc] initLeft:YES];
 retry.title=JGText(@"再検索",@"Rescan");
 if(mode>=4)return;
 for(int i=0;i<2;i++){
    if(mode==i||(mode==3&&i==1))continue;
    links[i]=[JGLink new];links[i].model=mode==3?PRO2:(i?RIGHT2:LEFT2);[links[i] restart];
 }
}
-(void)retryInput:(id)sender{
 if(mode==5&&pad&&sender==retry)[self reset:sender];else [self choose:nil];
}
#include "Web.inc"
-(void)applicationDidFinishLaunching:(NSNotification*)note{
 playback=[JGPlayback new];focusCycle=[JGFocusCycle new];
 prefs=NSUserDefaults.standardUserDefaults;
 voiceEnabled=[prefs boolForKey:@"localSkydiveY"];
 voiceToggle=[JGVoiceToggle new];
 __weak App *weakApp=self;
 focusCycle.failure=^{
    App *owner=weakApp;
    if(owner)owner->recordText.stringValue=JGText(@"切り替え先のウィンドウが見つかりません。",@"No other available window.");
 };
 voiceToggle.failure=^{
    App *owner=weakApp;
    if(owner)owner->recordText.stringValue=JGText(@"Skydiveの音声状態と小窓を確認してください。",@"Check Skydive voice and the floating panel.");
    NSBeep();
 };
 NSDictionary *page=[prefs dictionaryForKey:@"localPage"];
 localPage=localPageURL(page);
 NSDictionary *alternate=[prefs dictionaryForKey:@"localAlternatePage"];
 alternatePage=localPageURL(alternate);
 alternatePageTitle=[alternate[@"title"] isKindOfClass:NSString.class]?alternate[@"title"]:alternatePage.host;
 localPageTitle=[page[@"title"] isKindOfClass:NSString.class]?page[@"title"]:localPage.host;
 localPageEnabled=localPage&&![prefs boolForKey:@"localPageDisabled"];
 [prefs registerDefaults:@{@"speed":@19,@"wheel":@15}];
 GCController.shouldMonitorBackgroundEvents=YES;
 win=[[NSWindow alloc] initWithContentRect:NSMakeRect(0,0,794,580) styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable backing:NSBackingStoreBuffered defer:NO];
 win.title=@"JoyGlide";win.releasedWhenClosed=NO;[win center];[win setFrameAutosaveName:@"JoyGlide"];
 NSString *language=[prefs stringForKey:@"language"]?:NSLocale.preferredLanguages.firstObject;
 jgEnglish=![language hasPrefix:@"ja"];
 [self buildUI];
 [NSWorkspace.sharedWorkspace.notificationCenter addObserver:self selector:@selector(followApp:) name:NSWorkspaceDidActivateApplicationNotification object:nil];
 [self choose:nil];[self startWeb];[self show:nil];
 [NSEvent addLocalMonitorForEventsMatchingMask:NSEventMaskKeyDown|NSEventMaskFlagsChanged handler:^NSEvent*(NSEvent *e){return [self capture:e];}];
 NSTimer *timer=[NSTimer timerWithTimeInterval:1./60 target:self selector:@selector(tick:) userInfo:nil repeats:YES];
 [NSRunLoop.mainRunLoop addTimer:timer forMode:NSRunLoopCommonModes];
}
-(void)changeLanguage:(NSPopUpButton*)sender{
 BOOL paused=[pause.title isEqual:JGText(@"再開",@"Resume")];
 NSInteger currentLayer=layer.indexOfSelectedItem;
 jgEnglish=sender.indexOfSelectedItem==1;
 [prefs setObject:jgEnglish?@"en":@"ja" forKey:@"language"];
 win.contentView=[[NSView alloc] initWithFrame:win.contentView.bounds];
 [self buildUI];

 [layer selectItemAtIndex:currentLayer];
 [self render];
 if(paused)[self toggle:nil];
}
-(void)toggleVoiceSetting:(id)sender{
 voiceEnabled=!voiceEnabled;
 [prefs setBool:voiceEnabled forKey:@"localSkydiveY"];
 for(NSMenu *m in @[item.menu,NSApp.mainMenu.itemArray.firstObject.submenu])
    [m itemWithTag:502].state=voiceEnabled?NSControlStateValueOn:NSControlStateValueOff;
 [self render];
}
-(void)toggleLocalPage:(id)sender{
 localPageEnabled=!localPageEnabled;
 [prefs setBool:!localPageEnabled forKey:@"localPageDisabled"];
 for(NSMenu *m in @[item.menu,NSApp.mainMenu.itemArray.firstObject.submenu])
    [m itemWithTag:501].state=localPageEnabled?NSControlStateValueOn:NSControlStateValueOff;
 [self render];
}
-(void)buildUI{
 NSPopUpButton *languageMenu=[self menu:@[@"日本語",@"English"] x:210 y:531 w:110 sel:@selector(changeLanguage:)];
 [languageMenu selectItemAtIndex:jgEnglish?1:0];
 [self text:[@"v" stringByAppendingString:NSBundle.mainBundle.infoDictionary[@"CFBundleShortVersionString"]] x:135 y:535 w:100 size:12].textColor=NSColor.secondaryLabelColor;
 NSBox *divider=[NSBox new];divider.boxType=NSBoxSeparator;divider.frame=NSMakeRect(332,20,1,540);[win.contentView addSubview:divider];
 [self text:@"JoyGlide" x:22 y:535 w:110 size:20];
 modeMenu=[self menu:@[@"Joy-Con 2 (R)",@"Joy-Con 2 (L)",@"Joy-Con 2 (L) + (R)",JGText(@"Nintendo Switch 2 Proコントローラー",@"Nintendo Switch 2 Pro Controller"),JGText(@"Nintendo Switch Proコントローラー",@"Nintendo Switch Pro Controller"),@"Joy-Con (R)",JGText(@"汎用パッド（Xbox・PS など）",@"Gamepad (Xbox, PS, etc.)"),@"Joy-Con (L)",@"Joy-Con (L) + (R)"] x:18 y:493 w:302 sel:@selector(choose:)];
 [modeMenu selectItemAtIndex:[prefs integerForKey:@"model.v3"]];
 device=[self text:@"" x:22 y:462 w:303 size:12];
 detail=[self text:@"" x:22 y:440 w:303 size:12];
 hint=[self text:@"" x:22 y:407 w:307 size:13];hint.textColor=NSColor.controlAccentColor;
 for(int i=0;i<2;i++){
   [self text:i?JGText(@"Rスティック",@"R Stick"):JGText(@"Lスティック",@"L Stick") x:22 y:365-i*34 w:114 size:13];
   roles[i]=[self menu:@[JGText(@"カーソル移動",@"Move pointer"),JGText(@"縦スクロール",@"Scroll vertically"),JGText(@"無効",@"Off")] x:139 y:365-i*34 w:181 sel:@selector(changeRole:)];
   roles[i].tag=i;
 }
 [self text:JGText(@"カーソル速度",@"Pointer speed") x:22 y:276 w:112 size:13];speed=[self slider:@"speed" y:276];
 [self text:JGText(@"スクロール速度",@"Scroll speed") x:22 y:238 w:112 size:13];wheel=[self slider:@"wheel" y:238];
 speedValue=[self text:@"" x:290 y:276 w:29 size:13];
 wheelValue=[self text:@"" x:290 y:238 w:29 size:13];
 [self refreshSpeeds];
 reverse=[NSButton checkboxWithTitle:JGText(@"スクロール方向を反転",@"Reverse scrolling") target:self action:@selector(save:)];
 reverse.frame=NSMakeRect(22,198,288,26);reverse.state=[prefs boolForKey:@"reverse"];[win.contentView addSubview:reverse];
 access=[self text:@"" x:22 y:147 w:303 size:13];
 [self button:JGText(@"権限設定を開く",@"Permissions") x:16 y:108 width:153 sel:@selector(grant:)];
 retry=[self button:JGText(@"再検索",@"Rescan") x:173 y:108 width:148 sel:@selector(retryInput:)];
 pause=[self button:JGText(@"一時停止",@"Pause") x:16 y:37 width:153 sel:@selector(toggle:)];
 [self button:JGText(@"終了",@"Quit") x:173 y:37 width:148 sel:@selector(terminate:)].target=NSApp;
 layer=[self menu:@[JGText(@"通常押し",@"Tap"),JGText(@"長押し",@"Hold"),JGText(@"二度押し",@"Double press"),JGText(@"同時押し",@"Chord")] x:342 y:530 w:130 sel:@selector(editLayer:)];
 modifier=[self menu:@[] x:475 y:530 w:126 sel:@selector(editLayer:)];
 defaultsButton=[self button:JGText(@"この配置を初期化",@"Reset layout") x:608 y:530 width:167 sel:@selector(restore:)];
 scopes=[self menu:@[] x:342 y:492 w:210 sel:@selector(scopeChanged:)];
 scopes.toolTip=JGText(@"対象アプリに切り替えると、この配置が自動で有効になります",@"Switch to the selected app to activate this layout automatically.");

 live=[self text:@"" x:557 y:496 w:220 size:11];live.textColor=NSColor.controlAccentColor;
 recordText=[self text:@"" x:346 y:18 w:438 size:11];
 [self buildRecorder];
 // Stable preference keys, independent of display language.
 names=@[@"Y",@"X",@"B",@"A",@"SR 右",@"SL 右",@"R",@"ZR",@"−",@"＋",@"R 押込",@"L 押込",@"HOME",@"撮影",@"C",@"予約",@"↓",@"↑",@"→",@"←",@"SR 左",@"SL 左",@"L",@"ZL",@"GR",@"GL"];
 displayNames=@[@"Y",@"X",@"B",@"A",JGText(@"SR 右",@"SR (R)"),JGText(@"SL 右",@"SL (R)"),@"R",@"ZR",@"−",@"＋",JGText(@"R押し込み",@"R Stick"),JGText(@"L押し込み",@"L Stick"),@"HOME",JGText(@"キャプチャー",@"Capture"),@"C",JGText(@"予約",@"Reserved"),@"↓",@"↑",@"→",@"←",JGText(@"SR 左",@"SR (L)"),JGText(@"SL 左",@"SL (L)"),@"L",@"ZL",@"GR",@"GL"];
 options=@[JGText(@"なし",@"None"),JGText(@"左クリック",@"Left click"),JGText(@"右クリック",@"Right click"),JGText(@"中央クリック",@"Middle click"),JGText(@"押下中スクロール",@"Hold to scroll"),JGText(@"前のタブ",@"Previous tab"),JGText(@"次のタブ",@"Next tab"),JGText(@"戻る  ⌘[",@"Back  ⌘["),JGText(@"進む  ⌘]",@"Forward  ⌘]"),JGText(@"タブを閉じる",@"Close tab"),JGText(@"新規タブ",@"New tab"),@"Return",@"Space",@"Esc",@"↑",@"↓",@"←",@"→",@"Page Up",@"Page Down",JGText(@"拡大",@"Zoom in"),JGText(@"縮小",@"Zoom out"),JGText(@"コピー",@"Copy"),JGText(@"ペースト",@"Paste"),JGText(@"取り消す",@"Undo"),JGText(@"キーを記録…",@"Record keys…"),JGText(@"音量を上げる",@"Volume up"),JGText(@"音量を下げる",@"Volume down"),JGText(@"次のアプリへ",@"Next app"),JGText(@"スクロール切替",@"Toggle scroll")];
 for(int i=0;i<26;i++){
   labels[i]=[self text:displayNames[i] x:0 y:0 w:60 size:11];
   labels[i].toolTip=JGButtonTitle(i,displayNames[i]);
   rows[i]=[self menu:@[] x:0 y:0 w:150 sel:@selector(assign:)];rows[i].tag=i;
 }
 if(!item)item=[NSStatusBar.systemStatusBar statusItemWithLength:NSVariableStatusItemLength];
 item.button.title=@"JG";item.button.toolTip=@"JoyGlide";
 NSMenu *menu=[NSMenu new];item.menu=menu;
 [menu addItemWithTitle:JGText(@"JoyGlide を開く",@"Open JoyGlide") action:@selector(show:) keyEquivalent:@""].target=self;
 pauseMenu=[menu addItemWithTitle:JGText(@"一時停止",@"Pause") action:@selector(toggle:) keyEquivalent:@""];pauseMenu.target=self;
 [menu addItemWithTitle:JGText(@"再接続",@"Reconnect") action:@selector(retryInput:) keyEquivalent:@""].target=self;
 [menu addItemWithTitle:JGText(@"Web 設定を開く",@"Open Web Settings") action:@selector(website:) keyEquivalent:@""].target=self;
 if(localPage){
    NSMenuItem *page=[menu addItemWithTitle:JGText(@"HOME・キャプチャーでローカル設定のページを開く",@"Open personal page with HOME or Capture") action:@selector(toggleLocalPage:) keyEquivalent:@""];
    page.target=self;page.tag=501;page.state=localPageEnabled?NSControlStateValueOn:NSControlStateValueOff;
 }
 NSMenuItem *voice=[menu addItemWithTitle:JGText(@"YでSkydive音声を切り替え",@"Toggle Skydive voice with Y") action:@selector(toggleVoiceSetting:) keyEquivalent:@""];
 voice.target=self;voice.tag=502;voice.state=voiceEnabled?NSControlStateValueOn:NSControlStateValueOff;
 [menu addItem:NSMenuItem.separatorItem];
 [menu addItemWithTitle:JGText(@"JoyGlide を終了",@"Quit JoyGlide") action:@selector(terminate:) keyEquivalent:@"q"].target=NSApp;
 NSMenu *bar=[NSMenu new];[bar addItemWithTitle:@"" action:NULL keyEquivalent:@""].submenu=[menu copy];
 NSMenu *windows=[[NSMenu alloc] initWithTitle:JGText(@"ウインドウ",@"Window")];
 [bar addItemWithTitle:@"" action:NULL keyEquivalent:@""].submenu=windows;
 [windows addItemWithTitle:JGText(@"閉じる",@"Close") action:@selector(performClose:) keyEquivalent:@"w"];
 [windows addItemWithTitle:JGText(@"しまう",@"Minimize") action:@selector(performMiniaturize:) keyEquivalent:@"m"];
 NSApp.mainMenu=bar;
 [self button:JGText(@"Web 設定を開く",@"Open Web Settings") x:16 y:75 width:153 sel:@selector(website:)];
 [self button:JGText(@"コピーを取込",@"Import clipboard") x:173 y:75 width:148 sel:@selector(importWeb:)];
}
-(void)direct{
 JGAxis axes[2]={0};uint32_t keys=0;BOOL ok=YES;
 if(mode==4||mode==6){
   if(!pad||![GCController.controllers containsObject:pad]){
      pad=nil;[self disarm];
      for(GCController *c in GCController.controllers){
         if(!c.extendedGamepad)continue;
         if(mode==6){pad=c;break;}
         NSString *s=[NSString stringWithFormat:@"%@ %@",c.vendorName,c.productCategory];
         if([s localizedCaseInsensitiveContainsString:@"Pro Controller"]||[s localizedCaseInsensitiveContainsString:@"SwitchPro"]){pad=c;break;}
      }
      if(mode==4&&!pad&&GCController.controllers.count==1){GCController *only=GCController.controllers.firstObject;if([only.vendorName localizedCaseInsensitiveContainsString:@"Nintendo"])pad=only;}
   }
   ok=pad.extendedGamepad!=nil;
   device.stringValue=ok?(pad.vendorName?:JGText(@"接続済み",@"Connected")):JGText(@"システム設定 → Bluetooth で接続",@"Pair in System Settings → Bluetooth");
   detail.stringValue=mode==6?JGText(@"A＝右  B＝下  X＝上  Y＝左（物理位置）",@"A right  B bottom  X top  Y left (physical positions)"):ok?JGText(@"ボタン名と実際の入力を確認してください",@"Check button names against actual input"):JGText(@"ほかのゲームパッドは取り外してください",@"Disconnect other gamepads");
   if(ok)keys=readPro(pad.extendedGamepad,axes);
   if(ok){
      NSDictionary<NSString*,GCControllerButtonInput*> *buttons=pad.physicalInputProfile.buttons;
      for(NSString *k in buttons)if(([k localizedCaseInsensitiveContainsString:@"share"]||[k localizedCaseInsensitiveContainsString:@"capture"])&&buttons[k].isPressed)keys|=1u<<13;
   }
 }else{
   double t=nowJG();
   for(int i=0;i<2;i++){
      JGLink *l=links[i];if(!l)continue;
      if(l.started&&t-(l.last?:l.started)>(l.last?3:12))
        [l fail:[JGText(@"時間切れ · ",@"Timeout · ") stringByAppendingString:(l.last?JGText(@"入力停止",@"Input stopped"):l.status)]];
      BOOL fresh=l.last&&t-l.last<.2&&l.packets>=6;
      NSTextField *line=(mode==2&&i)?detail:device;
      line.stringValue=[NSString stringWithFormat:@"%@   %@",mode==3?@"Pro":(i?JGText(@"右",@"Right"):JGText(@"左",@"Left")),fresh?JGText(@"接続済み",@"Connected"):(l.last?JGText(@"受信確認中",@"Checking input"):l.localizedStatus)];
      if(!fresh){ok=NO;continue;}
      NSString *level=l.batteryText;
      if(level.length)line.stringValue=[line.stringValue stringByAppendingFormat:JGText(@"   電池 %@",@"   Battery %@"),level];
      JGFrame f=l.frame;
      if(mode==3||!i)axes[0]=(JGAxis){f.lx,f.ly};
      if(mode==3||i)axes[1]=(JGAxis){f.x,f.y};
      keys|=f.keys&(mode==3?PRO_MASK:(i?RIGHT_MASK:LEFT_MASK));
   }
   if(ok){
     for(int i=0;i<2;i++){
        if(role[i]==JG_DISABLED){axes[i]=(JGAxis){0};continue;}
        if(!ready){
           if(fabs(axes[i].x-2048)>450||fabs(axes[i].y-2048)>450){
             hint.stringValue=JGText(@"スティックを中央に戻してください",@"Center the stick");return;
           }
           center[i]=axes[i];
        }
        axes[i]=(JGAxis){(axes[i].x-center[i].x)/1450.,(axes[i].y-center[i].y)/1450.};
     }
   }
 }
 [self dispatchAxes:axes buttons:keys online:ok];
}
-(void)dispatchAxes:(JGAxis*)axes buttons:(uint32_t)keys online:(BOOL)ok{
 keys&=activeMask(mode);webKeys=ok?keys:0;webOnline=ok;
 if(previous!=keys||ticks%10==0){
   NSMutableArray *pressed=[NSMutableArray array];
   for(int i=0;i<26;i++){
      BOOL on=keys&(1u<<i)?YES:NO;
      labels[i].textColor=on?NSColor.controlAccentColor:NSColor.labelColor;
      if(on)[pressed addObject:displayNames[i]];
   }
   live.stringValue=!ok?JGText(@"接続待ち",@"Waiting for connection"):(keys?[JGText(@"入力    ",@"Input    ") stringByAppendingString:[pressed componentsJoinedByString:@"  +  "]]:[NSString stringWithFormat:@"L   %+.2f   %+.2f           R   %+.2f   %+.2f",axes[0].x,axes[0].y,axes[1].x,axes[1].y]);
 }
 if(!ok||[pause.title isEqual:JGText(@"再開",@"Resume")]||recording>=0){
    [self disarm];hint.stringValue=!ok?(mode==2?JGText(@"左右それぞれの SYNC を長押し",@"Hold SYNC on both controllers"):JGText(@"接続待ち",@"Waiting for connection")):JGText(@"出力を一時停止中",@"Output paused");return;
 }
 if(!ready){
    if(keys||hypot(axes[0].x,axes[0].y)>.25||hypot(axes[1].x,axes[1].y)>.25){
       hint.stringValue=JGText(@"ボタンとスティックを離してください",@"Release all buttons and sticks");return;
    }
    ready=YES;
 }
 double t=nowJG();
 BOOL shift=scrollLockStep(&scrollLock,t,keys,mapping)||scrollHeld(keys,mapping);
 hint.stringValue=scrollLock.locked?JGText(@"スクロール固定中  /  短押しで解除",@"Scroll locked  /  Tap to unlock"):shift?JGText(@"押下中   /   縦スクロール",@"Scrolling vertically"):JGText(@"操作可能   /   ボタン設定は右側から変更",@"Ready   /   Edit buttons on the right");
 if(!trusted)hint.stringValue=JGText(@"入力確認中   /   操作には権限が必要です",@"Testing input   /   Permission required for output");
 NSString *title=scrollLock.locked?@"JG ↕ ●":shift?@"JG ↕":@"JG";if(![item.button.title isEqual:title])item.button.title=title;
 uint32_t was=previous;previous=keys;if(!trusted){[self disarm];return;}
 Output o=combine(states,axes,role,shift,speed.doubleValue,wheel.doubleValue);
 if(reverse.state==NSControlStateValueOn)o.scroll=-o.scroll;
 sendOutput(o,NO);
 int mod=(int)modifier.selectedTag;
 PageTarget destination=localPageTarget(keys,was,localPageEnabled,alternatePage!=nil);
 if(destination!=PageNone){
    playback.steps=nil;
    NSURL *url=destination==PageAlternate?alternatePage:localPage;
    if(![NSWorkspace.sharedWorkspace openURL:url])NSBeep();
    return;
 }
 for(int i=0;i<26;i++){
    uint32_t bit=1u<<i;
    if(localPageButton(i,0,localPageEnabled))continue;
    int chord=mod>=0&&mod!=i&&(keys&(1u<<mod))&&extra[JG_CHORD][i];
    int l=gestureJG(&presses[i],t,keys&bit,was&bit,extra[JG_HOLD][i],extra[JG_DOUBLE][i],chord);
    if(l<0||extra[l][i]==JG_SCROLL_LOCK)continue;
    if(voiceEnabled&&i==0&&l==JG_TAP){
       playback.steps=nil;
       [voiceToggle toggle:[JGVoiceSession new]];
       return;
    }
    id binding=shortcuts[l][i];
    if([binding isKindOfClass:NSDictionary.class])[playback start:binding at:t];
    else if(extra[l][i]==JG_FOCUS_NEXT){
       playback.steps=nil;
       [focusCycle next];
       return;
    }else performJG(extra[l][i],binding);
 }
 id stepAction=[playback nextAt:t];
 if([stepAction isKindOfClass:NSArray.class])performJG(JG_CUSTOM,stepAction);
 else if(stepAction)performJG([stepAction intValue],nil);
 if(playback.steps){
    hint.stringValue=[NSString stringWithFormat:JGText(@"マクロ再生中  %lu / %lu",@"Playing macro  %lu / %lu"),(unsigned long)playback.index,(unsigned long)playback.steps.count];
 }
}
-(void)tick:(NSTimer*)timer{
 if(reviewing)return;
 if(ticks++%30==0){
 trusted=AXIsProcessTrusted();
 access.stringValue=trusted?JGText(@"アクセシビリティ許可済み",@"Accessibility granted"):JGText(@"操作にはアクセシビリティ許可が必要",@"Accessibility permission required");
 }
 webOnline=NO;webKeys=0;if(!originalMode(mode)){[self direct];return;}
 [self tickOriginal];
}
#include "Original.inc"
@end
int main(void){@autoreleasepool{
 NSApplication *app=NSApplication.sharedApplication;
 __attribute__((objc_precise_lifetime)) App *delegate=[App new];app.delegate=delegate;[app run];(void)delegate;
}return 0;}
