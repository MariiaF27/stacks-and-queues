#include <stdio.h>
#include <stdlib.h>
#include <math.h>
//#include <time.h>
#include "queue.h"

// Инициализация очереди
Queue* init_queue() {
    Queue* q = malloc(sizeof(Queue));
    if(!q) return NULL;
    q->first = q->last = NULL;
    return q;
}

// Инициализация системы
System* init_system(int workerCount, double p1, double p2, double p3) {
    System* system = malloc(sizeof(System));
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

    for (int i = 0; i < workerCount; i++) {
        system->workers[i].id = i;
        system->workers[i].queues = malloc(sizeof(QueuePair));
        system->workers[i].queues->toWorker = init_queue();
        system->workers[i].queues->toMaster = init_queue();
    }

    return system;
}

// Добавление задания
void send_task(Queue* queue, int angle) {
    Task* task = malloc(sizeof(Task));
    task->angle = angle;

    QueueNode* node = malloc(sizeof(QueueNode));
    node->data = task;
    node->next = NULL;

    if (queue->last) queue->last->next = node;
    else queue->first = node;

    queue->last = node;
}

// Получение задания
Task* receive_task(Queue* queue) {
    if (!queue->first) return NULL;

    QueueNode* node = queue->first;
    Task* task = (Task*)node->data;
    queue->first = node->next;
    if (!queue->first) queue->last = NULL;
    free(node);

    return task;
}

// Отправка результата
void send_result(Queue* queue, int angle, double sine) {
    Result* result = malloc(sizeof(Result));
    result->angle = angle;
    result->sine = sine;

    QueueNode* node = malloc(sizeof(QueueNode));
    node->data = result;
    node->next = NULL;

    if (queue->last) queue->last->next = node;
    else queue->first = node;

    queue->last = node;
}

// Получение результата
Result* receive_result(Queue* queue) {
    if (!queue->first) return NULL;

    QueueNode* node = queue->first;
    Result* result = (Result*)node->data;
    queue->first = node->next;
    if (!queue->first) queue->last = NULL;
    free(node);

    return result;
}

// Факториал
double factorial(int n) {
    double result = 1.0;
    for (int i = 2; i <= n; i++) result *= i;
    return result;
}

// Маклорен
double maclaurin_sin(double x, int terms) {
    double sum = 0.0;
	for (int n = 1; n < terms; n++) {
        double term = pow(-1, n+1) * pow(x, 2 * n - 1) / factorial(2 * n - 1);
        sum += term;
    }
    return sum;
}

// Мастер: раздача задач и приём результатов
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

// Worker: обработка задачи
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

// Запуск системы
void run_system(System* system, int start, int end) {
    int currentAngle = start;
    int processedCount = 0;
    int totalAngles = end - start + 1;

    while (processedCount < totalAngles) {
        master_process(system, &currentAngle, end, &processedCount);
        for (int i = 0; i < system->workerCount; i++) {
            worker_process(system, &system->workers[i]);
        }
    }
}

// Очистка памяти
void cleanup_system(System* system) {
    for (int i = 0; i < system->workerCount; i++) {
        free(system->workers[i].queues->toWorker);
        free(system->workers[i].queues->toMaster);
        free(system->workers[i].queues);
    }
    free(system->workers);
    free(system);
}

