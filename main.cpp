// main.cpp - console menu for the bank system
#include <iostream>
#include <string>

#include "bank.h"

const std::string DATA_FILE = "accounts.txt";

// Read an amount like 12.50 and return it in cents.
Money readMoney(const std::string& text) {
    return static_cast<Money>(std::stod(text) * 100 + 0.5);
}

int readInt(const std::string& prompt) {
    std::string text;
    std::cout << prompt;
    std::getline(std::cin, text);
    try {
        return std::stoi(text);
    } catch (...) {
        return -1;
    }
}

Money readAmount(const std::string& prompt) {
    std::string text;
    std::cout << prompt;
    std::getline(std::cin, text);
    try {
        return readMoney(text);
    } catch (...) {
        return -1;
    }
}

void printMenu() {
    std::cout << "\n=== Bank System ===\n"
              << "1. Create account\n"
              << "2. Deposit\n"
              << "3. Withdraw\n"
              << "4. Transfer\n"
              << "5. List accounts\n"
              << "6. Save\n"
              << "7. Exit\n";
}

int main() {
    Bank bank;
    if (bank.load(DATA_FILE))
        std::cout << "Loaded accounts from " << DATA_FILE << ".\n";

    while (true) {
        printMenu();
        int choice = readInt("Choose: ");

        if (choice == 1) {
            std::string type, owner;
            std::cout << "Type (savings/checking): ";
            std::getline(std::cin, type);
            if (type != "savings" && type != "checking") {
                std::cout << "Unknown type.\n";
                continue;
            }
            std::cout << "Owner name: ";
            std::getline(std::cin, owner);
            Money start = readAmount("Starting balance: ");
            if (start < 0 || owner.empty() || owner.find(';') != std::string::npos) {
                std::cout << "Invalid owner or amount.\n";
                continue;
            }
            int id = bank.createAccount(type, owner, start);
            std::cout << "Account created. Id: " << id << "\n";
        } else if (choice == 2) {
            int id = readInt("Account id: ");
            Money amount = readAmount("Amount: ");
            std::cout << (bank.deposit(id, amount) ? "Deposit done.\n"
                                                   : "Deposit failed.\n");
        } else if (choice == 3) {
            int id = readInt("Account id: ");
            Money amount = readAmount("Amount: ");
            std::cout << (bank.withdraw(id, amount) ? "Withdraw done.\n"
                                                    : "Withdraw failed.\n");
        } else if (choice == 4) {
            int from = readInt("From account id: ");
            int to = readInt("To account id: ");
            Money amount = readAmount("Amount: ");
            std::cout << (bank.transfer(from, to, amount) ? "Transfer done.\n"
                                                          : "Transfer failed.\n");
        } else if (choice == 5) {
            bank.listAccounts();
        } else if (choice == 6) {
            std::cout << (bank.save(DATA_FILE) ? "Saved.\n" : "Could not save.\n");
        } else if (choice == 7) {
            bank.save(DATA_FILE);
            std::cout << "Saved. Goodbye!\n";
            break;
        } else {
            std::cout << "Please choose 1-7.\n";
        }
    }
    return 0;
}
