#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANS 5

typedef struct {
    char type; // 'D' for Deposit, 'W' for Withdraw, 'T' for Transfer
    int amount;
} Transaction;

typedef struct {
    int accNo;
    char name[50];
    float balance;
    Transaction trans[MAX_TRANS];
    int transCount;
} Account;

Account accounts[MAX_ACCOUNTS];
int accCount = 0;

// Function Prototypes
void createAccount();
void deposit();
void withdraw();
void transfer();
void balanceEnquiry();
void viewLast5Transactions();
void displayAllAccounts();
void saveAccounts();
void loadAccounts();
void findAccount();
void addTransaction(Account *acc, char type, int amount);

int main() {
    char choice;
    loadAccounts(); // Load data from file at start

    do {
        printf("\n-----------------MENU-----------------\n");
        printf("C/c: Create account\n");
        printf("H/h: View last 5 transactions\n");
        printf("W/w: Withdraw amount\n");
        printf("D/d: Deposit amount\n");
        printf("B/b: Balance enquiry\n");
        printf("T/t: Transfer money\n");
        printf("E/e: Display all accounts\n");
        printf("S/s: Save all account data\n");
        printf("F/f: Find specific account\n");
        printf("Q/q: Quit\n");
        printf("--------------------------------------\n");
        printf("Enter your choice: ");
        scanf(" %c", &choice);

        switch(choice) {
            case 'C': case 'c': createAccount(); break;
            case 'H': case 'h': viewLast5Transactions(); break;
            case 'W': case 'w': withdraw(); break;
            case 'D': case 'd': deposit(); break;
            case 'B': case 'b': balanceEnquiry(); break;
            case 'T': case 't': transfer(); break;
            case 'E': case 'e': displayAllAccounts(); break;
            case 'S': case 's': saveAccounts(); break;
            case 'F': case 'f': findAccount(); break;
            case 'Q': case 'q': 
                saveAccounts();
                printf("Exiting... Data saved.\n");
                break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while(choice != 'Q' && choice != 'q');

    return 0;
}

void createAccount() {
    if(accCount >= MAX_ACCOUNTS) {
        printf("Account limit reached!\n");
        return;
    }
    Account newAcc;
    newAcc.accNo = accCount + 1;
    printf("Enter account holder name: ");
    scanf(" %[^\n]", newAcc.name);
    newAcc.balance = 0;
    newAcc.transCount = 0;

    accounts[accCount++] = newAcc;
    printf("Account created successfully! Account No: %d\n", newAcc.accNo);
}

void deposit() {
    int accNo, amount;
    printf("Enter account number: ");
    scanf("%d", &accNo);
    printf("Enter deposit amount: ");
    scanf("%d", &amount);

    if(accNo <= accCount && accNo > 0) {
        accounts[accNo-1].balance += amount;
        addTransaction(&accounts[accNo-1], 'D', amount);
        printf("Deposit successful! New Balance: %.2f\n", accounts[accNo-1].balance);
    } else {
        printf("Invalid account number!\n");
    }
}

void withdraw() {
    int accNo, amount;
    printf("Enter account number: ");
    scanf("%d", &accNo);
    printf("Enter withdraw amount: ");
    scanf("%d", &amount);

    if(accNo <= accCount && accNo > 0) {
        if(accounts[accNo-1].balance >= amount) {
            accounts[accNo-1].balance -= amount;
            addTransaction(&accounts[accNo-1], 'W', amount);
            printf("Withdrawal successful! New Balance: %.2f\n", accounts[accNo-1].balance);
        } else {
            printf("Insufficient balance!\n");
        }
    } else {
        printf("Invalid account number!\n");
    }
}

void transfer() {
    int fromAcc, toAcc, amount;
    printf("Enter sender account number: ");
    scanf("%d", &fromAcc);
    printf("Enter receiver account number: ");
    scanf("%d", &toAcc);
    printf("Enter transfer amount: ");
    scanf("%d", &amount);

    if(fromAcc <= accCount && toAcc <= accCount && fromAcc > 0 && toAcc > 0) {
        if(accounts[fromAcc-1].balance >= amount) {
            accounts[fromAcc-1].balance -= amount;
            accounts[toAcc-1].balance += amount;

            addTransaction(&accounts[fromAcc-1], 'T', -amount);
            addTransaction(&accounts[toAcc-1], 'T', amount);

            printf("Transfer successful!\n");
        } else {
            printf("Insufficient balance in sender account!\n");
        }
    } else {
        printf("Invalid account number(s)!\n");
    }
}

void balanceEnquiry() {
    int accNo;
    printf("Enter account number: ");
    scanf("%d", &accNo);

    if(accNo <= accCount && accNo > 0) {
        printf("Account No: %d, Name: %s, Balance: %.2f\n",
            accounts[accNo-1].accNo, accounts[accNo-1].name, accounts[accNo-1].balance);
    } else {
        printf("Invalid account number!\n");
    }
}

void viewLast5Transactions() {
    int accNo;
    printf("Enter account number: ");
    scanf("%d", &accNo);

    if(accNo <= accCount && accNo > 0) {
        Account *acc = &accounts[accNo-1];
        printf("Last %d transactions for Account %d:\n", MAX_TRANS, acc->accNo);
        for(int i = 0; i < acc->transCount; i++) {
            printf("%c %d\n", acc->trans[i].type, acc->trans[i].amount);
        }
    } else {
        printf("Invalid account number!\n");
    }
}

void displayAllAccounts() {
    for(int i = 0; i < accCount; i++) {
        printf("AccNo: %d, Name: %s, Balance: %.2f\n",
               accounts[i].accNo, accounts[i].name, accounts[i].balance);
    }
}

void saveAccounts() {
    FILE *fp = fopen("accounts.dat", "wb");
    if(fp == NULL) {
        printf("Error saving file!\n");
        return;
    }
    fwrite(&accCount, sizeof(int), 1, fp);
    fwrite(accounts, sizeof(Account), accCount, fp);
    fclose(fp);
    printf("Accounts saved successfully!\n");
}

void loadAccounts() {
    FILE *fp = fopen("accounts.dat", "rb");
    if(fp == NULL) return;
    fread(&accCount, sizeof(int), 1, fp);
    fread(accounts, sizeof(Account), accCount, fp);
    fclose(fp);
}

void findAccount() {
    int accNo;
    printf("Enter account number: ");
    scanf("%d", &accNo);

    if(accNo <= accCount && accNo > 0) {
        Account *acc = &accounts[accNo-1];
        printf("Account Found -> AccNo: %d, Name: %s, Balance: %.2f\n",
               acc->accNo, acc->name, acc->balance);
    } else {
        printf("Account not found!\n");
    }
}

void addTransaction(Account *acc, char type, int amount) {
    if(acc->transCount < MAX_TRANS) {
        acc->trans[acc->transCount].type = type;
        acc->trans[acc->transCount].amount = amount;
        acc->transCount++;
    } else {
        // Shift transactions left if full
        for(int i = 1; i < MAX_TRANS; i++) {
            acc->trans[i-1] = acc->trans[i];
        }
        acc->trans[MAX_TRANS-1].type = type;
        acc->trans[MAX_TRANS-1].amount = amount;
    }
}
