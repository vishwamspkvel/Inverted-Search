//Program to save the inverted search database to a file
#include "inverted_search.h"

static int has_txt_ext(const char *name)
{
    const char *p = strrchr(name, '.');
    if (!p)
        return 0;

    return (strcmp(p, ".txt") == 0);
}

void save_database(const char *savefile)
{
    if (!savefile)
    {
        printf("save_database: invalid filename\n");
        return;
    }

    if (!has_txt_ext(savefile))
    {
        printf("Error: filename must have .txt extension\n");
        return;
    }

    FILE *fp = fopen(savefile, "w");
    if (!fp)
    {
        printf("Cannot open %s for writing\n", savefile);
        return;
    }

    for (int i = 0; i < TABLE_SIZE; ++i)
    {
        WordNode *w = hash_table[i];

        while (w)
        {
            /* count how many files store this word */
            int fcount = 0;
            FileNode *f = w->files;

            while (f)
            {
                fcount++;
                f = f->next;
            }

            /* start record: #index;word;f_count */
            fprintf(fp, "#%d;%s;%d", i, w->word, fcount);

            /* append file info pairs ;filename;count */
            f = w->files;

            while (f)
            {
                fprintf(fp, ";%s;%d", f->filename, f->count); // append file info
                f = f->next;
            }

            fprintf(fp, "#\n"); // end of record
            w = w->next;
        }
    }

    fclose(fp);
    printf("Database saved to %s\n", savefile);
}
