#include <stddef.h>
#include "deque.h"

void sift_down(Deque *heap, int heap_size, int start_index, Deque *before_deque, Deque *between_deque) {
    int current_index;
    int left_child_index;
    int right_child_index;
    int has_right_child;
    int smallest_branch;
    float min_value;
    float current_val;
    float left_child_val;
    float right_child_val;
    float val;

    if (start_index >= heap_size) {
        return;
    }

    current_index = start_index;
    for (int i = 0; i < current_index; i++) {
        deque_pop_front(heap, &val);
        deque_push_back(before_deque, val);
    }
    deque_pop_front(heap, &current_val);

    while (1) {
        left_child_index = 2 * current_index + 1;
        right_child_index = 2 * current_index + 2;
        if (left_child_index >= heap_size) {
            break;
        }

        for (int i = 0; i < current_index; i++) {
            deque_pop_front(heap, &val);
            deque_push_back(between_deque, val);
        }

        deque_pop_front(heap, &left_child_val);
        has_right_child = (right_child_index < heap_size);
        right_child_val = 0.0f;
        if (has_right_child) {
            deque_pop_front(heap, &right_child_val);
        }

        smallest_branch = 0;
        min_value = current_val;
        if (left_child_val < min_value) {
            min_value = left_child_val;
            smallest_branch = 1;
        }
        if (has_right_child && right_child_val < min_value) {
            smallest_branch = 2;
        }

        if (smallest_branch == 0) {
            if (has_right_child) {
                deque_push_front(heap, right_child_val);
            }
            deque_push_front(heap, left_child_val);
            while (between_deque->front != NULL) {
                deque_pop_back(between_deque, &val);
                deque_push_front(heap, val);
            }
            break;
        }

        deque_push_back(before_deque, smallest_branch == 1 ? left_child_val : right_child_val);
        while (between_deque->front != NULL) {
            deque_pop_front(between_deque, &val);
            deque_push_back(before_deque, val);
        }

        if (smallest_branch == 1) {
            if (has_right_child) {
                deque_push_front(heap, right_child_val);
            }
            current_index = left_child_index;
        } else {
            deque_push_back(before_deque, left_child_val);
            current_index = right_child_index;
        }
    }

    deque_push_front(heap, current_val);
    while (before_deque->front != NULL) {
        deque_pop_back(before_deque, &val);
        deque_push_front(heap, val);
    }
}

int heap_sort(Deque *deque) {
    int total_count = 0;
    int remaining_heap_size;
    float val;
    Deque *before_deque;
    Deque *between_deque;
    Deque *sorted_deque;

    if (deque == NULL || deque->front == NULL) {
        return 1;
    }

    sorted_deque = deque_create();
    if (sorted_deque == NULL) {
        return 1;
    }

    while (deque->front != NULL) {
        deque_pop_front(deque, &val);
        deque_push_back(sorted_deque, val);
        total_count++;
    }

    while (sorted_deque->front != NULL) {
        deque_pop_front(sorted_deque, &val);
        deque_push_back(deque, val);
    }

    if (total_count <= 1) {
        deque_destroy(sorted_deque);
        return 0;
    }

    before_deque = deque_create();
    if (before_deque == NULL) {
        deque_destroy(sorted_deque);
        return 1;
    }

    between_deque = deque_create();
    if (between_deque == NULL) {
        deque_destroy(sorted_deque);
        deque_destroy(before_deque);
        return 1;
    }

    for (int i = total_count / 2 - 1; i >= 0; i--) {
        sift_down(deque, total_count, i, before_deque, between_deque);
    }

    remaining_heap_size = total_count;
    while (deque->front != NULL) {
        deque_pop_front(deque, &val);
        deque_push_back(sorted_deque, val);
        remaining_heap_size--;

        if (deque->front != NULL) {
            float last_val;
            deque_pop_back(deque, &last_val);
            deque_push_front(deque, last_val);
            sift_down(deque, remaining_heap_size, 0, before_deque, between_deque);
        }
    }

    while (sorted_deque->front != NULL) {
        deque_pop_front(sorted_deque, &val);
        deque_push_back(deque, val);
    }

    deque_destroy(before_deque);
    deque_destroy(between_deque);
    deque_destroy(sorted_deque);

    return 0;
}