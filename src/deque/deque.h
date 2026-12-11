#ifndef DEQUE_H
#define DEQUE_H

typedef struct Item {
    float data;
    struct Item *next;
    struct Item *previous;
} Item;

typedef struct Deque {
    Item *first;
    Item *last;
} Deque;

// --- Utility
int deque_size(Deque* deque);
int deque_is_empty(Deque* deque);
char* deque_to_str(Deque *deque);
Item *deque_detach_node(Deque *deque, int from_back);
void deque_attach_node(Deque *deque, Item *node, int to_back);
// ---

// --- Initialization
Deque* deque_create(void);
// ---

// --- Destruction
int deque_destroy(Deque* dq);
// ---

// --- Insertion
int deque_push_front(Deque* deque, float value);
int deque_push_back(Deque* deque, float value);
// ---

// --- Access
int deque_pop_front(Deque* deque, float *out_value);
int deque_pop_back(Deque* deque, float *out_value);
// ---

// --- Sorting
int bubble_sort(Deque *deque);
int heap_sort(Deque *deque);
// ---

#endif