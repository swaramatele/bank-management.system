
struct Transaction *head = NULL;

struct Account* searchAccount(int accno)
{
    struct Account* acc = search(root, accno);

    if(acc != NULL && acc->status == 'A')
    {
        printf("Account found successfully!\n");
        return acc;
    }

    printf("Account not found!\n");
    return NULL;
}

int verifyPassword(struct Account* acc)
{
    char password[7];
    int i;

    if(!read_line("Enter 6-Digit Password: ", password, sizeof(password)))
    {
        return 0;
    }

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

    if(strcmp(acc->password, password) == 0)
    {
        return 1;
    }

    return 0;
}

double minimumBalance(struct Account* acc)
{
    if(acc->type == 'S')
    {
        printf("Saving Account detected.\n");
        printf("Minimum balance required is Rs. 500\n");

        return 500;
    }

    printf("Current Account detected.\n");
    printf("Minimum balance required is Rs. 3000\n");

    return 3000;
}

int setBalanceDB(int accno, double balance)
{
    char sql[128];

    snprintf(sql, sizeof(sql),
             "UPDATE Account SET balance = %.2f WHERE account_number = %d",
             balance, accno);

    return dbExec(sql);
}


int logTransactionDB(int accno, int receiver, const char name[],
                     const char type[], double amount, double balance)
{
    char escName[256], receiverText[16], sql[1024];

    dbEscape(name, escName);

    if(receiver == 0)
    {
        strcpy(receiverText, "NULL");
    }
    else
    {
        snprintf(receiverText, sizeof(receiverText), "%d", receiver);
    }

    snprintf(sql, sizeof(sql),
             "INSERT INTO Transactions (account_number, receiver_account, "
             "account_holder_name, type, amount, balance) "
             "VALUES (%d, %s, '%s', '%s', %.2f, %.2f)",
             accno, receiverText, escName, type, amount, balance);

    if(!dbExec(sql))
    {
        return 0;
    }

    return (int)mysql_insert_id(conn);
}

