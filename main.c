/*Name: Vishwa K
Date: 22.11.25
Title: Inverted Search
Description: Inverted Search is a project that builds an index mapping 
             each unique word to the files in which it appears, enabling fast and 
             efficient text lookup across multiple documents.*/

#include <stdio.h>
#include <string.h>
#include "inverted_search.h"

int main() {
    int choice;
    char filename[100], word[50];

    while (1) {
        printf("\n------------- MENU -------------\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter input file: ");
                scanf("%s", filename);
                create_database(filename);
                break;

            case 2:
                display_database();
                break;

            case 3:
                printf("Enter word to search: ");
                scanf("%s", word);
                search_database(word);
                break;

            case 4:
                printf("Enter save filename (.txt): ");
                scanf("%s", filename);
                save_database(filename);
                break;

            case 5:
                printf("Enter backup file to update: ");
                scanf("%s", filename);
                update_database(filename);
                break;

            case 6:
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}
