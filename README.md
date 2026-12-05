
# In-Memory Key-Value Database

## Project Overview
A lightweight in-memory key-value database developed from scratch using C.

## Project Objectives
- Strengthen C programming skills.
- Understand database fundamentals.
- Implement data structures and memory management.
- Understand backend development and API integration.

## Implemented Features
- Store key-value pairs.
- Retrieve stored values.
- Update existing values.
- Delete records.
- Display all stored records.
- Save and load data from files.

## Supported Commands

| Command | Description | Example |
|---|---|---|
| `HELP` | Display availble commands | `HELP` |
| `EXIT` | Terminate the program | `EXIT` |
| `SET <key> <value>` |Create or update a record | `SET name John` |
| `GET <key>` | Retrieve a stored value | `GET name` |
| `DELETE <key>` | Delete a record | `DELETE name` |
| `KEYS` | List all stored keys | `KEYS` |
| `COUNT` | Display the number of stored records | `COUNT` |
    
**Note:** Commands are currently case-sensitive.
    
## REST API

The server runs on port `9090`.
| Method | Route | Purpose |
|---|---|---|
| GET | `/key?key=<key>` | Retrieve a value |
| PUT | `/key?key=<key>` | Add or update a pair using the request body as the value |
| DELETE | `/key?key=<key>` | Delete a pair |
| GET | `/keys` | List stored keys |
| GET | `/count` | Return the number of stored pairs |

## Development Roadmap

- [x] Phase 1: Basic database structure
- [x] Phase 2: Command-line interface (CLI)
- [x] Phase 3: CRUD operations
- [x] Phase 4: Dynamic memory allocation
- [x] Phase 5: Hashmap implementation
- [x] Phase 6: File persistence
- [x] Phase 7: REST API integration
- [x] Phase 8: Testing and performance evaluation

## Technologies
- C
- CivetWeb (REST API server)
- Git and GitHub

## Project Status
Complete. All eight development phases are finished.
