#include <stddef.h>
#include "deque.h"
#include "utilities.h"

float bubble_pass(Deque *deque, float current_max, int *swapped) {
    float next_val = 0.0f;
    float kept = 0.0f;

    if (deque_pop_front(deque, &next_val) != 0) {
        return current_max;
    }

    if (compare(current_max, next_val) > 0) {
        kept = next_val;
        *swapped = 1;
    } else {
        kept = current_max;
        current_max = next_val;
    }

    current_max = bubble_pass(deque, current_max, swapped);
    deque_push_front(deque, kept);
    return current_max;
}

int bubble_sort(Deque *deque) {
    float max_val = 0.0f;
    int swapped = 0;

    if (deque == NULL) {
        return 1;
    }

    if (deque_pop_front(deque, &max_val) != 0) {
        return 1;
    }

    max_val = bubble_pass(deque, max_val, &swapped);

    if (swapped) {
        bubble_sort(deque);
    }

    deque_push_back(deque, max_val);
    return 0;
}