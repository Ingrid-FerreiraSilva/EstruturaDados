#include <string.h>
#include "queue.h"

void queue_init(t_queue *q)
{
    q->front = 0;
    q->rear = 0;
    q->size = 0;
}

int queue_is_empty(t_queue *q)
{
    return q->size == 0;
}

int queue_is_full(t_queue *q)
{
    return q->size == MAX_QUEUE;
}

int enqueue(t_queue *q, char name[])
{
    if(queue_is_full(q))
        return 0;

    strcpy(q->data[q->rear].name, name);

    q->rear = (q->rear + 1) % MAX_QUEUE;

    q->size++;

    return 1;
}

int dequeue(t_queue *q, Client *client)
{
    if(queue_is_empty(q))
        return 0;

    *client = q->data[q->front];

    q->front = (q->front + 1) % MAX_QUEUE;

    q->size--;

    return 1;
}