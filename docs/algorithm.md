# Algorithm for MiniDB

## Phase 1: Basic database structure

### Objective
Establish a fixed-size database storage system using an array of structures.

### High-Level Algorithm
    START
        Define maximum database capicity as 100

        Define a structure named Pair
            Declare key with size 50
            Declare value with size of 50 
        END Structure

        Declare an array of 100 Pair structures
        set pair_count to 0
    END

### Expected Outcome
- Database storage is allocated.
- Maximum size is 100 key-value pairs.
- Initial record count is zero.

### Limitations
- Fixed database capicity of 100 records.
- keys and values are limited to 49 characters each.
- Data is stored temporarily in memory.
- Dynamic memory allocation is not implemented.

## Phase 2: Command-line interface (CLI)

### Objective
Develop a command-line interface that allows users to interac with the database through text commands.

### High-Level Algorithm
    START 
        Declare input array with size 100

        WHILE TRUE
            Display command prompt
            Read user input

            IF input cannot be read
                Terminate loop
            END IF

            Remove newline from input
            Retrieve the first word as the command

            IF no command is entered 
                Continue to next iteration

            ELSE IF command is HELP 
                Display available commands

            ELSE IF command is EXIT
                Terminate loop

            ELSE IF command is SET
                Perform DELETE operation

            ELSE IF command is GET 
                Perform GET operation

            ELSE IF command is KEYS
                Perform KEYS operation
            
            ELSE IF command is COUNT
                Perform COUNT operation
            
            ELSE 
                Display unknown command error
            END IF

        END WHILE
    END
   
### Expected Outcome
- Users can interact with the database through the terminal.
- Commands are identified and processed correctly.
- Empty input and known commands are handled.
- Users can terminate the program using EXIT.

### Limitations
- Commands are case-sensitive.
- Input buffer has a fixed capicity of 100 characters.
- Commands and arugments are seperated by spaces.

## Phase 3: CRUD operations

### Objective 
Implement database operations to manage stored key-value pairs.

### 3.1 SET Operation

#### Objective
Add a new key and value, or change the value of an existing key.

#### Input
- One key and one value: SET <key> <value>

#### Output
- Saved. - a new key and value were added.
- Updates. - an existing key's value was change.
- An error message - the input is invalid, too long, or the database is full.

#### High-Level Algorithm
    START 
        Read key, value and any extra argument from user input

        IF key or value is missing OR extra argument exists
            Display usage error
        
        ELSE IF database is full
            Display database full error
        
        ELSE IF key or value exceeds maximum length
             Display length error

        ELSE
            Set found to 0 

            FOR each stored key-value pair
                IF stored key matches input key
                    Replace existing value
                    Set found to 1
                    Display update confirmation
                    Terminate FOR loop
                END IF
            END FOR

            IF found equals 0
                IF database is full 
                    Display database full error
                ELSE
                    Store new key and value
                    Increment pair_count by 1
                    Display ave confirmation
                END IF
            END IF
        END IF
    END 

### 3.2 GET Operation

#### Objective
- Show the value stored under a key.

#### Input
- One key: GET <key>

#### Output
- The stored value, if the key exists.
- Key not found, if the key does not exist.
- Usage: GET <key>, if the input is missing a key or has extra words.

#### High-Level Algorithm
    START 
        Read key and any extra arugument from user input

        IF key is missing OR an extra argument exists
            Display usage error
        ELSE 
            Set found to 0

            FOR each stored key-value pair
                IF stored key matches input key
                    Display its value
                    Set found to 1
                    Terminate FOR loop
                END IF
            END FOR

            IF found equals 0
                Display "Key not found."
            END IF
        END IF
    END 

### 3.3 DELETE Operation

#### Objective
- Remove a key and its value from the database.

#### Input
- One key: DELETE <key>

#### Output
- Deleted. - the key and its value were removed.
- Key not found. - the key does not exist.
- Usage: DELETE <KEY> - the key is missing or extra words were entered.

