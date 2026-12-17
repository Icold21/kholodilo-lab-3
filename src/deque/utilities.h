#ifndef UTILITIES_H
#define UTILITIES_H

#include "deque.h"

// --- Initialization
Deque* deque_create(void);
// ---

// --- Destruction
int deque_destroy(Deque* dq);
// ---

// --- Comparator
int compare(float a, float b);
// ---

// --- Sorting
int bubble_sort(Deque *deque);
int heap_sort(Deque *deque);
// ---

#endif