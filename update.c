//Program to update the inverted search database from a backup file

#include "inverted_search.h"

void update_database(const char *backup_filename)
{
    /* ---------- VALIDATION ---------- */
    if (!backup_filename || strlen(backup_filename) == 0)
    {
        printf("Error: filename is empty!\n");
        return;
    }

    /* must end with .txt */
    const char *ext = strrchr(backup_filename, '.');
    if (!ext || strcmp(ext, ".txt") != 0)
    {
        printf("Error: backup file must have .txt extension!\n");
        return;
    }

    FILE *fp = fopen(backup_filename, "r");
    if (!fp)
    {
        printf("Error: cannot open %s\n", backup_filename);
        return;
    }

    char line[1024];

    /* ---------- READ BACKUP FILE LINE BY LINE ---------- */
    while (fgets(line, sizeof(line), fp))
    {
        char *s = line;

        /* Skip whitespace */
        while (*s == ' ' || *s == '\t' || *s == '\n')
            s++;

        /* Valid line must start with '#' */
        if (*s != '#')
            continue;

        /* Find last '#' (end marker) */
        char *endhash = strrchr(s, '#');
        if (!endhash)
            continue;

        *endhash = '\0';  /* terminate before last '#' */

        /* Format:
           #index;word;fcount;fname;count;fname;count...
        */

        /* Skip leading '#' */
        char *token = strtok(s + 1, ";");
        if (!token)
            continue;

        /* token = index (we ignore it here) */
        // int index = atoi(token);

        /* token = word */
        token = strtok(NULL, ";");
        if (!token)
            continue;

        char word[WORD_MAX];
        strncpy(word, token, WORD_MAX - 1);
        word[WORD_MAX - 1] = '\0';

        /* token = file_count */
        token = strtok(NULL, ";");
        if (!token)
            continue;

        int fcount = atoi(token);

        /* ---------- MERGE INTO HASH TABLE ---------- */

        /* check if word exists */
        int h = hash_function(word);
        WordNode *wn = hash_table[h];

        while (wn && strcmp(wn->word, word) != 0)
            wn = wn->next;

        if (!wn)
        {
            wn = create_word_node(word);
            wn->next = hash_table[h];
            hash_table[h] = wn;
        }

        /* ---------- PROCESS fcount FILE ENTRIES ---------- */
        for (int i = 0; i < fcount; ++i)
        {
            /* filename */
            token = strtok(NULL, ";");
            if (!token)
                break;

            char fname[FNAME_MAX];
            strncpy(fname, token, FNAME_MAX - 1);
            fname[FNAME_MAX - 1] = '\0';

            /* word count */
            token = strtok(NULL, ";");
            if (!token)
                break;

            int wcount = atoi(token);

            /* merge file node */
            FileNode *fn = wn->files;

            while (fn && strcmp(fn->filename, fname) != 0)
                fn = fn->next;

            if (!fn)
            {
                fn = create_file_node(fname);
                fn->next = wn->files;
                wn->files = fn;
            }

            fn->count = wcount;
        }
    }

    fclose(fp);
    printf("Database updated from backup file %s\n", backup_filename);
}
