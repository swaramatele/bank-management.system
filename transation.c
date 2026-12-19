
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MINISTATEMENT 5
#define MAX_ACCOUNTS 100

struct Account
{
    int account_number;
    char accountholder_name[100];
    char password[7];
    char account_type[20];
    double balance;
};

struct MiniTransaction
{
    int transaction_id;
    int account_number;
    char accountholder_name[100];
    char type[30];
    double amount;
    double balance;
};

struct MiniQueue
{
    int front;
    int rear;
    int count;
};

struct Transaction
{
    int transaction_id;
    int account_number;
    int receiver_account;
    char accountholder_name[100];
    char type[30];
    double amount;
    double balance_after;
    struct Transaction *next;
};

struct Account accounts[MAX_ACCOUNTS];
struct MiniTransaction mini[MAX_ACCOUNTS][MAX_MINISTATEMENT];
struct MiniQueue queue[MAX_ACCOUNTS];

int totalAccounts = 0;
int transaction_id = 1;

struct Transaction *head = NULL;

void initMiniQueues(void)
{
    int i;

    for(i = 0; i < MAX_ACCOUNTS; i++)
    {
        queue[i].front = 0;
        queue[i].rear = -1;
        queue[i].count = 0;
    }
}

int searchAccount(int accno)
{
    int i;

    for(i = 0; i < totalAccounts; i++)
    {
        if(accounts[i].account_number == accno)
        {
            printf("Account found successfully!\n");
            return i;
        }
    }

    printf("Account not found!\n");
    return -1;
}

int verifyPassword(int index)
{
    char password[7];
    int i;

    readLine("Enter 6-Digit Password: ", password, sizeof(password));

    if(strlen(password) != 6)
    {
        return 0;
    }

    for(i = 0; i < 6; i++)
    {
        if(password[i] < '0' || password[i] > '9')
        {
            return 0;
        }
    }

    if(strcmp(accounts[index].password, password) == 0)
    {
        return 1;
    }

    return 0;
}

double minimumBalance(int index)
{
    if(strcmp(accounts[index].account_type, "Saving") == 0)
    {
        printf("Saving Account detected.\n");
        printf("Minimum balance required is Rs. 500\n");

        return 500;
    }

    printf("Current Account detected.\n");
    printf("Minimum balance required is Rs. 3000\n");

    return 3000;
}

void saveTransaction(int accno, int receiver, char name[], char type[], double amount, double balance)
{
    struct Transaction *nn;

    nn = (struct Transaction *)malloc(sizeof(struct Transaction));

    if(nn == NULL)
    {
        printf("Unable to create transaction record.\n");
        return;
    }

    nn->transaction_id = transaction_id++;

    nn->account_number = accno;
    nn->receiver_account = receiver;

    snprintf(nn->accountholder_name,
             sizeof(nn->accountholder_name), "%s", name);

    snprintf(nn->type, sizeof(nn->type), "%s", type);

    nn->amount = amount;
    nn->balance_after = balance;

    nn->next = head;
    head = nn;
}

void addMiniStatement(int index, char type[],
                      double amount, double balance)
{
    queue[index].rear =
        (queue[index].rear + 1) % MAX_MINISTATEMENT;

    if(queue[index].count == MAX_MINISTATEMENT)
    {
        queue[index].front =
            (queue[index].front + 1) % MAX_MINISTATEMENT;
    }
    else
    {
        queue[index].count++;
    }

    mini[index][queue[index].rear].transaction_id = transaction_id - 1;

    mini[index][queue[index].rear].account_number =
        accounts[index].account_number;

    snprintf(mini[index][queue[index].rear].accountholder_name,
             sizeof(mini[index][queue[index].rear].accountholder_name),
             "%s", accounts[index].accountholder_name);

    snprintf(mini[index][queue[index].rear].type,
             sizeof(mini[index][queue[index].rear].type),
             "%s", type);

    mini[index][queue[index].rear].amount = amount;

    mini[index][queue[index].rear].balance = balance;
}

void deposit(int index)
{
    double amount;

    amount = readDouble("Enter Deposit Amount: ");

    if(amount <= 0)
    {
        printf("Invalid Amount.\n");
        return;
    }

    accounts[index].balance += amount;

    printf("\nDeposit Successful!\n");
    printf("Updated Balance: %.2lf\n",
           accounts[index].balance);

    saveTransaction(accounts[index].account_number, 0,
                    accounts[index].accountholder_name,
                    "Deposit", amount, accounts[index].balance);

    addMiniStatement(index, "Deposit", amount,
                     accounts[index].balance);
}

