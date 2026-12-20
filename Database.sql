


CREATE DATABASE IF NOT EXISTS BankManagementSystem;

USE BankManagementSystem;



CREATE TABLE Account (
    account_number INT PRIMARY KEY,
    account_holder_name VARCHAR(100) NOT NULL,
    password VARCHAR(6) NOT NULL,
    phone VARCHAR(15),
    age INT,
    gender CHAR(1),
    address VARCHAR(100),
    account_type ENUM('Savings', 'Current') NOT NULL,
    balance DECIMAL(12,2) NOT NULL,
    status ENUM('Active', 'Closed') DEFAULT 'Active',

    CHECK (age BETWEEN 18 AND 120),

    CHECK (gender IN ('M', 'F', 'O')),

    CHECK (
        balance >= CASE
            WHEN account_type = 'Savings' THEN 500
            WHEN account_type = 'Current' THEN 3000
        END
    )
);



CREATE TABLE Transactions (
    transaction_id INT AUTO_INCREMENT PRIMARY KEY,
    account_number INT NOT NULL,
    receiver_account INT DEFAULT NULL,
    account_holder_name VARCHAR(100) NOT NULL,
    type ENUM(
        'Deposit',
        'Withdraw',
        'Transfer Out',
        'Transfer In'
    ) NOT NULL,
    amount DECIMAL(12,2) NOT NULL,
    balance DECIMAL(12,2) NOT NULL,
    transaction_date DATETIME DEFAULT CURRENT_TIMESTAMP,

    FOREIGN KEY (account_number)
        REFERENCES Account(account_number),

    FOREIGN KEY (receiver_account)
        REFERENCES Account(account_number),

    CHECK (amount > 0),
    CHECK (balance >= 0)
);



INSERT INTO Account
(account_number, account_holder_name, password,
 phone, age, gender, address, account_type, balance)
VALUES

(1001, 'Rahul Patil', '123456',
 '9876543210', 25, 'M', 'Pune', 'Savings', 10000.00),

(1002, 'Priya Sharma', '234567',
 '9876543211', 22, 'F', 'Mumbai', 'Current', 15000.00),

(1003, 'Amit Shah', '345678',
 '9876543212', 30, 'M', 'Nashik', 'Savings', 8000.00);



CREATE INDEX idx_account_holder
ON Account(account_holder_name);

CREATE INDEX idx_transaction_account
ON Transactions(account_number);



SHOW TABLES;



SELECT * FROM Account;



SELECT * FROM Transactions;


DESC Account;



DESC Transactions;



SELECT SUM(balance) AS Total_Bank_Balance
FROM Account
WHERE status = 'Active';



SELECT *
FROM Transactions
WHERE account_number = 1001
ORDER BY transaction_id DESC
LIMIT 5;



SELECT *
FROM Transactions
WHERE account_number = 1001
ORDER BY transaction_id DESC;
