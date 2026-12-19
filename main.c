
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
void AccountMenu(void);        
void initMiniQueues(void);     
void transactionMenu(void);    
void generateReport(void);     

#define ADMIN_PASSWORD "admin123"

void clear_input(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

static int get_line(char *buf, size_t size)
{
    size_t len;

    if (fgets(buf, (int)size, stdin) == NULL)
        exit(0);

    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        return 1;
    }

    clear_input();
    return 0;
}

int read_line(const char *prompt, char *buf, size_t size)
{
    printf("%s", prompt);
    return get_line(buf, size);
}

int read_int(const char *prompt, int *out)
{
    char input[100];
    char extra;

    printf("%s", prompt);
    get_line(input, sizeof input);
    return sscanf(input, " %d %c", out, &extra) == 1;
}

int read_double(const char *prompt, double *out)
{
    char input[100];
    char extra;

    printf("%s", prompt);
    get_line(input, sizeof input);
    return sscanf(input, " %lf %c", out, &extra) == 1 && isfinite(*out);
}

int read_char(const char *prompt, char *out)
{
    char input[100];
    char extra;

    printf("%s", prompt);
    get_line(input, sizeof input);
    return sscanf(input, " %c %c", out, &extra) == 1;
}

void readLine(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    get_line(buf, (size_t)size);
}

int readInt(const char *prompt)
{
    int value;

    while (!read_int(prompt, &value))
        printf("Invalid input. Enter a number.\n");

    return value;
}

double readDouble(const char *prompt)
{
    double value;

    while (!read_double(prompt, &value))
        printf("Invalid input. Enter an amount.\n");

    return value;
}



static int adminLogin(void)
{
    char pw[32];
    int tries;

    for (tries = 1; tries <= 3; tries++) {
        read_line("Administrator Password: ", pw, sizeof pw);

        if (strcmp(pw, ADMIN_PASSWORD) == 0) {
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

    printf("===== BANK MANAGEMENT SYSTEM =====\n");

    if (!adminLogin()) {
        printf("Access denied.\n");
        return 1;
    }

    do {
        printf("\n===== MAIN MENU =====\n");
        printf("1. Account Management\n");
        printf("2. Transactions\n");
        printf("3. Reports\n");
        printf("4. Exit\n");

        choice = readInt("Enter Choice: ");

        switch (choice) {
            case 1: AccountMenu(); break;
            case 2: transactionMenu(); break;
            case 3:
#ifdef USE_REPORT
                generateReport();
#else
                printf("Report module not built (needs MySQL). See main.c.\n");
#endif
                break;
            case 4: break;
            default: printf("Invalid Choice.\n");
        }

    } while (choice != 4);

    printf("Thank you for banking with us!\n");
    return 0;
}