void withdraw(int index)
{
    double amount;
    double minBalance;

    amount = readDouble("Enter Withdrawal Amount: ");

    if(amount <= 0)
    {
        printf("Invalid Amount.\n");
        return;
    }

    minBalance = minimumBalance(index);

    if(accounts[index].balance - amount < minBalance)
    {
        printf("Insufficient Balance or Minimum Balance Required.\n");
        return;
    }

    accounts[index].balance -= amount;

    printf("\nWithdrawal Successful!\n");
    printf("Updated Balance: %.2lf\n", accounts[index].balance);

    saveTransaction(accounts[index].account_number, 0,
                    accounts[index].accountholder_name,
                    "Withdraw", amount, accounts[index].balance);

    addMiniStatement(index, "Withdraw", amount,
                     accounts[index].balance);
}

void transfer(int index)
{
    int receiver, receiverIndex;
    double amount;
    double minBalance;

    receiver = readInt("Enter Receiver Account Number: ");

    receiverIndex = searchAccount(receiver);

    if(receiverIndex == -1)
    {
        printf("Receiver Account Not Found.\n");
        return;
    }

    if(receiverIndex == index)
    {
        printf("Cannot Transfer To Same Account.\n");
        return;
    }

    amount = readDouble("Enter Transfer Amount: ");

    if(amount <= 0)
    {
        printf("Invalid Amount.\n");
        return;
    }

    minBalance = minimumBalance(index);

    if(accounts[index].balance - amount < minBalance)
    {
        printf("Insufficient Balance or Minimum Balance Required.\n");
        return;
    }

    accounts[index].balance -= amount;

    accounts[receiverIndex].balance += amount;

    printf("\nTransfer Successful!\n");

    printf("Sender Balance: %.2lf\n", accounts[index].balance);

    printf("Receiver Balance: %.2lf\n", accounts[receiverIndex].balance);

    saveTransaction(accounts[index].account_number, receiver,
                    accounts[index].accountholder_name,
                    "Transfer Out", amount, accounts[index].balance);

    addMiniStatement(index, "Transfer Out", amount,
                     accounts[index].balance);

    saveTransaction(accounts[receiverIndex].account_number,
                    accounts[index].account_number,
                    accounts[receiverIndex].accountholder_name,
                    "Transfer In", amount,
                    accounts[receiverIndex].balance);

    addMiniStatement(receiverIndex, "Transfer In", amount,
                     accounts[receiverIndex].balance);
}

void miniStatement(int index)
{
    int i, pos;

    if(queue[index].count == 0)
    {
        printf("\nNo Transactions Available.\n");
        return;
    }

    printf("\nMINI STATEMENT\n");

    printf("%-12s %-18s %-20s %-20s %-15s %-15s\n",
           "ID",
           "Account",
           "Holder Name",
           "Transaction Type",
           "Amount",
           "Balance");

    pos = queue[index].front;

    for(i = 0; i < queue[index].count; i++)
    {
        printf("%-12d %-18d %-20s %-20s %-15.2lf %-15.2lf\n",
               mini[index][pos].transaction_id,
               mini[index][pos].account_number,
               mini[index][pos].accountholder_name,
               mini[index][pos].type,
               mini[index][pos].amount,
               mini[index][pos].balance);

        pos = (pos + 1) % MAX_MINISTATEMENT;
    }
}

void fullHistory(int accno)
{
    struct Transaction *temp;
    int found = 0;

    temp = head;

    printf("\nFULL TRANSACTION HISTORY\n");

    printf("%-8s %-12s %-18s %-15s %-15s %-15s\n",
           "ID",
           "Account",
           "Holder Name",
           "Type",
           "Amount",
           "Balance");

    while(temp != NULL)
    {
        if(temp->account_number == accno)
        {
            printf("%-8d %-12d %-18s %-15s %-15.2lf %-15.2lf\n",
                   temp->transaction_id,
                   temp->account_number,
                   temp->accountholder_name,
                   temp->type,
                   temp->amount,
                   temp->balance_after);

            found = 1;
        }

        temp = temp->next;
    }

    if(found == 0)
    {
        printf("No Transaction History Found.\n");
    }
}

void transactionMenu(void)
{
    int accno, index, choice;

    accno = readInt("\nEnter Account Number: ");

    index = searchAccount(accno);

    if(index == -1)
    {
        return;
    }

    if(verifyPassword(index) == 0)
    {
        printf("Incorrect Password.\n");
        return;
    }

    do
    {
        printf("\n===== TRANSACTION MENU =====\n");

        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Transfer\n");
        printf("4. Mini Statement\n");
        printf("5. Full Transaction History\n");
        printf("6. Exit\n");

        choice = readInt("Enter Choice: ");

        switch(choice)
        {
            case 1:
                deposit(index);
                break;

            case 2:
                withdraw(index);
                break;

            case 3:
                transfer(index);
                break;

            case 4:
                miniStatement(index);
                break;

            case 5:
                fullHistory(accno);
                break;

            case 6:
                return;

            default:
                printf("Invalid Choice.\n");
        }

    }
    while(1);
}
