//Header file for inverted search database implementation

#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100
#define WORD_MAX 64
#define FNAME_MAX 128

// File (sub) node
typedef struct FileNode {
    char filename[FNAME_MAX];
    int count;                  // w_count for that word in that file
    struct FileNode *next;     // next file node
} FileNode;

// Word (main) node
typedef struct WordNode {
    char word[WORD_MAX];
    FileNode *files;            // linked list of FileNode
    struct WordNode *next;      // collision chain in hash table
} WordNode;

extern WordNode *hash_table[TABLE_SIZE];


/* hash.c */
int hash_function(const char *word);
WordNode *create_word_node(const char *word);
FileNode *create_file_node(const char *filename);


/* create.c */
void create_database(const char *input_filename);
void add_word(const char *word, const char *filename);


/* display.c */
void display_database(void);


/* search.c */
void search_database(const char *word);


/* save.c */
void save_database(const char *savefile);


/* update.c */
void update_database(const char *backup_filename);


#endif // INVERTED_SEARCH_H