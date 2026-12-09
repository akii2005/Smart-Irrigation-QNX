#include "node.h"
pthread_mutex_t lock;pthread_cond_t ready=PTHREAD_COND_INITIALIZER;sem_t stress_start,publish_start;sample_t ring[RING],pending;
int head,tail,count,fixed_mode,done;atomic_int snapshot_a,snapshot_b,pump,stop_watch,corruptions;atomic_llong last_ns;FILE *metrics;
static void launch(pthread_t *t,void *(*fn)(void*),int priority){pthread_attr_t a;struct sched_param p={.sched_priority=priority};CHECK(pthread_attr_init(&a));CHECK(pthread_attr_setinheritsched(&a,PTHREAD_EXPLICIT_SCHED));CHECK(pthread_attr_setschedpolicy(&a,SCHED_FIFO));CHECK(pthread_attr_setschedparam(&a,&p));CHECK(pthread_create(t,&a,fn,NULL));CHECK(pthread_attr_destroy(&a));}
int main(int argc,char **argv){setvbuf(stdout,NULL,_IOLBF,0);if(argc!=2||(strcmp(argv[1],"baseline")&&strcmp(argv[1],"resolved"))){fprintf(stderr,"usage: sensor_node baseline|resolved\n");return 2;}fixed_mode=!strcmp(argv[1],"resolved");
 pthread_mutexattr_t a;CHECK(pthread_mutexattr_init(&a));CHECK(pthread_mutexattr_setprotocol(&a,fixed_mode?PTHREAD_PRIO_INHERIT:PTHREAD_PRIO_NONE));CHECK(pthread_mutex_init(&lock,&a));CHECK(pthread_mutexattr_destroy(&a));SYS(sem_init(&stress_start,0,0));SYS(sem_init(&publish_start,0,0));
 char path[64];snprintf(path,sizeof(path),"%s.csv",argv[1]);metrics=fopen(path,"w");if(!metrics){perror(path);return 1;}fprintf(metrics,"seq,moisture,temp,valid,pump,response_ms,control_cpu_ms,deadline_miss\n");
 printf("MODE=%s SCHED_FIFO sensor=%d load=%d actuator=%d watchdog=%d deadline=%d ms\n",argv[1],P_SENSOR,P_LOAD,P_CTRL,P_WATCH,DEADLINE_MS);
 pthread_t s,h,m,w,p;launch(&h,actuator,P_CTRL);launch(&w,watchdog,P_WATCH);launch(&m,load_worker,P_LOAD);launch(&p,publisher,8);launch(&s,sensor,P_SENSOR);
 CHECK(pthread_join(s,NULL));CHECK(pthread_join(h,NULL));CHECK(pthread_join(m,NULL));CHECK(pthread_join(p,NULL));sleep_ms(1200);atomic_store(&stop_watch,1);CHECK(pthread_join(w,NULL));printf("SNAPSHOT_ERRORS=%d\n",atomic_load(&corruptions));fclose(metrics);return 0;}
