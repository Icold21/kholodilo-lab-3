#ifndef DEQUE_H
#define DEQUE_H

typedef struct Deque Deque;

// --- Insertion
int deque_push_front(Deque* deque, float value);
int deque_push_back(Deque* deque, float value);
// ---

// --- Access
int deque_pop_front(Deque* deque, float *out_value);
int deque_pop_back(Deque* deque, float *out_value);
// ---

#endif

// gcc -E -Isrc/deque src/main.c