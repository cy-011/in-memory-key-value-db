#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include "commands.h"

int load_Database(const char *filename, Pair ***buckets_ptr, int *pair_count, size_t *bucket_count_ptr) {
    
    // Open the database file for reading
    FILE *file = fopen(filename, "r");
    char key[50];
    char value[50];

    // If the file cannot be opened, start with empty table
    if (file == NULL) {
        return 0;
    }

    // Read each key-value pair from the file.
    while (fscanf(file, "%49s %49s", key, value) == 2) {

        // Use the key's hash to select the bucket to search.
        size_t index = get_Bucket_Index(key, *bucket_count_ptr);
        Pair *current = (*buckets_ptr)[index];
        int found = 0;

        while (current != NULL) {
            if (strcmp(current->key, key) == 0) {
                strcpy(current->value, value);
                found = 1;
                break;
            }
            current = current->next;
        }

        if (found) {
            continue;
        }
        
        // Resize the table when the number of pairs reaches the bucket count.
        if((size_t)*pair_count >= *bucket_count_ptr) {
            if(!resize_Buckets(buckets_ptr, bucket_count_ptr)) {
                printf("Could not resize table.\n");
                fclose(file);
                return -1;
            }
            // Bucket count changed, recalculate this key's bucket.
            index = get_Bucket_Index(key, *bucket_count_ptr);
        }

        // Create a new pair if the key was not found.
        Pair *new_pair = malloc(sizeof *new_pair);
        if (new_pair == NULL) {
            printf("Could not allocate memory.\n");
            fclose(file);
            return -1;
        }

        strcpy(new_pair->key, key);
        strcpy(new_pair->value, value);

        // Link the new pair to the front of its bucket.
        new_pair->next = (*buckets_ptr)[index];
        (*buckets_ptr)[index] = new_pair;
        (*pair_count)++;
        
    }

    fclose(file);
    return 0;
}

int save_Database(const char *filename, Pair **buckets, size_t bucket_count) {

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Could not open file %s for writing.\n", filename);
        return -1;
    }

    for (size_t i = 0; i < bucket_count; i++) {
        Pair *current = buckets[i];

        while (current != NULL) {
            fprintf(file, "%s %s\n", current->key, current->value);
            current = current->next;
        }
    }

    fclose(file);
    return 0;
}

size_t get_Bucket_Index (const char *key, size_t bucket_count) {
    size_t hash = 0;

    for (size_t i = 0; key[i] != '\0'; i++) {
       hash = hash * 31 + (unsigned char)key[i];
    }

    return hash % bucket_count;
}

static int resize_Buckets(Pair ***buckets_ptr, size_t *bucket_count_ptr) {

    // Double the bucket count for the larger table.
    size_t old_count = *bucket_count_ptr;
    size_t new_count = old_count * 2;

    // Allocate a new bucket array with zll bucket pointers set to NULL.
    Pair **new_buckets = calloc(new_count, sizeof *new_buckets);

    if (new_buckets == NULL) {
        return 0;
    }

    // Rehash every existing pair into the new bucket array.
    for (size_t i = 0; i < old_count; i++) {
        Pair *current = (*buckets_ptr)[i];

        while (current != NULL) {
            // Save the next pair before changing this pair's link.
            Pair *next = current->next;

            // Find this pair's bucket in the larger table.
            size_t new_index = get_Bucket_Index(current->key, new_count);

            // Link the pair into the new bucket.
            current->next = new_buckets[new_index];
            new_buckets[new_index] = current;

            current = next;
        }
    }

    free(*buckets_ptr);
    *buckets_ptr = new_buckets;
    *bucket_count_ptr = new_count;

    return 1;
}

void handle_set(Pair ***buckets_ptr, int *pair_count, size_t *bucket_count_ptr, const char *key, const char *value){

    // Reject keys or values that are too long for a Pair.
    if (strlen(key) >= 50 || strlen(value) >= 50) {
        printf("Key or value is too long.\n");
        return;

    } else {
        
        // Use the key's hash to select the bucket to search.
        size_t index = get_Bucket_Index(key, *bucket_count_ptr);
        Pair *current = (*buckets_ptr)[index];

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

        // Grow the table before adding a new pair if all buckets are occupied.
        if((size_t)*pair_count >= *bucket_count_ptr) {
            if(!resize_Buckets(buckets_ptr, bucket_count_ptr)) {
                printf("Could not resize table.\n");
                return;
            }
            // Bucket count changed, recalculate this key's bucket.
            index = get_Bucket_Index(key, *bucket_count_ptr);
        }

        strcpy(new_pair->key, key);
        strcpy(new_pair->value, value);

        // Link the new pair to the front of its bucket.
        new_pair->next = (*buckets_ptr)[index];
        (*buckets_ptr)[index] = new_pair;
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

int find_value(Pair **buckets, size_t bucket_count, const char *key, char *value_out) {

    size_t index = get_Bucket_Index(key, bucket_count);
    Pair *current = buckets[index];

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            strcpy(value_out, current->value);
            return 1; // found
        }
        current = current->next;
    }

    return 0; // not found
}

int 