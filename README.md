# 🏦 Bank Management System

A menu-driven **Bank Management System** developed using **C Programming, Data Structures and MySQL**. This project simulates essential banking operations through a console-based application that supports account management, financial transactions and report generation.

The system integrates C programming with a MySQL database using MySQL Connector/C to maintain persistent customer account information and transaction records.

It also demonstrates the practical implementation of fundamental data structures such as Binary Search Trees, Linked Lists, Circular Queues and Arrays in real-world banking operations.

---

## 📌 Table of Contents

1. Project Overview
2. Project Objectives
3. Features
4. Technologies Used
5. Data Structures Implemented
6. Project Architecture
7. Project Directory Structure
8. Database Design
9. Installation and Setup
10. Compilation and Execution
11. Application Menu
12. Work Division and Team Contributions
13. Limitations
14. Future Scope
15. Conclusion

---

## 1. Project Overview

The Bank Management System is a console-based application designed to simplify and organize basic banking activities.

It provides functionalities for managing customer accounts, performing financial transactions and generating account-related reports.

The application follows a modular programming approach, with different operations organized into separate C source files. MySQL is integrated as the backend database to store and retrieve banking information.

The primary focus of this project is to demonstrate how C programming, data structures and database connectivity can work together to develop a practical application.

## 2. Project Objectives

The major objectives of this project are:

- To develop a menu-driven banking application using C programming.
- To implement data structures in practical banking operations.
- To provide functionalities for opening, searching and closing bank accounts.
- To perform essential banking transactions such as deposits, withdrawals and fund transfers.
- To integrate C programming with a MySQL database.
- To maintain account information and transaction history.
- To generate sorted reports and calculate the total balance across active accounts.
- To apply modular programming principles for better code organization.
- To understand database connectivity using MySQL Connector/C.

## 3. Features

### A. Account Management

The account management module handles customer bank accounts.

- **Open Account:** Create a new bank account and store customer details.
- **Search Account:** Search for an existing account using its account number.
- **Close Account:** Close an existing account by updating its status to `Closed`, while preserving its transaction history.
- **Check Balance:** Display the current balance of an account.
- **Minimum Balance:** Maintain the required minimum balance according to the account type.
- **Account Validation:** Validate customer details such as age, gender, phone number and password.

**Minimum Balance Requirements:**

| Account Type | Minimum Balance |
|---|---:|
| Savings | ₹500 |
| Current | ₹3,000 |

### B. Transaction Management

This module handles financial operations between bank accounts.

- **Deposit:** Add money to an existing bank account.
- **Withdraw:** Withdraw money while validating the available balance and minimum balance requirements.
- **Fund Transfer:** Transfer money between two valid bank accounts.
- **Transaction History:** Maintain records of financial transactions.
- **Password Verification:** Verify the six-digit account password before processing transactions.
- **Balance Validation:** Check account balances before processing withdrawals and transfers.
- **Mini Statement:** Display the latest five transactions using a Circular Queue.

### C. Report Management

The report management module provides account-related information and financial summaries.

- Generate sorted bank account reports.
- Display active account information.
- Calculate the total balance maintained across active accounts.
- Display the total number of active accounts.
- Retrieve relevant information from the MySQL database.
- Use Bubble Sort to arrange account records by account number.

## 4. Technologies Used

| Technology | Purpose |
|---|---|
| C Programming | Application development and banking logic |
| MySQL | Database management and persistent storage |
| MySQL Connector/C | Connectivity between C and MySQL |
| GCC Compiler | Compilation of C source files |
| SQL | Database creation and management |
| Visual Studio Code | Development environment |

## 5. Data Structures Implemented

The project incorporates different data structures to organize and process banking information.

| Data Structure | Application |
|---|---|
| Binary Search Tree (BST) | Storing, searching and managing bank accounts |
| Linked List | Maintaining transaction records dynamically |
| Circular Queue | Managing the latest five transactions in the mini statement |
| Array | Storing account information for report generation |

**Importance of Data Structures:**

- Improve the organization of application data.
- Provide suitable mechanisms for searching and accessing records.
- Support dynamic data management.
- Demonstrate the practical application of DSA concepts.

The project combines these data structures with MySQL for database-backed storage.

