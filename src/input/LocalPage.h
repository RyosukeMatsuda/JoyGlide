#pragma once
#import <Foundation/Foundation.h>

// Read only from this Mac's preferences. No action ID or URL on the wire.
static NSURL *localPageURL(NSDictionary *config){
 if(![config isKindOfClass:NSDictionary.class])return nil;
 NSString *text=config[@"url"];
 if(![text isKindOfClass:NSString.class]||text.length>4096)return nil;
 NSURL *url=[NSURL URLWithString:text];
 if(![url.scheme.lowercaseString isEqual:@"https"]||!url.host.length||url.user||url.password)return nil;
 return url;
}
static BOOL localPageButton(int button,int layer,BOOL enabled){
 return enabled && layer==0 && (button==12||button==13);
}

// Select one destination on the rising edge, never on release or key repeat.
typedef enum { PageNone, PagePrimary, PageAlternate } PageTarget;
static PageTarget localPageTarget(uint32_t keys,uint32_t previous,BOOL enabled,BOOL hasAlternate){
 if(!enabled)return PageNone;
 const uint32_t home=1u<<12,capture=1u<<13,rightShoulder=1u<<6,leftShoulder=1u<<22;
 uint32_t pressed=keys&~previous;
 if(pressed&home)return hasAlternate&&(keys&rightShoulder)?PageAlternate:PagePrimary;
 if(pressed&capture)return hasAlternate&&(keys&leftShoulder)?PageAlternate:PagePrimary;
 return PageNone;
}
