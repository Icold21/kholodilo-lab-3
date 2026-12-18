#include <stdlib.h>
#include "deque.h"
#include "utilities.h"

void heapify(Deque *deque, Deque *buffer, int skip, float current) {
    float left = 0.0f;
    float right = 0.0f;
    float winner = 0.0f;
    float val = 0.0f;

    int has_left = 0;
    int has_right = 0;
    int largest = 0;
    int moved = 0;
    int i = 0;

    for (i = 0; i < skip; i++) {
        if (deque_pop_front(deque, &val) != 0) {
            break;
        }
        deque_push_back(buffer, val);
        moved++;
    }

    if (moved == skip) {
        has_left = (deque_pop_front(deque, &left) == 0);
        if (has_left) {
            has_right = (deque_pop_front(deque, &right) == 0);
        }
    }

    if (has_left && compare(left, current) > 0) {
        largest = 1;
    }
    if (has_right && compare(right, current) > 0 && compare(right, left) > 0) {
        largest = 2;
    }

    if (largest == 0) {
        if (has_right) {
            deque_push_front(deque, right);
        }
        if (has_left) {
            deque_push_front(deque, left);
        }
        while (moved > 0) {
            deque_pop_back(buffer, &val);
            deque_push_front(deque, val);
            moved--;
        }
        deque_push_front(deque, current);
        return;
    }

    if (largest == 1) {
        winner = left;
        if (has_right) {
            deque_push_front(deque, right);
        }
    } else {
        winner = right;
        deque_push_back(buffer, left);
        moved++;
    }

    heapify(deque, buffer, skip + 1 + moved, current);

    while (moved > 0) {
        deque_pop_back(buffer, &val);
        deque_push_front(deque, val);
        moved--;
    }
    deque_push_front(deque, winner);
}

int split_half(Deque *deque, Deque *buffer) {
    float back_val = 0.0f;
    float front_val = 0.0f;
    int count = 0;

    if (deque_pop_back(deque, &back_val) != 0) {
        return 0;
    }

    if (deque_pop_front(deque, &front_val) == 0) {
        deque_push_back(buffer, front_val);
        count = 1 + split_half(deque, buffer);
    }

    deque_push_back(deque, back_val);
    return count;
}

void extract_sorted(Deque *deque, Deque *buffer) {
    float maximum = 0.0f;
    float last = 0.0f;

    if (deque_pop_front(deque, &maximum) != 0) {
        return;
    }

    if (deque_pop_back(deque, &last) == 0) {
        heapify(deque, buffer, 0, last);
        extract_sorted(deque, buffer);
    }

    deque_push_back(deque, maximum);
}

int heap_sort(Deque *deque) {
    Deque *buffer = NULL;
    float val = 0.0f;
    float first = 0.0f;
    float second = 0.0f;
    int skip = 0;

    if (deque == NULL) {
        return 1;
    }

    if (deque_pop_front(deque, &first) != 0) {
        return 1;
    }

    if (deque_pop_front(deque, &second) != 0) {
        deque_push_front(deque, first);
        return 0;
    }

    deque_push_front(deque, second);
    deque_push_front(deque, first);

    buffer = deque_create();
    if (!buffer) {
        return 1;
    }

    skip = split_half(deque, buffer);

    while (deque_pop_back(buffer, &val) == 0) {
        skip--;
        heapify(deque, buffer, skip, val);
    }

    extract_sorted(deque, buffer);

    deque_destroy(buffer);
    return 0;
}