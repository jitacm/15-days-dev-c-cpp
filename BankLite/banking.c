
#include "banking.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int readText(const char *prompt, char *output, size_t capacity)
{
    char line[256];

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);

        if (!fgets(line, sizeof line, stdin))
            return 0;

        /* Discard the rest of an oversized line before asking again. */
        if (!strchr(line, '\n') && !feof(stdin)) {
            int ch;
            do {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);

            puts("Input too long. Try again.");
            continue;
        }

        char *start = line;

        while (isspace((unsigned char)*start))
            start++;

        size_t length = strlen(start);

        while (length && isspace((unsigned char)start[length - 1]))
            length--;

        start[length] = '\0';

        if (!length)
            puts("This field cannot be empty.");
        else if (length >= capacity)
            printf("Enter at most %zu bytes.\n", capacity - 1);
        else if (strpbrk(start, "\t\r\v\f"))
            puts("Use ordinary spaces between words.");
        else {
            strcpy(output, start);
            return 1;
        }
    }
}

/* Zero indicates that input ended before a valid choice was entered. */
int readPositiveInt(const char *prompt, int maximum)
{
    char text[64];

    while (readText(prompt, text, sizeof text)) {
        char *end;
        errno = 0;

        long value = strtol(text, &end, 10);

        if (!errno && *end == '\0' && value > 0 && value <= maximum)
            return (int)value;

        printf("Enter a whole number from 1 to %d.\n", maximum);
    }

    return 0;
}

/* Convert rupees into paise. */
static long long parsePaise(const char *text)
{
    long long value = 0;
    int decimal = 0;
    int fractionDigits = 0;

    if (!isdigit((unsigned char)text[0]))
        return -1;

    for (int i = 0; text[i]; i++) {
        if (text[i] == '.' && !decimal) {
            decimal = 1;
            continue;
        }

        if (!isdigit((unsigned char)text[i]))
            return -1;

        if (decimal && ++fractionDigits > 2)
            return -1;

        int digit = text[i] - '0';

        if (value > (LLONG_MAX - digit) / 10)
            return -1;

        value = value * 10 + digit;
    }

    if (decimal && fractionDigits == 0)
        return -1;

    while (fractionDigits < 2) {
        if (value > LLONG_MAX / 10)
            return -1;

        value *= 10;
        fractionDigits++;
    }

    return value;
}

static long long readAmount(const char *prompt, int allowZero)
{
    char text[64];

    while (readText(prompt, text, sizeof text)) {
        long long amount = parsePaise(text);

        if (amount < 0)
            puts("Invalid amount. Use non-negative rupees within range, e.g. 1250.50.");
        else if (amount == 0 && !allowZero)
            puts("Amount must be greater than zero.");
        else
            return amount;
    }

    return -1;
}

static void displayAmount(const char *label, long long paise)
{
    printf("%-17s : INR %lld.%02lld\n",
           label, paise / 100, paise % 100);
}

static int findAccount(const Account accounts[], int count, int number)
{
    for (int i = 0; i < count; i++) {
        if (accounts[i].accountNumber == number)
            return i;
    }

    return -1;
}

static int selectAccount(const Account accounts[], int count)
{
    int number = readPositiveInt("Account number: ", INT_MAX);

    if (!number)
        return -1;

    int index = findAccount(accounts, count, number);

    if (index < 0)
        puts("Account not found.");

    return index;
}

static void printDetails(const Account *account)
{
    printf("Account number    : %d\n", account->accountNumber);
    printf("Account holder    : %s\n", account->holderName);
    printf("Account type      : %s\n", account->accountType);

    displayAmount("Balance", account->balancePaise);
}

void createAccount(Account accounts[], int *count)
{
    puts("\n========== CREATE NEW ACCOUNT ==========");

    if (*count >= MAX_ACCOUNTS) {
        printf("Account limit reached (%d).\n", MAX_ACCOUNTS);
        return;
    }

    Account account = {0};

    if (!readText("Account holder name: ",
                  account.holderName,
                  sizeof account.holderName))
        return;

    account.accountNumber = readPositiveInt("Account number: ", INT_MAX);

    if (!account.accountNumber)
        return;

    if (findAccount(accounts, *count, account.accountNumber) >= 0) {
        puts("Account number already exists.");
        return;
    }

    int type = readPositiveInt(
        "Account type (1 = Savings, 2 = Current): ", 2);

    if (!type)
        return;

    strcpy(account.accountType,
           type == 1 ? "Savings" : "Current");

    account.balancePaise = readAmount("Initial deposit (INR): ", 1);

    if (account.balancePaise < 0)
        return;

    accounts[*count] = account;
    (*count)++;

    puts("Account created successfully.");
    printDetails(&account);
}

