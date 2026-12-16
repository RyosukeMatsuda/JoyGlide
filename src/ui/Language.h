#pragma once
static BOOL jgEnglish;
#define JGText(ja,en) (jgEnglish ? (en) : (ja))

static NSString *JGButtonTitle(int i, NSString *label){
 if(i==10)return JGText(@"Rスティックボタン",@"Right Stick Button");
 if(i==11)return JGText(@"Lスティックボタン",@"Left Stick Button");
 if(i==13)return JGText(@"キャプチャーボタン",@"Capture Button");
 if(i>=16&&i<=19)return
    [JGText(@"方向ボタン ",@"Directional Button ") stringByAppendingString:label];
 return [label stringByAppendingString:JGText(@"ボタン",@" Button")];
}
