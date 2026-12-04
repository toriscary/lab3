#include <stdlib.h>
#include "deque.h"

void init(deque *d) {
    d->head = NULL;
    d->tail = NULL;
}

int empty(deque *d) {
    return d->head == NULL;
}

void push_back(deque *d, int value) {
    node *p = malloc(sizeof(node));

    if (p == NULL) {
        exit(1);
    }

    p->value = value;
    p->prev = d->tail;
    p->next = NULL;

    if (empty(d)) {
        d->head = p;
    } 
    else {
        d->tail->next = p;
    }

    d->tail = p;
}

void push_front(deque *d, int value) {
    node *p = malloc(sizeof(node));

    if (p == NULL) {
        exit(1);
    }

    p->value = value;
    p->prev = NULL;
    p->next = d->head;

    if (empty(d)) {
        d->tail = p;
    } else {
        d->head->prev = p;
    }

    d->head = p;
}

int pop_front(deque *d) {
    node *p = d->head;
    int value = p->value;

    d->head = p->next;

    if (d->head == NULL) {
        d->tail = NULL;
    } 
    else {
        d->head->prev = NULL;
    }

    free(p);

    return value;
}

int pop_back(deque *d) {
    node *p = d->tail;
    int value = p->value;

    d->tail = p->prev;

    if (d->tail == NULL) {
        d->head = NULL;
    } 
    else {
        d->tail->next = NULL;
    }

    free(p);

    return value;
}

void clear(deque *d) {
    while (!empty(d)) {
        pop_front(d);
    }
}

int get(deque *d, int i, int *value) {
    deque temp;
    init(&temp);

    if (i < 0) {
        return 0;
    }

    while (i > 0 && !empty(d)) {
        push_back(&temp, pop_front(d));
        i--;
    }

    int ok = !empty(d);

    if (ok) {
        *value = pop_front(d);
        push_front(d, *value);
    }

    while (!empty(&temp)) {
        push_front(d, pop_back(&temp));
    }

    return ok;
}

int set(deque *d, int i, int value) {
    deque temp;
    init(&temp);

    if (i < 0) {
        return 0;
    }

    while (i > 0 && !empty(d)) {
        push_back(&temp, pop_front(d));
        i--;
    }

    int ok = !empty(d);

    if (ok) {
        pop_front(d);
        push_front(d, value);
    }

    while (!empty(&temp)) {
        push_front(d, pop_back(&temp));
    }

    return ok;
}

int count(deque *d) {
    deque temp;
    init(&temp);

    int n = 0;

    while (!empty(d)) {
        push_back(&temp, pop_front(d));
        n++;
    }

    while (!empty(&temp)) {
        push_back(d, pop_front(&temp));
    }

    return n;
}

void copy(deque *from, deque *to) {
    deque temp;
    init(&temp);

    while (!empty(from)) {
        int x = pop_front(from);

        push_back(&temp, x);
        push_back(to, x);
    }

    while (!empty(&temp)) {
        push_back(from, pop_front(&temp));
    }
}