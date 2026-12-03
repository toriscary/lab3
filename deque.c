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
    } else {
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
    } else {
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