# Algorithm for minidb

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

## Phase 3.6: Code Refactoring

### Objective
- Seperate the database commands into smaller functions so the code is easier to read and maintain.

### Changes made
- Move the SET, GET, DELETE, KEYS, and COUNT operations into functions in command.c.
- Added their declarations and the shared Pair defination to commands.h.
- Kept command input and argument checks in main.c.

### Veficication
- Ran MiniDB and tested SET name Alice, GET name, COUNT, KEYS, and DELETE name.
- The commands displayed Saved., Alice, 1, name, and Deleted., respectively.
- Get name displayed Unknown command. Type HELP., showinf that command names are case-sensitive.
- EXIT closed the program.

## Phase 4: Dynamic memory allocation

## Phase 5: Hashmap implementation

## Phase 6: File persistence

## Phase 7: REST API integration

## Phase 8: Testing and performance evaluation



