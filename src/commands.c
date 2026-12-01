#include <stdio.h>
#include <string.h>
#include "commands.h"

void handle_set(Pair pairs[], int *pair_count, const char *key, const char *value){
   if (strlen(key) >= sizeof pairs[0].key || 
       strlen(value) >= sizeof pairs[0].value) {
            printf("Key or value is too long.\n");
    } else {
        int found = 0;

        // If the key already exists, replace its value.
        for (int i = 0; i < *pair_count; i++) {
            if (strcmp(pairs[i].key, key) == 0) {
                strcpy(pairs[i].value, value);
                found = 1;
                printf("Updates.\n");
                break;
            }
        }

        // Add a new pair only if the key was not found 
        if (!found) {
            if (*pair_count >= MAX_PAIRS) {
                printf("Database is full.\n");
            } else {
                strcpy(pairs[*pair_count].key, key);
                strcpy(pairs[*pair_count].value, value);
                (*pair_count)++;
                printf("Saved.\n");
            }
        }
    }
}

void handle_get(const Pair pairs[], int pair_count, const char *key){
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

void handle_delete(Pair pairs[], int *pair_count, const char *key){
    int found = 0;

    for (int i = 0; i < *pair_count; i++) {
        if (strcmp(pairs[i].key, key) == 0) {
            for (int j = i; j < *pair_count -1; j++) {
                pairs[j] = pairs[j + 1];
            }

            (*pair_count)--;
            found = 1;
            printf("Deleted.\n");
            break;
        }
    }

    if (!found) {
        printf("Key not found.\n");
    }
}

void handle_keys(const Pair pairs[], int pair_count){
    for (int i = 0; i < pair_count; i++) {
        printf("%s\n", pairs[i].key);                    
    }   
}

void handle_count(int pair_count){
    printf("%d\n", pair_count);
}