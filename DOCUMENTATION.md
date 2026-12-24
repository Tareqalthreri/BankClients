# Technical Documentation — Bank Clients Management System

> **Document scope:** This document describes the source-code version reviewed for this project. It records current behavior, not assumptions about requirements that may be introduced in later lessons.

## 1. Purpose

This document explains how the current console application is organized, how execution moves between the menu and its feature screens, how client data moves between the text file and program memory, and why the current implementation uses different data-access paths for different operations.

## 2. Current Project Scope

The application currently provides five client-record operations:

- Display all clients.
- Add a new client.
- Delete a client.
- Update an existing client.
- Find a client by account number.

The program stores client records in a text file named `Clients.txt`.

The current code does not implement account authentication, banking transactions, deposits, withdrawals, transfers, database storage, or a graphical user interface. These statements describe the supplied implementation only; they do not determine what future lesson requirements may add.

## 3. High-Level Structure

The supplied implementation is procedural and is written in one C++ source file, `BankClients.cpp`.

The main parts are:

| Part | Main responsibility |
|---|---|
| Menu and navigation | Display the main menu, read the selected option, and route execution to a feature screen. |
| Feature screens | Coordinate the steps required for each client operation. |
| Client operations | Perform searching, marking for deletion, adding, and updating. |
| File and conversion functions | Read and write records and convert between text lines and `stClient` values. |
| Display functions | Print the client list and individual client cards. |

The feature screens are logical sections of the same application. They are not separate executables or independent services.

## 4. Application Execution Flow

### 4.1 Entry Point

`main()` calls `ShowMainMenue()`. After the menu flow eventually returns, `main()` executes `system("pause>0")` and returns `0`.

### 4.2 Main Menu and Option Routing

`ShowMainMenue()` clears the console, prints the six menu options, reads the user's selection through `ReadMainMenueOption()`, and passes the selected `enMainMenueOptions` value to `PerfromMainMenueOption()`.

`ReadMainMenueOption()` uses `ReadNumberInRange()` to restrict the menu selection to values from 1 through 6. The `switch` statement in `PerfromMainMenueOption()` selects the corresponding screen function.

| Menu option | Screen function |
|---|---|
| Show all clients | `ShowAllClientsScreen()` |
| Add new client | `ShowAddNewClientsScreen()` |
| Delete client | `ShowDeleteClientScreen()` |
| Update client | `ShowUpdateClientScreen()` |
| Find client | `ShowFindClientScreen()` |
| Exit | `ShowEndScreen()` |

### 4.3 Returning to the Main Menu

After each non-exit feature screen, `PerfromMainMenueOption()` calls `GoBackToMainMenu()`. That function pauses and then calls `ShowMainMenue()` again.

This is **indirect recursion**, not an iterative loop: `GoBackToMainMenu()` calls `ShowMainMenue()`, which can route to another feature that eventually calls `GoBackToMainMenu()` again. Each return to the menu adds another set of active function calls to the call stack until the user selects Exit and the calls unwind.

This matches the current source code, but repeated menu navigation can cause the call stack to grow. An explicit loop in the application's control function would avoid that recursive growth and is a potential implementation improvement.

### 4.4 Execution Flow Diagram

```mermaid
flowchart TD
    A[main] --> B[ShowMainMenue]
    B --> C[ReadMainMenueOption]
    C --> D[PerfromMainMenueOption]
    D --> E{Selected option}
    E -->|Show| F[ShowAllClientsScreen]
    E -->|Add| G[ShowAddNewClientsScreen]
    E -->|Delete| H[ShowDeleteClientScreen]
    E -->|Update| I[ShowUpdateClientScreen]
    E -->|Find| J[ShowFindClientScreen]
    E -->|Exit| K[ShowEndScreen]
    F --> L[GoBackToMainMenu]
    G --> L
    H --> L
    I --> L
    J --> L
    L --> B
    K --> M[Return through active calls to main]
```

## 5. Client Data Model

The `stClient` structure represents one client in program memory.

| Field | Type | Meaning |
|---|---|---|
| `AccountNumber` | `string` | Client's account identifier. |
| `PinCode` | `string` | Client's PIN value. |
| `FullName` | `string` | Client's full name. |
| `Phone` | `string` | Client's phone number. |
| `AccountBalance` | `double` | Client's stored balance value. |
| `MarkForDelete` | `bool` | Temporary in-memory flag used by the deletion workflow. |

`MarkForDelete` is initialized to `false`. It is not part of the serialized file record.

## 6. File Storage and Record Format

### 6.1 Storage File

The file name is defined by:

```cpp
const string ClientsFileName = "Clients.txt";
```

This is a relative path. The actual file location is resolved from the process's working directory, which may be configured by the development environment.

### 6.2 Record Layout

Each client is stored on one line using the delimiter `#//#` and this field order:

```text
AccountNumber#//#PinCode#//#FullName#//#Phone#//#AccountBalance
```

