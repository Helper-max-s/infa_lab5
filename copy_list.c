#include <stdio.h>
#include <stdlib.h>
#include "list.h"


STATUS init_list(List* list){
    list->head = NULL;
    list->size = 0;
    char element = getchar();
    STATUS status = OK;
    while(1){
        if(element == '\n')
            return OK;
        if(element == EOF)
            return END;
        status = push_back(list, element);
        if(status != OK){
            free_list(list);
            return status;
        }
        element = getchar();
    }
    return OK;
}


Node* make_node(char element){
    Node* node = malloc(sizeof(Node));
    if(!node)
        return NULL;
    node->info = element;
    node->next = NULL;
    node->prev = NULL;
    return node;
}


Node* get_end(List list){
    Node* node = list.head;
    while(node->next)
        node = node->next;
    return node;
}




void insert_trade_reltion(Node* prev_node,Node* next_node){
    prev_node->next = next_node;
    next_node->prev = prev_node;
}



STATUS push_back(List* list, char element){
    if(!list)
        return NULLPOINT;
    Node* new_node = make_node(element);
    if(!new_node)
        return MEMORY;
    list->size++;
    if(!list->head){
        list->head = new_node;
        return OK;
    }
    Node* end_node = get_end(*list);
    insert_trade_reltion(end_node, new_node);
    return OK;
}

STATUS push_front(List* list, char element){
    if(!list)
        return NULLPOINT;
    Node* new_node = make_node(element);
    if(!new_node)
        return MEMORY;
    list->size++;
    if(!list->head){
        list->head = new_node;
        return OK;
    }
    insert_trade_reltion(new_node, list->head);
    return OK;
}


Node* get_node(List list, size_t index){
    size_t point_index = 0;
    Node* node = list.head;
    while(point_index < index){
        if(node == NULL)
            return NULL;
        node = node->next;
        point_index++;
    }
    return node;
}


STATUS insert(List* list, size_t index, char element){
    if(!list)
        return NULLPOINT;
    if(index == 0)
        return push_front(list, element);
    Node* node = get_node(*list, index);
    if(!node)
        return OUTOFRANGE;
    Node* new_node = make_node(element);
    if(!new_node)
        return MEMORY;
    Node* prev_node = node->prev;
    list->size++;
    insert_trade_reltion(prev_node, new_node);
    insert_trade_reltion(new_node, node);
    return OK;
}


STATUS swap_element(List list, size_t index_elem1, size_t index_elem2){
    Node* node_elem1 = get_node(list, index_elem1), *node_elem2 = get_node(list, index_elem2);
    if(!node_elem1 || !node_elem2)
        return OUTOFRANGE;
    char copy_elem1 = node_elem1->info;
    node_elem1->info = node_elem2->info;
    node_elem2->info = copy_elem1;
    return OK;
}


STATUS pop(List* list, size_t index){
    if(!list)
        return NULLPOINT;
    Node* node = get_node(*list, index);
    if(!node)
        return OUTOFRANGE;
    list->size--;
    Node* node_prev = node->prev, *node_next = node->next;
    if(node_prev)
        node_prev->next = node_next;
    if(node_next)
        node_next->prev = node_prev;
    if(node == list->head)
        list->head = node_next;
    free(node);
    return OK;
}

void print(List list){
    Node* node = list.head;
    printf("\'");
    while(node){
        printf("%c", node->info);
        node = node->next;
    }
    printf("\'\n");
}

void free_list(List* list){
    Node* node = list->head;
    while(node){
        if(node->prev)
            free(node->prev);
        if(!node->next){
            free(node);
            return ;
        }
        node = node->next;
    }
    list->size = 0;
}

