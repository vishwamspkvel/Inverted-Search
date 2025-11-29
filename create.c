//Program to create an inverted search database from an input file

#include "inverted_search.h"

static void sanitize_word(char *out, const char *in) 
{
    // copy letters/digits only, convert to lowercase
    int j = 0;
    for (int i = 0; in[i] != '\0' && j < WORD_MAX - 1; ++i) { 
        char c = in[i];

        if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            out[j++] = c;
        } 
        else if (c >= 'A' && c <= 'Z') {
            out[j++] = (char)(c - 'A' + 'a'); 
        }
    }
    out[j] = '\0';
}

void add_word(const char *word, const char *filename) 
{
    if (!word || word[0] == '\0')
        return;

    char wclean[WORD_MAX];
    sanitize_word(wclean, word);

    if (wclean[0] == '\0')
        return;

    int idx = hash_function(wclean);    // get hash index
    WordNode *wn = hash_table[idx];     

    // Search for word node
    while (wn) {
        if (strcmp(wn->word, wclean) == 0) 
            break;
        wn = wn->next;
    }

    // Word not found → create new word node
    if (!wn) {
        wn = create_word_node(wclean); 
        wn->next = hash_table[idx];  
        hash_table[idx] = wn;

        // create first file node
        FileNode *fn = create_file_node(filename);
        wn->files = fn;
        return;
    }

    // Word exists → search for file node
    FileNode *fn = wn->files;
    while (fn) {
        if (strcmp(fn->filename, filename) == 0) {
            fn->count++;  
            return;
        }
        fn = fn->next;
    }

    // File not present → insert new file node at head
    FileNode *newf = create_file_node(filename); // create new file node
    newf->next = wn->files;     // insert at head
    wn->files = newf;           // update head pointer
}

void create_database(const char *input_filename) 
{
    if (!input_filename) {
        printf("create_database: invalid filename\n");
        return;
    }

    FILE *fp = fopen(input_filename, "r");  
    if (!fp) {
        printf("Cannot open %s\n", input_filename);
        return;
    }

    char word[WORD_MAX];

    while (fscanf(fp, "%s", word) != EOF) {   //read word by word
        add_word(word, input_filename);
    }

    fclose(fp);
    printf("Database created successfully from %s\n", input_filename);
}