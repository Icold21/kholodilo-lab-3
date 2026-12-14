#include <stddef.h>
#include "deque.h"

int bubble_sort(Deque *deque) {
    float current_max;
    float next_val;
    float val;
    Deque *temp;
    int size = 0;
    int swapped = 0;

    if (deque == NULL || deque->front == NULL) {
        return 1;
    }

    temp = deque_create();
    if (temp == NULL) {
        return 1;
    }

    deque_pop_front(deque, &current_max);
    size = 1;

    while (deque->front != NULL) {
        deque_pop_front(deque, &next_val);
        size++;

        if (current_max > next_val) {
            deque_push_back(temp, next_val);
            swapped = 1;
        } else {
            deque_push_back(temp, current_max);
            current_max = next_val;
        }
    }

    deque_push_back(temp, current_max);

    while (temp->front != NULL) {
        deque_pop_front(temp, &val);
        deque_push_back(deque, val);
    }
    deque_destroy(temp);

    if (size < 2 || swapped == 0) {
        return 0;
    }

    for (int i = 1; i < size - 1; i++) {
        swapped = 0;
        deque_pop_front(deque, &current_max);

        for (int j = 0; j < size - 1 - i; j++) {
            deque_pop_front(deque, &next_val);

            if (current_max > next_val) {
                deque_push_back(deque, next_val);
                swapped = 1;
            } else {
                deque_push_back(deque, current_max);
                current_max = next_val;
            }
        }

        deque_push_back(deque, current_max);

        for (int k = 0; k < i; k++) {
            deque_pop_front(deque, &val);
            deque_push_back(deque, val);
        }

        if (swapped == 0) {
            break;
        }
    }

    return 0;
}