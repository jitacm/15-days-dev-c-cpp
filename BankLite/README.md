# BankLite – Banking Management Simulator

## Project Overview

BankLite is a C99 console application for the JIT ACM 15 Days Dev Challenge 2026. Create fictional accounts and follow a simulated balance down to the last paisa. Each session starts with an empty account list.

## Problem Statement

A deposit should change exactly one account. A rejected withdrawal should change none. Build a menu-driven program that keeps account numbers unique, handles invalid input and updates balances without rounding errors.

## Project Objectives

- Represent up to 100 accounts with a fixed array.
- Find the right account before changing a balance.
- Handle rupees and paise exactly, including amounts like INR 0.01.
- Keep the menu separate from the account operations so contributors can work on individual functions.

## Existing Features

| Choice | Operation | Behavior |
| --- | --- | --- |
| 1 | Create New Account | Enter a name, unique positive account number, type and opening deposit. Zero is allowed. |
| 2 | Deposit Money | View the current balance and add a positive amount within the storage limit. |
| 3 | Withdraw Money | Withdraw up to the full available balance. Insufficient funds leave the balance unchanged. |
| 4 | Check Account Balance | See the account number, holder and available balance. |
| 5 | Display Account Details | See the full name, account number, account type and balance. |
| 6 | Display All Accounts | List accounts in creation order and show the account count. |
| 7 | Exit Application | Close the session and clear all records. |

## Technology Stack

C99, GCC and the C standard library. A terminal is sufficient to run the program.

## Programming Concepts Used

| Concept | How BankLite uses it |
| --- | --- |
| Structures | An `Account` groups the fields for one fictional customer. |
| Arrays of structures | One array holds all the accounts. The count tells us how many entries are in use. |
| Functions | Each function handles a task, such as reading an amount or showing a balance. |
| Modular programming | The menu calls operations declared in a header and implemented in another source file. |
| Conditional statements | An `if` check stops a withdrawal when the amount exceeds the balance. |
| Loops | The menu repeats until exit. A separate loop prints the account rows. |
| Linear searching | `findAccount` checks each stored number in turn until it finds a match or reaches the end. |
| String handling | The program trims surrounding whitespace and keeps spaces inside names. |
| Input validation | The program checks ranges and rejects malformed numbers before changing a record. |
| Integer-based monetary calculations | One rupee equals 100 paise. Whole-number arithmetic keeps each paisa exact. |

## Project Structure

| File | Responsibility |
| --- | --- |
| `main.c` | Session array, menu and choice handling |
| `banking.h` | Account definition, capacity and shared function declarations |
| `banking.c` | Validation, account lookup, transactions and display |
| `README.md` | Usage examples and contribution guide |

## Data Structure Explanation

The array `Account accounts[MAX_ACCOUNTS]` reserves space for 100 records. A new record joins the array only after all fields pass validation.

| Field | C type | Example |
| --- | --- | --- |
| `accountNumber` | `int` | `1001` |
| `holderName` | `char[100]` | `Rahul Sharma` |
| `accountType` | `char[20]` | `Savings` or `Current` |
| `balancePaise` | `long long` | `125050` for INR 1250.50 |

For input `1250.5`, the parser supplies the missing final zero. To display the stored value, division by 100 gives 1250 rupees and the remainder gives 50 paise.

## How to Compile and Run

Open a terminal in the `BankLite` folder with GCC installed.

**Compile**

```sh
gcc -std=c99 -Wall -Wextra -pedantic main.c banking.c -o banklite
```

**Run on Windows PowerShell**

```powershell
.\banklite.exe
```

**Run on Linux or macOS**

```sh
./banklite
```

## Application Workflow

Enter one value per prompt. Use plain amounts like `5000`, `10.5` or `0.01` without commas or currency symbols.

1. Choose **1**. Enter `Rahul Sharma`, account number `1001`, type `1` (Savings) and opening deposit `5000`. Type `2` creates a Current account.
2. Choose **2**, enter `1001` and deposit `2500.50`. The balance becomes INR 7500.50.
3. Choose **3**, enter `1001` and withdraw `1200.25`. The balance becomes INR 6300.25.
4. Try withdrawing `6300.26`. Choose **4** and enter `1001` to verify the rejected withdrawal left INR 6300.25 available.
5. Choose **5** for individual details or **6** for the list. Choose **7** to exit.

## Sample Console Output

Choosing **5** after the walkthrough gives the following result.

```text
========== ACCOUNT DETAILS ==========
Account number: 1001
Account number    : 1001
Account holder    : Rahul Sharma
Account type      : Savings
Balance           : INR 6300.25
```

## Current Limitations

- **Records are held temporarily in memory and cleared when the application terminates.**
- The session supports 100 accounts. Account numbers must fit a positive C `int`. Leading zeros have no significance.
- Names can use up to 99 bytes. The list shortens names longer than 24 bytes. Choice **5** shows the full name. Column alignment can vary with multibyte characters.
- Savings and Current accounts follow the same rules. Only the current balance is tracked.

## Future Enhancements

Potential extensions include transfers, transaction histories, statements and file storage. A transaction history could support later work on monthly reports and activity summaries.

## Contribution Opportunities

| Level | Suggested issue | How to verify it |
| --- | --- | --- |
| Beginner | Filter the list by account type | A mixed list returns only the requested type and the correct count. |
| Beginner | Add a highest-balance report | Handle empty lists and ties without changing account order. |
| Intermediate | Add account-to-account transfers | Reject identical accounts, insufficient funds and destination overflow without changing either balance. |
| Intermediate | Add a mini statement | Show recent successful transactions for the selected account only. |
| Advanced | Save and restore fictional records | Reject a malformed file without losing the active session. |
| Advanced | Add automated tests for amount parsing | Cover one paisa, excess decimal places and the largest representable balance. |

## Contribution Guidelines

1. Check existing issues and pull requests. Describe one proposed change and its expected behavior.
2. Work on a focused branch. Keep monetary arithmetic in integer paise.
3. Compile with the flags above and resolve any warnings.
4. Test a successful operation and a rejected one. Check that unrelated accounts keep their original balances.
5. Open a pull request linking the issue. Include the inputs you tried, expected results and actual results. Update the guide when behavior changes.

## Educational Disclaimer

BankLite is an educational simulator using fictional customers and simulated money. It is unsuitable for real financial transactions or confidential customer information. Never enter real account details, PINs or credentials. Use fictional credentials in any future authentication demonstrations.
