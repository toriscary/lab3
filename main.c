#include <stdio.h>
#include "deque.h"
#include "sort.h"

int main() {
    deque d;
    deque b;
    deque h;

    init(&d);
    init(&b);
    init(&h);

    push_back(&d, 5);
    push_back(&d, 2);
    push_back(&d, 8);
    push_back(&d, 1);
    push_back(&d, -3);
    push_back(&d, 5);
    push_back(&d, 0);

    bubble(&d, &b);
    heap(&d, &h);

    printf("Original: ");

    while (!empty(&d)) {
        printf("%d ", pop_front(&d));
    }

    printf("\nBubble: ");

    while (!empty(&b)) {
        printf("%d ", pop_front(&b));
    }

    printf("\nHeap: ");

    while (!empty(&h)) {
        printf("%d ", pop_front(&h));
    }

    printf("\n");

    return 0;
}