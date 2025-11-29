//Program to search for a word in the inverted search database
#include "inverted_search.h"

void search_database(const char *word)
{
    if (!word)
        return;

    char wclean[WORD_MAX];

    /* sanitize: lowercase + alnum */
    int j = 0;
    for (int i = 0; word[i] != '\0' && j < WORD_MAX - 1; ++i) 
    {
        char c = word[i];
        if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))  // alnum
        {
            wclean[j++] = c;  // copy as is  
        } 
        else if (c >= 'A' && c <= 'Z')  // uppercase to lowercase
        {
            wclean[j++] = (char)(c - 'A' + 'a'); // convert to lowercase
        }
    }

    wclean[j] = '\0';

    if (wclean[0] == '\0') 
    {
        printf("Search: invalid word\n");
        return;
    }

    int idx = hash_function(wclean);
    WordNode *temp = hash_table[idx];

    while (temp) 
    {
        if (strcmp(temp->word, wclean) == 0) 
        {
            /* found — count files */
            int f_count = 0;
            FileNode *f = temp->files;

            while (f) 
            { 
                f_count++; 
                f = f->next; 
            }

            printf("Word '%s' found at index %d; file count = %d\n",
                   wclean, idx, f_count);

            f = temp->files;
            while (f) 
            {
                printf("  - %s : %d\n", f->filename, f->count);
                f = f->next;
            }

            return;
        }

        temp = temp->next;
    }

    printf("Word '%s' NOT FOUND!\n", wclean);
}
