#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SAVINGS_MIN_BALANCE 500.0
#define CURRENT_MIN_BALANCE 3000.0
#define DATA_FILE   "accounts.txt"
#define MIN_AGE     18
#define MAX_AGE     120
#define MAX_ACCOUNTS 100

struct Account {
    int acc_no;
    char holder_name[50];
    char phone[15];
    int age;
    char gender;
    char address[100];
    char type;
    double balance;
    struct Account *left, *right;
};

struct Account* root = NULL;
int next_acc_no = 1001;

double min_balance_for(char type)
{
    return type == 'C' ? CURRENT_MIN_BALANCE : SAVINGS_MIN_BALANCE;
}

const char* type_text(char type)
{
    return type == 'C' ? "Current" : "Savings";
}

int same_text(const char* a, const char* b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

char parse_type(const char* s)
{
    if (same_text(s, "savings") || same_text(s, "savings account")) return 'S';
    if (same_text(s, "current") || same_text(s, "current account")) return 'C';
    return 0;
}

struct Account* create_node(const struct Account* src)
{
    struct Account* n = (struct Account*)malloc(sizeof(struct Account));
    if (n == NULL) return NULL;
    *n = *src;
    n->left = NULL;
    n->right = NULL;
    return n;
}

struct Account* insert(struct Account* node, struct Account* new_node)
{
    if (node == NULL) return new_node;
    if (new_node->acc_no < node->acc_no)
        node->left = insert(node->left, new_node);
    else if (new_node->acc_no > node->acc_no)
        node->right = insert(node->right, new_node);
    return node;
}

struct Account* search(struct Account* node, int acc_no)
{
    if (node == NULL) return NULL;
    if (acc_no == node->acc_no) return node;
    if (acc_no < node->acc_no) return search(node->left, acc_no);
    return search(node->right, acc_no);
}

struct Account* find_min(struct Account* node)
{
    while (node->left != NULL) node = node->left;
    return node;
}

struct Account* delete_node(struct Account* node, int acc_no)
{
    if (node == NULL) return NULL;
    if (acc_no < node->acc_no)
        node->left = delete_node(node->left, acc_no);
    else if (acc_no > node->acc_no)
        node->right = delete_node(node->right, acc_no);
    else {
        if (node->left == NULL) {
            struct Account* temp = node->right;
            free(node);
            return temp;
        }
        if (node->right == NULL) {
            struct Account* temp = node->left;
            free(node);
            return temp;
        }
        struct Account* succ = find_min(node->right);
        struct Account* l = node->left;
        struct Account* r = node->right;
        *node = *succ;
        node->left = l;
        node->right = r;
        node->right = delete_node(node->right, node->acc_no);
    }
    return node;
}

void inorder(struct Account* node)
{
    if (node == NULL) return;
    inorder(node->left);
    printf("%-8d %-18s %-8s %-4d %-3c %-12s %10.2f\n",
           node->acc_no, node->holder_name, type_text(node->type), node->age,
           node->gender, node->phone, node->balance);
    inorder(node->right);
}

void free_tree(struct Account* node)
{
    if (node == NULL) return;
    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

int valid_phone(const char* p)
{
    if (strlen(p) != 10) return 0;
    for (int i = 0; p[i]; i++)
        if (p[i] < '0' || p[i] > '9') return 0;
    return 1;
}

const char* gender_text(char g)
{
    return g == 'M' ? "Male" : g == 'F' ? "Female" : "Other";
}

void print_account(const struct Account* a)
{
    printf("Acc No              : %d\nAccount type        : %s\n"
           "Account Holder Name : %s\nAge                 : %d\n"
           "Gender              : %s\nPhone               : %s\n"
           "Address             : %s\nBalance             : %.2f\n",
           a->acc_no, type_text(a->type), a->holder_name, a->age,
           gender_text(a->gender), a->phone, a->address, a->balance);
}

void save_node(FILE* f, struct Account* node)
{
    if (node == NULL) return;
    fprintf(f, "%d|%s|%s|%d|%c|%s|%.2f|%c\n",
            node->acc_no, node->holder_name, node->phone, node->age,
            node->gender, node->address, node->balance, node->type);
    save_node(f, node->left);
    save_node(f, node->right);
}

void save_accounts(void)
{
    FILE* f = fopen(DATA_FILE, "w");
    if (f == NULL) { printf("Could not save accounts.\n"); return; }
    save_node(f, root);
    fclose(f);
}

void load_accounts(void)
{
    FILE* f = fopen(DATA_FILE, "r");
    if (f == NULL) return;

    char line[400];
    while (fgets(line, sizeof(line), f)) {
        struct Account a;
        char gender = 'O', type = 'S';
        memset(&a, 0, sizeof(a));
        int got = sscanf(line, "%d|%49[^|]|%14[^|]|%d|%c|%99[^|]|%lf|%c",
                         &a.acc_no, a.holder_name, a.phone, &a.age,
                         &gender, a.address, &a.balance, &type);
        if (got >= 7) {
            a.gender = gender;
            a.type = (got == 8 && type == 'C') ? 'C' : 'S';
            struct Account* n = create_node(&a);
            if (n == NULL) break;
            root = insert(root, n);
            if (a.acc_no >= next_acc_no) next_acc_no = a.acc_no + 1;
        }
    }
    fclose(f);
}

void open_account(void)
{
    struct Account a;
    char type_in[20];
    char g;
    memset(&a, 0, sizeof(a));

    printf("\n");
    read_line("Account type (Savings / Current): ", type_in, sizeof(type_in));
    a.type = parse_type(type_in);
    if (a.type == 0) { printf("Type Savings or Current.\n"); return; }

    if (!read_double("Initial deposit: ", &a.balance)) { printf("Invalid amount.\n"); return; }
    if (a.balance < min_balance_for(a.type)) {
        printf("A %s account needs a minimum opening balance of %.2f.\n",
               type_text(a.type), min_balance_for(a.type));
        return;
    }

    if (!read_line("Account Holder Name: ", a.holder_name, sizeof(a.holder_name))) {
        printf("Too long (max %zu characters).\n", sizeof(a.holder_name) - 1);
        return;
    }
    if (a.holder_name[0] == '\0') { printf("Account Holder Name cannot be empty.\n"); return; }
    if (strchr(a.holder_name, '|')) { printf("Account Holder Name cannot contain '|'.\n"); return; }

    if (!read_int("Age: ", &a.age)) { printf("Invalid age.\n"); return; }
    if (a.age < MIN_AGE || a.age > MAX_AGE) {
        printf("Age must be between %d and %d.\n", MIN_AGE, MAX_AGE);
        return;
    }

    if (!read_char("Gender (M/F/O): ", &g)) { printf("Invalid gender.\n"); return; }
    g = (char)toupper((unsigned char)g);
    if (g != 'M' && g != 'F' && g != 'O') { printf("Gender must be M, F or O.\n"); return; }
    a.gender = g;

    if (!read_line("Address: ", a.address, sizeof(a.address))) {
        printf("Too long (max %zu characters).\n", sizeof(a.address) - 1);
        return;
    }
    if (a.address[0] == '\0') { printf("Address cannot be empty.\n"); return; }
    if (strchr(a.address, '|')) { printf("Address cannot contain '|'.\n"); return; }

    if (!read_line("Phone (10 digits): ", a.phone, sizeof(a.phone)) || !valid_phone(a.phone)) {
        printf("Invalid phone number.\n");
        return;
    }

    a.acc_no = next_acc_no;

    struct Account* n = create_node(&a);
    if (n == NULL) { printf("Out of memory.\n"); return; }

    root = insert(root, n);
    printf("%s account opened. \n\n Account number: %d\n", type_text(a.type), a.acc_no);
    next_acc_no++;
    save_accounts();
}

void search_account(void)
{
    int no;
    if (!read_int("Account number: ", &no)) { printf("Invalid input.\n"); return; }

    struct Account* a = search(root, no);
    if (a == NULL) { printf("Account not found.\n"); return; }
    print_account(a);
}

void check_balance(void)
{
    int no;
    if (!read_int("Account number: ", &no)) { printf("Invalid input.\n"); return; }

    struct Account* a = search(root, no);
    if (a == NULL) { printf("Account not found.\n"); return; }

    double min = min_balance_for(a->type);
    printf("Account type: %s\nBalance: %.2f\nMinimum balance: %.2f\nAvailable to withdraw: %.2f\n",
           type_text(a->type), a->balance, min, a->balance - min);
}

void close_account(void)
{
    int no;
    char confirm;
    if (!read_int("Account number to close: ", &no)) { printf("Invalid input.\n"); return; }

    struct Account* a = search(root, no);
    if (a == NULL) { printf("Account not found.\n"); return; }

    printf("Closing %s account %d (%s). Remaining balance %.2f will be paid out.\n",
           type_text(a->type), a->acc_no, a->holder_name, a->balance);
    if (!read_char("Confirm (y/n): ", &confirm) || (confirm != 'y' && confirm != 'Y')) {
        printf("Cancelled.\n");
        return;
    }

    root = delete_node(root, no);
    printf("Account closed.\n");
    save_accounts();
}

void show_all(void)
{
    if (root == NULL) { printf("No accounts.\n"); return; }
    printf("%-8s %-18s %-8s %-4s %-3s %-12s %10s\n",
           "AccNo", "Account Holder", "Type", "Age", "G", "Phone", "Balance");
    inorder(root);
}

void AccountMenu(void)
{
    int c = -1;
    load_accounts();

    while (c != 0) {
        printf("\n===== BANK ACCOUNT SYSTEM =====\n"
               "1. Open account\n"
               "2. Search account\n"
               "3. Check balance\n"
               "4. Close account\n"
               "5. Show all accounts\n"
               "6. Exit\n");
        printf("Choice: ");

        c = -1;
        scanf("%d", &c);
        clear_input();

        switch (c) {
            case 1: open_account();   
            break;
            case 2: search_account(); 
            break;
            case 3: check_balance();  
            break;
            case 4: close_account();  
            break;
            case 5: show_all();       
            break;
            case 6: 
            return;

            default: printf("Invalid choice.\n");
        }
    }

    save_accounts();
    free_tree(root);
    root = NULL;
    return;
}
