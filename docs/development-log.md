# Development Log

## 30 November 2026 - Project initialisation

### Completed 
- Created Github repository.
- Define project objectives and planned features.
- Established development roadmap.
- Created project documentation.

### Challenges
- Understanding database architecture.
- Understanding hashmaps and CRUD operations.

### What I Learned
- How to create and document a GitHub repository.
- The fundamentals of key-value databases.
- The purpose of CRUD operations.

### Next Steps
- Connect GitHub repository to VS Code.
- Design the high-level algorithm.
- Begin Phase 1: Basic database structure.

## 1 December 2026 — Initial Database Implementation

### Completed
- Implemented basic key-value database storage.
- Developed the command-line interface.
- Implemented CRUD operations.
- Implemented HELP, EXIT, KEYS and COUNT commands.
- Implemented basic input validation and error handling.
- Refractored SET, GET, DELETE, KEYS, and COUNT into functions in commands.c

### Testing
- Conducted 17 initial functionality tests.
- All 17 tests passed.
- Verified record creation, retrieval, updating and deletion.
- Verified handling of missing keys and invalid commands.
- After refractoring, manually verified SET, GET, COUNT, KEYS, DELETE, and EXIT in one run.
- Completed 29 Phase 3.7 boundary test covering invalid input, CRUD operations, key and value lengths, database capicity, and the input buffer.
- All 29 tests passed in the final run.
- The overlong-input test initially failed becasue one line was read as two commands. Fixed main,c to reject and discard whole line, then rerun the test successfully.

### Limitations
- Commands are case-sensitive.
- File persistence is not yet implemented.
- Boundary and memory-safety testing is still required.

### Next Steps
- Improve modularity and maintainability.
- Implement dynamic memory allocation.

## 2 December 2026 - Dynamic Memory Allocation

### Completed 
- Replace the fixed 100-pair array with a dymanically allocated array.
- Made SET grow the array when it reaches capacity.
- Added memory cleanup when MiniDB exirts.

### Testing
- Added 9 pairs, crossing the starting capacity of 4 and the next capacity of 8.
- Verified GET, update, DELETE, and COUNT after growth.
- Added 101 pairs and retrieve the 101st pair; all three Phase 4 verification tests passed.

### Next Steps
- Begin Phase 5: hashmap implementation.

## 3 December 2026 - Implement Hash Table

### Completed
- Replace the dynamic `Pair` array with a fixed-size array of bucket pointers and linked lists.
- Added a hash function to choose a bucket and link-list collission handling.
- Updated SET, GET, DELETE, and KEYS to work with buckets; COUNT uses `pair_count`.
- Added cleanup to free all pair nodes and the bucket array when MiniDB exits.

### Testing
- Basic commands, colliding keys (`a` and `i`), deleteing each key while confirming the other remains acessible, and exiting MiniDB.

### To-Note
- Resizing is not implemented. Table currently uses a fixed numbers of buckets.

### Next Steps
- Implement Resizing
- Begin Phase 6: File Persistence

## 3 December 2026 - File Persistence

### Completed
- Added `load_Database` to read key-value pairs from `minidb.txt` into the hash table at startup.
- Added `save_Database` to write all pairs to `minidb.txt` when MiniDB exits.
- Stored one key-valye pair perline, seperated by a space.

### Error Handling
- If the database file cannot be opened at startup, MiniDB starts with an empty table.
- If memory allocation fails while loading a pair, loading returns and error and closes the file.
- If the database file cannot be opened for saving, saving returns an error.

### Verification
- Set a key, exited, and restarted MiniDB; the key and value loaded correctly.
- Updated an existing key, exited, and restarted; the updated value loaded correctly.
- Deleted a key, exited, and restarted; the key remained absent and `COUNT` was `0`.

### Next Steps
- Begin Phase 7: REST API integration.

## 4 December 2026 — REST API Integration

### Completed
- Added CivetWeb and started the HTTP server on port `9090`.
- Added the `GET /key` handler to retrieve a stored value using the shared hash table.
- Added a reusable `find_value` operation for looking up a key.

### Verification
- Requested `/hello` with `curl` and received `Hello from MiniDB`.
- Tested `GET /key` with an existing key and received its value.
- Tested `GET /key` with a missing key and received HTTP `404`.

### Next Steps
- Add `PUT` and `DELETE` operations to the `/key` handler.
- Add `GET /keys` and `GET /count` routes.
- Test API changes for persistence after restarting MiniDB.

## 5 December 2026 — REST API Integration

### Completed
- Added `PUT /key` to add or update a pair using the HTTP request body.
- Added `DELETE /key` to remove a pair.
- Added `GET /keys` to list stored keys and `GET /count` to return the pair count.
- Added responses for missing keys, unsupported methods, and oversized PUT values.
- Updated the Phase 7 algorithm and verification notes.

### Verification
- Tested the API routes with `curl`: GET, PUT, DELETE, keys, and count.
- Confirmed a missing key returns HTTP `404`, a missing key parameter returns HTTP `400`, and an unsupported `POST` returns HTTP `405`.
- Confirmed an oversized PUT value returns HTTP `400`.
- Stored `fruit = mango` through HTTP PUT, exited and restarted MiniDB, then confirmed GET still returned `mango`.

### Next Steps
- Review the Phase 7 changes and continue with the next project phase.

## 5 December 2026 – Testing and Performance Evaluation

### Completed
- Tested core database operations: setting, getting, updating, deleting, listing keys, and counting pairs.
- Tested REST API routes for GET, PUT, DELETE, `/keys`, and `/count`.
- Checked error handling for a missing key parameter, an unsupported method, a missing key, and a value that was too long.
- Verified persistence by storing a value through the REST API, restarting MiniDB, and retrieving the value.
- Measured insert and lookup runs using generated commands for 100, 1,000, and 10,000 pairs.

### Results
- All recorded functional checks passed.
- MiniDB-reported total times were recorded in the Phase 8 measurements table. They include startup and shutdown time.
- Phase 8 is complete.