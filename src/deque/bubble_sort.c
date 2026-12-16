#include <stdlib.h>
#include "deque.h"

int bubble_sort(Deque *deque) {
    Deque *temp = NULL;
    Deque *sorted = NULL;
    float current_max = 0.0f;
    float next_val = 0.0f;
    float val = 0.0f;
    int swapped = 0;

    if (deque == NULL || deque->front == NULL) {
        return 1;
    }

    if (deque->front == deque->back) {
        return 0;
    }

    temp = deque_create();
    sorted = deque_create();
    if (!temp || !sorted) {
        if (temp) deque_destroy(temp);
        if (sorted) deque_destroy(sorted);
        return 1;
    }

    while (deque->front != NULL) {
        swapped = 0;
        deque_pop_front(deque, &current_max);

        while (deque->front != NULL) {
            deque_pop_front(deque, &next_val);

            if (compare(current_max, next_val) > 0) {
                deque_push_back(temp, next_val);
                swapped = 1;
            } else {
                deque_push_back(temp, current_max);
                current_max = next_val;
            }
        }

        deque_push_front(sorted, current_max);

        if (!swapped) {
            while (deque_pop_back(temp, &val) == 0) {
                deque_push_front(sorted, val);
            }
            break;
        }

        while (deque_pop_front(temp, &val) == 0) {
            deque_push_back(deque, val);
        }
    }

    while (deque_pop_front(sorted, &val) == 0) {
        deque_push_back(deque, val);
    }

    deque_destroy(temp);
    deque_destroy(sorted);

    return 0;
}