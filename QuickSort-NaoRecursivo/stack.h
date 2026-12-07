#ifndef STACK_H
#define STACK_H

typedef struct
{
    int left;
    int right;
} Interval;

typedef struct
{
    Interval *data;
    int top;
    int capacity;
} t_stack;

t_stack *stack_create(int capacity);

void stack_destroy(t_stack *stack);

int stack_push(t_stack *stack, int left, int right);

int stack_pop(t_stack *stack, Interval *item);

int stack_is_empty(t_stack *stack);

#endif