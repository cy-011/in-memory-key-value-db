#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>

#include "civetweb.h"
#include "api.h"

// GET logic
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
    
    // Handle requests that use the HTTP GET method.
    if (strcmp(request->request_method, "GET") == 0) {

        // Look up the key; if found, send its value back to the client.
        if (find_value(*api->buckets, *api->bucket_count, key, value)) {
            mg_send_http_ok(conn, "text/plain", strlen(value));
            mg_write(conn, value, strlen(value));
            return 200;
        }

        // Tell the client the requested key is not stored in MiniDB.
        mg_send_http_error(conn, 404, "Key not found\n");
        return 404;

    // Handle requests that use the HTTP PUT method.
    } else if (strcmp(request->request_method, "PUT") == 0) {

        // Read the PUT value from the HTTP request body.
        long long body_length = request->content_length;

        // Reject a missing value or one too large for the value buffer.
        if (body_length < 0 || body_length >= (long long) sizeof(value)) {
            mg_send_http_error(conn, 400, "Missing or too-long value\n");
            return 400;
        }

        // Read the body bytes into the value buffer.
        int bytes_read = mg_read(conn, value, (size_t) body_length);

        // Reject the request if the full body could not be read.
        if (bytes_read != body_length) {
            mg_send_http_error(conn, 400, "Could not read request body\n");
            return 400;
        }
        // Add a string terminator so value can be used as a C string.
        value[bytes_read] = '\0';

        // Add the key-value pair to the shared MiniDB table.
        handle_set(api->buckets, api->pair_count, api->bucket_count, key, value);

            // Tell the client the PUT succeeded.
            mg_send_http_ok(conn, "text/plain", 2);
            mg_write(conn, "OK", 2);
            return 200;
    
    // Handle requests that use the HTTP DELETE method.
    } else if (strcmp(request->request_method, "DELETE") == 0) {

        // Remove the key-value pair from the shared MiniDB table.
        handle_delete(*api->buckets, api->pair_count, *api->bucket_count, key);

            // Tell the client that the DELETE request completed.
            mg_send_http_ok(conn, "text/plain", 9);
            mg_write(conn, "Deleted.\n", 9);
            return 200;
     }
    
    mg_send_http_error(conn, 405, "Method not allowed\n");
    return 405;
}



void register_api_handlers(struct mg_context *server, ApiContext *api) {
    mg_set_request_handler(server, "/key", key_handler, api);
}