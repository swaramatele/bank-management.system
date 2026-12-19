#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "common.h"
#include "account.h"
#include "transaction.h"
#include "report.h"

#define ACCOUNTS_FILE "accounts.txt"
#define TXN_FILE "transactions.txt"

void clearBuffer(void)
{
    int c;
    while((c = getchar()) != '\n' && c != EOF) { }
}

static void getLine(char *input, int size)
{
    if(fgets(input, size, stdin) == NULL)
        exit(0);
    if(strchr(input, '\n') == NULL)
        clearBuffer();
}

int readInt(const char *prompt)
{
    char input[100];
    int value;
    char extra;

    while(1)
    {
        printf("%s", prompt);
        getLine(input, sizeof input);

        if(sscanf(input, " %d %c", &value, &extra) == 1)
            return value;

        printf("Invalid input. Enter a number.\n");
    }
}

double readAmount(const char *prompt)
{
    char input[100];
    double value;
    char extra;
   while(1)
    {
        printf("%s", prompt);
        getLine(input, sizeof input);

        if(sscanf(input, " %lf %c", &value, &extra) == 1 && isfinite(value))
            return value;

        printf("Invalid input. Enter an amount.\n");
    }
}

void readLine(const char *prompt, char *buf, int size)
{
    int len;

    printf("%s", prompt);
    getLine(buf, size);

    len = (int)strlen(buf);
    if(len > 0 && buf[len - 1] == '\n')
        buf[len - 1] = '\0';
}


#ifndef TRANSACTION_STANDALONE

static void saveData(void)
{
    FILE *f;

    f = fopen(ACCOUNTS_FILE, "w");
    if(f == NULL) { printf("Warning: could not save accounts.\n"); return; }
    saveAccounts(f);
    fclose(f);

    f = fopen(TXN_FILE, "w");
    if(f == NULL) { printf("Warning: could not save transactions.\n"); return; }
    saveTransactions(f);
    fclose(f);
}

static void loadData(void)
{
    FILE *f;

    f = fopen(ACCOUNTS_FILE, "r");
    if(f == NULL)
        return;

    loadAccounts(f);
    fclose(f);

    f = fopen(TXN_FILE, "r");
    if(f != NULL)
    {
        loadTransactions(f);
        fclose(f);
    }
}

static int adminLogin(void)
{
    char pw[32];
    int tries;

    for(tries = 1; tries <= 3; tries++)
    {
        readLine("Administrator Password: ", pw, sizeof pw);

        if(strcmp(pw, ADMIN_PASSWORD) == 0)
        {
            printf("Welcome, Administrator.\n");
            return 1;
        }

        printf("Wrong password (%d/3).\n", tries);
    }

    return 0;
}

int main(void)
{
    int choice;

    initMiniQueues();
    loadData();            

    printf("===== BANK MANAGEMENT SYSTEM =====\n");

    if(!adminLogin())
    {
        printf("Access denied.\n");
        freeTransactions();
        return 1;
    }

    do
    {
        printf("\n===== MAIN MENU =====\n");
        printf("1. Account Management\n");
        printf("2. Transactions\n");
        printf("3. Reports\n");
        printf("4. Exit\n");

        choice = readInt("Enter Choice: ");

        switch(choice)
        {
            case 1: accountMenu(); break;
            case 2: transactionMenu(); break;
            case 3: reportMenu(); break;
            case 4: break;
            default: printf("Invalid Choice.\n");
        }

        saveData();

    } while(choice != 4);

    printf("Thank you for banking with us!\n");

    freeTransactions();
    return 0;
}
#endif
