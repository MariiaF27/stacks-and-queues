#ifndef VECTOR
#define VECTOR
#define Q_SIZE 10

// Структуры данных
typedef struct Task {
    int angle;
} Task;

typedef struct Result {
    int angle;
    double sine;
} Result;

typedef struct Queue {
    void** data;
    int head, tail, capacity, size;
} Queue;

typedef struct QueuePair {
    Queue* toWorker;
    Queue* toMaster;
} QueuePair;

typedef struct Worker {
    int id;
    QueuePair* queues;
} Worker;

typedef struct System {
    int workerCount;
    Worker* workers;
    double p1, p2, p3;
} System;


System* init_system(int workerCount, double p1, double p2, double p3);

void run_system(System* system, int start, int end);

void cleanup_system(System* system);

 
#endif

