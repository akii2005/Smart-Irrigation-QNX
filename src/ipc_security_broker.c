#include "common.h"
int main(void){setvbuf(stdout,NULL,_IOLBF,0);name_attach_t *a=name_attach(NULL,SERVICE,0);if(!a){perror("name_attach");return 1;}sample_t latest={0};puts("BROKER ready");
 for(;;){union{request_t r;struct _pulse p;uint16_t type;}u;memset(&u,0,sizeof(u));struct _msg_info info;int id=MsgReceive(a->chid,&u,sizeof(u),&info);if(id<0){if(errno==EINTR)continue;perror("MsgReceive");return 1;}if(!id){if(u.p.code==_PULSE_CODE_DISCONNECT)ConnectDetach(u.p.scoid);else if(u.p.code==PULSE_FAULT)printf("BROKER fault pulse seq=%d (advisory)\n",u.p.value.sival_int);continue;}
 if(u.type==_IO_CONNECT){MsgReply(id,EOK,NULL,0);continue;}if(info.srcmsglen!=sizeof(request_t)){MsgError(id,EINVAL);continue;}
 request_t *r=&u.r;reply_t out={0};
 if((r->type!=PUT&&r->type!=GET)||(r->type==PUT&&r->token!=WRITE_TOKEN)||(r->type==GET&&r->token!=READ_TOKEN))out.status=EACCES;
 else if(r->checksum!=checksum(r))out.status=EBADMSG;
 else if(r->type==PUT){if(r->data.seq<=latest.seq)out.status=EALREADY;else if(r->data.valid<0||r->data.valid>1||r->data.pump<0||r->data.pump>1||(r->data.valid&&(r->data.moisture<0||r->data.moisture>100))||(!r->data.valid&&r->data.pump))out.status=EINVAL;else{latest=r->data;printf("BROKER accepted seq=%d pump=%d\n",latest.seq,latest.pump);}}
 else{out.data=latest;if(latest.seq>r->data.seq&&!latest.valid&&latest.seq){if(MsgDeliverEvent(id,&r->event)==-1)perror("MsgDeliverEvent");else puts("BROKER delivered registered alarm event");}}
 if(out.status)printf("BROKER rejected type=%u status=%d\n",r->type,out.status);
 if(MsgReply(id,EOK,&out,sizeof(out))==-1)perror("MsgReply");
 } }
