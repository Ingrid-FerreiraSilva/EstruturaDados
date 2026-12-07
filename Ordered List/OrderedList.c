/*
1- Indique o(s) ponto(s) forte(s) e fraco(s) de uma lista ordenada, justificando-os:
Pontos fortes:
- Os elementos ficam sempre ordenados.
- Facilita encontrar o menor e o maior elemento.
- Mantém a organização dos dados.

Pontos fracos:
- Inserções podem ser mais lentas porque é necessário
  deslocar elementos.
- Remoções também exigem deslocamentos.

2- Descreva a estratégia utilizada para o aumento de memória quando o usuário deseja inserir mais itens que o alocado previamente:
A estratégia utilizada foi dobrar a capacidade da lista
sempre que ela ficar cheia. Para isso é utilizado realloc().
Assim a lista consegue armazenar mais elementos sem que o
usuário precise informar um novo tamanho.
*/

#include <stdio.h>
#include <stdlib.h>

#include "OrderedList.h"

t_ordered_list *ol_create(int capacity)
{
    t_ordered_list *list;

    list = malloc(sizeof(t_ordered_list));

    if (list == NULL)
        return NULL;

    list->data = malloc(capacity * sizeof(int));

    if (list->data == NULL)
    {
        free(list);
        return NULL;
    }

    list->size = 0;
    list->capacity = capacity;

    return list;
}

void ol_destroy(t_ordered_list *list)
{
    if (list == NULL)
        return;

    free(list->data);
    free(list);
}

int ol_insert(t_ordered_list *list, int value)
{
    if (list == NULL)
        return 0;

    if (list->size == list->capacity)
    {
        int *temp;

        list->capacity = list->capacity * 2;

        temp = realloc(
            list->data,
            list->capacity * sizeof(int)
        );

        if (temp == NULL)
            return 0;

        list->data = temp;
    }

    int i = list->size - 1;

    while (i >= 0 && list->data[i] > value)
    {
        list->data[i + 1] = list->data[i];
        i--;
    }

    list->data[i + 1] = value;

    list->size++;

    return 1;
}

int ol_search(t_ordered_list *list, int value)
{
    if (list == NULL)
        return -1;

    for (int i = 0; i < list->size; i++)
    {
        if (list->data[i] == value)
            return i;
    }

    return -1;
}

int ol_remove(t_ordered_list *list, int value)
{
    int pos;

    pos = ol_search(list, value);

    if (pos == -1)
        return 0;

    for (int i = pos; i < list->size - 1; i++)
    {
        list->data[i] = list->data[i + 1];
    }

    list->size--;

    return 1;
}

int ol_is_empty(t_ordered_list *list)
{
    if (list->size == 0)
        return 1;

    return 0;
}

int ol_size(t_ordered_list *list)
{
    return list->size;
}

int ol_get(t_ordered_list *list, int index)
{
    if (index < 0 || index >= list->size)
        return -1;

    return list->data[index];
}

void ol_print(t_ordered_list *list)
{
    printf("[");

    for (int i = 0; i < list->size; i++)
    {
        printf("%d", list->data[i]);

        if (i != list->size - 1)
            printf(", ");
    }

    printf("]\n");
}

void ol_clear(t_ordered_list *list)
{
    list->size = 0;
}