void saveTransaction(int id, int accno, int receiver, const char name[],
                     const char type[], double amount, double balance)
{
    struct Transaction *nn;

    nn = (struct Transaction *)malloc(sizeof(struct Transaction));

    if(nn == NULL)
    {
        printf("Unable to create transaction record.\n");
        return;
    }

    nn->transaction_id = id;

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

void addMiniStatement(struct Account* acc, int id, const char type[],
                      double amount, double balance)
{
    acc->queue.rear =
        (acc->queue.rear + 1) % MAX_MINISTATEMENT;

    if(acc->queue.count == MAX_MINISTATEMENT)
    {
        acc->queue.front =
            (acc->queue.front + 1) % MAX_MINISTATEMENT;
    }
    else
    {
        acc->queue.count++;
    }

    acc->mini[acc->queue.rear].transaction_id = id;

    acc->mini[acc->queue.rear].account_number = acc->acc_no;

    snprintf(acc->mini[acc->queue.rear].accountholder_name,
             sizeof(acc->mini[acc->queue.rear].accountholder_name),
             "%s", acc->holder_name);

    snprintf(acc->mini[acc->queue.rear].type,
             sizeof(acc->mini[acc->queue.rear].type),
             "%s", type);

    acc->mini[acc->queue.rear].amount = amount;

    acc->mini[acc->queue.rear].balance = balance;
}

void load_transactions(void)
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    if(mysql_query(conn,
            "SELECT transaction_id, account_number, IFNULL(receiver_account, 0), "
            "account_holder_name, type, amount, balance "
            "FROM Transactions ORDER BY transaction_id ASC"))
    {
        printf("Could not load transactions: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if(res == NULL)
    {
        return;
    }

    while((row = mysql_fetch_row(res)) != NULL)
    {
        int id = atoi(row[0]);
        int accno = atoi(row[1]);
        double amount = atof(row[5]);
        double balance = atof(row[6]);
        struct Account *acc;

        saveTransaction(id, accno, atoi(row[2]), row[3], row[4], amount, balance);

        acc = search(root, accno);

        if(acc != NULL)
        {
            addMiniStatement(acc, id, row[4], amount, balance);
        }
    }

    mysql_free_result(res);
}

void free_transactions(void)
{
    struct Transaction *temp;

    while(head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void deposit(struct Account* acc)
{
    double amount, newBalance;
    int id;

    if(!read_double("Enter Deposit Amount: ", &amount) || amount <= 0)
    {
        printf("Invalid Amount.\n");
        return;
    }

    newBalance = acc->balance + amount;

    if(!dbExec("START TRANSACTION") ||
       !setBalanceDB(acc->acc_no, newBalance) ||
       !(id = logTransactionDB(acc->acc_no, 0, acc->holder_name,
                               "Deposit", amount, newBalance)) ||
       !dbExec("COMMIT"))
    {
        dbExec("ROLLBACK");
        printf("Deposit Failed.\n");
        return;
    }

    acc->balance = newBalance;

    printf("\nDeposit Successful!\n");
    printf("Updated Balance: %.2lf\n", acc->balance);

    saveTransaction(id, acc->acc_no, 0, acc->holder_name,
                    "Deposit", amount, acc->balance);

    addMiniStatement(acc, id, "Deposit", amount, acc->balance);
}

void withdraw(struct Account* acc)
{
    double amount, newBalance;
    double minBalance;
    int id;

    if(!read_double("Enter Withdrawal Amount: ", &amount) || amount <= 0)
    {
        printf("Invalid Amount.\n");
        return;
    }

    minBalance = minimumBalance(acc);

    if(acc->balance - amount < minBalance)
    {
        printf("Insufficient Balance or Minimum Balance Required.\n");
        return;
    }

    newBalance = acc->balance - amount;

    if(!dbExec("START TRANSACTION") ||
       !setBalanceDB(acc->acc_no, newBalance) ||
       !(id = logTransactionDB(acc->acc_no, 0, acc->holder_name,
                               "Withdraw", amount, newBalance)) ||
       !dbExec("COMMIT"))
    {
        dbExec("ROLLBACK");
        printf("Withdrawal Failed.\n");
        return;
    }

    acc->balance = newBalance;

    printf("\nWithdrawal Successful!\n");
    printf("Updated Balance: %.2lf\n", acc->balance);

    saveTransaction(id, acc->acc_no, 0, acc->holder_name,
                    "Withdraw", amount, acc->balance);

    addMiniStatement(acc, id, "Withdraw", amount, acc->balance);
}

void transfer(struct Account* acc)
{
    int receiver;
    struct Account* rec;
    double amount;
    double minBalance;
    double newSender, newReceiver;
    int idOut, idIn;

    if(!read_int("Enter Receiver Account Number: ", &receiver))
    {
        printf("Invalid Account Number.\n");
        return;
    }

    rec = searchAccount(receiver);

    if(rec == NULL)
    {
        printf("Receiver Account Not Found.\n");
        return;
    }

    if(rec == acc)
    {
        printf("Cannot Transfer To Same Account.\n");
        return;
    }

    if(!read_double("Enter Transfer Amount: ", &amount) || amount <= 0)
    {
        printf("Invalid Amount.\n");
        return;
    }

    minBalance = minimumBalance(acc);

    if(acc->balance - amount < minBalance)
    {
        printf("Insufficient Balance or Minimum Balance Required.\n");
        return;
    }

    newSender = acc->balance - amount;
    newReceiver = rec->balance + amount;

    if(!dbExec("START TRANSACTION") ||
       !setBalanceDB(acc->acc_no, newSender) ||
       !setBalanceDB(rec->acc_no, newReceiver) ||
       !(idOut = logTransactionDB(acc->acc_no, rec->acc_no, acc->holder_name,
                                  "Transfer Out", amount, newSender)) ||
       !(idIn = logTransactionDB(rec->acc_no, acc->acc_no, rec->holder_name,
                                 "Transfer In", amount, newReceiver)) ||
       !dbExec("COMMIT"))
    {
        dbExec("ROLLBACK");
        printf("Transfer Failed.\n");
        return;
    }

    acc->balance = newSender;

    rec->balance = newReceiver;

    printf("\nTransfer Successful!\n");

    printf("Sender Balance: %.2lf\n", acc->balance);

    printf("Receiver Balance: %.2lf\n", rec->balance);

    saveTransaction(idOut, acc->acc_no, receiver,
                    acc->holder_name,
                    "Transfer Out", amount, acc->balance);

    addMiniStatement(acc, idOut, "Transfer Out", amount, acc->balance);

    saveTransaction(idIn, rec->acc_no,
                    acc->acc_no,
                    rec->holder_name,
                    "Transfer In", amount,
                    rec->balance);

    addMiniStatement(rec, idIn, "Transfer In", amount, rec->balance);
}

void miniStatement(struct Account* acc)
{
    int i, pos;

    if(acc->queue.count == 0)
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

    pos = acc->queue.front;

    for(i = 0; i < acc->queue.count; i++)
    {
        printf("%-12d %-18d %-20s %-20s %-15.2lf %-15.2lf\n",
               acc->mini[pos].transaction_id,
               acc->mini[pos].account_number,
               acc->mini[pos].accountholder_name,
               acc->mini[pos].type,
               acc->mini[pos].amount,
               acc->mini[pos].balance);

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
    int accno, choice;
    struct Account* acc;

    if(!read_int("\nEnter Account Number: ", &accno))
    {
        printf("Invalid Account Number.\n");
        return;
    }

    acc = searchAccount(accno);

    if(acc == NULL)
    {
        return;
    }

    if(verifyPassword(acc) == 0)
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

        if(!read_int("Enter Choice: ", &choice))
        {
            choice = -1;
        }

        switch(choice)
        {
            case 1:
                deposit(acc);
                break;

            case 2:
                withdraw(acc);
                break;

            case 3:
                transfer(acc);
                break;

            case 4:
                miniStatement(acc);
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
