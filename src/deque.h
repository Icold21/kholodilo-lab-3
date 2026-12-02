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
int deque_size(Deque* deque);
int deque_is_empty(Deque* deque);
char* float_to_str(float num);
char* deque_to_str(Deque *deque);
// ---

// --- Initialization
Deque* deque_create(void);
// ---

// --- Destruction
void deque_destroy(Deque* dq);
// ---

// --- Insertion
int deque_push_front(Deque* deque, Item *item);
int deque_push_back(Deque* deque, Item *item);
// ---

// --- Deletion
int deque_pop_front(Deque* deque);
int deque_pop_back(Deque* deque);
// ---

// --- Access
int deque_peek_front(Deque* deque);
int deque_peek_back(Deque* deque);
// ---