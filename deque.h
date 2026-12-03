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