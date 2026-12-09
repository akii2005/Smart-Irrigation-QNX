#ifndef IRRIGATION_H
#define IRRIGATION_H
#define _QNX_SOURCE 1
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <sys/iomsg.h>
#include <sys/types.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <sched.h>
#define SERVICE "irrigation_broker"
#define P_SENSOR 10
#define P_LOAD 25
#define P_WATCH 35
#define P_CTRL 40
#define PERIOD_MS 500
#define DEADLINE_MS 80
#define N 12
#define RING 16
#define PULSE_TICK (_PULSE_CODE_MINAVAIL+1)
#define PULSE_FAULT (_PULSE_CODE_MINAVAIL+2)
#define PULSE_ALERT (_PULSE_CODE_MINAVAIL+3)
#define PUT (_IO_MAX+1)
#define GET (_IO_MAX+2)
#define WRITE_TOKEN 0x1627ab31u
#define READ_TOKEN 0x85342df1u
#define NS_PER_MS 1000000LL
#define CHECK(x) do { int e_=(x); if(e_) { fprintf(stderr,"%s: %s\n",#x,strerror(e_)); exit(1); } } while(0)
#define SYS(x) do { if((x)==-1){perror(#x);exit(1);} }while(0)
typedef struct { int seq, moisture, temp, humidity, valid, pump; int64_t release_ns; } sample_t;
typedef struct { uint16_t type; uint16_t pad; uint32_t token, checksum; sample_t data; struct sigevent event; } request_t;
typedef struct { int status; sample_t data; } reply_t;
static inline int64_t ns(clockid_t c){struct timespec t; SYS(clock_gettime(c,&t)); return (int64_t)t.tv_sec*1000000000LL+t.tv_nsec;}
static inline void sleep_ms(int ms){struct timespec t={ms/1000,(ms%1000)*1000000L}; while(nanosleep(&t,&t)==-1&&errno==EINTR){} }
static inline void burn_ms(int ms){int64_t end=ns(CLOCK_THREAD_CPUTIME_ID)+(int64_t)ms*NS_PER_MS; while(ns(CLOCK_THREAD_CPUTIME_ID)<end){} }
static inline uint32_t mix(uint32_t h,uint32_t v){return (h^v)*16777619u;}
static inline uint32_t checksum(const request_t *r){uint32_t h=2166136261u;h=mix(h,r->type);h=mix(h,r->token);h=mix(h,r->data.seq);h=mix(h,r->data.moisture);h=mix(h,r->data.temp);h=mix(h,r->data.humidity);h=mix(h,r->data.valid);h=mix(h,r->data.pump);h=mix(h,(uint32_t)r->data.release_ns);return mix(h,(uint32_t)((uint64_t)r->data.release_ns>>32));}
static inline int connect_broker(void){for(int i=0;i<50;i++){int c=name_open(SERVICE,0);if(c!=-1)return c;sleep_ms(100);}perror("name_open");exit(1);}
#endif
