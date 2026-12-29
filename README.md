# Simple Bank Clients Management System

> A basic C++ console application to manage bank client records. This project allows users to display, add, delete, update, and search for clients using their account numbers. It implements CRUD (Create, Read, Update, Delete) operations for client records and provides basic financial transaction features, including deposits, withdrawals, and total balance calculation. It demonstrates fundamental C++ concepts such as structures, functions, vectors, enumerations, file handling, and basic input/output operations.

## Features

- **Display Clients:** Read from the file and display all client records.
- **Add New Client:** Add a new client after checking that the account number does not already exist in the file.
- **Delete Client:** Find an existing client, confirm the deletion, mark it for deletion in memory (vector), and rewrite the client data file without the marked record.
- **Update Client:** Find an existing client, confirm the update, and modify all client details except the account number.
- **Find Client:** Search for a client by account number.
- **Deposit:** Find a client, enter a deposit amount, confirm the transaction, and add the amount to the client's balance.
- **Withdraw:** Find a client, enter a withdrawal amount, check it against the available balance, confirm the transaction, and subtract it from the client's balance.
- **Total Balances:** Display the clients' balances and calculate their combined total.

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

### Transactions Menu Screen
![Transactions Menu](Screenshots/TransactionMenue.png)

---

### Deposit Screen
![Deposit](Screenshots/DepositScreen.png)

---

### Withdraw Screen
![Withdraw](Screenshots/WithDrawScreen.png)

---

### Total Balances Screen
![Total Balances](Screenshots/TotalBalances.png)

---

### End Program Screen
![End Screen](Screenshots/EndScreen.png)

## Technologies Used

- Language: C++
- Standard Library: iostream, string, vector, iomanip.
- File Handling: fstream.
- Programming Paradigm: Procedural Programming.

### Data Storage Format

Client records are persisted in a text file named `Clients.txt`.

Each client is stored as a separate line, with fields separated by the `#//#` delimiter. The fields are stored in the following order:

1. **Account Number**
2. **PIN Code**
3. **Full Name**
4. **Phone Number**
5. **Account Balance**

The `MarkForDelete` field is used temporarily in memory and is not written to the file. Deposit and withdrawal operations update the fifth field (`Account Balance`) and save the updated client records to `Clients.txt`. The program does not store a separate transaction history.

**Example record:**

```text
A101#//#1234#//#Tareq Abdo#//#777123456#//#5000.000000
```

## Development Status

**Implemented Features:**

- Client Management (CRUD operations).
- Financial Transactions (Deposit and Withdraw).
- Total Balances calculation and display.

The Transactions section, which was a pending requirement in the initial version, has now been implemented.

## Technical Documentation

For the current program flow, data model, file format, feature workflows, function responsibilities, and implementation notes, see [Technical Documentation](DOCUMENTATION.md).

## Learning Highlights

**1. Menu Navigation**

Learning how to organize the main menu and a separate transactions menu, route user selections to feature screens, and return between the menus.

**2. File-Based Deletion**

Learning how to delete a client from a file by identifying the target record, rebuilding the file while excluding that record, and then synchronizing the in-memory data with the updated file contents.

**3. Modular Program Design**

Learning how to divide a program into smaller functions, where each operation handles its own responsibilities and data-loading requirements.

**4. Selective Data Loading**

Understanding that not all operations require loading client records. Each feature loads the data it needs when it is entered, rather than maintaining one application-wide vector. This keeps data access within the relevant feature, although entering different screens can cause repeated file reads.

**5. Memory vs. File Searching**

Understanding the difference between searching for clients in the in-memory `vector` and checking the data file directly when adding a new client to ensure that the account number is not duplicated.

**6. Balance Transactions**

Learning how to update a client's balance, save the changed records to a file, validate a withdrawal against the available balance, and calculate the total balances of all clients.

## Sample Data Notice

All client data used in this project, including names, account numbers, PIN codes, phone numbers, and account balances, is fictional and intended solely for testing and demonstration purposes.

No real customer or personal information is used in this project.
