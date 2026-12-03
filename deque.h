#ifndef DEQUE_H
#define DEQUE_H

typedef struct node {
    int value;
    struct node *prev;
    struct node *next;
} node;

typedef struct {
    node *head;
    node *tail;
} deque;

void init(deque *d);
int empty(deque *d);
void push_back(deque *d, int value);
void push_front(deque *d, int value);
int pop_front(deque *d);
int pop_back(deque *d);
void clear(deque *d);

int get(deque *d, int i, int *value);
int set(deque *d, int i, int value);
int count(deque *d);
void copy(deque *from, deque *to);

#endif