#ifndef HUFFMAN_H
#define HUFFMAN_H

#define MAX_CHARS 256
#define MAX_CODE 100

typedef struct node
{
    char character;
    int frequency;

    struct node *left;
    struct node *right;

} Node;

typedef struct
{
    char character;
    int frequency;
    char code[MAX_CODE];

} Entry;

extern Entry table[MAX_CHARS];

void add_frequency(char character, int frequency);

void calculate_huffman();

void print_codes();

void encode(char text[]);

void decode(char bits[]);

void clear_table();

void free_tree(Node *root);

#endif