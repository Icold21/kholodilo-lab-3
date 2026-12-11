#include <stdio.h>
#include "deque.h"

int bubble_sort(Deque *deque) {
    Item *current_max;
    Item *next_node;
    Deque sorted_deque;
    int size;
    int swapped;

    if (deque == NULL) {
        printf("[LOG] Ошибка: передан NULL вместо указателя на дек в bubble_sort.\n");
        return 1;
    } else if (deque->last == NULL) {
        printf("[LOG] Ошибка: дек пуст, невозможно отсортировать в bubble_sort.\n");
        return 1;
    }

    size = deque_size(deque);
    if (size < 2) {
        return 0;
    }

    sorted_deque.first = NULL;
    sorted_deque.last = NULL;

    for (int i = 0; i < size - 1; i++) {
        swapped = 0;
        current_max = deque_detach_node(deque, 0);

        for (int j = 0; j < size - 1 - i; j++) {
            next_node = deque_detach_node(deque, 0);

            if (current_max->data > next_node->data) {
                deque_attach_node(deque, next_node, 1);
                swapped = 1;
            } else {
                deque_attach_node(deque, current_max, 1);
                current_max = next_node;
            }
        }

        deque_attach_node(&sorted_deque, current_max, 0);

        if (swapped == 0) {
            break;
        }
    }

    while (!deque_is_empty(&sorted_deque)) {
        deque_attach_node(deque, deque_detach_node(&sorted_deque, 0), 1);
    }

    return 0;
}