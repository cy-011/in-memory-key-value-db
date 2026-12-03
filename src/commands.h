#include <stdio.h>
#include <string.h>
#define MAX_PAIRS 100

typedef struct Pair {
    char key[50];
    char value[50];
    struct Pair *next;
} Pair;

void handle_set(Pair **buckets, int *pair_count, size_t bucket_count, const char *key, const char *value);

void handle_get(Pair *const buckets[], size_t bucket_count, const char *key);

void handle_delete(Pair *buckets[], int *pair_count, size_t bucket_count, const char *key);

void handle_keys(Pair *bucket[], size_t bucket_count);

void handle_count(int pair_count);