void depositMoney(Account accounts[], int count)
{
    puts("\n========== DEPOSIT MONEY ==========");

    int index = selectAccount(accounts, count);

    if (index < 0)
        return;

    Account *account = &accounts[index];

    printf("Account holder    : %s\n", account->holderName);

    displayAmount("Current balance", account->balancePaise);

    long long amount = readAmount("Deposit amount (INR): ", 0);

    if (amount < 0)
        return;

    if (amount > LLONG_MAX - account->balancePaise) {
        puts("Deposit exceeds the balance limit. Balance unchanged.");
        return;
    }

    account->balancePaise += amount;

    puts("Deposit successful.");

    displayAmount("Updated balance", account->balancePaise);
}

void withdrawMoney(Account accounts[], int count)
{
    puts("\n========== WITHDRAW MONEY ==========");

    int index = selectAccount(accounts, count);

    if (index < 0)
        return;

    Account *account = &accounts[index];

    displayAmount("Available balance", account->balancePaise);

    long long amount = readAmount("Withdrawal amount (INR): ", 0);

    if (amount < 0)
        return;

    if (amount > account->balancePaise) {
        puts("Insufficient balance. Balance unchanged.");
        return;
    }

    account->balancePaise -= amount;

    puts("Withdrawal successful.");

    displayAmount("Remaining balance", account->balancePaise);
}

void checkBalance(const Account accounts[], int count)
{
    puts("\n========== BALANCE ENQUIRY ==========");

    int index = selectAccount(accounts, count);

    if (index < 0)
        return;

    printf("Account number    : %d\n",
           accounts[index].accountNumber);

    printf("Account holder    : %s\n",
           accounts[index].holderName);

    displayAmount("Available balance",
                  accounts[index].balancePaise);
}

void displayAccountDetails(const Account accounts[], int count)
{
    puts("\n========== ACCOUNT DETAILS ==========");

    int index = selectAccount(accounts, count);

    if (index >= 0)
        printDetails(&accounts[index]);
}

void displayAllAccounts(const Account accounts[], int count)
{
    puts("\nALL ACCOUNTS");

    if (!count) {
        puts("No accounts available.");
        return;
    }

    printf("%-11s  %-24s  %-7s  %24s\n",
           "Account No.", "Holder name", "Type", "Balance (INR)");

    puts("------------------------------------------------------------------------");

    for (int i = 0; i < count; i++) {
        const Account *a = &accounts[i];

        char amount[40];

        snprintf(amount, sizeof amount, "INR %lld.%02lld",
                 a->balancePaise / 100,
                 a->balancePaise % 100);

        char name[25];

        if (strlen(a->holderName) > 24) {
            int cut = 21;

            /* Avoid cutting a UTF-8 character in half. */
            while (cut > 0 &&
                   ((unsigned char)a->holderName[cut] & 0xC0) == 0x80)
                cut--;

            snprintf(name, sizeof name, "%.*s...", cut, a->holderName);
        }
        else {
            strcpy(name, a->holderName);
        }

        printf("%-11d  %-24s  %-7s  %24s\n",
               a->accountNumber, name, a->accountType, amount);
    }

    printf("Total accounts: %d\n", count);
}

/* Display the account(s) having the highest balance. */
void displayHighestBalance(const Account accounts[], int count)
{
    puts("\n========== HIGHEST BALANCE REPORT ==========");

    if (count == 0) {
        puts("No accounts available.");
        return;
    }

    long long highestBalance = accounts[0].balancePaise;

    /* Find the highest balance. */
    for (int i = 1; i < count; i++) {
        if (accounts[i].balancePaise > highestBalance) {
            highestBalance = accounts[i].balancePaise;
        }
    }

    puts("\nAccount(s) with the highest balance:");

    /* Display all accounts having the highest balance. */
    for (int i = 0; i < count; i++) {
        if (accounts[i].balancePaise == highestBalance) {
            puts("--------------------------------------------");
            printDetails(&accounts[i]);
        }
    }

    puts("--------------------------------------------");
}
