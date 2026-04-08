# Bank Management System

A console-based bank management system built in C++ that stores 
client data in a text file for persistence across sessions.

## Features
- **Show Client List** — displays all clients in a formatted table
- **Add Client** — add one or multiple new clients with duplicate check
- **Delete Client** — find and delete a client with confirmation prompt
- **Update Client** — modify existing client information
- **Find Client** — search for a client by account number
- **Transactions Menu**:
  - Deposit money into an account
  - Withdraw money with balance validation
  - View total balances across all accounts

## How It Works
- Client data is stored in a plain text file (`new_clients_data.txt`)
- Each record is serialized using a `#//#` delimiter
- Data is loaded into a `vector<stClientData>` at runtime
- Changes are written back to the file immediately after each operation

## Project Structure
- bank_management_system.cpp # Main source file
- ReadAndPrint.h # Utility header for input handling
- new_clients_data.txt # Data file (auto-created on first run)


## Tech Stack
- C++
- STL (`vector`, `fstream`, `string`, `iomanip`)
- File I/O for data persistence
