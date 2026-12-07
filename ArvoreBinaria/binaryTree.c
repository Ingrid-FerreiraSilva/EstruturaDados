#include <stdio.h>
#include <stdlib.h>
#include "binaryTree.h"

int validate_expression(char expression[])
{
    int count = 0;

    for(int i = 0; expression[i] != '\0'; i++)
    {
        if(expression[i] == '(')
            count++;

        else if(expression[i] == ')')
            count--;

        if(count < 0)
            return 0;
    }

    return count == 0;
}

Node *create_tree(char expression[], int *pos)
{
    if(expression[*pos] != '(')
        return NULL;

    (*pos)++;

    if(expression[*pos] == ')')
    {
        (*pos)++;
        return NULL;
    }

    Node *node = malloc(sizeof(Node));

    node->value = expression[*pos];
    node->left = NULL;
    node->right = NULL;

    (*pos)++;

    if(expression[*pos] == ',')
        (*pos)++;

    node->left = create_tree(expression, pos);

    if(expression[*pos] == ',')
        (*pos)++;

    node->right = create_tree(expression, pos);

    if(expression[*pos] == ')')
        (*pos)++;

    return node;
}

void preorder(Node *root)
{
    if(root == NULL)
        return;

    printf("%c ", root->value);

    preorder(root->left);
    preorder(root->right);
}

void inorder(Node *root)
{
    if(root == NULL)
        return;

    inorder(root->left);

    printf("%c ", root->value);

    inorder(root->right);
}

void postorder(Node *root)
{
    if(root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);

    printf("%c ", root->value);
}

Node *find_node(Node *root, char value)
{
    Node *result;

    if(root == NULL)
        return NULL;

    if(root->value == value)
        return root;

    result = find_node(root->left, value);

    if(result != NULL)
        return result;

    return find_node(root->right, value);
}

int height(Node *root)
{
    int left_height;
    int right_height;

    if(root == NULL)
        return -1;

    left_height = height(root->left);
    right_height = height(root->right);

    if(left_height > right_height)
        return left_height + 1;

    return right_height + 1;
}

void print_tree(Node *root, int level)
{
    if(root == NULL)
        return;

    print_tree(root->right, level + 1);

    for(int i = 0; i < level; i++)
    {
        printf("   ");
    }

    printf("%c\n", root->value);

    print_tree(root->left, level + 1);
}

void free_tree(Node *root)
{
    if(root == NULL)
        return;

    free_tree(root->left);
    free_tree(root->right);

    free(root);
}