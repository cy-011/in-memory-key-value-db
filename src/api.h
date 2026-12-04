#ifndef API_H
#define API_H

#include <stdio.h>
#include <string.h>
#include <stddef.h>

#include "commands.h"
#include "civetweb.h"

typedef struct {
    Pair ***buckets;
    size_t *bucket_count;
    int *pair_count;
} ApiContext;

void register_api_handlers(struct mg_context *server, ApiContext *api);
static int keys_handler(struct mg_connection *conn, void *data);

#endif