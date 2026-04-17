#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "vector.h"

int main() {
    srand(time(NULL));

    int workerCount, start, end;
    double p1, p2, p3;

    printf("Введите количество ведомых узлов(workers): ");
    scanf("%d", &workerCount);

    printf("Введите диапазон углов в формате (start end): ");
    scanf("%d %d", &start, &end);

    printf("Введите вероятности (p1 p2 p3): ");
    scanf("%lf %lf %lf", &p1, &p2, &p3);

    if (p1 <= 0.0 || p2 <= 0.0 || p3 <= 0.0) {
        printf("Заданные вероятности не могут принимать значения 0.Будет установлена мин ненулевая вероятность.\n");
    }
    if (p1 > 1.0 || p2 > 1.0 || p3 > 1.0) {
        printf("Предупреждение: вероятности не могут быть больше >1. Значение соответствующего p в таком случает = 1.\n");
    }

    System* system = init_system(workerCount, p1, p2, p3);
    run_system(system, start, end);
    cleanup_system(system);
    return 0;
}

