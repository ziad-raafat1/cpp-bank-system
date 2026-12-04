# C++ Bank System

A small console bank app written in C++. It uses classes and inheritance, and it saves the accounts to a file.

## What it does

- Create a savings or checking account
- Deposit money
- Withdraw money
- Transfer money between two accounts
- List all accounts
- Save accounts to a file and load them when the program starts

## Build and run

You need a C++ compiler (for example g++).

```
g++ -std=c++14 -Wall -Wextra -o bank main.cpp
./bank
```

On Windows, run `bank.exe` instead of `./bank`.

The program saves your accounts in `accounts.txt` (in the folder where you run it). Next time you start the program, it loads this file.

## Example menu

```
=== Bank System ===
1. Create account
2. Deposit
3. Withdraw
4. Transfer
5. List accounts
6. Save
7. Exit
```

## Rules

- A **savings** account cannot go below 0.
- A **checking** account can go down to -500.00 (overdraft).
- Money is saved in cents (a whole number), so there are no decimal rounding errors.

## Concepts used

- **OOP**: class `Account` is the base class. `SavingsAccount` and `CheckingAccount` inherit from it.
- **Polymorphism**: `availableToWithdraw()` is a virtual function. Each account type gives its own answer.
- **Encapsulation**: data is `protected` or `private` and used through methods.
- **File I/O**: `ofstream` writes the accounts and `ifstream` reads them back.
- **Vectors and smart pointers**: `std::vector<std::unique_ptr<Account>>` holds all accounts.

## Files

- `bank.h` - the classes (`Account`, `SavingsAccount`, `CheckingAccount`, `Bank`)
- `main.cpp` - the menu and user input
