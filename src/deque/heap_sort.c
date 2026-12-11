#include <stddef.h>
#include "deque.h"

static void sift_down(Deque *heap, int heap_size, int start_index, Deque *before_deque, Deque *between_deque) {
    int current_index;
    int left_child_index;
    int right_child_index;
    int has_right_child;
    int smallest_branch;
    float min_value;
    Item *current_node;
    Item *left_child_node;
    Item *right_child_node;

    if (start_index >= heap_size) {
        return;
    }

    current_index = start_index;
    for (int i = 0; i < current_index; i++) {
        deque_attach_node(before_deque, deque_detach_node(heap, 0), 1);
    }
    current_node = deque_detach_node(heap, 0);

    while (1) {
        left_child_index = 2 * current_index + 1;
        right_child_index = 2 * current_index + 2;
        if (left_child_index >= heap_size) {
            break;
        }

        for (int i = 0; i < current_index; i++) {
            deque_attach_node(between_deque, deque_detach_node(heap, 0), 1);
        }

        left_child_node = deque_detach_node(heap, 0);
        has_right_child = (right_child_index < heap_size);
        right_child_node = has_right_child ? deque_detach_node(heap, 0) : NULL;

        smallest_branch = 0;
        min_value = current_node->data;
        if (left_child_node->data < min_value) {
            min_value = left_child_node->data;
            smallest_branch = 1;
        }
        if (has_right_child && right_child_node->data < min_value) {
            smallest_branch = 2;
        }

        if (smallest_branch == 0) {
            if (has_right_child) {
                deque_attach_node(heap, right_child_node, 0);
            }
            deque_attach_node(heap, left_child_node, 0);
            while (!deque_is_empty(between_deque)) {
                deque_attach_node(heap, deque_detach_node(between_deque, 1), 0);
            }
            break;
        }

        deque_attach_node(before_deque, smallest_branch == 1 ? left_child_node : right_child_node, 1);
        while (!deque_is_empty(between_deque)) {
            deque_attach_node(before_deque, deque_detach_node(between_deque, 0), 1);
        }

        if (smallest_branch == 1) {
            if (has_right_child) {
                deque_attach_node(heap, right_child_node, 0);
            }
            current_index = left_child_index;
        } else {
            deque_attach_node(before_deque, left_child_node, 1);
            current_index = right_child_index;
        }
    }

    deque_attach_node(heap, current_node, 0);
    while (!deque_is_empty(before_deque)) {
        deque_attach_node(heap, deque_detach_node(before_deque, 1), 0);
    }
}

int heap_sort(Deque *deque) {
    int total_count;
    int remaining_heap_size;
    Deque before_deque;
    Deque between_deque;
    Deque sorted_deque;

    if (!deque) {
        return -1;
    }

    total_count = deque_size(deque);
    if (total_count <= 1) {
        return 0;
    }

    before_deque.first = NULL;
    before_deque.last = NULL;
    between_deque.first = NULL;
    between_deque.last = NULL;
    sorted_deque.first = NULL;
    sorted_deque.last = NULL;

    for (int i = total_count / 2 - 1; i >= 0; i--) {
        sift_down(deque, total_count, i, &before_deque, &between_deque);
    }

    remaining_heap_size = total_count;
    while (!deque_is_empty(deque)) {
        deque_attach_node(&sorted_deque, deque_detach_node(deque, 0), 1);
        remaining_heap_size--;
        if (!deque_is_empty(deque)) {
            deque_attach_node(deque, deque_detach_node(deque, 1), 0);
            sift_down(deque, remaining_heap_size, 0, &before_deque, &between_deque);
        }
    }

    while (!deque_is_empty(&sorted_deque)) {
        deque_attach_node(deque, deque_detach_node(&sorted_deque, 0), 1);
    }

    return 0;
}