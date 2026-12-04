#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>

#include "civetweb.h"
#include "api.h"

// "GET /key" 
static int key_handler(struct mg_connection *conn, void *data) {

    // Get the shared MiniDB table and make buffers for the requested key and its value.
    ApiContext *api = data;
    char key[50];
    char value[50];

    // Read the query string from the HTTP request.
    const struct mg_request_info *request = mg_get_request_info(conn);
    const char *query = request->query_string;

    // Reject the request if it does not contain a valid key parameter.
    if (query == NULL || 
        mg_get_var(query, strlen(query), "key", key, sizeof(key)) < 0) {
        mg_send_http_error(conn, 400, "Missing or invalid key\n");
        return 400;
    }

    // Look up the key; if found, send its value back to the client.
    if (find_value(*api->buckets, *api->bucket_count, key, value)) {
        mg_send_http_ok(conn, "text/plain", strlen(value));
        mg_write(conn, value, strlen(value));
        return 200;
    }

    // Tell the client the requested key is not stored in MiniDB.
    mg_send_http_error(conn, 404, "Key not found\n");
    return 404;
}

void register_api_handlers(struct mg_context *server, ApiContext *api) {
    mg_set_request_handler(server, "/key", key_handler, api);
}