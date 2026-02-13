#ifndef LIST
#define LIST
#include <stddef.h>




typedef struct Node{
    struct Node* next;
    struct Node* prev;
    char info;
}Node;

typedef struct List{
    Node* head;
    size_t size;
}List;

typedef enum{
    OK,
    MEMORY,
    NULLPOINT, 
    OUTOFRANGE,
    END
}STATUS;


STATUS init_list(List* list);

STATUS push_back(List* list, char element);

STATUS push_front(List* list, char element);

STATUS insert(List* list, size_t index, char element);

STATUS swap_element(List list, size_t index_elem1, size_t index_elem2);

STATUS pop(List* list, size_t index);

void print(List list);

void free_list(List* list);

#endif