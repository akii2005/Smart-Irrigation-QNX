#include "node.h"
void *load_worker(void *unused){(void)unused;for(int i=0;i<N;i++){
  while(sem_wait(&stress_start)==-1){if(errno!=EINTR){perror("sem_wait");exit(1);}}
  sleep_ms(10);int a,b;if(fixed_mode)CHECK(pthread_mutex_lock(&lock));a=atomic_load(&snapshot_a);b=atomic_load(&snapshot_b);if(fixed_mode)CHECK(pthread_mutex_unlock(&lock));
  if(a!=b)atomic_fetch_add(&corruptions,1); // logical race, no undefined C data race
  printf("SNAPSHOT version_a=%d version_b=%d %s\n",a,b,a==b?"CONSISTENT":"INCONSISTENT");
  burn_ms(90); // same medium-priority CPU load in both configurations
 }return NULL;}
void *publisher(void *unused){(void)unused;int c=connect_broker();for(int i=0;i<N;i++){
  while(sem_wait(&publish_start)==-1){if(errno!=EINTR){perror("sem_wait");exit(1);}}
  request_t r={0};r.type=PUT;r.token=WRITE_TOKEN;CHECK(pthread_mutex_lock(&lock));r.data=pending;CHECK(pthread_mutex_unlock(&lock));r.checksum=checksum(&r);reply_t out={0};
  if(MsgSend(c,&r,sizeof(r),&out,sizeof(out))==-1)perror("publisher MsgSend");else if(out.status)printf("PUBLISH rejected %d\n",out.status);
 }name_close(c);return NULL;}
