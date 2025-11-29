#include <stdio.h>
#include <string.h>

struct Transaction {
    char type[10];
    float amount;
    char date[15];
};

struct Account {
    char name[50];
    int accNo;
    char type[20];
    float balance;
    char creationDate[15];
    char lastTransDate[15];
    struct Transaction trans[100];
    int transCount;
};

float minBalance(char *type) {
    if (strcmp(type, "Savings") == 0) return 1000;
    else if (strcmp(type, "Current") == 0) return 5000;
    else if (strcmp(type, "Fixed") == 0) return 10000;
    return 0;
}

float interestRate(char *type) {
    if (strcmp(type, "Savings") == 0) return 0.04;
    else if (strcmp(type, "Fixed") == 0) return 0.07;
    else return 0;
}

void createAccount(struct Account *a) {
    printf("Enter name: ");
    scanf(" %[^\n]", a->name);

    printf("Enter account number: ");
    scanf("%d", &a->accNo);

    printf("Enter account type (Savings/Current/Fixed): ");
    scanf("%s", a->type);

    float minBal = minBalance(a->type);
    do {
        printf("Enter initial balance (min %.2f): ", minBal);
        scanf("%f", &a->balance);
        if (a->balance < minBal) printf("Balance too low!\n");
    } while (a->balance < minBal);

    printf("Enter creation date (DD/MM/YYYY): ");
    scanf("%s", a->creationDate);

    strcpy(a->lastTransDate, a->creationDate);
    a->transCount = 0;
}

void deposit(struct Account *a) {
    float amt;
    char date[15];
    printf("Enter deposit amount: ");
    scanf("%f", &amt);
    printf("Enter date (DD/MM/YYYY): ");
    scanf("%s", date);

    a->balance += amt;
    strcpy(a->lastTransDate, date);

    strcpy(a->trans[a->transCount].type, "Deposit");
    a->trans[a->transCount].amount = amt;
    strcpy(a->trans[a->transCount].date, date);
    a->transCount++;
    printf("Deposit successful. Balance: %.2f\n", a->balance);
}

void withdraw(struct Account *a) {
    float amt;
    char date[15];
    float minBal = minBalance(a->type);

    printf("Enter withdrawal amount: ");
    scanf("%f", &amt);
    printf("Enter date (DD/MM/YYYY): ");
    scanf("%s", date);

    if (a->balance - amt < minBal) {
        printf("Cannot withdraw. Minimum balance %.2f required.\n", minBal);
    } else {
        a->balance -= amt;
        strcpy(a->lastTransDate, date);

        strcpy(a->trans[a->transCount].type, "Withdraw");
        a->trans[a->transCount].amount = amt;
        strcpy(a->trans[a->transCount].date, date);
        a->transCount++;
        printf("Withdrawal successful. Balance: %.2f\n", a->balance);
    }
}

void showAccount(struct Account *a) {
    printf("\nName: %s\nAccount No: %d\nType: %s\nBalance: %.2f\nCreation Date: %s\nLast Transaction: %s\n",
           a->name, a->accNo, a->type, a->balance, a->creationDate, a->lastTransDate);
}

void showTransactions(struct Account *a) {
    printf("\nTransaction History:\n");
    for (int i = 0; i < a->transCount; i++) {
        printf("%d. %s %.2f on %s\n", i + 1, a->trans[i].type, a->trans[i].amount, a->trans[i].date);
    }
}

int main() {
    struct Account accounts[100];
    int n = 0, choice, accIndex;

    while (1) {
        printf("\n1. Create Account");
        printf("\n2. Deposit");
        printf("\n3. Withdraw");
        printf("\n4. Show Account");
        printf("\n5. Show Transactions");
        printf("\n6. Exit");
        printf("\nChoose: ");
        scanf("%d", &choice);

        if (choice == 1) {
            createAccount(&accounts[n]);
            n++;
        } else if (choice == 2) {
            printf("Enter account index (0-%d): ", n - 1);
            scanf("%d", &accIndex);
            if (accIndex >= 0 && accIndex < n) deposit(&accounts[accIndex]);
        } else if (choice == 3) {
            printf("Enter account index (0-%d): ", n - 1);
            scanf("%d", &accIndex);
            if (accIndex >= 0 && accIndex < n) withdraw(&accounts[accIndex]);
        } else if (choice == 4) {
            printf("Enter account index (0-%d): ", n - 1);
            scanf("%d", &accIndex);
            if (accIndex >= 0 && accIndex < n) showAccount(&accounts[accIndex]);
        } else if (choice == 5) {
            printf("Enter account index (0-%d): ", n - 1);
            scanf("%d", &accIndex);
            if (accIndex >= 0 && accIndex < n) showTransactions(&accounts[accIndex]);
        } else if (choice == 6) break;
    }

    return 0;
}
