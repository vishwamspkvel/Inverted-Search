//Program to display the contents of the inverted search database

#include "inverted_search.h"
void display_database(void) 
{
    printf("\n----- DATABASE CONTENT -----\n");

    for (int i = 0; i < TABLE_SIZE; ++i) {
        WordNode *w = hash_table[i]; // head of word list

        while (w) {
            printf("%s -> ", w->word);

            FileNode *f = w->files;  // head of file list
            int fcount = 0;

            while (f) {
                printf("[%s : %d] ", f->filename, f->count);  // display filename and count
                f = f->next;  // next file node
                fcount++;
            }

            printf("(files: %d)\n", fcount);

            w = w->next;
        }
    }
}
