#ifndef NODE_H
#define NODE_H
#include "common.h"
extern pthread_mutex_t lock;
extern pthread_cond_t ready;
extern sem_t stress_start, publish_start;
extern sample_t ring[RING], pending;
extern int head, tail, count, fixed_mode, done;
extern atomic_int snapshot_a,snapshot_b,pump,stop_watch,corruptions;
extern atomic_llong last_ns;
extern FILE *metrics;
void *sensor(void*);
void *actuator(void*);
void *watchdog(void*);
void *load_worker(void*);
void *publisher(void*);
#endif
