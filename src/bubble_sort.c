#include <stdlib.h>
#include <stdio.h>
#include "deque.h"

int bubble_sort(Deque *deque) {
    float current_max = 0;
    float next_val;
    int size;
    int swapped;

    if (deque == NULL) {
        printf("[LOG] Ошибка: передан NULL вместо указателя на дек в deque_peek_back.\n");
        return 1;
    } else if (deque->last == NULL) {
        printf("[LOG] Ошибка: дек пуст, невозможно прочитать значение (deque_peek_back).\n");
        return 1;
    } else {
        size = deque_size(deque);
        if (size < 2) {
            return 0;
        }

        for (int i = 0; i < size - 1; i++) {
            swapped = 0;
            deque_pop_front(deque, &current_max);

            for (int j = 0; j < size - 1; j++) {
                deque_pop_front(deque, &next_val);

                if (current_max > next_val) {
                    deque_push_back(deque, next_val);
                    swapped = 1;
                } else {
                    deque_push_back(deque, current_max);
                    current_max = next_val;
                }
            }
            
            deque_push_back(deque, current_max);

            if (swapped == 0) {
                break;
            }
        }
    }

    return 0;
}