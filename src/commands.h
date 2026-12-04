#ifndef COMMANDS_H
#define COMMANDS_H

#include <stdio.h>
#include <string.h>
#define MAX_PAIRS 100

typedef struct Pair {
    char key[50];
    char value[50];
    struct Pair *next;
} Pair;

int load_Database(const char *filename, Pair ***buckets_ptr, int *pair_count, size_t *bucket_count_ptr);

int save_Database(const char *filename, Pair **buckets, size_t bucket_count);

size_t get_Bucket_Index (const char *key, size_t bucket_count);

static int resize_Buckets(Pair ***buckets_ptr, size_t *bucket_count_ptr);

void handle_set(Pair ***buckets_ptr, int *pair_count, size_t *bucket_count_ptr, const char *key, const char *value);

void handle_get(Pair *const buckets[], size_t bucket_count, const char *key);

void handle_delete(Pair *buckets[], int *pair_count, size_t bucket_count, const char *key);

void handle_keys(Pair *bucket[], size_t bucket_count);

void handle_count(int pair_count);

int find_value(Pair **buckets, size_t bucket_count, const char *key, char *value_out);

#endif