`ConvertRecordToDataLine()` serializes an `stClient` record into this format. It uses `std::to_string()` for the balance value.

`ConvertDataLineToRecord()` calls `SplitString()` and reads the five fields by index. It converts the balance field using `stod()`.

### 6.3 Parsing Behavior

`SplitString()` separates the line using the supplied delimiter. It does not add empty tokens to the result. Consequently, an empty field can shift the positions of later fields and cause the record to be interpreted incorrectly. The conversion function also assumes that all five fields exist and that the balance field contains a valid numeric value.

### 6.4 File Operations

| Function | File behavior |
|---|---|
| `LoadClientsDataFromFile()` | Opens the file for input, reads each line, converts it to `stClient`, and returns a vector. |
| `AddDataLineToFile()` | Opens the file with output and append flags, then writes one record line. |
| `SaveClientsDataToFile()` | Opens the file for output, rewrites the records, and skips records whose `MarkForDelete` flag is `true`. |
| `ClientExistsByAccountNumber()` | Reads records from the file one line at a time and compares account numbers. |

If `LoadClientsDataFromFile()` cannot open the file, it returns an empty vector. The current implementation does not distinguish an empty file from a file that could not be opened.

## 7. Feature Workflows

### 7.1 Display All Clients

1. `PerfromMainMenueOption()` routes the Show option to `ShowAllClientsScreen()`.
2. `ShowAllClientsScreen()` calls `LoadClientsDataFromFile()`.
3. The returned `vector<stClient>` is passed to `PrintAllClientsData()`.
4. `PrintAllClientsData()` prints the table and uses `PrintClientRecord()` for each client.

**Data path:** `Clients.txt` → `LoadClientsDataFromFile()` → `vector<stClient>` → display functions.

### 7.2 Add a New Client

1. `ShowAddNewClientsScreen()` calls `AddNewClients()`.
2. `AddNewClients()` repeats the add workflow while the user answers `Y`.
3. `AddNewClient()` calls `ReadNewClient()` to collect the new client's information.
4. `ReadNewClient()` calls `ClientExistsByAccountNumber()` to check whether the entered account number already exists in the file.
5. If the number is not found, `ConvertRecordToDataLine()` creates the text representation and `AddDataLineToFile()` appends it to `Clients.txt`.

This workflow does not load the full client file into a vector. It checks the file record by record and stops early if a matching account number is found.

### 7.3 Delete a Client

1. `ShowDeleteClientScreen()` loads the file into a local `vector<stClient>`.
2. The user enters an account number through `ReadClientAccountNumber()`.
3. `DeleteClientByAccountNumber()` searches the vector with `FindClientByAccountNumber()`.
4. If found, the client card is displayed and the user is asked to confirm deletion.
5. On confirmation, `MarkClientForDeleteByAccountNumber()` sets the matching record's `MarkForDelete` flag to `true`.
6. `SaveClientsDataToFile()` rewrites the file while omitting marked records.
7. The vector is loaded again from the file.

The record is first marked in memory; it is removed from the persistent file when the file is rewritten.

### 7.4 Update a Client

1. `ShowUpdateClientScreen()` loads the file into a local vector and asks for an account number.
2. `UpdateClientByAccountNumber()` searches for the client and displays the existing record.
3. After confirmation, the function finds the matching vector element and replaces it with the result of `UpdateClientData()`.
4. `UpdateClientData()` keeps the existing account number and reads a new PIN, full name, phone number, and balance.
5. `SaveClientsDataToFile()` writes the updated vector to the file.

The current update workflow does not reload the vector after saving because the screen finishes the operation and returns to menu navigation.

### 7.5 Find a Client

1. `ShowFindClientScreen()` loads the file into a vector.
2. The user enters an account number.
3. `FindClientByAccountNumber()` searches the vector and copies the matching record into the output parameter when found.
4. The screen displays the client card or a not-found message.

## 8. Function Responsibilities

| Function | Responsibility |
|---|---|
| `SplitString()` | Split a text line into tokens using a delimiter. |
| `ConvertRecordToDataLine()` | Convert a client structure into a delimited text line. |
| `ConvertDataLineToRecord()` | Convert a delimited text line into a client structure. |
| `ClientExistsByAccountNumber()` | Check for an account number directly in the file. |
| `LoadClientsDataFromFile()` | Load all readable client records into a vector. |
| `SaveClientsDataToFile()` | Rewrite the file, excluding records marked for deletion. |
| `AddDataLineToFile()` | Append one serialized record to the file. |
| `ReadNewClient()` | Read new client information and check account-number uniqueness. |
| `UpdateClientData()` | Read replacement details while retaining the account number. |
| `ReadNumberInRange()` | Read a numeric menu choice within the specified range. |
| `ReadClientAccountNumber()` | Prompt for and return an account number. |
| `AddNewClient()` / `AddNewClients()` | Add one client / repeat the add operation. |
| `FindClientByAccountNumber()` | Search a loaded vector and return the matching record through an output parameter. |
| `MarkClientForDeleteByAccountNumber()` | Set the deletion flag on a matching vector record. |
| `DeleteClientByAccountNumber()` | Coordinate finding, confirmation, marking, and saving a deletion. |
| `UpdateClientByAccountNumber()` | Coordinate finding, confirmation, updating, and saving. |
| `PrintClientCard()` / `PrintClientRecord()` / `PrintAllClientsData()` | Display one client or the client list. |
| `Show*Screen()` functions | Coordinate the user-facing steps for each menu feature. |
| `ShowMainMenue()` / `PerfromMainMenueOption()` | Display the menu and route the selected action. |
| `GoBackToMainMenu()` | Pause after a feature and call the main menu again. |

