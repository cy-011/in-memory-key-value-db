#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include "commands.h"

#define DATABASE_FILE "minidb.txt"

int main(){
    char input[100];
    size_t bucket_count = 8;
    int pair_count = 0; 
    Pair **buckets = calloc(bucket_count, sizeof *buckets);

    if (buckets == NULL) {
        printf("Could not allocate memory.\n");
        return 1;
    }

    // Load saved pairs into the hash table before starting the command loop.
    if (load_Database(DATABASE_FILE, &buckets, &pair_count, &bucket_count) != 0) {
        printf("Could not load database.\n");
        free(buckets);
        return 1;
    }

    while(1){
        printf("minidb >>> ");

        if (fgets(input, sizeof input, stdin) == NULL){
            break;
        }
            
        // Reject an overlong input line and discard its remaining characters.
        if (strchr(input, '\n') == NULL && strlen(input) == sizeof input -1 ) {
            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
                
            printf("Input too long.\n");
            continue;
        }
            
        input[strcspn(input, "\n")] = '\0'; // Remove newline (String complement span)

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue; // No command entered, prompt again
        }

        // HELP: Show the available commands
        if (strcmp(command, "HELP") == 0){ 
            printf("Commands: HELP, EXIT, SET, GET, DELETE, KEYS, COUNT\n");

        // EXIT: Stop the program.
        } else if (strcmp(command, "EXIT") == 0){ 
            if (save_Database(DATABASE_FILE, &buckets, &bucket_count) != 0) {
                printf("Could not save database.\n");
            }
            break;

        // SET: Add a new key and value, or update  an existing value.
        } else if (strcmp(command, "SET") == 0){ 
            char *key = strtok(NULL, " ");
            char *value = strtok(NULL, " ");
            char *extra = strtok(NULL, " ");

            if (key == NULL || value == NULL || extra != NULL){
                printf("Usage: SET <key> <value>\n");
            } else {
                handle_set(&buckets, &pair_count, &bucket_count, key, value);          
            }
        // GET: Show the value stored under a key.
        } else if (strcmp(command, "GET") == 0) {
            char *key = strtok(NULL, " ");
            char *extra = strtok(NULL, " ");

            if (key == NULL || extra != NULL) {
                printf("Usage: GET <key>\n");
            } else {
                handle_get(buckets, bucket_count, key);
            }

        // DELETE: Remove a key and its valus.
        } else if (strcmp(command, "DELETE") == 0) {
            char *key = strtok(NULL, " ");
            char *extra = strtok(NULL, " ");

            if (key == NULL || extra != NULL) {
                printf("Usage: DELETE <KEY>\n");
            } else {
                handle_delete(buckets, &pair_count, bucket_count, key);
            }

        // List all stored keys.
        } else if (strcmp(command, "KEYS") == 0) {
            handle_keys(buckets, bucket_count);  

        // COUNT: Show how many pairs are stored.
        } else if (strcmp(command, "COUNT") == 0) {
            handle_count(pair_count);

        } else {
            printf("Unknown command. Type HELP.\n");
        }
    }
    
    // Memory Cleanup - free memory allocated for each `Pair`
    for (size_t i = 0; i < bucket_count; i++) {
        Pair *current = buckets[i];

        while (current != NULL) {
            Pair *next = current->next;
            free(current);
            current = next;
        }
    }

    free(buckets);
    return 0;
}