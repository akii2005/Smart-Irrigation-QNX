#include "node.h"
void *actuator(void *unused){(void)unused; double max_response=0,max_cpu=0; int misses=0,n=0;
 for(;;){CHECK(pthread_mutex_lock(&lock));while(!count&&!done)CHECK(pthread_cond_wait(&ready,&lock));
  if(!count&&done){CHECK(pthread_mutex_unlock(&lock));break;}
  sample_t s=ring[tail];tail=(tail+1)%RING;count--;CHECK(pthread_mutex_unlock(&lock));
  int64_t start=ns(CLOCK_THREAD_CPUTIME_ID); int p=atomic_load(&pump);
  if(!s.valid || ns(CLOCK_MONOTONIC)-s.release_ns>1000LL*NS_PER_MS)p=0;
  else if(s.moisture<45)p=1;else if(s.moisture>=80)p=0;
  atomic_store(&pump,p);s.pump=p;
  double cpu=(ns(CLOCK_THREAD_CPUTIME_ID)-start)/1e6;
  double response=(ns(CLOCK_MONOTONIC)-s.release_ns)/1e6;
  int miss=response>DEADLINE_MS; misses+=miss;n++;if(response>max_response)max_response=response;if(cpu>max_cpu)max_cpu=cpu;
  // Hand off only after timing; publisher does IPC and console work off the control path.
  CHECK(pthread_mutex_lock(&lock));pending=s;CHECK(pthread_mutex_unlock(&lock));SYS(sem_post(&publish_start));
  fprintf(metrics,"%d,%d,%d,%d,%d,%.3f,%.3f,%d\n",s.seq,s.moisture,s.temp,s.valid,s.pump,response,cpu,miss);fflush(metrics);
  printf("CTRL seq=%02d moisture=%3d valid=%d pump=%s response=%.2f ms cpu=%.3f ms %s\n",s.seq,s.moisture,s.valid,p?"ON":"OFF",response,cpu,miss?"MISS":"PASS");
 }
 printf("SUMMARY cycles=%d misses=%d max_response_ms=%.3f max_control_cpu_ms=%.3f\n",n,misses,max_response,max_cpu);return NULL;}
void *watchdog(void *unused){(void)unused;int announced=0;while(!atomic_load(&stop_watch)){
  int64_t last=atomic_load(&last_ns);if(last&&ns(CLOCK_MONOTONIC)-last>1000LL*NS_PER_MS){atomic_store(&pump,0);if(!announced){puts("WATCHDOG stale sensor -> pump OFF");announced=1;}}else announced=0;sleep_ms(100);
 }return NULL;}
