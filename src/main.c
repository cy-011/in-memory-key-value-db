#include <stdio.h>
#include <string.h>
#include "commands.h"

int main(){
        char input[100];
        Pair pairs[MAX_PAIRS];
        int pair_count = 0;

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
                break;

            // SET: Add a new key and value, or update  an existing value.
            } else if (strcmp(command, "SET") == 0){ 
                char *key = strtok(NULL, " ");
                char *value = strtok(NULL, " ");
                char *extra = strtok(NULL, " ");

                if (key == NULL || value == NULL || extra != NULL){
                        printf("Usage: SET <key> <value>\n");
                } else {
                    handle_set(pairs, &pair_count, key, value);
                }
            
            // GET: Show the value stored under a key.
            } else if (strcmp(command, "GET") == 0) {
                char *key = strtok(NULL, " ");
                char *extra = strtok(NULL, " ");

                if (key == NULL || extra != NULL) {
                    printf("Usage: GET <key>\n");
                } else {
                    handle_get(pairs, pair_count, key);
                }

            // DELETE: Remove a key and its valus.
            } else if (strcmp(command, "DELETE") == 0) {
                char *key = strtok(NULL, " ");
                char *extra = strtok(NULL, " ");

                if (key == NULL || extra != NULL) {
                    printf("Usage: DELETE <KEY>\n");
                } else {
                    handle_delete(pairs, &pair_count, key);
                }

            // List all stored keys.
            } else if (strcmp(command, "KEYS") == 0) {
                handle_keys(pairs, pair_count);  

            // COUNT: Show how many pairs are stored.
            } else if (strcmp(command, "COUNT") == 0) {
                handle_count(pair_count);

            } else {
                printf("Unknown command. Type HELP.\n");
            }
        }
        
        return 0;
}