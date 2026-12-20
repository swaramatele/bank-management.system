#define SAVINGS_MIN_BALANCE 500.0
#define CURRENT_MIN_BALANCE 3000.0
#define MIN_AGE     18
#define MAX_AGE     120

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

const char* status_text(char status)
{
    return status == 'C' ? "Closed" : "Active";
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
    n->queue.front = 0;
    n->queue.rear = -1;
    n->queue.count = 0;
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
    printf("%-8d %-18s %-8s %-4d %-3c %-12s %10.2f  %s\n",
           node->acc_no, node->holder_name, type_text(node->type), node->age,
           node->gender, node->phone, node->balance, status_text(node->status));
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

int valid_password(const char* p)
{
    if (strlen(p) != 6) return 0;
    for (int i = 0; i < 6; i++)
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
           "Address             : %s\nBalance             : %.2f\n"
           "Status              : %s\n",
           a->acc_no, type_text(a->type), a->holder_name, a->age,
           gender_text(a->gender), a->phone, a->address, a->balance,
           status_text(a->status));
}
void load_accounts(void)
{
    MYSQL_RES* res;
    MYSQL_ROW row;

    if (mysql_query(conn,
            "SELECT account_number, account_holder_name, password, phone, age, "
            "gender, address, account_type, balance, status FROM Account")) {
        printf("Could not load accounts: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);
    if (res == NULL) return;

    while ((row = mysql_fetch_row(res)) != NULL) {
        struct Account a;
        memset(&a, 0, sizeof(a));

        a.acc_no = atoi(row[0]);
        snprintf(a.holder_name, sizeof(a.holder_name), "%s", row[1]);
        snprintf(a.password, sizeof(a.password), "%s", row[2]);
        snprintf(a.phone, sizeof(a.phone), "%s", row[3] ? row[3] : "");
        a.age = row[4] ? atoi(row[4]) : 0;
        a.gender = row[5] ? row[5][0] : 'O';
        snprintf(a.address, sizeof(a.address), "%s", row[6] ? row[6] : "");
        a.type = (strcmp(row[7], "Current") == 0) ? 'C' : 'S';
        a.balance = atof(row[8]);
        a.status = (strcmp(row[9], "Closed") == 0) ? 'C' : 'A';

        struct Account* n = create_node(&a);
        if (n == NULL) break;
        root = insert(root, n);
        if (a.acc_no >= next_acc_no) next_acc_no = a.acc_no + 1;
    }

    mysql_free_result(res);
}

int insert_account_db(const struct Account* a)
{
    char name[256], address[256], sql[1024];

    dbEscape(a->holder_name, name);
    dbEscape(a->address, address);

    snprintf(sql, sizeof(sql),
             "INSERT INTO Account (account_number, account_holder_name, password, "
             "phone, age, gender, address, account_type, balance, status) "
             "VALUES (%d, '%s', '%s', '%s', %d, '%c', '%s', '%s', %.2f, 'Active')",
             a->acc_no, name, a->password, a->phone, a->age, a->gender,
             address, type_text(a->type), a->balance);

    return dbExec(sql);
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

    if (!read_line("Set 6-digit password: ", a.password, sizeof(a.password)) ||
        !valid_password(a.password)) {
        printf("Password must be exactly 6 digits.\n");
        return;
    }

    a.status = 'A';
    a.acc_no = next_acc_no;

    struct Account* n = create_node(&a);
    if (n == NULL) { printf("Out of memory.\n"); return; }

    if (!insert_account_db(&a)) { free(n); return; }

    root = insert(root, n);
    printf("%s account opened. \n\n Account number: %d\n", type_text(a.type), a.acc_no);
    next_acc_no++;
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
    if (a->status == 'C') { printf("Account is closed.\n"); return; }

    double min = min_balance_for(a->type);
    printf("Account type: %s\nBalance: %.2f\nMinimum balance: %.2f\nAvailable to withdraw: %.2f\n",
           type_text(a->type), a->balance, min, a->balance - min);
}

void close_account(void)
{
    int no;
    char confirm;
    char sql[128];
    if (!read_int("Account number to close: ", &no)) { printf("Invalid input.\n"); return; }

    struct Account* a = search(root, no);
    if (a == NULL) { printf("Account not found.\n"); return; }
    if (a->status == 'C') { printf("Account is already closed.\n"); return; }

    printf("Closing %s account %d (%s). Remaining balance %.2f will be paid out.\n",
           type_text(a->type), a->acc_no, a->holder_name, a->balance);
    if (!read_char("Confirm (y/n): ", &confirm) || (confirm != 'y' && confirm != 'Y')) {
        printf("Cancelled.\n");
        return;
    }

    snprintf(sql, sizeof(sql),
             "UPDATE Account SET status = 'Closed' WHERE account_number = %d", no);
    if (!dbExec(sql)) return;

    a->status = 'C';   /* keep the record so transaction history stays valid */
    printf("Account closed.\n");
}

void show_all(void)
{
    if (root == NULL) { printf("No accounts.\n"); return; }
    printf("%-8s %-18s %-8s %-4s %-3s %-12s %10s  %s\n",
           "AccNo", "Account Holder", "Type", "Age", "G", "Phone", "Balance", "Status");
    inorder(root);
}

void AccountMenu(void)
{
    int c = -1;

    while (c != 6) {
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
            break;

            default: printf("Invalid choice.\n");
        }
    }
}
