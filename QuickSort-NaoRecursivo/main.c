/*A estrategia apresentada faz sentido.
Na versao recursiva do QuickSort, as chamadas de funcao
sao armazenadas automaticamente na pilha de execucao.

Na versao iterativa utilizamos uma pilha criada pelo
programador para armazenar os limites dos subvetores.

A implementacao realizada utiliza a ideia de processar
primeiro a menor particao e empilhar a maior, reduzindo
o tamanho maximo da pilha.
*/

#include <stdio.h>
#include <stdlib.h>

#include "stack.h"

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int v[], int left, int right)
{
    int pivot = v[right];

    int i = left - 1;

    for (int j = left; j < right; j++)
    {
        if (v[j] <= pivot)
        {
            i++;
            swap(&v[i], &v[j]);
        }
    }

    swap(&v[i + 1], &v[right]);

    return i + 1;
}

void quicksort_iterative(int v[], int n)
{
    t_stack *stack = stack_create(n);

    stack_push(stack, 0, n - 1);

    while (!stack_is_empty(stack))
    {
        Interval current;

        stack_pop(stack, &current);

        int left = current.left;
        int right = current.right;

        if (left >= right)
            continue;

        int pivot = partition(v, left, right);

        int left_size = pivot - left;
        int right_size = right - pivot;

        if (left_size > right_size)
        {
            stack_push(stack, left, pivot - 1);
            stack_push(stack, pivot + 1, right);
        }
        else
        {
            stack_push(stack, pivot + 1, right);
            stack_push(stack, left, pivot - 1);
        }
    }

    stack_destroy(stack);
}

int main()
{
    int n;

    scanf("%d", &n);

    int *v = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &v[i]);
    }

    quicksort_iterative(v, n);

    for (int i = 0; i < n; i++)
    {
        printf("%d", v[i]);

        if (i < n - 1)
            printf(" ");
    }

    printf("\n");

    free(v);

    return 0;
}