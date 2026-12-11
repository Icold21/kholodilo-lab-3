#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "windows.h"
#include "../src/deque/deque.h"

#define ASSERT_FLOAT_EQUAL(a, b) assert(fabsf((a) - (b)) < 1e-5f)

void setup_console_1251(void) {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
}

int main() {
    setup_console_1251();
    
    printf("--- Тест 1: Создание и пустота ---\n");
    Deque *dq = deque_create();
    assert(dq != NULL);
    assert(deque_is_empty(dq) == 1);
    assert(deque_size(dq) == 0);
    printf("OK\n");

    printf("--- Тест 2: Добавление и размер ---\n");
    deque_push_front(dq, 10.5f);
    deque_push_back(dq, 20.5f);
    deque_push_front(dq, 5.5f);
    assert(deque_size(dq) == 3);
    assert(deque_is_empty(dq) == 0);
    printf("OK\n");

    printf("--- Тест 3: Извлечение (pop) ---\n");
    float val;
    deque_pop_front(dq, &val);
    ASSERT_FLOAT_EQUAL(val, 5.5f);
    
    deque_pop_back(dq, &val);
    ASSERT_FLOAT_EQUAL(val, 20.5f);
    
    assert(deque_size(dq) == 1); 
    
    deque_pop_front(dq, &val);
    ASSERT_FLOAT_EQUAL(val, 10.5f);
    assert(deque_is_empty(dq) == 1); 
    printf("OK\n");

    printf("--- Тест 4: Сортировка пузырьком ---\n");
    deque_push_back(dq, 3.0f);
    deque_push_back(dq, 1.0f);
    deque_push_back(dq, 4.0f);
    deque_push_back(dq, 1.5f);
    deque_push_back(dq, 2.0f);
    bubble_sort(dq);
    
    assert(deque_size(dq) == 5);
    
    deque_pop_front(dq, &val); ASSERT_FLOAT_EQUAL(val, 1.0f);
    deque_pop_front(dq, &val); ASSERT_FLOAT_EQUAL(val, 1.5f);
    deque_pop_front(dq, &val); ASSERT_FLOAT_EQUAL(val, 2.0f);
    deque_pop_front(dq, &val); ASSERT_FLOAT_EQUAL(val, 3.0f);
    deque_pop_front(dq, &val); ASSERT_FLOAT_EQUAL(val, 4.0f);
    printf("OK\n");

    printf("--- Тест 5: Пирамидальная сортировка ---\n");
    deque_push_back(dq, 3.0f);
    deque_push_back(dq, 1.0f);
    deque_push_back(dq, 4.0f);
    deque_push_back(dq, 1.5f);
    deque_push_back(dq, 2.0f);
    heap_sort(dq);
    
    assert(deque_size(dq) == 5);
    
    deque_pop_front(dq, &val); ASSERT_FLOAT_EQUAL(val, 1.0f);
    deque_pop_front(dq, &val); ASSERT_FLOAT_EQUAL(val, 1.5f);
    deque_pop_front(dq, &val); ASSERT_FLOAT_EQUAL(val, 2.0f);
    deque_pop_front(dq, &val); ASSERT_FLOAT_EQUAL(val, 3.0f);
    deque_pop_front(dq, &val); ASSERT_FLOAT_EQUAL(val, 4.0f);
    printf("OK\n");

    printf("--- Тест 6: Уничтожение ---\n");
    assert(deque_destroy(dq) == 0);
    printf("OK\n\n");

    printf("Все тесты пройдены успешно.\n");
    return 0;
}

// compilation: gcc tests/test_deque.c src/deque/deque.c src/deque/bubble_sort.c src/deque/heap_sort.c -I src/deque -o tests/test_app.exe