#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <mysql.h>

#define DB_HOST     "localhost"
#define DB_USER     "root"
#define DB_PASSWORD "sakshi2006"
#define DB_NAME     "BankManagementSystem"
#define DB_PORT     3306


#define MAX_MINISTATEMENT 5    

struct MiniTransaction
{
    int    transaction_id;
    int    account_number;
    char   accountholder_name[100];
    char   type[20];
    double amount;
    double balance;
};


struct MiniQueue
{
    int front;
    int rear;
    int count;
};


struct Account
{
    int    acc_no;
    char   holder_name[100];
    char   password[7];         
    char   phone[16];
    int    age;
    char   gender;               
    char   address[100];
    char   type;                 
    char   status;              
    double balance;

    struct MiniQueue       queue;
    struct MiniTransaction mini[MAX_MINISTATEMENT];

    struct Account *left;
    struct Account *right;
};


struct Transaction
{
    int    transaction_id;
    int    account_number;
    int    receiver_account;     
    char   accountholder_name[100];
    char   type[20];
    double amount;
    double balance_after;
    struct Transaction *next;
};

MYSQL *conn = NULL;



void clear_input(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
        
}


int read_line(const char *msg, char *buf, size_t size)
{
    size_t len;

    printf("%s", msg);

    if (fgets(buf, (int)size, stdin) == NULL)
    {
        buf[0] = '\0';
        return 0;
    }

    len = strlen(buf);

    if (len > 0 && buf[len - 1] == '\n')
    {
        buf[len - 1] = '\0';
        return 1;
    }
    {
        int next = getchar();

        if (next == '\n' || next == EOF)
        {
            return 1;
        }

        clear_input();      /* really too long: discard the rest */
        return 0;
    }
}

int read_int(const char *msg, int *out)
{
    char line[64], *end;
    long v;

    if (!read_line(msg, line, sizeof(line)) || line[0] == '\0')
        return 0;

    v = strtol(line, &end, 10);

    while (*end == ' ' || *end == '\t')
        end++;

    if (*end != '\0')
        return 0;

    *out = (int)v;
    return 1;
}

int read_double(const char *msg, double *out)
{
    char line[64], *end;
    double v;

    if (!read_line(msg, line, sizeof(line)) || line[0] == '\0')
        return 0;

    v = strtod(line, &end);

    while (*end == ' ' || *end == '\t')
        end++;

    if (*end != '\0')
        return 0;

    *out = v;
    return 1;
}

int read_char(const char *msg, char *out)
{
    char line[16];

    if (!read_line(msg, line, sizeof(line)) || line[0] == '\0')
        return 0;

    *out = line[0];
    return 1;
}


int dbExec(const char *sql)
{
    if (mysql_query(conn, sql))
    {
        printf("Database error: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}


void dbEscape(const char *src, char *dst)
{
    mysql_real_escape_string(conn, dst, src, (unsigned long)strlen(src));
}

int dbConnect(void)
{
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialisation failed.\n");
        return 0;
    }

    if (mysql_real_connect(conn, DB_HOST, DB_USER, DB_PASSWORD,
                           DB_NAME, DB_PORT, NULL, 0) == NULL)
    {
        printf("Could not connect to database: %s\n", mysql_error(conn));
        mysql_close(conn);
        conn = NULL;
        return 0;
    }

    return 1;
}


#include "account.c"
#include "transaction.c"
#include "report.c"

int main(void)
{
    int choice = -1;

    if (!dbConnect())
    {
        return 1;
    }

    
    load_accounts();
    load_transactions();

    do
    {
        printf("\n========== BANK MANAGEMENT SYSTEM ==========\n");
        printf("1. Account Management\n");
        printf("2. Transactions\n");
        printf("3. Reports\n");
        printf("4. Exit\n");

        if (!read_int("Enter Choice: ", &choice))
        {
            choice = -1;
        }

        switch (choice)
        {
            case 1:
                AccountMenu();
                break;

            case 2:
                transactionMenu();
                break;

            case 3:
                generateReport();
                break;

            case 4:
                printf("\nThank you for banking with us. Goodbye!\n");
                break;

            default:
                printf("Invalid Choice.\n");
        }
    }
    while (choice != 4);

    
    free_transactions();
    free_tree(root);
    mysql_close(conn);

    return 0;
}
