#include <stdio.h>
#include <stdlib.h>

typedef struct Item {
    float data;
    struct Item *next;
    struct Item *previous;
} Item;

typedef struct Deque {
    Item *front;
    Item *back;
} Deque;

// --- Initialization
Deque *deque_create(void) {
    Deque *deque = (Deque*)calloc(1, sizeof(Deque));
    return deque;
}
// ---

// --- Destruction
int deque_destroy(Deque *deque) {
    if (deque == NULL) {
        return 1;
    } else {
        Item *current = deque->front;
        while (current != NULL) {
            Item *next_item = current->next;
            free(current);
            current = next_item;
        }

        deque->front = NULL;
        deque->back = NULL;
        
        free(deque); 
    }
    return 0;
}
// ---

// --- Insertion
int deque_push_front(Deque *deque, float value) {
    if (deque == NULL) {
        return 1;
    } else {
        Item *item = (Item*)calloc(1, sizeof(Item));
        if (item == NULL) {
            return 1;
        } else { 
            item->data = value;
            item->previous = NULL;
            item->next = deque->front;

            if (deque->front != NULL) {
                deque->front->previous = item;
            } else {
                deque->back = item;
            }
            deque->front = item;
        }
        return 0;
    }
}

int deque_push_back(Deque *deque, float value) {
    if (deque == NULL) {
        return 1;
    } else {
        Item *item = (Item*)calloc(1, sizeof(Item));
        if (item == NULL) {
            return 1;
        } else {
            item->data = value;
            item->previous = deque->back;
            item->next = NULL;

            if (deque->back != NULL) {
                deque->back->next = item;
            } else {
                deque->front = item;
            }
            deque->back = item;
        }

        return 0;
    }
}
// ---

// --- Access
int deque_pop_front(Deque *deque, float *out_value) {
    if (deque == NULL) {
        return 1;
    } else if (deque->front == NULL) {
        return 2;
    } else if (out_value == NULL) {
        return 3;
    } else {
        Item *temp = deque->front;
        *out_value = temp->data;

        if (temp == deque->back) {
            deque->front = NULL;
            deque->back = NULL;
        } else {
            deque->front = temp->next;
            deque->front->previous = NULL;
        }
        free(temp);

        return 0;
    }
}

int deque_pop_back(Deque *deque, float *out_value) {
    if (deque == NULL) {
        return 1;
    } else if (deque->back == NULL) {
        return 2;
    } else if (out_value == NULL) {
        return 3;
    } else {
        Item *temp = deque->back;
        *out_value = temp->data;
        
        if (temp == deque->front) {
            deque->front = NULL;
            deque->back = NULL;
        } else {
            deque->back = temp->previous;
            deque->back->next = NULL;
        }
        free(temp);
        
        return 0;
    }
}
// ---

// --- Comparator
int compare(float a, float b) {
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}
// ---