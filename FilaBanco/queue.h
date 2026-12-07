#ifndef QUEUE_H
#define QUEUE_H

#define MAX_NAME 50
#define MAX_QUEUE 100

typedef struct
{
    char name[MAX_NAME];
} Client;

typedef struct
{
    Client data[MAX_QUEUE];
    int front;
    int rear;
    int size;
} t_queue;

void queue_init(t_queue *q);

int queue_is_empty(t_queue *q);

int queue_is_full(t_queue *q);

int enqueue(t_queue *q, char name[]);

int dequeue(t_queue *q, Client *client);

#endif