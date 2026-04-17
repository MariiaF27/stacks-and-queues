#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "queue.h"
#define Q_SIZE 10
struct Task {
    int angle;
};

struct Result {
    int angle;
    double sine;
};

struct Queue {
    void** data;
    int head, tail, capacity, size;
};

struct QueuePair {
    Queue* toWorker;
    Queue* toMaster;
};

struct Worker {
    int id;
    QueuePair* queues;
};

struct System {
    int workerCount;
    Worker* workers;
    double p1, p2, p3;
};

Queue* init_queue() {
    Queue* q = malloc(sizeof(Queue));
    if (!q) return NULL;

    q->capacity = Q_SIZE;
    q->size = 0;
    q->head = 0;
    q->tail = 0;
    q->data = malloc(q->capacity * sizeof(void*));

    if (!q->data) {
        free(q);
        return NULL;
    }
    return q;
}

void free_queue(Queue* queue) {
    if (!queue) return;

    while (queue->size > 0) {
        free(queue->data[queue->head]);
        queue->head = (queue->head + 1) % queue->capacity;
        queue->size--;
    }

    free(queue->data);
    free(queue);
}

System* init_system(int workerCount, double p1, double p2, double p3) {
    System* system = malloc(sizeof(System));
    if (!system) return NULL;

    system->workerCount = workerCount;

    if (p1 > 0.0) {
    	system->p1 = p1;
    } else {
        system->p1 = 0.01;
    }
    if (p2 > 0.0) {
        system->p2 = p2;
    } else {
        system->p2 = 0.01;
    }
    if (p3 > 0.0) {
        system->p3 = p3;
    } else {
        system->p3 = 0.01;
    }

    system->workers = malloc(workerCount * sizeof(Worker));
    if (!system->workers) {
        free(system);
        return NULL;
    }

    for (int i = 0; i < workerCount; i++) {
        system->workers[i].id = i;
        system->workers[i].queues = malloc(sizeof(QueuePair));

        if (!system->workers[i].queues) {
            for (int j = 0; j < i; j++) {
                free_queue(system->workers[j].queues->toWorker);
                free_queue(system->workers[j].queues->toMaster);
                free(system->workers[j].queues);
            }
            free(system->workers);
            free(system);
            return NULL;
        }

        system->workers[i].queues->toWorker = init_queue();
        system->workers[i].queues->toMaster = init_queue();

        if (!system->workers[i].queues->toWorker || !system->workers[i].queues->toMaster) {
            free_queue(system->workers[i].queues->toWorker);
            free_queue(system->workers[i].queues->toMaster);
            free(system->workers[i].queues);
            
            for (int j = 0; j < i; j++) {
                free_queue(system->workers[j].queues->toWorker);
                free_queue(system->workers[j].queues->toMaster);
                free(system->workers[j].queues);
            }
            free(system->workers);
            free(system);
            return NULL;
        }
    }

    return system;
}

void send_task(Queue* queue, int angle) {
    if (queue->size == queue->capacity) {
        int newCapacity = queue->capacity * 2;
        void** newData = realloc(queue->data, newCapacity * sizeof(void*));
        if (!newData) return;

        queue->data = newData;
        queue->capacity = newCapacity;
    }

    Task* task = malloc(sizeof(Task));
    if (!task) return;
    task->angle = angle;

    queue->data[queue->tail] = task;
    queue->tail = (queue->tail + 1) % queue->capacity;
    queue->size++;
}

Task* receive_task(Queue* queue) {
    if (queue->size == 0) return NULL;

    Task* task = (Task*)queue->data[queue->head];
    queue->head = (queue->head + 1) % queue->capacity;
    queue->size--;

    Task* taskCopy = malloc(sizeof(Task));
    if (taskCopy) *taskCopy = *task;
    free(task);
    return taskCopy;
}

void send_result(Queue* queue, int angle, double sine) {
    if (queue->size == queue->capacity) {
        int newCapacity = queue->capacity * 2;
        void** newData = realloc(queue->data, newCapacity * sizeof(void*));
        if (!newData) return;

        queue->data = newData;
        queue->capacity = newCapacity;
    }

    Result* result = malloc(sizeof(Result));
    if (!result) return;
    result->angle = angle;
    result->sine = sine;

    queue->data[queue->tail] = result;
    queue->tail = (queue->tail + 1) % queue->capacity;
    queue->size++;
}


Result* receive_result(Queue* queue) {
    if (queue->size == 0) return NULL;

    Result* result = (Result*)queue->data[queue->head];
    queue->head = (queue->head + 1) % queue->capacity;
    queue->size--;

    Result* resultCopy = malloc(sizeof(Result));
    if (resultCopy) *resultCopy = *result;
    free(result);
    return resultCopy;
}


double factorial(int n) {
    double result = 1.0;
    for (int i = 2; i <= n; i++) result *= i;
    return result;
}


double maclaurin_sin(double x, int terms) {
    double sum = 0.0;
	for (int n = 1; n < terms; n++) {
        double term = pow(-1, n+1) * pow(x, 2 * n - 1) / factorial(2 * n - 1);
        sum += term;
    }
    return sum;
}



void master_process(System* system, int* currentAngle, int end, int* processedCount) {
    for (int i = 0; i < system->workerCount; i++) {
        if (*currentAngle <= end && 
            (system->p1 >= 1.0 || (double)rand() / RAND_MAX < system->p1)) {
            send_task(system->workers[i].queues->toWorker, *currentAngle);
            printf("Master отправил угол %d на worker %d\n", *currentAngle, i);
            (*currentAngle)++;
        }
    }

    for (int i = 0; i < system->workerCount; i++) {
        if (system->p3 >= 1.0 || (double)rand() / RAND_MAX < system->p3) {
            Result* result = receive_result(system->workers[i].queues->toMaster);
            if (result) {
                printf("Master получил: sin(%d°) = %.6lf\n", result->angle, result->sine);
                (*processedCount)++;
                free(result);
            }
        }
    }
}


void worker_process(System* system, Worker* worker) {
    if (system->p2 >= 1.0 || (double)rand() / RAND_MAX < system->p2) {
        Task* task = receive_task(worker->queues->toWorker);
        if (task) {
            double radians = task->angle * M_PI / 180.0;
            double sine = maclaurin_sin(radians, 10);
            send_result(worker->queues->toMaster, task->angle, sine);
            printf("Worker %d вычислил: sin(%d°) = %.6lf\n", worker->id, task->angle, sine);
            free(task);
        }
    }
}


void run_system(System* system, int start, int end) {
    int currentAngle = start, processedCount = 0;
    while (processedCount < end - start + 1) {
        master_process(system, &currentAngle, end, &processedCount);
        for (int i = 0; i < system->workerCount; i++) worker_process(system, &system->workers[i]);
    }
}

void cleanup_system(System* system) {
    for (int i = 0; i < system->workerCount; i++) {
        free_queue(system->workers[i].queues->toWorker);
        free_queue(system->workers[i].queues->toMaster);
        free(system->workers[i].queues);
    }
    free(system->workers);
    free(system);
}

