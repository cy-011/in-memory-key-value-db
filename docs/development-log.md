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
- BEgin Phase 7: REST API integration.