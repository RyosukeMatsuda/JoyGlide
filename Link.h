#import <CoreBluetooth/CoreBluetooth.h>
#import "Report.h"
@interface JGLink:NSObject<CBCentralManagerDelegate,CBPeripheralDelegate>
@property(nonatomic,strong) CBCentralManager *central;
@property(nonatomic,strong) CBPeripheral *peer;
@property(nonatomic,strong) CBCharacteristic *input,*command;
@property(nonatomic,copy) NSString *status;
@property(nonatomic) int model;
@property(nonatomic) JGFrame frame;
@property(nonatomic) double last,started;
@property(nonatomic) int pending,serial,packets;
@property(nonatomic) BOOL active;
-(void)fail:(NSString*)reason;
-(void)restart;
-(void)stop;
@end

@implementation JGLink
static double nowJG(void){return NSProcessInfo.processInfo.systemUptime;}
-(void)clear{
    self.serial++; self.last=0; self.started=0;self.packets=0;
    self.input=nil;self.command=nil;
    CBPeripheral *old=self.peer;self.peer=nil;old.delegate=nil;
    if(self.central.state==CBManagerStatePoweredOn){
        [self.central stopScan];
        if(old)[self.central cancelPeripheralConnection:old];
    }
}
-(void)stop{self.active=NO;[self clear];}
-(void)fail:(NSString*)reason{
    [self clear];self.status=[reason stringByAppendingString:@" · 再試行中"];
    int serial=self.serial;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,2*NSEC_PER_SEC),dispatch_get_main_queue(),^{
        if(self.active && self.serial==serial && self.central.state==CBManagerStatePoweredOn)[self restart];
    });
}
-(void)restart{
    self.active=YES;
    if(!self.central){
        self.status=@"Bluetooth の許可を確認中";
        self.central=[[CBCentralManager alloc] initWithDelegate:self queue:nil];
    }else [self centralManagerDidUpdateState:self.central];
}
-(void)centralManagerDidUpdateState:(CBCentralManager*)c{
    if(!self.active)return;
    [self clear];
    switch(c.state){
      case CBManagerStatePoweredOn:
        self.status=@"検索中   ·   SYNC を長押し";
        [c scanForPeripheralsWithServices:nil options:nil];break;
      case CBManagerStateUnauthorized:self.status=@"システム設定で Bluetooth の使用を許可してください";break;
      case CBManagerStatePoweredOff:self.status=@"Mac の Bluetooth をオンにしてください";break;
      case CBManagerStateUnsupported:self.status=@"Bluetooth LE を使用できません";break;
      default:self.status=@"Bluetooth の準備中";
    }
}
-(void)centralManager:(CBCentralManager*)c didDiscoverPeripheral:(CBPeripheral*)p advertisementData:(NSDictionary*)ad RSSI:(NSNumber*)rssi{
    if(!self.active||self.peer)return;
    NSData *m=ad[CBAdvertisementDataManufacturerDataKey];
    if(modelAd(m.bytes,m.length)!=self.model)return;
    [c stopScan]; self.peer=p;p.delegate=self;self.started=nowJG();
    self.status=@"検出済み   ·   接続中";
    [c connectPeripheral:p options:nil];
}
-(void)centralManager:(CBCentralManager*)c didConnectPeripheral:(CBPeripheral*)p{
    if(p!=self.peer)return;
    self.status=@"接続済み   ·   サービス確認中";[p discoverServices:nil];
}
-(void)centralManager:(CBCentralManager*)c didFailToConnectPeripheral:(CBPeripheral*)p error:(NSError*)e{
    if(p==self.peer)[self fail:@"接続失敗   ·   再検索して SYNC を長押し"];
}
-(void)centralManager:(CBCentralManager*)c didDisconnectPeripheral:(CBPeripheral*)p error:(NSError*)e{
    if(p==self.peer)[self fail:@"切断   ·   再検索して SYNC を長押し"];
}
-(void)peripheral:(CBPeripheral*)p didDiscoverServices:(NSError*)e{
    if(p!=self.peer)return;
    if(e||!p.services.count){[self fail:@"サービス取得失敗"];return;}
    self.pending=(int)p.services.count;
    for(CBService *s in p.services)[p discoverCharacteristics:nil forService:s];
}
-(void)peripheral:(CBPeripheral*)p didDiscoverCharacteristicsForService:(CBService*)s error:(NSError*)e{
    if(p!=self.peer)return;
    for(CBCharacteristic *v in s.characteristics){
        if([v.UUID isEqual:[CBUUID UUIDWithString:@"AB7DE9BE-89FE-49AD-828F-118F09DF7FD2"]])self.input=v;
        if([v.UUID isEqual:[CBUUID UUIDWithString:@"649D4AC9-8EB7-4E6C-AF44-1EA54FE5F005"]])self.command=v;
    }
    if(--_pending>0)return;
    if(!self.input){[self fail:@"入力サービス FD2 が見つかりません"];return;}
    self.status=@"入力通知を設定中";[p setNotifyValue:YES forCharacteristic:self.input];
}
-(void)enable:(uint8_t)sub{
    if(!self.command)return;
    const uint8_t bytes[]={12,145,1,sub,0,4,0,0,255,0,0,0};
    CBCharacteristicWriteType type=(self.command.properties&CBCharacteristicPropertyWriteWithoutResponse)?
        CBCharacteristicWriteWithoutResponse:CBCharacteristicWriteWithResponse;
    [self.peer writeValue:[NSData dataWithBytes:bytes length:sizeof bytes] forCharacteristic:self.command type:type];
}
-(void)peripheral:(CBPeripheral*)p didUpdateNotificationStateForCharacteristic:(CBCharacteristic*)v error:(NSError*)e{
    if(p!=self.peer||v!=self.input)return;
    if(e||!v.isNotifying){[self fail:@"入力通知を開始できません"];return;}
    self.status=@"通知オン   ·   入力待ち";
    [self enable:2];int token=self.serial;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,500*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        if(token==self.serial)[self enable:4];
    });
}
-(void)peripheral:(CBPeripheral*)p didUpdateValueForCharacteristic:(CBCharacteristic*)v error:(NSError*)e{
    if(p!=self.peer||v!=self.input||e)return;
    NSData *data=v.value;JGFrame f;
    if(!parseFrame(data.bytes,data.length,&f)){
        self.status=[NSString stringWithFormat:@"未対応の入力長 %lu bytes",(unsigned long)data.length];return;
    }
    self.frame=f;self.last=nowJG();self.packets++;
}
@end
