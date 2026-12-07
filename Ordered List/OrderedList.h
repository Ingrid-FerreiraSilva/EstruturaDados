#ifndef ORDERED_LIST_H
#define ORDERED_LIST_H

typedef struct
{
    int *data;
    int size;
    int capacity;
} t_ordered_list;

t_ordered_list *ol_create(int capacity);

void ol_destroy(t_ordered_list *list);

int ol_insert(t_ordered_list *list, int value);

int ol_remove(t_ordered_list *list, int value);

int ol_search(t_ordered_list *list, int value);

int ol_is_empty(t_ordered_list *list);

int ol_size(t_ordered_list *list);

int ol_get(t_ordered_list *list, int index);

void ol_print(t_ordered_list *list);

void ol_clear(t_ordered_list *list);

#endif