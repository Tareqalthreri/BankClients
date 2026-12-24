# Simple Bank Clients Management System
> A basic C++ console application to manage bank client records. This project allows users to display, add, delete, update, and search for clients using their [Account Numbers]. It demonstrates fundamental C++ concepts such as structures, functions, vectors, enumerations, file handling, and basic input/output operations.


## Features

- **Display Clients:** Read From File and Display All Client Records.
- **Add New Client:** Add a New Client After Checking That The Account Number Does Not Already Exist In The File.
- **Delete Client:** Find an Existing Client, Confirm The Delete, Mark it For Deletion in Memory (Vector), and Rewrite The Data Cliens File Without The Marked Record.
- **Update Client:** Find an Existing Client, Confirm The Update, and modify all client details except the account number.
- **Find Client:** Search For a Client By Account Number.

## Screenshots

### Main Menu Screen
![Main Menu](Screenshots/MainMenue.png)

---

### Show Clients Screen
![Client List](Screenshots/ShowClients.png)

---

### Add New Client Screen
![Add Client](Screenshots/AddNewClient.png)

---

### Delete Client Screen
![Delete Client](Screenshots/DeleteClient.png)

---

### Update Client Screen
![Update Client](Screenshots/UpdateClient.png)

---

### Find Client Screen
![Find Client](Screenshots/FindClient.png)

---

### End Program Screen
![End Screen](Screenshots/EndScreen.png)


## Technologies Used

- Language: C++
- Standard Library: iostream, string, vector, iomanip.
- File Handling: fstream.
- Programming Paradigm: Procedural Programming.

### Data Storage Format
---
Client records are persisted in a text file named `Clients.txt`.

Each client is stored as a separate line, with fields separated by the `#//#` delimiter. The fields are stored in the following order:

1. **Account Number**
2. **PIN Code**
3. **Full Name**
4. **Phone Number**
5. **Account Balance**
6. **The `MarkForDelete` field is used temporarily in memory and is not written to the file.**

**Example record:**

```text
A101#//#1234#//#Tareq Abdo#//#777123456#//#5000.00
```

## Development Status

**Implemented in the current code:** The five client-management operations listed above.

**Pending requirements:** 

## Technical Documentation

For the current program flow, data model, file format, feature workflows, function responsibilities, and implementation notes, see [Technical Documentation](DOCUMENTATION.md).

## Learning Highlights

**1. Menu Navigation**

Learning how to implement a mechanism that returns to the main menu after completing an operation, allowing the program to continue running and accept new user choices.

**2. File-Based Deletion**

Learning how to delete a client from a file by identifying the target record, rebuilding the file while excluding that record, and then synchronizing the in-memory data with the updated file contents.

**3. Modular Program Design**

Learning how to divide a program into smaller, independent functions, where each operation handles its own responsibilities and data-loading requirements.

**4. Selective Data Loading**

Understanding that not all operations require loading client records, and that loading data only when needed helps avoid unnecessary file operations and ensures access to up-to-date data.

**5. Memory vs. File Searching**

Understanding the difference between searching for clients in the in-memory `vector` and checking the data file directly when adding a new client to ensure that the account number is not duplicated.

## Sample Data Notice

All client data used in this project, including names, account numbers, PIN codes, phone numbers, and account balances, is fictional and intended solely for testing and demonstration purposes.

No real customer or personal information is used in this project.