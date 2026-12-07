#include <stdio.h>
#include "OrderedList.h"

int main()
{
    t_ordered_list *list = ol_create(3);

    ol_insert(list, 10);
    ol_insert(list, 5);
    ol_insert(list, 20);
    ol_insert(list, 15);

    printf("Lista ordenada:\n");
    ol_print(list);

    printf("\nRemovendo o valor 10...\n");
    ol_remove(list, 10);

    ol_print(list);

    ol_destroy(list);

    return 0;
}