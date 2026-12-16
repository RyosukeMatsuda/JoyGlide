#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#import <Cocoa/Cocoa.h>
#import <GameController/GameController.h>
#import <ApplicationServices/ApplicationServices.h>

#import "Controls.h"
#import "Link.h"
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
#import "Macro.h"
#import "Local.h"
@interface App:NSObject<NSApplicationDelegate>{
 BOOL webAvailable,webOnline,reviewing; double webDeadline; NSString *webSecret; uint32_t webKeys;
 NSWindow *win;NSStatusItem *item;NSTextField *device,*hint,*access,*detail,*live,*recordText;
 NSSlider *speed,*wheel; NSButton *pause,*reverse,*retry,*defaultsButton;
 GCController *pad; NSString *stick,*trigger,*action;
 int stage,ux,uy,ticks; BOOL ready,held,trusted; Motion motion;
 NSUserDefaults *prefs;
 JGLink *links[2]; Motion states[2]; JGAxis center[2];
 NSPopUpButton *modeMenu,*roles[2],*rows[26];
 NSTextField *labels[26]; NSArray *names,*options;
 NSButton *keyMods[4],*saveKeyButton;
 NSPanel *recorder; NSStackView *keyPreview; NSTextField *keyTitle;
 NSArray *pendingKey; NSUInteger heldFlags;
 int mode,mapping[26],role[2],recording;uint32_t previous;
 NSMutableDictionary *profile;
 NSString *scope; NSPopUpButton *scopes;
 NSPopUpButton *layer,*modifier;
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
 NSSlider *s=[NSSlider sliderWithValue:[prefs doubleForKey:key] minValue:2 maxValue:46 target:self action:@selector(save:)];
 s.frame=NSMakeRect(139,y,174,26);[win.contentView addSubview:s];return s;
}
-(void)save:(id)sender{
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
 playback.steps=nil;
 memset(presses,0,sizeof presses);ready=NO;previous=0;motion=(Motion){0};states[0]=states[1]=(Motion){0};item.button.title=[pause.title isEqual:@"再開"]?@"JG Ⅱ":@"JG";
}
-(void)toggle:(id)sender{
 pause.title=[pause.title isEqual:@"一時停止"]?@"再開":@"一時停止";pauseMenu.title=pause.title;[NSApp.mainMenu.itemArray.firstObject.submenu itemAtIndex:1].title=pause.title;[self disarm];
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
 modifier.hidden=l!=JG_CHORD||mode==5;layer.hidden=mode==5;
 [modifier removeAllItems];
 for(int j=0;j<26;j++)if(activeMask(mode)&(1u<<j)){
    [modifier addItemWithTitle:[names[j] stringByAppendingString:@" ＋"]];modifier.lastItem.tag=j;
 }
 if(profile[@"modifier"])[modifier selectItemWithTag:[profile[@"modifier"] integerValue]];

 int count[2]={0};uint32_t mask=activeMask(mode);
 const int order[]={3,2,6,7,22,23,17,16,1,0,19,18,10,11,9,8,12,14,13,4,5,20,21,24,25,15};
 for(int n=0;n<26;n++){
   int i=order[n];
   NSPopUpButton *p=rows[i];NSTextField *caption=labels[i];
   BOOL hidden=!(mask&(1u<<i));p.hidden=hidden;caption.hidden=hidden;if(hidden)continue;
   int col=(mode<2)?0:!!(RIGHT_MASK&(1u<<i)||i==24);
   int x=346+col*218,y=452-32*count[col]++;
   caption.frame=NSMakeRect(x,y,68,22);p.frame=NSMakeRect(x+63,y,152,27);
   id value=profile[[self binding:i layer:l]];
   int def=JG_OFF;
   if(i==3||(mode==1&&i==22))def=JG_CLICK;
   if(i==7||(mode==1&&i==23))def=JG_SHIFT_SCROLL;
   for(int j=0;j<4;j++){
     id a=profile[[self binding:i layer:j]];
     shortcuts[j][i]=([a isKindOfClass:NSArray.class]||[a isKindOfClass:NSDictionary.class])?a:nil;
     extra[j][i]=shortcuts[j][i]?JG_CUSTOM:(a?[a intValue]:(j?JG_OFF:def));
   }
   mapping[i]=extra[0][i];

   int op=extra[l][i];
   p.enabled=l!=JG_CHORD||i!=modifier.selectedTag;
   [p removeAllItems];[p addItemsWithTitles:options];
   p.autoenablesItems=NO;[p itemAtIndex:JG_SHIFT_SCROLL].enabled=!l;
   if([value isKindOfClass:NSDictionary.class]){
     [p addItemWithTitle:[NSString stringWithFormat:@"マクロ · %lu 操作",(unsigned long)[value[@"macro"] count]]];
     [p selectItemAtIndex:JG_CUSTOM+1];
   }else if(op==JG_CUSTOM){[p addItemWithTitle:[@"⌨ " stringByAppendingString:value[2]]];[p selectItemAtIndex:JG_CUSTOM+1];}
   else [p selectItemAtIndex:op];
 }
 for(int i=0;i<2;i++){
    NSString *key=i?@"rightStick":@"leftStick";
    role[i]=profile[key]?[profile[key] intValue]:((i==0&&mode>=2)?JG_SCROLL:JG_CURSOR);
    roles[i].enabled=mode!=5&&mode!=i;
    [roles[i] selectItemAtIndex:roles[i].enabled?role[i]:JG_DISABLED];
    if(!roles[i].enabled)role[i]=JG_DISABLED;
 }
 defaultsButton.hidden=mode==5;
 recordText.stringValue=mode==5?@"初代の右 Joy-Con は従来の入力登録を使用します。":@"変更は自動保存されます。キーを指定するには「キーを記録…」を選択。";
 if(l&&mode!=5)recordText.stringValue=(@[@"",@"0.45 秒で実行。短く押すと通常の操作。",@"0.26 秒以内にもう一度押すと実行。",@"左上で選んだボタンを押しながら入力。修飾側の通常操作も有効。"])[l];
 [self disarm];
}
-(void)changeRole:(NSPopUpButton*)p{
 profile[p.tag?@"rightStick":@"leftStick"]=@(p.indexOfSelectedItem);[self persist];[self render];
}
-(void)restore:(id)sender{
 NSAlert *a=[NSAlert new];a.messageText=@"この機種のボタンとスティック設定を戻しますか？";
 a.informativeText=@"長押し・二度押し・同時押しの設定も消去されます。";
 [a addButtonWithTitle:@"キャンセル"];[a addButtonWithTitle:@"初期化"];
 if(a.runModal!=NSAlertSecondButtonReturn)return;
 recording=-1;profile=[NSMutableDictionary dictionary];[self persist];[self render];
}
-(void)assign:(NSPopUpButton*)p{
 int i=(int)p.tag,op=(int)p.indexOfSelectedItem;
 if(op==JG_CUSTOM){
    recording=i;[self disarm];
    for(int j=0;j<4;j++)keyMods[j].state=NSControlStateValueOff;
    keyTitle.stringValue=[NSString stringWithFormat:@"%@ ・ %@ のショートカット",names[i],layer.titleOfSelectedItem];
    heldFlags=0;[self changeMods:nil];
    [win beginSheet:recorder completionHandler:nil];return;
 }
 recording=-1;
 if(op<JG_CUSTOM)profile[[self binding:i layer:layer.indexOfSelectedItem]]=@(op);
 [self persist];[self render];
}
#include "Recorder.inc"
-(void)choose:(id)sender{
 for(int i=0;i<2;i++){[links[i] stop];links[i]=nil;}
 scope=nil;recording=-1;mode=(int)modeMenu.indexOfSelectedItem;pad=nil;[self reset:nil];
 [prefs setInteger:mode forKey:@"model.v3"];
 profile=[[prefs dictionaryForKey:[self storage]] mutableCopy]?:[NSMutableDictionary dictionary];
 [self render];device.stringValue=@"";detail.stringValue=@"";live.stringValue=@"";hint.stringValue=@"接続待ち";
 retry.title=mode==5?@"入力を再登録":@"再検索";
 if(mode>=4)return;
 for(int i=0;i<2;i++){
    if(mode==i||(mode==3&&i==1))continue;
    links[i]=[JGLink new];links[i].model=mode==3?PRO2:(i?RIGHT2:LEFT2);[links[i] restart];
 }
}
-(void)retryInput:(id)sender{
 if(mode==5)[self reset:sender];else [self choose:nil];
}
#include "Web.inc"
-(void)applicationDidFinishLaunching:(NSNotification*)note{
 playback=[JGPlayback new];
 prefs=NSUserDefaults.standardUserDefaults;
 [prefs registerDefaults:@{@"speed":@19,@"wheel":@15}];
 GCController.shouldMonitorBackgroundEvents=YES;
 win=[[NSWindow alloc] initWithContentRect:NSMakeRect(0,0,794,580) styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable backing:NSBackingStoreBuffered defer:NO];
 win.title=@"JoyGlide";win.releasedWhenClosed=NO;[win center];[win setFrameAutosaveName:@"JoyGlide"];
 [self text:[@"v" stringByAppendingString:NSBundle.mainBundle.infoDictionary[@"CFBundleShortVersionString"]] x:135 y:535 w:100 size:12].textColor=NSColor.secondaryLabelColor;
 NSBox *divider=[NSBox new];divider.boxType=NSBoxSeparator;divider.frame=NSMakeRect(332,20,1,540);[win.contentView addSubview:divider];
 [self text:@"JoyGlide" x:22 y:535 w:300 size:20];
 modeMenu=[self menu:@[@"Joy-Con 2   /   右",@"Joy-Con 2   /   左",@"Joy-Con 2   /   左右",@"Switch 2 Pro コントローラー",@"Switch Pro コントローラー（初代）",@"Joy-Con（初代・右）",@"汎用パッド（Xbox・PS など）"] x:18 y:493 w:302 sel:@selector(choose:)];
 [modeMenu selectItemAtIndex:[prefs integerForKey:@"model.v3"]];
 device=[self text:@"" x:22 y:462 w:303 size:12];
 detail=[self text:@"" x:22 y:440 w:303 size:12];
 hint=[self text:@"" x:22 y:407 w:307 size:13];hint.textColor=NSColor.controlAccentColor;
 for(int i=0;i<2;i++){
   [self text:i?@"右スティック":@"左スティック" x:22 y:365-i*34 w:114 size:13];
   roles[i]=[self menu:@[@"カーソル移動",@"縦スクロール",@"無効"] x:139 y:365-i*34 w:181 sel:@selector(changeRole:)];
   roles[i].tag=i;
 }
 [self text:@"カーソル速度" x:22 y:276 w:112 size:13];speed=[self slider:@"speed" y:276];
 [self text:@"スクロール速度" x:22 y:238 w:112 size:13];wheel=[self slider:@"wheel" y:238];
 reverse=[NSButton checkboxWithTitle:@"スクロール方向を反転" target:self action:@selector(save:)];
 reverse.frame=NSMakeRect(22,198,288,26);reverse.state=[prefs boolForKey:@"reverse"];[win.contentView addSubview:reverse];
 access=[self text:@"" x:22 y:147 w:303 size:13];
 [self button:@"権限設定を開く" x:16 y:108 width:153 sel:@selector(grant:)];
 retry=[self button:@"再検索" x:173 y:108 width:148 sel:@selector(retryInput:)];
 pause=[self button:@"一時停止" x:16 y:37 width:153 sel:@selector(toggle:)];
 [self button:@"終了" x:173 y:37 width:148 sel:@selector(terminate:)].target=NSApp;
 layer=[self menu:@[@"通常押し",@"長押し",@"二度押し",@"同時押し"] x:342 y:530 w:130 sel:@selector(editLayer:)];
 modifier=[self menu:@[] x:475 y:530 w:126 sel:@selector(editLayer:)];
 defaultsButton=[self button:@"この配置を初期化" x:608 y:530 width:167 sel:@selector(restore:)];
 scopes=[self menu:@[] x:342 y:492 w:210 sel:@selector(scopeChanged:)];
 scopes.toolTip=@"対象アプリに切り替えると、この配置が自動で有効になります";
 [NSWorkspace.sharedWorkspace.notificationCenter addObserver:self selector:@selector(followApp:) name:NSWorkspaceDidActivateApplicationNotification object:nil];
 live=[self text:@"" x:557 y:496 w:220 size:11];live.textColor=NSColor.controlAccentColor;
 recordText=[self text:@"" x:346 y:18 w:438 size:11];
 [self buildRecorder];
 names=@[@"Y",@"X",@"B",@"A",@"SR 右",@"SL 右",@"R",@"ZR",@"−",@"＋",@"R 押込",@"L 押込",@"HOME",@"撮影",@"C",@"予約",@"↓",@"↑",@"→",@"←",@"SR 左",@"SL 左",@"L",@"ZL",@"GR",@"GL"];
 options=@[@"なし",@"左クリック",@"右クリック",@"中央クリック",@"押下中スクロール",@"前のタブ",@"次のタブ",@"戻る  ⌘[",@"進む  ⌘]",@"タブを閉じる",@"新規タブ",@"Return",@"Space",@"Esc",@"↑",@"↓",@"←",@"→",@"Page Up",@"Page Down",@"拡大",@"縮小",@"コピー",@"ペースト",@"取り消す",@"キーを記録…"];
 for(int i=0;i<26;i++){
   labels[i]=[self text:names[i] x:0 y:0 w:60 size:12];
   rows[i]=[self menu:@[] x:0 y:0 w:150 sel:@selector(assign:)];rows[i].tag=i;
 }
 item=[NSStatusBar.systemStatusBar statusItemWithLength:NSVariableStatusItemLength];
 item.button.title=@"JG";item.button.toolTip=@"JoyGlide";
 NSMenu *menu=[NSMenu new];item.menu=menu;
 [menu addItemWithTitle:@"JoyGlide を開く" action:@selector(show:) keyEquivalent:@""].target=self;
 pauseMenu=[menu addItemWithTitle:@"一時停止" action:@selector(toggle:) keyEquivalent:@""];pauseMenu.target=self;
 [menu addItemWithTitle:@"再接続" action:@selector(retryInput:) keyEquivalent:@""].target=self;
 [menu addItemWithTitle:@"Web 設定を開く" action:@selector(website:) keyEquivalent:@""].target=self;
 [menu addItem:NSMenuItem.separatorItem];
 [menu addItemWithTitle:@"JoyGlide を終了" action:@selector(terminate:) keyEquivalent:@"q"].target=NSApp;
 NSMenu *bar=[NSMenu new];[bar addItemWithTitle:@"" action:NULL keyEquivalent:@""].submenu=[menu copy];
 NSMenu *windows=[[NSMenu alloc] initWithTitle:@"ウインドウ"];
 [bar addItemWithTitle:@"" action:NULL keyEquivalent:@""].submenu=windows;
 [windows addItemWithTitle:@"閉じる" action:@selector(performClose:) keyEquivalent:@"w"];
 [windows addItemWithTitle:@"しまう" action:@selector(performMiniaturize:) keyEquivalent:@"m"];
 NSApp.mainMenu=bar;
 [self button:@"Web 設定を開く" x:16 y:75 width:153 sel:@selector(website:)];
 [self button:@"コピーを取込" x:173 y:75 width:148 sel:@selector(importWeb:)];
 [self choose:nil];[self startWeb];[self show:nil];
 [NSEvent addLocalMonitorForEventsMatchingMask:NSEventMaskKeyDown|NSEventMaskFlagsChanged handler:^NSEvent*(NSEvent *e){return [self capture:e];}];
 NSTimer *timer=[NSTimer timerWithTimeInterval:1./60 target:self selector:@selector(tick:) userInfo:nil repeats:YES];
 [NSRunLoop.mainRunLoop addTimer:timer forMode:NSRunLoopCommonModes];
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
   device.stringValue=ok?(pad.vendorName?:@"接続済み"):@"システム設定 → Bluetooth で接続";
   detail.stringValue=mode==6?@"A＝右  B＝下  X＝上  Y＝左（物理位置）":ok?@"ボタン名と実際の入力を確認してください":@"ほかのゲームパッドは取り外してください";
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
        [l fail:[@"時間切れ · " stringByAppendingString:(l.last?@"入力停止":l.status)]];
      BOOL fresh=l.last&&t-l.last<.2&&l.packets>=6;
      NSTextField *line=(mode==2&&i)?detail:device;
      line.stringValue=[NSString stringWithFormat:@"%@   %@",mode==3?@"Pro":(i?@"右":@"左"),fresh?@"接続済み":(l.last?@"受信確認中":l.status)];
      if(!fresh){ok=NO;continue;}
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
             hint.stringValue=@"スティックを中央に戻してください";return;
           }
           center[i]=axes[i];
        }
        axes[i]=(JGAxis){(axes[i].x-center[i].x)/1450.,(axes[i].y-center[i].y)/1450.};
     }
   }
 }
 keys&=activeMask(mode);webKeys=ok?keys:0;webOnline=ok;
 if(previous!=keys||ticks%10==0){
   NSMutableArray *pressed=[NSMutableArray array];
   for(int i=0;i<26;i++){
      BOOL on=keys&(1u<<i)?YES:NO;
      labels[i].textColor=on?NSColor.controlAccentColor:NSColor.labelColor;
      if(on)[pressed addObject:names[i]];
   }
   live.stringValue=!ok?@"接続待ち":(keys?[@"入力    " stringByAppendingString:[pressed componentsJoinedByString:@"  +  "]]:[NSString stringWithFormat:@"L   %+.2f   %+.2f           R   %+.2f   %+.2f",axes[0].x,axes[0].y,axes[1].x,axes[1].y]);
 }
 if(!ok||[pause.title isEqual:@"再開"]||recording>=0){
    [self disarm];hint.stringValue=!ok?(mode==2?@"左右それぞれの SYNC を長押し":@"接続待ち"):@"出力を一時停止中";return;
 }
 if(!ready){
    if(keys||hypot(axes[0].x,axes[0].y)>.25||hypot(axes[1].x,axes[1].y)>.25){
       hint.stringValue=@"ボタンとスティックを離してください";return;
    }
    ready=YES;
 }
 BOOL shift=scrollHeld(keys,mapping);
 hint.stringValue=shift?@"押下中   /   縦スクロール":@"操作可能   /   ボタン設定は右側から変更";
 if(!trusted)hint.stringValue=@"入力確認中   /   操作には権限が必要です";
 NSString *title=shift?@"JG ↕":@"JG";if(![item.button.title isEqual:title])item.button.title=title;
 uint32_t was=previous;previous=keys;if(!trusted){[self disarm];return;}
 Output o=combine(states,axes,role,shift,speed.doubleValue,wheel.doubleValue);
 if(reverse.state==NSControlStateValueOn)o.scroll=-o.scroll;
 sendOutput(o,NO);
 double t=nowJG();int mod=(int)modifier.selectedTag;
 for(int i=0;i<26;i++){
    uint32_t bit=1u<<i;
    int chord=mod>=0&&mod!=i&&(keys&(1u<<mod))&&extra[JG_CHORD][i];
    int l=gestureJG(&presses[i],t,keys&bit,was&bit,extra[JG_HOLD][i],extra[JG_DOUBLE][i],chord);
    if(l<0)continue;
    id binding=shortcuts[l][i];
    if([binding isKindOfClass:NSDictionary.class])[playback start:binding at:t];
    else performJG(extra[l][i],binding);
 }
 id stepAction=[playback nextAt:t];
 if([stepAction isKindOfClass:NSArray.class])performJG(JG_CUSTOM,stepAction);
 else if(stepAction)performJG([stepAction intValue],nil);
 if(playback.steps){
    hint.stringValue=[NSString stringWithFormat:@"マクロ再生中  %lu / %lu",(unsigned long)playback.index,(unsigned long)playback.steps.count];
 }
}
-(void)tick:(NSTimer*)timer{
 if(reviewing)return;
 if(ticks++%30==0){
 trusted=AXIsProcessTrusted();
 access.stringValue=trusted?@"アクセシビリティ許可済み":@"操作にはアクセシビリティ許可が必要";
 }
 webOnline=NO;webKeys=0;if(mode!=5){[self direct];return;}
 NSArray<GCController*> *list=GCController.controllers;
 if(!pad||![list containsObject:pad]){
    pad=nil;
    for(GCController *c in list)if([c.vendorName localizedCaseInsensitiveContainsString:@"Joy-Con"]&&![c.vendorName containsString:@"(L)"]){pad=c;break;}
    if(!pad&&list.count==1)pad=list.firstObject;
    [self reset:nil];item.button.title=@"JG";
    if(!pad){device.stringValue=@"Bluetooth で右 Joy-Con だけを接続してください";hint.stringValue=@"接続待ち";return;}
    device.stringValue=pad.vendorName?:@"コントローラー";
    NSArray *a=[prefs arrayForKey:@"mapping"];
    if(a.count==6&&[a[0] isEqual:device.stringValue]){
       stick=a[1];trigger=a[2];action=a[3];ux=[a[4] intValue];uy=[a[5] intValue];stage=3;
    }
 }
 if([pause.title isEqual:@"再開"]){hint.stringValue=@"一時停止中";item.button.title=@"JG Ⅱ";return;}
 GCPhysicalInputProfile *legacyProfile=pad.physicalInputProfile;
 NSDictionary<NSString*,GCControllerDirectionPad*> *d=legacyProfile.dpads;
 NSDictionary<NSString*,GCControllerButtonInput*> *b=legacyProfile.buttons;
 if(stage==0){
   hint.stringValue=@"1 / 3    縦持ちでスティックを真上に倒す";
   for(NSString *k in d){
      double x=d[k].xAxis.value,y=d[k].yAxis.value;
      if(fmax(fabs(x),fabs(y))>.72){
        stick=k;ux=fabs(x)>fabs(y)?(x>0?1:-1):0;uy=ux?0:(y>0?1:-1);stage=1;break;
      }
   }return;
 }
 double x=d[stick].xAxis.value,y=d[stick].yAxis.value;
 if(stage<3){
    hint.stringValue=stage==1?@"2 / 3    スティックを戻して ZR を押す":@"3 / 3    ZR を離して A を押す";
    if(hypot(x,y)>.3)return;
    NSString *key=nil;for(NSString *k in b)if(b[k].isPressed){key=k;break;}
    if(!ready){ready=!key;return;}
    if(!key)return;
    if(stage==1){trigger=key;stage=2;ready=NO;return;}
    if([key isEqual:trigger])return;
    action=key;stage=3;ready=NO;
    [prefs setObject:@[device.stringValue,stick,trigger,action,@(ux),@(uy)] forKey:@"mapping"];return;
 }
 if(!d[stick]||!b[trigger]||!b[action]){hint.stringValue=@"入力を再登録してください";return;}
 BOOL zr=b[trigger].isPressed,a=b[action].isPressed;
 if(!ready){ready=!zr&&!a&&hypot(x,y)<.25;hint.stringValue=@"ボタンとスティックを離してください";return;}
 BOOL click=a&&!held;held=a;
 hint.stringValue=zr?@"ZR   •   縦スクロール":@"カーソル移動    /    ZR でスクロール    /    A でクリック";
 NSString *title=zr?@"JG ↕":@"JG";
 if(![item.button.title isEqual:title])item.button.title=title;
 if(!trusted)return;
 Output o=step(&motion,x,y,ux,uy,zr,speed.doubleValue,wheel.doubleValue);
 if(reverse.state==NSControlStateValueOn)o.scroll=-o.scroll;
 sendOutput(o,click);
}
@end
int main(void){@autoreleasepool{
 NSApplication *app=NSApplication.sharedApplication;
 __attribute__((objc_precise_lifetime)) App *delegate=[App new];app.delegate=delegate;[app run];(void)delegate;
}return 0;}
