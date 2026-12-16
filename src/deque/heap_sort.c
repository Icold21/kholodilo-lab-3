#include <stdlib.h>
#include "deque.h"

int restore(Deque *source, Deque *destination) {
    float value = 0.0f;
    while (deque_pop_back(source, &value) == 0) {
        if (deque_push_front(destination, value) != 0) {
            return 0;
        }
    }
    return 1;
}

int move_gap(Deque *deque, Deque *source, Deque *between, Deque *temp) {
    float value = 0.0f;
    float element = 0.0f;

    while (deque_pop_front(source, &value) == 0) {
        deque_push_back(temp, value);

        if (deque_pop_front(deque, &element) != 0) {
            break;
        }

        deque_push_back(between, element);
    }

    restore(temp, source);
    return 1;
}

int heapify(Deque *deque, Deque *before, Deque *path, float current, Deque *between, Deque *temp) {
    float left = 0.0f;
    float right = 0.0f;
    float value = 0.0f;

    int has_left = 0;
    int has_right = 0;
    int largest = 0;

    move_gap(deque, before, between, temp);
    move_gap(deque, path, between, temp);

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
        restore(path, deque);
        return 1;
    }

    if (largest == 1) {
        deque_push_back(path, left);
    } else {
        deque_push_back(path, right);
    }

    while (deque_pop_front(between, &value) == 0) {
        deque_push_back(path, value);
    }

    if (largest == 1) {
        if (has_right) {
            deque_push_front(deque, right);
        }
    } else {
        deque_push_back(path, left);
    }

    return heapify(deque, before, path, current, between, temp);
}

int sift_down(Deque *deque, Deque *before, Deque *path, Deque *between, Deque *temp) {
    float current = 0.0f;

    if (deque_pop_front(deque, &current) != 0) {
        return 1;
    }

    return heapify(deque, before, path, current, between, temp);
}

int build_heap(Deque *deque, Deque *before, Deque *leaves, Deque *path, Deque *between, Deque *temp) {
    float value = 0.0f;

    while (deque_pop_back(deque, &value) == 0) {
        deque_push_front(leaves, value);

        if (deque_pop_front(deque, &value) != 0) {
            break;
        }

        deque_push_back(before, value);
    }

    restore(leaves, deque);

    while (deque_pop_back(before, &value) == 0) {
        deque_push_front(deque, value);
        sift_down(deque, before, path, between, temp);
    }

    return 1;
}

int heap_sort(Deque *deque) {
    Deque *sorted = NULL;
    Deque *before = NULL;
    Deque *leaves = NULL;
    Deque *path = NULL;
    Deque *between = NULL;
    Deque *temp = NULL;

    float maximum = 0.0f;
    float last = 0.0f;

    if (deque == NULL || deque->front == NULL) {
        return 1;
    }

    sorted = deque_create();
    before = deque_create();
    leaves = deque_create();
    path = deque_create();
    between = deque_create();
    temp = deque_create();

    if (!sorted || !before || !leaves || !path || !between || !temp) {
        if (sorted) deque_destroy(sorted);
        if (before) deque_destroy(before);
        if (leaves) deque_destroy(leaves);
        if (path) deque_destroy(path);
        if (between) deque_destroy(between);
        if (temp) deque_destroy(temp);
        return 1;
    }

    build_heap(deque, before, leaves, path, between, temp);

    while (deque_pop_front(deque, &maximum) == 0) {
        deque_push_front(sorted, maximum);

        if (deque_pop_back(deque, &last) == 0) {
            deque_push_front(deque, last);
            sift_down(deque, before, path, between, temp);
        }
    }

    restore(sorted, deque);

    deque_destroy(sorted);
    deque_destroy(before);
    deque_destroy(leaves);
    deque_destroy(path);
    deque_destroy(between);
    deque_destroy(temp);

    return 0;
}