#### High-Level Algorithm
    START
        Read key and any extra arugument from user input
        
        IF key is missing OR an extra argument exists
            Display usage error
        ELSE 
            Set found to 0

            FOR each stored key-value pair
                IF stored key matches input key
                    Shift all following pairs one position left
                    Decrease pair count by 1
                    Display "Deleted."
                    Terminate FOR loop
                END IF
            END FOR

            IF found equals 0
                Display "Key not found."
            END IF
        END IF
    END 

### 3.4 KEYS Operation

#### Objective
- Show all the keys stored in the database.

#### Input
- KEYS

#### Output
- Each stored key on a seperate line.
- Nothing is displayed if the database is empty.

#### High-Level Algorithm
    START 
        FOR each stored key-value pair
            Display its key
        END FOR
    END

### 3.5 COUNT Operation

#### Objective
- Show how many key-value pairs are stored in the database.

#### Input
- COUNT

#### Output
- The number of stored pairs, such as 3.
- 0 if the database is empty.

#### High-Level Algorithm
    START 
        Display the number of stored pairs
    END 

### Phase 3.6: Code Refactoring

#### Objective
- Seperate the database commands into smaller functions so the code is easier to read and maintain.

#### Changes made
- Move the SET, GET, DELETE, KEYS, and COUNT operations into functions in command.c.
- Added their declarations and the shared Pair defination to commands.h.
- Kept command input and argument checks in main.c.

#### Veficication
- Ran MiniDB and tested SET name Alice, GET name, COUNT, KEYS, and DELETE name.
- The commands displayed Saved., Alice, 1, name, and Deleted., respectively.
- Get name displayed Unknown command. Type HELP., showinf that command names are case-sensitive.
- EXIT closed the program.

### Phase 3.7: Boundary Testing

#### 1. Empty database and invalid input
| Test | Command or setup | Expected | Actual | Result |
|---|---|---|---|---|
| Count empty database | COUNT | 0 | 0 | Pass |
| List keys in empty database | KEYS | No keys printed | No keys printed | Pass |
| GET without a key | GET | `Usage: GET <key>` | `Usage: GET <key>` | Pass |
| DELETE without a key | DELETE | `Usage: DELETE <KEY>` | `Usage: DELETE <KEY>` | Pass |
| SET without a value | SET name | `Usage: SET <key> <value>` | `Usage: SET <key> <value>` | Pass |
| GET with an extra argument | GET name extra | `Usage: GET <key>` | `Usage: GET <key>` | Pass |
| SET with an extra argument | SET name Alice extra	| `Usage: SET <key> <value>` | `Usage: SET <key> <value>` | Pass |
| GET nonexistent key | GET missing | Key not found. | Key not found. | Pass |
| DELETE nonexistent key | DELETE missing | Key not found. | Key not found. | Pass |

#### 2. Add, update, and delete
| Test | Command or setup | Expected | Actual | Result |
|---|---|---|---|---| 
| Add a new key | SET name Alice | Saved. | Saved. | Pass |
| Retrieve a value | GET name | Alice | Alice | Pass |
| Count after adding | COUNT | 1 | 1 | Pass |
| Update an existing key | SET name Bob | Updates. | Updates. | Pass |
| Retrieve updated value | GET name | Bob | Bob | Pass |
| Count after updating | COUNT | 1 | 1 | Pass |
| Delete an existing key | DELETE name | Deleted. | Deleted. | Pass |
| Count after deleting | COUNT	| 0 | 0 | Pass |
| Retrieve deleted key | GET name | Key not found. | Key not found. | Pass |

#### 3. Length limits
| Test | Command or setup | Expected | Actual | Result |
|---|---|---|---|---| 
| Maximum valid key length (49-character key) | SET + 49 a character + x as the value | Saved. | Saved. | Pass |
| Key exceeds maximum length (50-character key) | SET + 50 b characters + x as the value |  Key or value is too long. | Key or value is too long. | Pass |
| Maximum valid value length (49-character value) | SET short + 49 c characters | Saved. | Saved. | Pass |
| Value exceeds maximum length (50-character value) | SET short + 50 d characters | Key or value is too long. | Key or value is too long. | Pass |
| Count after rejected SET commands | COUNT after the four SET commands | 2 | 2 | Pass |

