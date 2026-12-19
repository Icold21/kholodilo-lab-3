#include <stdlib.h>
#include "deque.h"
#include "utilities.h"

void restore(Deque *from, Deque *to) {
    float val = 0.0f;

    while (deque_pop_front(from, &val) == 0) {
        deque_push_back(to, val);
    }
}

int process_level(Deque *source, Deque *work, Deque *result, int *changes) {
    float parent = 0.0f;
    float left = 0.0f;
    float right = 0.0f;
    float temp = 0.0f;

    if (deque_pop_back(work, &parent) != 0) {
        return 0;
    }

    process_level(source, work, result, changes);

    if (deque_pop_front(source, &left) == 0) {
        if (deque_pop_front(source, &right) == 0) {
            if (compare(right, left) > 0) {
                if (compare(right, parent) > 0) {
                    temp = parent;
                    parent = right;
                    right = temp;
                    *changes = 1;
                }
            } else if (compare(left, parent) > 0) {
                temp = parent;
                parent = left;
                left = temp;
                *changes = 1;
            }
            deque_push_back(work, left);
            deque_push_back(work, right);
        } else {
            if (compare(left, parent) > 0) {
                temp = parent;
                parent = left;
                left = temp;
                *changes = 1;
            }
            deque_push_back(work, left);
        }
    }

    deque_push_back(result, parent);
    return 1;
}

int sift_down(Deque *dq, Deque *work, Deque *result) {
    float root = 0.0f;
    int changes = 0;

    if (deque_pop_front(dq, &root) != 0) {
        return 0;
    }

    deque_push_back(work, root);
    while (process_level(dq, work, result, &changes)) {
    }

    restore(result, dq);
    return changes;
}

void sort_heap(Deque *dq, Deque *work, Deque *result) {
    float last = 0.0f;
    float root = 0.0f;

    if (deque_pop_back(dq, &last) != 0) {
        return;
    }

    if (deque_pop_front(dq, &root) != 0) {
        deque_push_back(dq, last);
        return;
    }

    deque_push_front(dq, last);
    sift_down(dq, work, result);
    sort_heap(dq, work, result);
    deque_push_back(dq, root);
}

int heap_sort(Deque *deque) {
    Deque *work = NULL;
    Deque *result = NULL;
    float first = 0.0f;
    float second = 0.0f;
    int changes = 1;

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

    work = deque_create();
    result = deque_create();
    if (work == NULL || result == NULL) {
        if (work != NULL) deque_destroy(work);
        if (result != NULL) deque_destroy(result);
        return 1;
    }

    while (changes) {
        changes = sift_down(deque, work, result);
    }

    sort_heap(deque, work, result);

    deque_destroy(work);
    deque_destroy(result);
    return 0;
}