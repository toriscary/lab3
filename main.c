#include <stdio.h>
#include "deque.h"

int main() {
    deque d;
    init(&d);

    push_back(&d, 5);
    push_back(&d, 7);
    push_front(&d, 2);
    push_back(&d, 9);

    while (!empty(&d)) {
        printf("%d ", pop_back(&d));
    }

    printf("\n");

    return 0;
}