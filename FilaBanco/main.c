#include <stdio.h>
#include <string.h>
#include "queue.h"

int main()
{
    t_queue general;
    t_queue priority;

    queue_init(&general);
    queue_init(&priority);

    char command;
    char name[50];

    char attended[1000][50];
    int total_attended = 0;

    int priority_count = 0;

    while(scanf(" %c", &command) == 1)
    {
        if(command == 'f')
        {
            break;
        }

        if(command == 'g')
        {
            scanf("%s", name);
            enqueue(&general, name);
        }

        else if(command == 'p')
        {
            scanf("%s", name);
            enqueue(&priority, name);
        }

        else if(command == 's')
        {
            Client client;

            if(!queue_is_empty(&priority) &&
               priority_count < 3)
            {
                dequeue(&priority, &client);

                strcpy(
                    attended[total_attended],
                    client.name
                );

                total_attended++;

                priority_count++;
            }
            else
            {
                if(!queue_is_empty(&general))
                {
                    dequeue(&general, &client);

                    strcpy(
                        attended[total_attended],
                        client.name
                    );

                    total_attended++;

                    priority_count = 0;
                }
                else if(!queue_is_empty(&priority))
                {
                    dequeue(&priority, &client);

                    strcpy(
                        attended[total_attended],
                        client.name
                    );

                    total_attended++;

                    priority_count++;
                }
            }
        }
    }

    for(int i = 0; i < total_attended; i++)
    {
        printf("%s\n", attended[i]);
    }

    return 0;
}