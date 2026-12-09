#include "node.h"
void *sensor(void *unused){
 (void)unused;
 int chid=ChannelCreate(0), coid; SYS(chid); coid=ConnectAttach(0,0,chid,_NTO_SIDE_CHANNEL,0); SYS(coid);
 int broker=connect_broker(); struct sigevent ev; SIGEV_PULSE_INIT(&ev,coid,P_SENSOR,PULSE_TICK,0);
 timer_t timer; SYS(timer_create(CLOCK_MONOTONIC,&ev,&timer));
 struct itimerspec it={{0,PERIOD_MS*1000000L},{0,PERIOD_MS*1000000L}}; SYS(timer_settime(timer,0,&it,NULL));
 const int raw[N]={30,35,50,70,42,-1,42,40,61,98,32,98}; int previous=30;
 for(int i=0;i<N;i++){
  struct _pulse p; SYS(MsgReceivePulse(chid,&p,sizeof(p),NULL));
  int64_t release=ns(CLOCK_MONOTONIC); int valid=raw[i]>=0&&raw[i]<=100;
  // Deterministic noise (+/-2), then a weighted low-pass filter; invalid input bypasses filter.
  int noisy=valid?raw[i]+(i%3-1)*2:-1;
  int filtered=valid?(3*noisy+previous)/4:-1; if(valid)previous=filtered;
  sample_t s={.seq=i+1,.moisture=filtered,.temp=29+i%4,.humidity=65+i%5,.valid=valid,.release_ns=release};
  CHECK(pthread_mutex_lock(&lock));
  if(count==RING){fprintf(stderr,"ring overflow\n");exit(1);} ring[head]=s;head=(head+1)%RING;count++;
  atomic_store(&snapshot_a,s.seq); // first half of a multi-field update
  SYS(sem_post(&stress_start)); // medium wakes and delays 10 ms before running
  CHECK(pthread_cond_signal(&ready)); // high attempts to reacquire the held lock
  burn_ms(30); // identical deliberately long critical section in both modes
  atomic_store(&snapshot_b,s.seq); // second half
  atomic_store(&last_ns,release);
  CHECK(pthread_mutex_unlock(&lock));
  if(!valid) SYS(MsgSendPulse(broker,P_SENSOR,PULSE_FAULT,s.seq));
 }
 SYS(timer_delete(timer)); name_close(broker); ConnectDetach(coid); ChannelDestroy(chid);
 CHECK(pthread_mutex_lock(&lock));done=1;CHECK(pthread_cond_broadcast(&ready));CHECK(pthread_mutex_unlock(&lock));
 return NULL;
}