#### 4. Full database
Added 100 different keys (`k1` to `k100`) before running these tests. 
| Test | Command or setup | Expected | Actual | Result |
|---|---|---|---|---| 
| Count at full capacity | COUNT | 100 | 100 | Pass |
| Add a key when full | SET k101 x | Database is full. | Database is full. | Pass |
| Update a key when full | SET k1 changed | Updates. | Updates. | Pass
| Retrieve updated value when full | GET k1 | changed | changed | Pass |
| Count after update when full | COUNT | 100 | 100 | Pass |

#### 5. Input buffer limit
| Test | Command or setup | Expected | Actual | Result |
|---|---|---|---|---| 
| Input longer than the 100-character buffer | SET with a 120-character key and x as the value, followed by COUNT | `Input too long.`; COUNT is `0` | `Input too long.`; COUNT was `0` | Pass |

The test initially failed because the long line was split into two commands. After fixing input handling in main.c, the same test passed.


## Phase 4: Dynamic memory allocation

### Objective
- Allow MiniDB to store a growing number of key-value pairs by allocating and expanding the `Pair` array as needed

### Data Structure Changes
- Replace fixed `Pair pairs[MAX_PAIRS]` array with a dynamic allocation `Pair *pairs`.
- Add a capacity variable to track how many pairs currently fit.
- Keep `pair_count` to track how many pairs are stored.
- Keep the `Pair` struct's `key[50]` an `value[50]`.
- `malloc` allocates the initial array, `realloc` grows when MiniDB needs more space.

### High-Level Algorithm

    INITIAL ALLOCATION (main.c) 
    START
        Set starting capacity to 4
        Set number of stored pairs to 0
        Allocate memory for 4 pairs

        IF allocation fails
            Display an error
            Stop the program
        END IF
    END
    
    GROW ARRAY WHEN ADDING A NEW KEY (handle_set in commands.c)
    START
        IF pair_count equals capacity
            Try to double the array's capacity
        
            IF resizing fails
                Display an error and do not add the pair
                Stop SET
            ELSE
                Use the resized array
                Update capacity to the new size
            END IF
        END IF
        Add the new pair
        Increase pair_count by 1
    END


### Memory Cleanup
    START
        CLEANUP (main.c)
        Free the pair array when command loop end
    END

### Verification
| Test | Expected | Actual | Result |
|---|---|---|---|
| Grow past starting capacity | Add 9 pairs; `COUNT` shows 9 | 9 pairs saved; `COUNT` showed 9 | Pass|
| Commands after growth | GET, update, and DELETE work; final `COUNT` is `8` | `v5`, `Updates.`, `changed`, `Deleted.`, then `8` | Pass |
| Grow beyond old 100-pair limit | `COUNT` shows `101`; `GET k101` shows `x` | `101`, `x` | Pass |


## Phase 5: Hashmap implementation

### Objective
- Use a hash table to store key-value pairs so MiniDB can find, add, update, and delete keys efficiently.

### Data Structure Changes
- Add `next` to structure name `Pair`. 
- Replace the growing `Pair` array with an array of bucke pointers, and keep a pair count.

    START
        Set number of buckets to 8
        Set number of stored pairs to 0

        Create an array of 8 bucket pointers

        IF creating the array fails 
            Display an error
            Stop the program
        END IF

        Set every bucket pointer to empty (NULL)

        When a pair is added 
            Find the bucket for the new key
            Use the new pair's pointer to link it to the pairs already in that bucket
            Increase the number of stored pairs by 1
    END


### Hash Function 
- Func name - get_Bucket_Index
- The hash function uses a kye to choose a bucket. 
- It calculates a number from the key's characters, then uses MOD to turn the number into a valid bucket index.
    
    START
        Set hash to 0
        FOR each character in the key
            Multiply hash by 31
            Add the character's numeric value
        END FOR

        Return hash MOD number of buckets
    END
        

