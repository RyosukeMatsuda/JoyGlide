#pragma once
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#define JG_ORIGIN "https://ryosukematsuda.github.io"
#define JG_PORT 49316
#define JG_BODY_LIMIT 262144
static int openLocal(void){
 int s=socket(AF_INET,SOCK_STREAM,0);
 if(s<0)return -1;
 int one=1;setsockopt(s,SOL_SOCKET,SO_REUSEADDR,&one,sizeof one);
 struct sockaddr_in a={0};a.sin_family=AF_INET;a.sin_port=htons(JG_PORT);a.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
 if(bind(s,(struct sockaddr*)&a,sizeof a)||listen(s,8)){close(s);return -1;}
 return s;
}
static int sendAllJG(int fd,const char *s,size_t n){
 while(n){ssize_t x=send(fd,s,n,0);if(x<=0)return 0;n-=x;s+=x;}return 1;
}
static void answerJG(int fd,int status,const char *data){
 char buf[1024];int n=snprintf(buf,sizeof buf,
 "HTTP/1.1 %d %s\r\nAccess-Control-Allow-Origin: " JG_ORIGIN "\r\nVary: Origin\r\nAccess-Control-Allow-Methods: POST, OPTIONS\r\nAccess-Control-Allow-Headers: Content-Type, X-JoyGlide\r\nAccess-Control-Allow-Private-Network: true\r\nAccess-Control-Max-Age: 600\r\nCache-Control: no-store\r\nContent-Type: application/json\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",status,status==200?"OK":"Denied",strlen(data));
 if(sendAllJG(fd,buf,n))sendAllJG(fd,data,strlen(data));
}
// 1 = authenticated request, 0 = answered preflight, -1 = reject.
static int requestJG(int fd,const char *secret,char *body){
 struct timeval timeout={2,0};
 time_t deadline=time(NULL)+6;
 setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof timeout);
 setsockopt(fd,SOL_SOCKET,SO_SNDTIMEO,&timeout,sizeof timeout);
#ifdef SO_NOSIGPIPE
 int one=1;setsockopt(fd,SOL_SOCKET,SO_NOSIGPIPE,&one,sizeof one);
#endif
 char b[16385]={0},*end=NULL;size_t n=0;
 while(!(end=strstr(b,"\r\n\r\n"))){
    if(time(NULL)>=deadline)return -1;
    ssize_t r=recv(fd,b+n,sizeof b-1-n,0);if(r<=0)return -1;n+=r;
 }
 size_t skip=end-b+4;*end=0;
 char *save=NULL,*first=strtok_r(b,"\r\n",&save);
 if(!first)return -1;
 int pre=!strcmp(first,"OPTIONS /v4 HTTP/1.1");
 if(!pre&&strcmp(first,"POST /v4 HTTP/1.1"))return -1;
 int host=0,origin=0,key=0,json=0;long length=-1;
 for(char *h=strtok_r(NULL,"\r\n",&save);h;h=strtok_r(NULL,"\r\n",&save)){
   char *v=strchr(h,':');if(!v)return -1;*v++=0;while(*v==' '||*v=='\t')v++;
   if(!strcasecmp(h,"Host")){if(host++||strcmp(v,"127.0.0.1:49316"))return -1;}
   if(!strcasecmp(h,"Origin")){if(origin++||strcmp(v,JG_ORIGIN))return -1;}
   if(!strcasecmp(h,"X-JoyGlide")){if(key++||!secret||!*secret||strcmp(v,secret))return -1;}
   if(!strcasecmp(h,"Content-Type")&&(json++||strcasecmp(v,"application/json")))return -1;
   if(!strcasecmp(h,"Transfer-Encoding"))return -1;
   if(!strcasecmp(h,"Content-Length")){if(length!=-1||strspn(v,"0123456789")!=strlen(v))return -1;length=strtol(v,NULL,10);}
 }
 if(!host||!origin)return -1;
 if(pre){if(length>0||key||n!=skip)return -1;answerJG(fd,200,"{}");return 0;}
 if(!key||!json||length<1||length>JG_BODY_LIMIT||n-skip>(size_t)length)return -1;
 size_t used=n-skip;memcpy(body,b+skip,used);
 while(used<(size_t)length){if(time(NULL)>=deadline)return -1;ssize_t r=recv(fd,body+used,length-used,0);if(r<=0)return -1;used+=r;}
 body[used]=0;return memchr(body,0,used)?-1:1;
}
