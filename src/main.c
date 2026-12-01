#include <stdio.h>
#include <string.h>
#define MAX_PAIRS 100

typedef struct {
    char key[50];
    char value[50];
} Pair;

int main(){
        char input[100];
        Pair pairs[MAX_PAIRS];
        int pair_count = 0;

        while(1){
            printf("minidb >>> ");

            if (fgets(input, sizeof input, stdin) == NULL){
                    break;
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
                } else if (pair_count >= MAX_PAIRS) {
                    printf("Database is full.\n");
                } else if (strlen(key) >= sizeof pairs[0].key || 
                           strlen(value) >= sizeof pairs[0].value) {
                    printf("Key or value is too long.\n");
                } else {
                   int found = 0;

                   // If the key already exists, replace its value.
                   for (int i = 0; i < pair_count; i++) {
                        if (strcmp(pairs[i].key, key) == 0) {
                            strcpy(pairs[i].value, value);
                            found = 1;
                            printf("Updates.\n");
                            break;
                        }
                    }

                   // Add a new pair only if the key was not found 
                   if (!found) {
                        if (pair_count >= MAX_PAIRS) {
                        printf("Database is full.\n");
                        } else {
                            strcpy(pairs[pair_count].key, key);
                            strcpy(pairs[pair_count].value, value);
                            pair_count++;
                            printf("Saved.\n");
                        }
                    }
                }
            
            // GET: Show the value stored under a key.
            } else if (strcmp(command, "GET") == 0) {
                char *key = strtok(NULL, " ");
                char *extra = strtok(NULL, " ");

                if (key == NULL || extra != NULL) {
                    printf("Usage: GET <key>\n");
                } else {
                    int found = 0;
                    // Check each stored pair, stopping when the key matches.
                    for (int i = 0; i < pair_count; i++) {
                        if (strcmp(pairs[i].key, key) == 0) {
                            printf("%s\n", pairs[i].value);
                            found = 1;
                            break;
                        }  
                    }
                    if (!found) {
                        printf("Key not found.\n");
                    }
                }

            // DELETE: Remove a key and its valus.
            } else if (strcmp(command, "DELETE") == 0) {
                char *key = strtok(NULL, " ");
                char *extra = strtok(NULL, " ");

                if (key == NULL || extra != NULL) {
                    printf("Usage: DELETE <KEY>\n");
                } else {
                    int found = 0;

                    for (int i = 0; i < pair_count; i++) {
                        if (strcmp(pairs[i].key, key) == 0) {
                            for (int j = i; j < pair_count -1; j++) {
                                pairs[j] = pairs[j + 1];
                            }

                            pair_count--;
                            found = 1;
                            printf("Deleted.\n");
                            break;
                        }
                    }

                    if (!found) {
                        printf("Key not found.\n");
                    }
                }

            // List all stored keys.
            } else if (strcmp(command, "KEYS") == 0) {
                for (int i = 0; i < pair_count; i++) {
                    printf("%s\n", pairs[i].key);                    
                }   

            // COUNT: Show how many pairs are stored.
            } else if (strcmp(command, "COUNT") == 0) {
                printf("%d\n", pair_count);

            } else {
                printf("Unknown command. Type HELP.\n");
            }
        }
        
        return 0;
}