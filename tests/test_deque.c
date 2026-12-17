#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "windows.h"
#include "../src/deque/deque.h"
#include "../src/deque/utilities.h"

#define ASSERT_FLOAT_EQUAL(a, b) assert(fabsf((a) - (b)) < 1e-5f)

void setup_console_1251(void) {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
}

int main(void) {
    setup_console_1251();
    float val;
    
    printf("--- Тест 1: Создание и пустота ---\n");
    Deque *dq = deque_create();
    assert(dq != NULL);
    assert(dq->front == NULL);
    assert(deque_pop_front(dq, &val) == 2);
    printf("OK\n");

    printf("--- Тест 2: Добавление ---\n");
    assert(deque_push_front(dq, 10.5f) == 0);
    assert(deque_push_back(dq, 20.5f) == 0);
    assert(deque_push_front(dq, 5.5f) == 0);
    assert(dq->front != NULL);
    printf("OK\n");

    printf("--- Тест 3: Извлечение (pop) ---\n");
    assert(deque_pop_front(dq, &val) == 0);
    ASSERT_FLOAT_EQUAL(val, 5.5f);
    
    assert(deque_pop_back(dq, &val) == 0);
    ASSERT_FLOAT_EQUAL(val, 20.5f);
    
    assert(deque_pop_front(dq, &val) == 0);
    ASSERT_FLOAT_EQUAL(val, 10.5f);
    assert(dq->front == NULL); 
    printf("OK\n");

    printf("--- Тест 4: Сортировка пузырьком ---\n");
    deque_push_back(dq, 3.0f);
    deque_push_back(dq, 1.0f);
    deque_push_back(dq, 4.0f);
    deque_push_back(dq, 1.5f);
    deque_push_back(dq, 2.0f);
    assert(bubble_sort(dq) == 0);
    
    assert(deque_pop_front(dq, &val) == 0); ASSERT_FLOAT_EQUAL(val, 1.0f);
    assert(deque_pop_front(dq, &val) == 0); ASSERT_FLOAT_EQUAL(val, 1.5f);
    assert(deque_pop_front(dq, &val) == 0); ASSERT_FLOAT_EQUAL(val, 2.0f);
    assert(deque_pop_front(dq, &val) == 0); ASSERT_FLOAT_EQUAL(val, 3.0f);
    assert(deque_pop_front(dq, &val) == 0); ASSERT_FLOAT_EQUAL(val, 4.0f);
    assert(dq->front == NULL);
    printf("OK\n");

    printf("--- Тест 5: Пирамидальная сортировка ---\n");
    deque_push_back(dq, 3.0f);
    deque_push_back(dq, 1.0f);
    deque_push_back(dq, 4.0f);
    deque_push_back(dq, 1.5f);
    deque_push_back(dq, 2.0f);
    assert(heap_sort(dq) == 0);
    
    assert(deque_pop_front(dq, &val) == 0); ASSERT_FLOAT_EQUAL(val, 1.0f);
    assert(deque_pop_front(dq, &val) == 0); ASSERT_FLOAT_EQUAL(val, 1.5f);
    assert(deque_pop_front(dq, &val) == 0); ASSERT_FLOAT_EQUAL(val, 2.0f);
    assert(deque_pop_front(dq, &val) == 0); ASSERT_FLOAT_EQUAL(val, 3.0f);
    assert(deque_pop_front(dq, &val) == 0); ASSERT_FLOAT_EQUAL(val, 4.0f);
    assert(dq->front == NULL);
    printf("OK\n");

    printf("--- Тест 6: Уничтожение ---\n");
    assert(deque_destroy(dq) == 0);
    printf("OK\n\n");

    printf("Все тесты пройдены успешно.\n");
    return 0;
}