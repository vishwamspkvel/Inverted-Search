//Program to implement hash table functions for inverted search

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inverted_search.h"

/* Global hash table */
WordNode *hash_table[TABLE_SIZE] = { NULL };

/* ---------------------------------------------------------
 * Hash Function
 * --------------------------------------------------------- */
int hash_function(const char *word)
{
    unsigned long h = 5381;
    int c;

    while ((c = *word++))
        h = ((h << 5) + h) + c;  /* h * 33 + c */

    return (int)(h % TABLE_SIZE);
}

/* ---------------------------------------------------------
 * Create a Word Node
 * --------------------------------------------------------- */
WordNode *create_word_node(const char *word)
{
    WordNode *node = (WordNode *)malloc(sizeof(WordNode));
    if (!node)
        return NULL;

    strncpy(node->word, word, WORD_MAX - 1);
    node->word[WORD_MAX - 1] = '\0';

    node->files = NULL;
    node->next = NULL;

    return node;
}

/* ---------------------------------------------------------
 * Create a File Node
 * --------------------------------------------------------- */
FileNode *create_file_node(const char *filename)
{
    FileNode *node = (FileNode *)malloc(sizeof(FileNode));
    if (!node)
        return NULL;

    strncpy(node->filename, filename, FNAME_MAX - 1);
    node->filename[FNAME_MAX - 1] = '\0';

    node->count = 1;
    node->next = NULL;

    return node;
}