### Collision Handling
- Different keys can map to the same bucket. 
- MiniDB stores those pairs in a linked list using each pair’s next pointer, then checks the keys in that list to find the right pair.

| Test | Expected | Actual | Result |
|---|---|---|---|
| Store and retrieve colliding keys | `SET a first` and `SET i second` both save; `GET a` returns `first`; `GET i` returns `second` | Both saved; each GET returned its matching value | Pass |
| Delete second key in collision chain | After storing both keys, `DELETE i` removes `i`; `GET a` returns `first`; `COUNT` is `1` | `a` remained with value `first`; COUNT was `1` | Pass |
| Delete first key in collision chain | After storing both keys, `DELETE a` removes `a`; `GET i` returns `second`; `COUNT` is `1` | `i` remained with value `second`; COUNT was `1` | Pass |

### Command Algorithms

#### SET
    START
        Check that the key and value are valid
        Find the bucket for the key
        Search that bucket for the key
        IF found
            Update its value
        ELSE
            Create and link a new pair
            Increase pair_count 
        END IF
    END 

#### GET
    START 
        Find the bucket for the key
        Search that bucket for the key
        IF the key is found
            Display its value
        ELSE 
            Display "Key not found."
        END IF
    END

#### DELETE
    START
        Find the bucket for the key
        Search that bucket for the key
        IF the key is found
            Unlink the pair from the bucket's linked list
            Free the pair's memory
            Decrease pair_count by 1
            Display "Deleted."
        ELSE
            Display "Key not found."
        END IF
    END

#### KEYS
    START
        FOR each bucket
            Visit each pair in that bucket's linked list
            Display the pair's key
        END FOR
    END

#### COUNT
    START
        Display pair_count
    END

### Resizing and Memory Cleanup
- Resizing - grows the bucket array and redistributes the existing pairs using bucket count.
    START
        Double the bucket count
        Allocate a new empty bucket array

        IF allocation fails
            Keep the old table unchanged
            Report failure
        ELSE
            FOR each bucket in the old array
                FOR each pair's next pointer
                    Calculate its new bucket index
                    Link the pair into the new bucket
                    Continue with the saved next pair
                END FOR
            END FOR

            Free the old bucket array
            Replace the old bucket array with the new one
            Update the bucket count
            Report success
        END IF
    END

- Memory Cleanup - free memory allocated for each `Pair`
    START
        FOR each bucket
            visit each pair in its linked list
            Save the next pointer
            Free the current pair
            Move to the saved next pair
        END FOR
        Free the bucket array
    END

### Verification

#### Collision Handling Test
| Test | Expected | Actual | Result |
|---|---|---|---|
| Delete later pair in a collision bucket | Store `a` and `i`; delete `i`; `GET a` returns `first`; `COUNT` is `1` | [Record your observed output] | Pass/Fail |
| Delete first pair in a collision bucket | Store `a` and `i`; delete `a`; `GET i` returns `second`; `COUNT` is `1` | [Record your observed output] | Pass/Fail |

#### Resizing Test
| Test | Expected | Actual | Result |
|---|---|---|---|
| Resize after reaching 8 buckets | Add 9 unique pairs; all remain retrievable and `COUNT` is 9 | Added `k1`–`k9`; `COUNT` was 9; `GET k1` returned `v1`; `GET k9` returned `v9`; `KEYS` listed all 9 keys | Pass |
| Commands after resizing | Update and delete still work; count changes correctly | Updated `k9`, retrieved its new value, deleted `k1`, and count became 8 | Pass |

## Phase 6: File persistence

### Objective
- Keep MiniDB's data between runs: 
    1. save key-value pairs to a file before program closes
    2. load back into hash table when it starts

### File Format
- Store one key-value pair per line as `key value`
- Seperate the key and value with a space.
- Keys and values cannot contain spaces.

### Loading Data at Startup
    START
        Open the database file for reading
        IF the file do not exist
            Start with an empty hash table
        ELSE
            FOR each line in the file
                Read the key and value
                Add the pair to the hash table
                Increase the pair_count for each new key
            END FOR
            Close the file
        END IF
    END

