#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

Entry table[MAX_CHARS];

static Node *root = NULL;

Node *create_node(char c, int freq)
{
    Node *node = malloc(sizeof(Node));

    node->character = c;
    node->frequency = freq;

    node->left = NULL;
    node->right = NULL;

    return node;
}

void add_frequency(char character, int frequency)
{
    table[(unsigned char)character].character = character;
    table[(unsigned char)character].frequency = frequency;
}

void generate_codes(Node *node, char code[], int depth)
{
    if(node == NULL)
        return;

    if(node->left == NULL && node->right == NULL)
    {
        code[depth] = '\0';

        strcpy(
            table[(unsigned char)node->character].code,
            code
        );

        return;
    }

    code[depth] = '0';
    generate_codes(node->left, code, depth + 1);

    code[depth] = '1';
    generate_codes(node->right, code, depth + 1);
}

void calculate_huffman()
{
    Node *nodes[MAX_CHARS];
    int n = 0;

    for(int i = 0; i < MAX_CHARS; i++)
    {
        if(table[i].frequency > 0)
        {
            nodes[n++] =
                create_node(
                    table[i].character,
                    table[i].frequency
                );
        }
    }

    if(n == 0)
        return;

    while(n > 1)
    {
        int min1 = 0;
        int min2 = 1;

        if(nodes[min2]->frequency <
           nodes[min1]->frequency)
        {
            int temp = min1;
            min1 = min2;
            min2 = temp;
        }

        for(int i = 2; i < n; i++)
        {
            if(nodes[i]->frequency <
               nodes[min1]->frequency)
            {
                min2 = min1;
                min1 = i;
            }
            else if(
                nodes[i]->frequency <
                nodes[min2]->frequency)
            {
                min2 = i;
            }
        }

        Node *parent =
            create_node(
                '\0',
                nodes[min1]->frequency +
                nodes[min2]->frequency
            );

        parent->left = nodes[min1];
        parent->right = nodes[min2];

        if(min1 > min2)
        {
            int temp = min1;
            min1 = min2;
            min2 = temp;
        }

        nodes[min1] = parent;

        for(int i = min2; i < n - 1; i++)
        {
            nodes[i] = nodes[i + 1];
        }

        n--;

        for(int i = min1; i < n - 1; i++)
        {
            nodes[i] = nodes[i + 1];
        }

        n--;

        nodes[n++] = parent;
    }

    root = nodes[0];

    char code[MAX_CODE];

    generate_codes(root, code, 0);
}

void print_codes()
{
    for(int i = 0; i < MAX_CHARS; i++)
    {
        if(table[i].frequency > 0)
        {
            printf(
                "%c com frequencia %d codificado como %s\n",
                table[i].character,
                table[i].frequency,
                table[i].code
            );
        }
    }
}

void encode(char text[])
{
    char result[5000] = "";

    int original_bits;
    int compressed_bits;

    for(int i = 0; text[i] != '\0'; i++)
    {
        strcat(
            result,
            table[(unsigned char)text[i]].code
        );
    }

    printf("%s ", result);

    original_bits = strlen(text) * 8;

    compressed_bits = strlen(result);

    if(original_bits > 0)
    {
        double rate1;

        rate1 =
            (1.0 -
            ((double)compressed_bits /
            original_bits))
            * 100.0;

        int used_chars = 0;

        for(int i = 0; i < MAX_CHARS; i++)
        {
            if(table[i].frequency > 0)
                used_chars++;
        }

        int min_bits = 1;

        while((1 << min_bits) < used_chars)
        {
            min_bits++;
        }

        double rate2 =
            (1.0 -
            ((double)compressed_bits /
            (strlen(text) * min_bits)))
            * 100.0;

        printf("%.2lf%% %.2lf%%\n",
               rate1,
               rate2);
    }
}

void decode(char bits[])
{
    Node *current = root;

    for(int i = 0; bits[i] != '\0'; i++)
    {
        if(bits[i] == '0')
            current = current->left;
        else
            current = current->right;

        if(current->left == NULL &&
           current->right == NULL)
        {
            printf("%c", current->character);

            current = root;
        }
    }

    printf("\n");
}

void clear_table()
{
    for(int i = 0; i < MAX_CHARS; i++)
    {
        table[i].character = 0;
        table[i].frequency = 0;

        strcpy(table[i].code, "");
    }

    free_tree(root);

    root = NULL;
}

void free_tree(Node *root)
{
    if(root == NULL)
        return;

    free_tree(root->left);
    free_tree(root->right);

    free(root);
}