#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Item {
    float data;
    struct Item *next;
    struct Item *previous;
} Item;

typedef struct Deque {
    Item *first;
    Item *last;
} Deque;

// --- Initialization
Deque *deque_create(void) {
    Deque *deque = (Deque*)calloc(1, sizeof(Deque));
    if (deque == NULL) {
        printf("[LOG] Ошибка: не удалось выделить память (calloc) в deque_create.\n");
    }
    return deque;
}
// ---

// --- Destruction
int deque_destroy(Deque *deque) {
    if (deque == NULL) {
        printf("[LOG] Ошибка: передан NULL вместо указателя на дек в deque_destroy.\n");
        return 1;
    } else {
        Item *current = deque->first;
        while (current != NULL) {
            Item *next_item = current->next;
            free(current);
            current = next_item;
        }

        deque->first = NULL;
        deque->last = NULL;
        
        free(deque); 
    }
    return 0;
}
// ---

// --- Insertion
int deque_push_front(Deque *deque, float value) {
    if (deque == NULL) {
        printf("[LOG] Ошибка: передан NULL вместо указателя на дек в deque_push_front.\n");
        return 1;
    } else {
        Item *item = (Item*)calloc(1, sizeof(Item));
        if (item == NULL) {
            printf("[LOG] Ошибка: не удалось выделить память под новый элемент в deque_push_front.\n");
            return 1;
        } else { 
            item->data = value;
            item->previous = NULL;
            item->next = deque->first;

            if (deque->first != NULL) {
                deque->first->previous = item;
            } else {
                deque->last = item;
            }
            deque->first = item;
        }
        return 0;
    }
}

int deque_push_back(Deque *deque, float value) {
    if (deque == NULL) {
        printf("[LOG] Ошибка: передан NULL вместо указателя на дек в deque_push_back.\n");
        return 1;
    } else {
        Item *item = (Item*)calloc(1, sizeof(Item));
        if (item == NULL) {
            printf("[LOG] Ошибка: не удалось выделить память под новый элемент в deque_push_back.\n");
            return 1;
        } else {
            item->data = value;
            item->previous = deque->last;
            item->next = NULL;

            if (deque->last != NULL) {
                deque->last->next = item;
            } else {
                deque->first = item;
            }
            deque->last = item;
        }

        return 0;
    }
}
// ---

// --- Access
int deque_pop_front(Deque *deque, float *out_value) {
    if (deque == NULL) {
        printf("[LOG] Ошибка: передан NULL вместо указателя на дек в deque_peek_front.\n");
        return 1;
    } else if (deque->first == NULL) {
        printf("[LOG] Ошибка: дек пуст, невозможно прочитать значение (deque_peek_front).\n");
        return 1;
    } else if (out_value == NULL) {
        printf("[LOG] Ошибка: передан NULL вместо указателя для записи результата в deque_peek_front.\n");
        return 1;
    } else {
        Item *temp = deque->first;
        *out_value = temp->data;

        if (temp == deque->last) {
            deque->first = NULL;
            deque->last = NULL;
        } else {
            deque->first = temp->next;
            deque->first->previous = NULL;
        }
        free(temp);

        return 0;
    }
}

int deque_pop_back(Deque *deque, float *out_value) {
    if (deque == NULL) {
        printf("[LOG] Ошибка: передан NULL вместо указателя на дек в deque_peek_back.\n");
        return 1;
    } else if (deque->last == NULL) {
        printf("[LOG] Ошибка: дек пуст, невозможно прочитать значение (deque_peek_back).\n");
        return 1;
    } else if (out_value == NULL) {
        printf("[LOG] Ошибка: передан NULL вместо указателя для записи результата в deque_peek_back.\n");
        return 1;
    } else {
        Item *temp = deque->last;
        *out_value = temp->data;
        
        if (temp == deque->first) {
            deque->first = NULL;
            deque->last = NULL;
        } else {
            deque->last = temp->previous;
            deque->last->next = NULL;
        }
        free(temp);
        
        return 0;
    }
}
// ---