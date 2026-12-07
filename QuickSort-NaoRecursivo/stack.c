#include <stdlib.h>
#include "stack.h"

t_stack *stack_create(int capacity)
{
    t_stack *stack;

    stack = malloc(sizeof(t_stack));

    if (stack == NULL)
        return NULL;

    stack->data = malloc(capacity * sizeof(Interval));

    if (stack->data == NULL)
    {
        free(stack);
        return NULL;
    }

    stack->top = -1;
    stack->capacity = capacity;

    return stack;
}

void stack_destroy(t_stack *stack)
{
    free(stack->data);
    free(stack);
}

int stack_push(t_stack *stack, int left, int right)
{
    stack->top++;

    stack->data[stack->top].left = left;
    stack->data[stack->top].right = right;

    return 1;
}

int stack_pop(t_stack *stack, Interval *item)
{
    if (stack->top == -1)
        return 0;

    *item = stack->data[stack->top];

    stack->top--;

    return 1;
}

int stack_is_empty(t_stack *stack)
{
    return stack->top == -1;
}