## 9. Design Decisions Reflected in the Current Code

### 9.1 Load Data When a Feature Needs It

The Show, Delete, Update, and Find screens each load the client records when that screen is entered. The Add workflow does not load every record into memory; it scans the file to validate the account number and then appends the new record.

This keeps each feature responsible for obtaining the data it needs and avoids passing one application-wide vector through the menu controller. The trade-off is that entering different screens can cause repeated file reads. For the current text-file learning project, this is a straightforward design; larger data sets may require a different storage approach.

### 9.2 Keep the Two Search Functions Separate

`ClientExistsByAccountNumber()` searches the file directly, while `FindClientByAccountNumber()` searches an already-loaded vector and returns the matching client record.

Their search condition is similar, but their data sources and responsibilities differ. Keeping them separate avoids forcing the Add workflow to load the entire file solely to use the vector-based search function.

### 9.3 Mark Before Rewriting for Deletion

The delete operation does not erase an element from the vector immediately. It marks the matching record, then `SaveClientsDataToFile()` rewrites the file and skips marked records. This separates locating the record from deciding which records are included in the rewritten file.

### 9.4 Keep Feature Screens as Coordinators

The screen functions coordinate data loading, user input, operations, and output. Lower-level functions handle more specific tasks such as parsing, searching, serialization, and writing. This is a procedural separation of responsibilities; it is not a class-based architecture.

## 10. Input Validation and Error Handling in the Current Version

- Menu choices are checked for numeric input failure and restricted to the range 1–6 by `ReadNumberInRange()`.
- New account numbers are checked against existing file records before the add operation continues.
- Delete and update operations ask for confirmation before changing data.
- The current code does not comprehensively validate PIN, name, phone, or balance values.
- The current file-reading and conversion functions do not provide robust handling for malformed lines or invalid balance values.
- File-open and file-write failures are not consistently reported to the user. Some screens can therefore continue without knowing whether the requested persistence operation succeeded.

## 11. Known Implementation Issues to Review

These are observations from the supplied source code, not additional features or requirements:

1. **Recursive menu navigation:** `GoBackToMainMenu()` calls `ShowMainMenue()` recursively through the menu flow. Repeated navigation can grow the call stack. An iterative loop is a safer control-flow design.
2. **Unused vector in the file-existence check:** `ClientExistsByAccountNumber()` creates a `vector<stClient>` and pushes each non-matching record into it, but never uses that vector. The vector is unnecessary for a file-only existence check.
3. **Missing return paths:** `DeleteClientByAccountNumber()` and `UpdateClientByAccountNumber()` return `bool`, but when a record is found and the user declines confirmation, execution can reach the end of the function without returning a value.
4. **Record parsing assumptions:** `ConvertDataLineToRecord()` assumes five valid fields. `SplitString()` discards empty fields, which can shift field positions if a record contains an empty value.
5. **Persistence feedback:** The save and append functions do not return a success/failure status. Calling code can print a success message without verifying that the file operation succeeded.
6. **Plain-text PIN storage:** PIN values are written directly into the text file. This is not suitable for a real banking or production application.
7. **Console portability:** `system("cls")` and `system("pause")` are Windows-specific commands.
8. **Direct standard-library includes:** The source uses `numeric_limits` and `toupper`; it should include their corresponding headers explicitly (`<limits>` and `<cctype>`) rather than depend on indirect includes.

## 12. Testing and Verification

This document is based on source-code inspection. No automated test suite or test execution results were supplied with the code, so this document does not claim that the application has passed a defined test plan.

When testing is documented, useful cases include:

- Displaying an empty file and a file containing multiple clients.
- Adding a unique account number and attempting to add a duplicate.
- Finding an existing and a non-existing account number.
- Updating an existing client and declining an update confirmation.
- Deleting an existing client and declining a deletion confirmation.
- Running read and write operations when `Clients.txt` is missing or cannot be opened.
- Handling records with empty fields or invalid balance values.

## 13. Pending Requirements and Future Documentation Updates

Additional requirements are expected to be introduced in later lessons. Their details are not yet specified in the current project description. Add each requirement here only after it is introduced; then update the README, feature workflows, data model, and relevant design sections when the implementation changes.

## 14. Change History

| Date | Change |
|---|---|
| 2026-12-22 | Initial technical documentation for the current client-management implementation. |
