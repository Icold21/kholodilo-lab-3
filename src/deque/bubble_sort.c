#include <stdlib.h>
#include "deque.h"
#include "utilities.h"

int bubble_sort(Deque *deque) {
    Deque *temp = NULL;
    float current = 0.0f;
    float next = 0.0f;
    float val = 0.0f;
    int swapped = 1;

    if (deque == NULL) {
        return 1;
    }

    if (deque_pop_front(deque, &current) != 0) {
        return 1;
    }

    if (deque_pop_front(deque, &next) != 0) {
        deque_push_front(deque, current);
        return 0;
    }

    deque_push_front(deque, next);
    deque_push_front(deque, current);

    temp = deque_create();
    if (temp == NULL) {
        return 1;
    }

    while (swapped) {
        swapped = 0;

        if (deque_pop_front(deque, &current) != 0) {
            break;
        }

        while (deque_pop_front(deque, &next) == 0) {
            if (compare(current, next) > 0) {
                deque_push_back(temp, next);
                swapped = 1;
            } else {
                deque_push_back(temp, current);
                current = next;
            }
        }

        deque_push_back(temp, current);

        while (deque_pop_front(temp, &val) == 0) {
            deque_push_back(deque, val);
        }
    }

    deque_destroy(temp);
    return 0;
}