#include <stdio.h>
#include "banking.h"

static void displayMenu(void)
{
    puts("\n=============================================");
    puts("                  BANKLITE");
    puts("         Banking Management Simulator");
    puts("=============================================");
    puts("1. Create New Account");
    puts("2. Deposit Money");
    puts("3. Withdraw Money");
    puts("4. Check Account Balance");
    puts("5. Display Account Details");
    puts("6. Display All Accounts");
    puts("7. Show Highest Balance Account");
    puts("8. Exit Application");
    puts("=============================================");
}

int main(void)
{
    Account accounts[MAX_ACCOUNTS];
    int count = 0;
    puts("Educational simulation. Use fictional details only.");

    while (!feof(stdin) && !ferror(stdin)) {
        displayMenu();
        int choice = readPositiveInt("Enter your choice: ", 8);
        if (choice == 0 || choice == 8)
            break;
        switch (choice) {
            case 1: createAccount(accounts, &count); break;
            case 2: depositMoney(accounts, count); break;
            case 3: withdrawMoney(accounts, count); break;
            case 4: checkBalance(accounts, count); break;
            case 5: displayAccountDetails(accounts, count); break;
            case 6: displayAllAccounts(accounts, count); break;
            case 7: showHighestBalanceAccount(accounts, count); break;
        }
    }
    puts("\nBankLite closed. Session records cleared.");
    return 0;
}