### Saving Data
    START
        Open database file for writing
        IF the file could not be opened
            Return an error
        END IF

        FOR each bucket from 0 to bucket_count -1
            Set current to first pair in that bucket

            WHILE current is not NULL
                Write current's key and value to the file
                Set current to the next pair
            END WHILE
        END FOR

        Close the file
        Return success
    END

### Error Handling
- If the database file cannot be opened at startup, MiniDB starts with an empty table.
- If memory allocation fails while loading a pair, loading returns and error and closes the file.
- If the database file cannot be opened for saving, saving returns an error.

### Verification
- Set a key, exited, and restarted MiniDB; the key and value loaded correctly.
- Updated an existing key, exited, and restarted; the updated value loaded correctly.
- Deleted a key, exited, and restarted; the key remained absent and `COUNT` was `0`.

## Phase 7: REST API integration

### Objective
- Allow programs to use MiniDB over HTTP.
- Have API requests operate on the same hash table as the terminal commands.
- Save changes to the database file when MiniDB exits.

### API Routes
- HTTP method: the action such as `GET` to retrieve or `PUT` to add/update.
- Path: the resource, such as `/key` or `/count`.

| Request | Purpose |
| `GET /key?key=name` | Retrieve a value |
| `PUT /key?key=name` | Add or update a pair |
| `DELETE /key?key=name` | Delete a pair |
| ` GET /keys` | List a stored keys |
| `GET /count` | Return the number of stored pairs |

### Starting the Server
1. Initialize CivetWeb.
2. Start the server on port 9090.
3. Create the API context using the shared hash table and pair count.
4. Register the `/key`, `/keys`, and `/count` handlers.

### GET /key?key=name
1. CivetWeb receives the request and calls the registered `/key` handler.
2. The handler checks that the request method is `GET`.
3. It reads and validates the `key` query parameter.
4. It calls the reusable lookup operation.
5. If the key is found, it returns the value with HTTP 200.
6. If the key is missing it return HTTP 404.

### Reusable lookup operation
1. Find the key's hash-table bucket.
2. Search the bucket's linked list for the key.
3. If found, copy its value to the output buffer and return success.
4. Otherwise, return not found.

### PUT /key?key=name
1. Civetweb calls the registered `/key` handler.
2. The handler checks that the request method is `PUT`.
3. t reads the `key` from the query parameter and the value from the request body.
4. It adds or updates the pair in the shared hash table.
5. It returns an HTTP success response.

### DELETE /key?key=name
1. Civetweb calls the registered `/key` handler.
2. The handler checks that the request method is `DELETE`.
3. It reads and validate the `key` query parameter.
4. It deletes the pair from the shared hash table.
5. It returns an HTTP success response.

### GET /count
1. CivetWeb receives the request and calls the registered `/count` handler.
2. The handler reads the current pair count from the shared MiniDB context.
3. It converts the count to text.
4. It returns the count with HTTP 200.

### GET /keys
1. CivetWeb receives the request and calls the registered `/keys` handler.
2. The handler visits each bucket in the shared hash table.
3. It walks through each bucket’s linked list and collects every key.
4. It returns the keys as text, one key per line, with HTTP 200.
 
### Shutting Down and Saving Data

#### Saving on Exit
- When the users enters `EXIT`, MiniDB saves the current key-value pairs to `minidb.txt`.

#### Loading on Startup
- When MiniDB starts, it loads saved key-value pairs from `minidb.txt` into the hash table.

#### Persistence Check
- I sent an HTTP PUT request to store `fruit = mango`, exited MiniDB, and restarted it, A GET request for `fruit` returned `mango`, confirming the value persisted.

### Verification
- `GET /key?key=fruit` returned `mango`.
- `PUT /key?key=fruit` returned HTTP 200; a follow-up GET returned `mango`.
- `DELETE /key?key=fruit` returned HTTP 200; a follow-up GET returned HTTP 404.
- `GET /keys` listed the stored keys.
- `GET /count` returned the number of stored pairs.
- A request without a `key` parameter returned HTTP 400.
- An unsupported `POST` request returned HTTP 405.
- A PUT request with an oversized value returned HTTP 400.
- Persistence: after exiting and restarting MiniDB, `GET /key?key=fruit` still returned `mango`.

