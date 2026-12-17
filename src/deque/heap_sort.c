#include <stdlib.h>
#include "deque.h"
#include "utilities.h"

void restore(Deque *source, Deque *destination) {
    float value = 0.0f;

    while (deque_pop_back(source, &value) == 0) {
        deque_push_front(destination, value);
    }
}

void move_gap(Deque *deque, Deque *source, Deque *between) {
    float source_val = 0.0f;
    float deque_val = 0.0f;

    if (deque_pop_front(source, &source_val) != 0) {
        return;
    }

    if (deque_pop_front(deque, &deque_val) == 0) {
        deque_push_back(between, deque_val);
        move_gap(deque, source, between);
    }

    deque_push_front(source, source_val);
}

void heapify(Deque *deque, Deque *prefix, Deque *between, float current) {
    float left = 0.0f;
    float right = 0.0f;
    float val = 0.0f;

    int has_left = 0;
    int has_right = 0;
    int largest = 0;

    if (deque_pop_front(between, &val) == 0) {
        deque_push_back(prefix, val);
        heapify(deque, prefix, between, current);
        deque_pop_back(prefix, &val);
        deque_push_front(deque, val);
        return;
    }

    move_gap(deque, prefix, between);

    has_left = (deque_pop_front(deque, &left) == 0);
    if (has_left) {
        has_right = (deque_pop_front(deque, &right) == 0);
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

        restore(between, deque);
        deque_push_front(deque, current);
        return;
    }

    if (largest == 1) {
        deque_push_back(prefix, left);
        if (has_right) {
            deque_push_front(deque, right);
        }
    } else {
        deque_push_back(prefix, right);
        deque_push_back(between, left);
    }

    heapify(deque, prefix, between, current);

    deque_pop_back(prefix, &val);
    deque_push_front(deque, val);
}

void sift_down(Deque *deque, Deque *prefix, Deque *between) {
    float current = 0.0f;

    if (deque_pop_front(deque, &current) != 0) {
        return;
    }

    heapify(deque, prefix, between, current);
}

void split_half(Deque *deque, Deque *prefix) {
    float back_val = 0.0f;
    float front_val = 0.0f;

    if (deque_pop_back(deque, &back_val) != 0) {
        return;
    }

    if (deque_pop_front(deque, &front_val) == 0) {
        deque_push_back(prefix, front_val);
        split_half(deque, prefix);
    }

    deque_push_back(deque, back_val);
}

void build_heap(Deque *deque, Deque *prefix, Deque *between) {
    float value = 0.0f;

    split_half(deque, prefix);

    while (deque_pop_back(prefix, &value) == 0) {
        deque_push_front(deque, value);
        sift_down(deque, prefix, between);
    }
}

void extract_sorted(Deque *deque, Deque *prefix, Deque *between) {
    float maximum = 0.0f;
    float last = 0.0f;

    if (deque_pop_front(deque, &maximum) != 0) {
        return;
    }

    if (deque_pop_back(deque, &last) == 0) {
        deque_push_front(deque, last);
        sift_down(deque, prefix, between);
        extract_sorted(deque, prefix, between);
    }

    deque_push_back(deque, maximum);
}

int heap_sort(Deque *deque) {
    Deque *prefix = NULL;
    Deque *between = NULL;

    if (deque == NULL || deque->front == NULL) {
        return 1;
    }

    if (deque->front == deque->back) {
        return 0;
    }

    prefix = deque_create();
    between = deque_create();
    if (!prefix || !between) {
        if (prefix) deque_destroy(prefix);
        if (between) deque_destroy(between);
        return 1;
    }

    build_heap(deque, prefix, between);
    extract_sorted(deque, prefix, between);

    deque_destroy(prefix);
    deque_destroy(between);

    return 0;
}