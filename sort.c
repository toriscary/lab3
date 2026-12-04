#include "sort.h"

void bubble(deque *from, deque *result) {
    deque work;
    deque temp;

    init(&work);
    init(&temp);

    copy(from, &work);

    while (!empty(&work)) {
        int a = pop_front(&work);

        while (!empty(&work)) {
            int b = pop_front(&work);

            if (a > b) {
                push_back(&temp, b);
            } 
            else {
                push_back(&temp, a);
                a = b;
            }
        }

        push_front(result, a);

        while (!empty(&temp)) {
            push_back(&work, pop_front(&temp));
        }
    }
}

void swap(deque *d, int i, int j) {
    int a, b;

    if (get(d, i, &a) && get(d, j, &b)) {
        set(d, i, b);
        set(d, j, a);
    }
}

void sift(deque *d, int n, int i) {
    while (i < n / 2) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int biggest = i;

        int a, b;

        get(d, i, &a);
        get(d, left, &b);

        if (b > a) {
            biggest = left;
            a = b;
        }

        if (right < n) {
            get(d, right, &b);

            if (b > a) {
                biggest = right;
            }
        }

        if (biggest == i) {
            return;
        }

        swap(d, i, biggest);

        i = biggest;
    }
}

void heap(deque *from, deque *result) {
    deque work;
    init(&work);

    copy(from, &work);

    int n = count(&work);

    for (int i = n / 2 - 1; i >= 0; i--) {
        sift(&work, n, i);
    }

    while (n > 0) {
        swap(&work, 0, n - 1);

        push_front(result, pop_back(&work));

        n--;

        sift(&work, n, 0);
    }
}