## Phase 8: Testing and Performance Evaluation

### Objectives
- Check that MiniDB's core database operations work correctly.
- Check that each REST API route returns the expected result.
- Check error handling and persistence.
- Measure hor operation times changes as the number of stored pairs grows.

### Test Plan

#### Core Database Operations
- test `SET`, `GET`, `DELETE`, and `COUNT` in the MiniDB terminal.

#### REST API Routes
- test `GET /key`, `PUT /key`, `DELETE /key`, `GET /keys`, and `GET /count`.

#### Error Handling
- tets a missing a key, an unsupported method, and a PUT value that is too long.

#### Persistence
- add a pair, exit MiniDB normally, restart it, and check that the pair remains.

### Test Results
Core Database Operations 
| Test | Actual | Result |
|---|---|---|
| `SET testkey hello`, then `GET testkey` | Displayed `hello` | Pass |
| Update `testkey` to `updated`, then `GET testkey` | Displayed `updated` | Pass |
| `DELETE testkey`, then `GET testkey` | Displayed “Key not found.” | Pass |
| Add `name` and `abc`, then run `KEYS` | Listed `abc` and `name` | Pass |
| Run `COUNT` after adding `name` and `abc` | Returned `2` | Pass |
| Run `Keys` with mixed capitalization | Rejected as an unknown command; uppercase `KEYS` worked | Pass (case-sensitive behavior) |

REST API Routes
| Test | Actual | Result |
|---|---|---|
| `PUT /key?key=testkey` with body `hello` | Returned HTTP 200 and `OK` | Pass |
| `GET /key?key=testkey` | Returned HTTP 200 and `hello` | Pass |
| `GET /keys` | Listed `abc`, `name`, and `testkey` | Pass |
| `GET /count` | Returned HTTP 200 and `3` | Pass |
| `DELETE /key?key=testkey`, then GET it | DELETE returned HTTP 200; follow-up GET returned HTTP 404 | Pass |

Error Handling
| Test | Actual | Result |
|---|---|---|
| `GET /key` without a `key` parameter | Returned HTTP 400 Bad Request | Pass |
| `POST /key?key=testkey` | Returned HTTP 405 Method Not Allowed | Pass |
| PUT with a value longer than the buffer allows | Returned HTTP 400 Bad Request | Pass |
| GET a key that does not exist | Returned HTTP 404 Not Found | Pass |

Persistence
| Test | Actual | Result |
|---|---|---|
| Store `persisttest = savedvalue` with HTTP PUT, exit and restart MiniDB, then GET the key | Returned HTTP 200 and `savedvalue` after restart | Pass |

### Performance Evaluation

#### Test Data Sizes
- Tested with 100, 1,000, and 10,000 key-value pairs.
- Generated the data using scripted `SET` commands with unique keys (`k0`, `k1`, …) and matching values (`v0`, `v1`, …).
- Used matching scripted `GET` commands to look up each key.

#### Measurements

| Number of pairs | Insert time (MiniDB-reported) | Lookup time (MiniDB-reported) | Machine / method |
|---:|---:|---:|---|
| 100 | 2.014 s | 2.015 s | MacBook Air; generated SET/GET commands |
| 1,000 | 2.015 s | 2.034 s | MacBook Air; generated SET/GET commands |
| 10,000 | 2.011 s | 2.021 s | MacBook Air; generated SET/GET commands |

#### Results and Observations
- The reported times were similar across the three data sizes. These measurements include MiniDB's startup and shutdown time, so they do not show operation time alone.

### Issues Found and Fixes
- No issues were found during these tests.

### Summary and Next Steps
- Core database operations, REST API routes, error handling, and persistence checks passed.
- Performance checks covered 100, 1,000, and 10,000 pairs. The recorded times include MiniDB startup and shutdown.
- No further steps remain; Phase 8 and the project are complete.

