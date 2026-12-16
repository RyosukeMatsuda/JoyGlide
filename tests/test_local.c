#include "Local.h"
#include <assert.h>
static int check(const char *method,const char *origin,const char *key,const char *host){
 int sv[2];assert(!socketpair(AF_UNIX,SOCK_STREAM,0,sv));
 char req[2048],body[262145];
 int len=snprintf(req,sizeof req,"%s /v4 HTTP/1.1\r\nHost: %s\r\nOrigin: %s\r\n%s: %s\r\ncontent-type: application/json\r\nContent-Length: 13\r\n\r\n{\"op\":\"read\"}",method,host,origin,*key?"X-JoyGlide":"Access-Control-Request-Headers",*key?key:"X-JoyGlide");
 if(!strcmp(method,"OPTIONS"))len=snprintf(req,sizeof req,"OPTIONS /v4 HTTP/1.1\r\nHost: %s\r\nOrigin: %s\r\nAccess-Control-Request-Method: POST\r\nAccess-Control-Request-Headers: content-type,x-joyglide\r\n\r\n",host,origin);
 assert(sendAllJG(sv[0],req,len));shutdown(sv[0],SHUT_WR);
 int rc=requestJG(sv[1],"test",body);
 if(rc==1)assert(!strcmp(body,"{\"op\":\"read\"}"));
 close(sv[0]);close(sv[1]);return rc;
}
int main(void){
 const char *h="127.0.0.1:49316";
 assert(check("POST",JG_ORIGIN,"test",h)==1);
 assert(check("OPTIONS",JG_ORIGIN,"",h)==0);
 assert(check("POST","https://example.org","test",h)==-1);
 assert(check("POST",JG_ORIGIN,"wrong",h)==-1);
 assert(check("POST","https://joyglide-studio.failab-6907.chatgpt.site","test",h)==-1);
 assert(check("POST",JG_ORIGIN,"test","example.org")==-1);
 assert(check("POST",JG_ORIGIN,"",h)==-1);
 assert(check("POST",JG_ORIGIN,"test\r\nContent-Type: application/json",h)==-1);
 assert(check("POST",JG_ORIGIN,"test\r\nTransfer-Encoding: chunked",h)==-1);
 assert(check("POST",JG_ORIGIN,"test\r\nContent-Length: 13",h)==-1);
 assert(check("GET",JG_ORIGIN,"test",h)==-1);
 puts("Loopback parser and access checks passed");
}
