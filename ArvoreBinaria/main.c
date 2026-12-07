#include <stdio.h>
#include <string.h>
#include "binaryTree.h"

int main()
{
    t_binary_tree tree;

    tree.root = NULL;

    char command[500];

    while(1)
    {
        fgets(command, sizeof(command), stdin);

        if(strncmp(command, "create", 6) == 0)
        {
            char expression[500];
            int pos = 0;

            sscanf(command + 7, "%[^\n]", expression);

            if(!validate_expression(expression))
            {
                printf("invalid\n");
                continue;
            }

            if(tree.root != NULL)
                free_tree(tree.root);

            tree.root = create_tree(expression, &pos);

            if(tree.root == NULL)
                printf("invalid\n");
        }

        else if(strncmp(command, "print", 5) == 0)
        {
            print_tree(tree.root, 0);
        }

        else if(strncmp(command, "pre", 3) == 0)
        {
            preorder(tree.root);
            printf("\n");
        }

        else if(strncmp(command, "in", 2) == 0)
        {
            inorder(tree.root);
            printf("\n");
        }

        else if(strncmp(command, "post", 4) == 0)
        {
            postorder(tree.root);
            printf("\n");
        }

        else if(strncmp(command, "height", 6) == 0)
        {
            char value;
            Node *node;

            sscanf(command + 7, " %c", &value);

            node = find_node(tree.root, value);

            if(node != NULL)
                printf("%d\n", height(node));
            else
                printf("node not found\n");
        }

        else if(strncmp(command, "exit", 4) == 0)
        {
            break;
        }
    }

    free_tree(tree.root);

    return 0;
}