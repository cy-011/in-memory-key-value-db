#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include "commands.h"

size_t get_Bucket_Index (const char *key, size_t bucket_count) {
    size_t hash = 0;

    for (size_t i = 0; key[i] != '\0'; i++) {
       hash = hash * 31 + (unsigned char)key[i];
    }

    return hash % bucket_count;
}

void handle_set(Pair **buckets, int *pair_count, size_t bucket_count, const char *key, const char *value){

    // Reject keys or values that are too long for a Pair.
    if (strlen(key) >= 50 || strlen(value) >= 50) {
        printf("Key or value is too long.\n");
        return;

    } else {
        
        // Use the key's hash to select the bucket to search.
        size_t index = get_Bucket_Index(key, bucket_count);
        Pair *current = buckets[index];

        while (current != NULL) {
            if (strcmp(current->key, key) == 0) {
                strcpy(current->value, value);
                printf("Updates.\n");
                return;
            }
            current = current->next;
         }

         // Create a new pair if the key was not found.
         Pair *new_pair = malloc(sizeof *new_pair);
         if (new_pair == NULL) {
            printf("Could not allocate memory.\n");
            return;
         }

        strcpy(new_pair->key, key);
        strcpy(new_pair->value, value);

        // Link the new pair to the front of its bucket.
        new_pair->next = buckets[index];
        buckets[index] = new_pair;
        (*pair_count)++;
        printf("Saved.\n");
    }
}


void handle_get(Pair *const buckets[], size_t bucket_count, const char *key){

    // Use the key's hash to select the bucket to search.
    size_t index = get_Bucket_Index(key, bucket_count);

    // Start at the first pair in that bucket.
    Pair *current = buckets[index];

    // Check each pair in the bucket for a matching key.
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            printf("%s\n", current->value);
            return;
        }
        // Move to the next pair in the bucket.
        current = current->next;
    }
    printf("Key not found.\n");
}

void handle_delete(Pair *buckets[], int *pair_count, size_t bucket_count, const char *key){
    
    // Use the key's hash to select the bucket to search.
    size_t index = get_Bucket_Index(key, bucket_count);

    // Point to the link that leads to the current pair.
    Pair **pair_link = &buckets[index];

    // Search the bucket's linked list for the key.
    while(*pair_link != NULL) {
        if (strcmp((*pair_link)->key, key) == 0) {

            // Unlink and free the matching pair.
            Pair *to_delete = *pair_link;
            *pair_link = to_delete->next;
            free(to_delete);

            // Update the number of stored pairs.
            (*pair_count)--;
            printf("Deleted.\n");
            return;
        }

        // Continue with the link to the next pair.
        pair_link = &(*pair_link)->next;
    }

    printf("Key not found.\n");
}

void handle_keys(Pair *buckets[], size_t bucket_count) {
    for (size_t i = 0; i < bucket_count; i++) {
        Pair *current = buckets[i];

        // Print every key in the bucket's linked list.
        while (current != NULL) {
            printf("%s\n", current->key);

            // Move to the next pair in this bucket.
            current = current->next;
        }
    }
}

void handle_count(int pair_count){
    printf("%d\n", pair_count);
}