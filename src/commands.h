#include <stdio.h>
#include <string.h>
#define MAX_PAIRS 100

typedef struct {
    char key[50];
    char value[50];
} Pair;

void handle_set(Pair **pairs, int *pair_count, int *capacity, const char *key, const char *value);

void handle_get(const Pair pairs[], int pair_count, const char *key);

void handle_delete(Pair pairs[], int *pair_count, const char *key);

void handle_keys(const Pair pairs[], int pair_count);

void handle_count(int pair_count);