#include "list.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


STATUS swaping(List list){
    size_t list_size = list.size;
    size_t index_elem1 = 0, index_elem2 = 1;
    STATUS status = OK;
    while(status == OK){
        status = swap_element(list, index_elem1, index_elem2);
        index_elem1 += 2;
        index_elem2 += 2;
    }
    return OK;
}


int main(){
    List list;
    STATUS status = OK;
    while(1){
        printf("Введите строку: ");
        status = init_list(&list);
        if(status == END){
            free_list(&list);
            break;
        }
        printf("Введенная строка - ");
        print(list);
        swaping(list);
        printf("Итоговая строка - ");
        print(list);
        free_list(&list);
    }
    return 0;
}