## 6. Project Architecture

The application follows a modular architecture consisting of a main control module and three major functional modules.

### Application Flow

```text
                BANK MANAGEMENT SYSTEM
                         |
                         v
                       main.c
                         |
                         v
                Database Connection
                         |
                         v
                 Main Menu / Navigation
                         |
             +-----------+-----------+
             |           |           |
             v           v           v
          Account    Transaction   Report
        Management   Management  Management
             |           |           |
             v           v           v
     Account_operations.c transaction.c report.c
             |           |           |
             +-----------+-----------+
                         |
                         v
                   MySQL Database
```

### Module Description

**1. main.c – Main Program**

- Acts as the entry point of the application.
- Establishes the database connection.
- Displays the main menu.
- Handles navigation between different modules.
- Loads account and transaction records from the database.
- Controls the overall execution of the program.

**2. Account_operations.c – Account Management**

- Handles account creation and closure.
- Provides account searching functionality.
- Manages account balance-related operations.
- Performs account-related validations.
- Uses a Binary Search Tree to organize account records.

**3. transaction.c – Transaction Management**

- Handles deposits and withdrawals.
- Performs fund transfers between accounts.
- Maintains transaction records.
- Verifies account passwords.
- Uses a Linked List for transaction history.
- Uses a Circular Queue for the mini statement.

**4. report.c – Report Management**

- Retrieves active account information.
- Generates sorted account reports.
- Uses Bubble Sort for sorting account records.
- Calculates the total balance across active accounts.
- Displays the total number of active accounts.

**5. Database.sql – Database Script**

- Creates the database and required tables.
- Defines the database structure.
- Establishes relationships between account and transaction records.
- Inserts sample account records.

## 7. Project Directory Structure

The project is organized into separate source files to maintain modularity and simplify development.

```text
Bank-Management-System/
│
├── main.c
│
├── Account_operations.c
│
├── transaction.c
│
├── report.c
│
├── Database.sql
│
└── README.md
```

| File | Description |
|---|---|
| main.c | Main program, menu handling and database connection |
| Account_operations.c | Account creation, searching, closure and balance operations |
| transaction.c | Deposits, withdrawals, fund transfers and transaction history |
| report.c | Report generation and financial calculations |
| Database.sql | Database and table creation script |
| README.md | Project documentation |

**Note:** The main program includes the other C source files directly. Therefore, `main.c` is the entry point for compilation.

## 8. Database Design

**Database Name:** `BankManagementSystem`

The application uses MySQL to store banking information persistently.

The database contains two main tables:

### A. Account Table

Stores customer account information.

| Column | Description |
|---|---|
| account_number | Unique account number and primary key |
| account_holder_name | Name of the account holder |
| password | Six-digit account password |
| phone | Customer contact number |
| age | Customer age |
| gender | Customer gender |
| address | Customer address |
| account_type | Savings or Current |
| balance | Current account balance |
| status | Active or Closed |

### B. Transactions Table

Stores financial transaction records.

| Column | Description |
|---|---|
| transaction_id | Unique transaction ID and primary key |
| account_number | Account associated with the transaction |
| receiver_account | Receiver account number, where applicable |
| account_holder_name | Account holder's name |
| type | Deposit, Withdraw, Transfer Out or Transfer In |
| amount | Transaction amount |
| balance | Account balance after the transaction |
| transaction_date | Date and time of transaction |

The `Transactions` table maintains a foreign key relationship with the `Account` table.

### Database Setup

**Step 1: Open MySQL**

Open the MySQL command-line client or terminal.

```bash
mysql -u root -p
```

Enter your MySQL password.

**Step 2: Import the SQL File**

Open the terminal in the project directory and execute:

```bash
mysql -u root -p < Database.sql
```

This command executes the SQL script and creates the required database and tables.

**Step 3: Verify Database Creation**

```sql
SHOW DATABASES;

USE BankManagementSystem;

SHOW TABLES;
```

**Note:** Ensure that the database name in `main.c` matches the database name defined in `Database.sql`.

## 9. Installation and Setup

Follow these steps to configure the project on your local system.

### Prerequisites

Make sure the following software is installed:

