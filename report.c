#define MAX_REPORT 500

struct ReportAccount
{
    int acc_no;
    char name[100];
    double balance;
};

static struct ReportAccount a[MAX_REPORT];
static int count = 0;

void fetchReport()
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    if(mysql_query(conn, "SELECT account_number, account_holder_name, balance FROM Account WHERE status = 'Active'"))
    {
        printf("Query Error!\n");
        return;
    }

    res = mysql_store_result(conn);

    if(res == NULL)
    {
        printf("Query Error!\n");
        return;
    }

    while((row = mysql_fetch_row(res)) != NULL && count < MAX_REPORT)
    {
        a[count].acc_no = atoi(row[0]);
        strcpy(a[count].name, row[1]);
        a[count].balance = atof(row[2]);
        count++;
    }

    mysql_free_result(res);
}

void sortReport()
{
    int i, j;
    struct ReportAccount temp;

    for(i = 0; i < count - 1; i++)
    {
        for(j = 0; j < count - i - 1; j++)
        {
            if(a[j].acc_no > a[j+1].acc_no)
            {
                temp = a[j];
                a[j] = a[j+1];
                a[j+1] = temp;
            }
        }
    }
}

void displayReport()
{
    int i;

    printf("\nACCOUNT DETAILS\n");
    printf("Acc No\tName\tBalance\n");

    for(i = 0; i < count; i++)
    {
        printf("%d\t%s\t%.2f\n",
               a[i].acc_no, a[i].name, a[i].balance);
    }
}

void totalMoney()
{
    int i;
    double total = 0;

    for(i = 0; i < count; i++)
    {
        total = total + a[i].balance;
    }

    printf("\nTotal Money in Bank = %.2f\n", total);
}

void generateReport()
{
    int ch = -1;

    count = 0;
    fetchReport();

    if(count == 0)
    {
        printf("\nNo records found!\n");
        return;
    }

    sortReport();

    do
    {
        printf("\n===== REPORT MENU =====\n");
        printf("1. Display All Accounts\n");
        printf("2. Display Sorted Accounts\n");
        printf("3. Total Money in Bank\n");
        printf("4. Total Number of Accounts\n");
        printf("5. Exit Report\n");

        printf("Enter your choice: ");

        if(scanf("%d", &ch) != 1)
        {
            ch = -1;
        }

        clear_input();

        switch(ch)
        {
            case 1:
                displayReport();
                break;

            case 2:
                sortReport();
                displayReport();
                break;

            case 3:
                totalMoney();
                break;

            case 4:
                printf("\nTotal Accounts = %d\n", count);
                break;

            case 5:
                printf("\nExiting Report Menu...\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while(ch != 5);
}
