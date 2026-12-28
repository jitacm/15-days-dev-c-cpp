#ifndef BANKING_H
#define BANKING_H

#define MAX_ACCOUNTS 100

typedef struct Account {
    int accountNumber;
    char holderName[100];
    char accountType[20];
    long long balancePaise;
} Account;

int readPositiveInt(const char *prompt, int maximum);
void createAccount(Account accounts[], int *count);
void depositMoney(Account accounts[], int count);
void withdrawMoney(Account accounts[], int count);
void checkBalance(const Account accounts[], int count);
void displayAccountDetails(const Account accounts[], int count);
void displayAllAccounts(const Account accounts[], int count);
void showHighestBalanceAccount(const Account accounts[], int count);

#endif
