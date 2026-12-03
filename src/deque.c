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

// --- Utility
int deque_size(Deque *deque) {
    int size = 0;
    if (deque == NULL || deque->first == NULL) {
        return size;
    } else {
        Item *current = deque->first;
        while (current != NULL) {
            size += 1;
            current = current->next;
        }
    }
    return size;
}

int deque_is_empty(Deque *deque) {
    return deque->first == NULL;
}

char* float_to_str(float num) {
    int len = snprintf(NULL, 0, "%.2f", num);
    if (len < 0) return NULL;

    char *buffer = (char*)malloc((len + 1) * sizeof(char));
    if (buffer != NULL) {
        snprintf(buffer, len + 1, "%.2f", num);
    }
    return buffer;
}

char* deque_to_str(Deque *deque) {
    if (deque == NULL) return NULL;

    size_t capacity = 64; 
    size_t length = 0;

    char *str_deque = (char*)malloc(capacity * sizeof(char));
    if (str_deque == NULL) return NULL;

    str_deque[length++] = '[';
    str_deque[length] = '\0';

    Item *current = deque->first;

    while (current != NULL) {
        char *str_item = float_to_str(current->data);
        if (str_item == NULL) {
            free(str_deque);
            return NULL;
        }

        size_t item_len = strlen(str_item);
        size_t required_size = length + item_len + 4;

        if (required_size > capacity) {
            while (capacity < required_size) {
                capacity *= 2;
            }
            
            char *temp = (char*)realloc(str_deque, capacity * sizeof(char));
            if (temp == NULL) {
                free(str_deque);
                free(str_item);
                return NULL;
            }
            str_deque = temp;
        }

        memcpy(str_deque + length, str_item, item_len);
        length += item_len;
        str_deque[length] = '\0';

        free(str_item);

        if (current->next != NULL) {
            str_deque[length++] = ',';
            str_deque[length++] = ' ';
            str_deque[length] = '\0';
        }

        current = current->next;
    }

    str_deque[length++] = ']';
    str_deque[length] = '\0';

    return str_deque;
}

// --- Initialization
Deque *deque_create(void) {
    return (Deque*)calloc(1, sizeof(Deque));
}
// ---

// --- Destruction
void deque_destroy(Deque *deque) {
    if (deque == NULL) {
        return 0;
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
        return 0;
    } else {
        Item *item = (Item*)calloc(1, sizeof(Item));
        item->data = value;
        item->previous = NULL;
        item->next = deque->first;

       if (deque->first != NULL) {
            deque->first->previous = item;
       } else {
            deque->last = item;
       }
        deque->first = item;

        return 0;
    }
}

int deque_push_back(Deque *deque, float value) {
    if (deque == NULL) {
        return 0;
    } else {
        Item *item = (Item*)calloc(1, sizeof(Item));
        item->data = value;
        item->previous = deque->last;
        item->next = NULL;

        if (deque->last != NULL) {
            deque->last->next = item;
        } else {
            deque->first = item;
        }
        deque->last = item;

        return 0;
    }
}
// ---

// --- Deletion
int deque_pop_front(Deque *deque) {
    NULL;
}

int deque_pop_back(Deque *deque) {
    NULL;
} 
// ---

// --- Access
int deque_peek_front(Deque *deque) {
    return deque->last;
}

int deque_peek_back(Deque *deque) {
    return deque->first;
}
// ---