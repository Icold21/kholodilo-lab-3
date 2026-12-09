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

// --- Deletion
int deque_pop_front(Deque* deque);
int deque_pop_back(Deque* deque);
// ---

// --- Access
int deque_peek_front(Deque* deque, float *out_value);
int deque_peek_back(Deque* deque, float *out_value);
// ---

#endif