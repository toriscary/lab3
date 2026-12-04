#include <time.h>
#include "test.h"
#include "sort.h"

float bubble_time(deque *d) {
    float total = 0;

    for (int i = 0; i < 100; i++) {
        deque result;
        init(&result);

        clock_t start = clock();

        bubble(d, &result);

        clock_t end = clock();

        clear(&result);

        total += (float)(end - start) / CLOCKS_PER_SEC;
    }

    return total / 100;
}

float heap_time(deque *d) {
    float total = 0;

    for (int i = 0; i < 100; i++) {
        deque result;
        init(&result);

        clock_t start = clock();

        heap(d, &result);

        clock_t end = clock();

        clear(&result);

        total += (float)(end - start) / CLOCKS_PER_SEC;
    }

    return total / 100;
}