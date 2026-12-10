#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include "deque.h"

int bubble_sort(Deque *deque) {
    float current_max = 0;

    if (deque == NULL) {
        printf("[LOG] Ошибка: передан NULL вместо указателя на дек в deque_peek_back.\n");
        return 1;
    } else if (deque->last == NULL) {
        printf("[LOG] Ошибка: дек пуст, невозможно прочитать значение (deque_peek_back).\n");
        return 1;
    } else {
        deque_pop_front(deque, &current_max);
    }

    return 0;
}