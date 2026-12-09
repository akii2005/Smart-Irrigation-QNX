#include "common.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
static int event_chid;
static void *events(void *unused){(void)unused;for(;;){struct _pulse p;if(MsgReceivePulse(event_chid,&p,sizeof(p),NULL)==-1)return NULL;if(p.code==PULSE_ALERT)puts("ALERT async sensor fault received");}}
static void probe(int c,int kind){request_t r={0};reply_t out={0};r.type=GET;r.token=kind==1?0:READ_TOKEN;r.checksum=checksum(&r);if(kind==2)r.checksum^=1;if(MsgSend(c,&r,sizeof(r),&out,sizeof(out))==-1)perror("probe");else printf("SECURITY %s status=%d expected=%d %s\n",kind==1?"bad token":"bad checksum",out.status,kind==1?EACCES:EBADMSG,out.status==(kind==1?EACCES:EBADMSG)?"PASS":"FAIL");}
int main(int argc,char **argv){setvbuf(stdout,NULL,_IOLBF,0);int c=connect_broker();probe(c,1);probe(c,2);event_chid=ChannelCreate(0);SYS(event_chid);int ecoid=ConnectAttach(0,0,event_chid,_NTO_SIDE_CHANNEL,0);SYS(ecoid);
 request_t r={0};r.type=GET;r.token=READ_TOKEN;SIGEV_PULSE_INIT(&r.event,ecoid,SIGEV_PULSE_PRIO_INHERIT,PULSE_ALERT,0);SYS(MsgRegisterEvent(&r.event,c));pthread_t t;CHECK(pthread_create(&t,NULL,events,NULL));
 int sock=socket(AF_INET,SOCK_DGRAM,0);SYS(sock);struct sockaddr_in dst={0};dst.sin_family=AF_INET;dst.sin_port=htons(5005);if(inet_pton(AF_INET,argc>1?argv[1]:"10.0.2.2",&dst.sin_addr)!=1){fprintf(stderr,"invalid host IP\n");return 1;}
 int last=0;for(int i=0;i<120&&last<N;i++){reply_t out={0};r.data.seq=last;r.checksum=checksum(&r);if(MsgSend(c,&r,sizeof(r),&out,sizeof(out))==-1){perror("telemetry MsgSend");break;}if(!out.status&&out.data.seq>last){sample_t s=out.data;last=s.seq;char json[256];int len=snprintf(json,sizeof(json),"{\"seq\":%d,\"moisture\":%d,\"temperature\":%d,\"humidity\":%d,\"valid\":%d,\"pump\":%d}",s.seq,s.moisture,s.temp,s.humidity,s.valid,s.pump);puts(json);if(sendto(sock,json,len,0,(struct sockaddr*)&dst,sizeof(dst))==-1)perror("UDP (local telemetry still available)");}sleep_ms(100);}
 close(sock);name_close(c);ChannelDestroy(event_chid);CHECK(pthread_join(t,NULL));ConnectDetach(ecoid);return last==N?0:1;}
