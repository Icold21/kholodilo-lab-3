#include <stdlib.h>
#include "deque.h"
#include "utilities.h"

static void restore(Deque *source, Deque *destination) {
    float value = 0.0f;

    while (deque_pop_back(source, &value) == 0) {
        deque_push_front(destination, value);
    }
}

static void move_gap(Deque *deque, Deque *prefix, Deque *gap) {
    float prefix_val = 0.0f;
    float deque_val = 0.0f;

    if (deque_pop_front(prefix, &prefix_val) != 0) {
        return;
    }

    if (deque_pop_front(deque, &deque_val) == 0) {
        deque_push_back(gap, deque_val);
        move_gap(deque, prefix, gap);
    }

    deque_push_front(prefix, prefix_val);
}

static void heapify(Deque *deque, Deque *prefix, Deque *gap, float current) {
    float left = 0.0f;
    float right = 0.0f;
    float val = 0.0f;
    int has_left = 0;
    int has_right = 0;
    int largest = 0;

    if (deque_pop_front(gap, &val) == 0) {
        deque_push_back(prefix, val);
        heapify(deque, prefix, gap, current);
        deque_pop_back(prefix, &val);
        deque_push_front(deque, val);
        return;
    }

    move_gap(deque, prefix, gap);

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
        restore(gap, deque);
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
        deque_push_back(gap, left);
    }

    heapify(deque, prefix, gap, current);

    deque_pop_back(prefix, &val);
    deque_push_front(deque, val);
}

static void split_half(Deque *deque, Deque *prefix) {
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

static void build_heap(Deque *deque, Deque *prefix, Deque *gap) {
    float value = 0.0f;

    split_half(deque, prefix);

    while (deque_pop_back(prefix, &value) == 0) {
        heapify(deque, prefix, gap, value);
    }
}

static void extract_sorted(Deque *deque, Deque *prefix, Deque *gap) {
    float maximum = 0.0f;
    float last = 0.0f;

    if (deque_pop_front(deque, &maximum) != 0) {
        return;
    }

    if (deque_pop_back(deque, &last) == 0) {
        heapify(deque, prefix, gap, last);
        extract_sorted(deque, prefix, gap);
    }

    deque_push_back(deque, maximum);
}

int heap_sort(Deque *deque) {
    Deque *prefix = NULL;
    Deque *gap = NULL;
    float first = 0.0f;
    float second = 0.0f;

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

    prefix = deque_create();
    gap = deque_create();
    if (prefix == NULL || gap == NULL) {
        if (prefix != NULL) {
            deque_destroy(prefix);
        }
        if (gap != NULL) {
            deque_destroy(gap);
        }
        return 1;
    }

    build_heap(deque, prefix, gap);
    extract_sorted(deque, prefix, gap);

    deque_destroy(prefix);
    deque_destroy(gap);

    return 0;
}