#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef struct node
{
    char value;
    struct node *left;
    struct node *right;
} Node;

typedef struct
{
    Node *root;
} t_binary_tree;

Node *create_tree(char expression[], int *pos);

void preorder(Node *root);
void inorder(Node *root);
void postorder(Node *root);

Node *find_node(Node *root, char value);

int height(Node *root);
void print_tree(Node *root, int level);
int validate_expression(char expression[]);
void free_tree(Node *root);

#endif