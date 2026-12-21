# BANK MANAGEMENT SYSTEM

A menu-driven Bank Management System developed using **C Programming, Data Structures and MySQL Database**. It manages bank accounts, transactions and account reports.

## Features

- Open, search and close bank accounts.
- Check account balance.
- Deposit and withdraw money.
- Transfer money between accounts.
- Maintain transaction history.
- Generate sorted bank reports.
- Calculate total bank balance.
- Maintain minimum balance requirements.

## Technologies Used

- C Programming
- MySQL Database
- MySQL Connector/C
- GCC Compiler
- Data Structures (BST, Linked List, Circular Queue and Array)
- Visual Studio Code

## Project Files

- `main.c` – Main program and database connection.
- `account.c` – Account management.
- `transaction.c` – Banking transactions.
- `report.c` – Bank reports.
- `database.sql` – Database and tables.
- `README.md` – Project documentation.

## Database Setup

### Step 1: Create Database

Open MySQL terminal:

```bash
mysql -u root -p
```

Execute:

```sql
CREATE DATABASE IF NOT EXISTS BankDB;
USE BankDB;
```

### Step 2: Import Database

Run the following command from the project folder:

```bash
mysql -u root -p < database.sql
```

## Compilation and Execution

Compile using GCC and MySQL Connector/C:

```bash
gcc main.c account.c transaction.c report.c -o bank.exe
```

Run the application:

```bash
bank.exe
```

*Note: Add the required MySQL include and library paths according to your installation.*

## Main Menu

1. Account Management
2. Transaction Management
3. Report Management
4. Exit

## Work Division and Team Contributions

| Sr. No. | Work / Module | Team Member |
|---|---|---|
| 1 | Main Program (main.c) | Swara Matele |
| 2 | Database Design and README | Sakshi Pisal |
| 3 | Data Structures | Prajakta Mohite |
| 4 | Account Operations | Khushi Deshmukh |
| 5 | Transaction Management | Grishma Bhoir |
| 6 | Report Management | Srushti Pisal |

## Project Objectives

- To develop a menu-driven banking application using C.
- To implement data structures in banking operations.
- To manage customer bank accounts efficiently.
- To perform deposit, withdrawal and fund transfer operations.
- To integrate C programming with MySQL.
- To maintain accurate account and transaction records.

## Conclusion

The Bank Management System demonstrates the practical implementation of C programming, Data Structures and MySQL database connectivity. It provides account management, transaction processing and report generation facilities.

---

**Project Name:** Bank Management System

**Programming Language:** C

**Database:** MySQL

**Project Type:** Data Structures Using C with MySQL

**Team Size:** 6 Members