# 🏦 Bank Management System

A menu-driven **Bank Management System** developed using **C Programming, Data Structures and MySQL**. The project aims to simulate basic banking operations through a structured application that supports account management, financial transactions and report generation.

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

The application follows a modular programming approach, where different operations are divided into separate C source files. MySQL is integrated as the backend database to store and retrieve banking information.

The primary focus of this project is to demonstrate how C programming, data structures and database connectivity can work together to develop a practical application.

## 2. Project Objectives

The major objectives of this project are:

- To develop a menu-driven banking application using C programming.
- To implement data structures in practical banking operations.
- To provide an efficient system for opening, searching and closing bank accounts.
- To perform essential banking transactions such as deposits, withdrawals and fund transfers.
- To integrate C programming with a MySQL database.
- To maintain account information and transaction history.
- To generate sorted reports and calculate the total bank balance.
- To apply modular programming principles for better code organization.
- To understand database connectivity using MySQL Connector/C.

## 3. Features

### A. Account Management

The account management module handles customer bank accounts.

- **Open Account:** Create a new bank account and store customer details.
- **Search Account:** Search for an existing account using its account number.
- **Close Account:** Remove or close an existing bank account.
- **Check Balance:** Display the current balance of an account.
- **Minimum Balance:** Maintain the required minimum balance according to the system's configured rules.

### B. Transaction Management

This module handles financial operations between bank accounts.

- **Deposit:** Add money to an existing bank account.
- **Withdraw:** Withdraw money while validating the available balance and minimum balance requirements.
- **Fund Transfer:** Transfer money between two valid bank accounts.
- **Transaction History:** Maintain records of financial transactions.
- **Balance Validation:** Check account balances before processing withdrawals and transfers.

### C. Report Management

The report management module provides account-related information and financial summaries.

- Generate sorted bank account reports.
- Display account-related information.
- Calculate the total balance maintained across bank accounts.
- Retrieve relevant information from the database.

## 4. Technologies Used

| Technology | Purpose |
|---|---|
| C Programming | Application development and banking logic |
| MySQL | Database management and persistent storage |
| MySQL Connector/C | Connectivity between C and MySQL |
| GCC Compiler | Compilation of C source files |
| Visual Studio Code | Development environment |
| SQL | Database creation and management |

## 5. Data Structures Implemented

The project incorporates different data structures to organize and process banking information.

| Data Structure | Application |
|---|---|
| Array | Storing and managing collections of data |
| Binary Search Tree (BST) | Organizing account-related data for efficient searching |
| Linked List | Maintaining dynamically organized transaction records |
| Circular Queue | Managing data in a circular queue structure |

**Importance of Data Structures:**

- Improve the organization of application data.
- Provide suitable mechanisms for searching and accessing records.
- Support dynamic data management.
- Demonstrate the practical application of DSA concepts.

The project combines these data structures with MySQL for database-backed storage.

## 6. Project Architecture

The application follows a modular architecture consisting of three major functional modules and a main control module.

**Application Flow:**

```text
              BANK MANAGEMENT SYSTEM
                       |
                       v
                  main.c
                       |
              Database Connection
                       |
             Main Menu / Navigation
                       |
          +------------+------------+
          |            |            |
          v            v            v
      Account      Transaction    Report
     Management    Management   Management
          |            |            |
      account.c   transaction.c  report.c
          |            |            |
          +------------+------------+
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
- Controls the overall execution of the program.

**2. account.c – Account Management**

- Handles account creation and closure.
- Provides account searching functionality.
- Manages account balance-related operations.
- Performs account-related validations.

**3. transaction.c – Transaction Management**

- Handles deposits and withdrawals.
- Performs fund transfers between accounts.
- Maintains transaction records.
- Validates transaction conditions.

**4. report.c – Report Management**

- Generates sorted account reports.
- Calculates the total bank balance.
- Displays relevant account and financial information.

**5. database.sql – Database Script**

- Contains SQL commands for database and table creation.
- Defines the database structure required by the application.

## 7. Project Directory Structure

The project is organized into separate source files to maintain modularity and simplify development.

```text
Bank-Management-System/
│
├── main.c
│
├── account.c
│
├── transaction.c
│
├── report.c
│
├── database.sql
│
└── README.md
```

| File | Description |
|---|---|
| main.c | Main program, menu handling and database connection |
| account.c | Account management operations |
| transaction.c | Deposit, withdrawal, transfer and transaction history |
| report.c | Report generation and financial calculations |
| database.sql | Database and table creation script |
| README.md | Project documentation |

## 8. Database Design

**Database Name:** `BankDB`

The application uses MySQL to store banking information persistently.

The database is responsible for maintaining the information required by the account management, transaction management and reporting modules.

The SQL script `database.sql` contains the database initialization and table definitions.

Database integration is performed through MySQL Connector/C, which allows the C application to execute SQL queries and communicate with the MySQL server.

### Database Setup

**Step 1: Open MySQL**

Open the MySQL command-line client or terminal.

```bash
mysql -u root -p
```

Enter your MySQL password.

**Step 2: Create the Database**

```sql
CREATE DATABASE IF NOT EXISTS BankDB;

USE BankDB;
```

**Step 3: Import the SQL File**

Open the terminal in the project directory and execute:

```bash
mysql -u root -p BankDB < database.sql
```

This command imports the SQL script into the `BankDB` database.

*Note: If your database.sql file already contains database creation and USE statements, ensure that they are consistent with the database name used by the application.*

**Step 4: Verify Database Creation**

```sql
SHOW DATABASES;

USE BankDB;

SHOW TABLES;
```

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
git clone [https://github.com/swaramatele/bank-management.system](https://github.com/swaramatele/bank-management.system)
```

Navigate to the project directory:

```bash
cd Bank-Management-System
```

### Configure Database Connectivity

Before executing the application:

1. Ensure that the MySQL server is running.
2. Verify the database name.
3. Configure the database connection credentials in the application.
4. Ensure that MySQL Connector/C is correctly installed.
5. Configure the required MySQL header and library paths.

## 10. Compilation and Execution

The project uses GCC for compilation and MySQL Connector/C for database connectivity.

### Compilation

Basic compilation command:

```bash
gcc main.c -o bank -I"C:/Program Files/MySQL/MySQL Server 26.10/include" -L"C:/Program Files/MySQL/MySQL Server 26.10/lib" -lmysql
.\bank
```

If MySQL Connector/C is not configured globally, specify the appropriate include and library paths.


### Execution

On Windows:

```bash
bank.exe
```

On Linux:

```bash
./bank
```

**Note:** Ensure that the MySQL server is running and the database has been initialized before starting the application.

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

Provides options to generate sorted reports and calculate the total bank balance.

### Exit

Terminates the application.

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
- The application can be extended to support multiple user roles.
- Additional database validation and recovery mechanisms can be implemented.

## 14. Future Scope

The project can be enhanced with additional functionalities in the future:

- Develop a graphical user interface (GUI).
- Implement secure user authentication and password encryption.
- Introduce administrator and customer login systems.
- Add account statements with date-wise transaction filtering.
- Implement automated report generation.
- Introduce improved transaction security and rollback mechanisms.
- Add support for different account types.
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
| IDE | Visual Studio Code |
| Project Type | Data Structures Using C with MySQL |
| Team Size | 6 Members |

---

**Developed as an academic team project.**
