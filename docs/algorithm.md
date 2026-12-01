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
        set pair_count -> 0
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

## Phase 4: Dynamic memory allocation

## Phase 5: Hashmap implementation

## Phase 6: File persistence

## Phase 7: REST API integration

## Phase 8: Testing and performance evaluation



