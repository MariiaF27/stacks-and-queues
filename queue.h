#ifndef QUEUE
#define QUEUE

typedef struct Task Task;
typedef struct Result Result;
typedef struct QueueNode QueueNode;
typedef struct Queue Queue;
typedef struct QueuePair QueuePair;
typedef struct Worker Worker;
typedef struct System System;

System* init_system(int workerCount, double p1, double p2, double p3);
void run_system(System* system, int start, int end); 
void cleanup_system(System* system); 

#endif