- GCC Compiler
- MySQL Server
- MySQL Connector/C
- Visual Studio Code
- C/C++ extension for Visual Studio Code (recommended)

### Clone the Repository

```bash
git clone https://github.com/swaramatele/bank-management.system.git
```

Navigate to the cloned project directory:

```bash
cd bank-management.system
```

### Configure Database Connectivity

Before executing the application:

1. Ensure that the MySQL server is running.
2. Import the `Database.sql` file.
3. Verify the database name.
4. Configure the database connection credentials in `main.c`.
5. Ensure that MySQL Connector/C is correctly installed.
6. Configure the required MySQL header and library paths.

**Security Note:** Do not publish actual database passwords in a public repository. Use environment variables or an appropriate local configuration file for database credentials.

## 10. Compilation and Execution

The project uses GCC for compilation and MySQL Connector/C for database connectivity.

### Compilation

Since `main.c` includes the other C source files directly, compile only `main.c`.

Example command for Windows:

```bash
gcc main.c -o bank.exe -I"C:/Program Files/MySQL/MySQL Server 26.10/include" -L"C:/Program Files/MySQL/MySQL Server 26.10/lib" -lmysql
```

**Note:** The MySQL include path, library path and linker option may differ depending on the installed MySQL Connector/C version.

### Execution

On Windows:

```powershell
.\bank.exe
```

On Linux:

```bash
./bank
```

Ensure that the MySQL server is running and the database has been initialized before starting the application.

## 11. Application Menu

The application provides a simple menu-driven interface.

```text
================================
       BANK MANAGEMENT SYSTEM
================================

1. Account Management
2. Transaction Management
3. Report Management
4. Exit

Enter your choice:
```

### Account Management

Provides options to open, search and close accounts and check account balances.

### Transaction Management

Provides options to deposit money, withdraw money, transfer funds and view transaction history.

### Report Management

Provides options to generate sorted reports and calculate the total balance across active accounts.

### Exit

Terminates the application and releases allocated resources and the database connection.

## 12. Work Division and Team Contributions

The project was collaboratively developed by a team of six members, with responsibilities distributed across different modules.

| Sr. No. | Work / Module | Team Member |
|---|---|---|
| 1 | Main Program (main.c) | Swara Matele |
| 2 | Database Design and README | Sakshi Pisal |
| 3 | Data Structures | Prajakta Mohite |
| 4 | Account Operations | Khushi Deshmukh |
| 5 | Transaction Management | Grishma Bhoir |
| 6 | Report Management | Srushti Pisal |

Each team member contributed to a specific part of the application, helping integrate programming concepts, data structures and database operations into a single project.

## 13. Limitations

Although the application demonstrates essential banking functionalities, there are certain areas that can be improved:

- The application currently uses a console-based interface.
- Advanced banking features are not included.
- Security mechanisms can be further strengthened.
- The application does not currently provide separate administrator and customer interfaces.
- Additional database validation and recovery mechanisms can be implemented.

## 14. Future Scope

The project can be enhanced with additional functionalities in the future:

- Develop a graphical user interface (GUI).
- Implement secure user authentication and password encryption.
- Introduce administrator and customer login systems.
- Add account statements with date-wise transaction filtering.
- Implement automated report generation.
- Improve transaction security and recovery mechanisms.
- Introduce additional banking functionalities.
- Develop an online banking interface.

## 15. Conclusion

The Bank Management System demonstrates the practical integration of **C Programming, Data Structures and MySQL Database Management**.

Through this project, we implemented essential banking operations such as account management, deposits, withdrawals, fund transfers and report generation.

The project provided an opportunity to understand modular programming, database connectivity, SQL operations and the application of data structures in a real-world problem.

It also strengthened our understanding of teamwork, code integration, debugging and collaborative software development.

---

## 📋 Project Information

| Category | Details |
|---|---|
| Project Name | Bank Management System |
| Programming Language | C |
| Database | MySQL |
| Database Connectivity | MySQL Connector/C |
| Compiler | GCC |
| Data Structures | BST, Linked List, Circular Queue, Array |
| Sorting Algorithm | Bubble Sort |
| IDE | Visual Studio Code |
| Project Type | Data Structures Using C with MySQL |
| Team Size | 6 Members |

---

**Developed as an academic team project.**
