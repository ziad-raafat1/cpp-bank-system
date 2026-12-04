// bank.h - classes for the bank system
#pragma once
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

// Money is stored in cents (a whole number) so we avoid decimal rounding errors.
using Money = long long;

std::string formatMoney(Money cents) {
    std::ostringstream out;
    if (cents < 0) {
        out << "-";
        cents = -cents;
    }
    out << cents / 100 << ".";
    int rest = cents % 100;
    if (rest < 10) out << "0";
    out << rest;
    return out.str();
}

// Base class. Every account has an id, an owner and a balance.
class Account {
protected:
    int id;
    std::string owner;
    Money balance;

public:
    Account(int id, const std::string& owner, Money balance)
        : id(id), owner(owner), balance(balance) {}
    virtual ~Account() {}

    int getId() const { return id; }
    std::string getOwner() const { return owner; }
    Money getBalance() const { return balance; }

    void deposit(Money amount) { balance += amount; }

    // Each account type has its own rule for how much can be withdrawn.
    virtual Money availableToWithdraw() const = 0;
    virtual std::string typeName() const = 0;

    bool withdraw(Money amount) {
        if (amount <= 0 || amount > availableToWithdraw()) return false;
        balance -= amount;
        return true;
    }
};

// Savings account: you cannot take out more than the balance.
class SavingsAccount : public Account {
public:
    SavingsAccount(int id, const std::string& owner, Money balance)
        : Account(id, owner, balance) {}
    Money availableToWithdraw() const override { return balance; }
    std::string typeName() const override { return "savings"; }
};

// Checking account: the balance may go down to -500.00 (overdraft).
class CheckingAccount : public Account {
    static const Money OVERDRAFT = 50000;  // 500.00 in cents

public:
    CheckingAccount(int id, const std::string& owner, Money balance)
        : Account(id, owner, balance) {}
    Money availableToWithdraw() const override { return balance + OVERDRAFT; }
    std::string typeName() const override { return "checking"; }
};

// The Bank keeps all accounts in a vector and saves them to a file.
class Bank {
    std::vector<std::unique_ptr<Account>> accounts;
    int nextId = 1001;

    Account* find(int id) {
        for (auto& a : accounts)
            if (a->getId() == id) return a.get();
        return nullptr;
    }

public:
    int createAccount(const std::string& type, const std::string& owner, Money start) {
        int id = nextId++;
        if (type == "savings")
            accounts.push_back(std::make_unique<SavingsAccount>(id, owner, start));
        else
            accounts.push_back(std::make_unique<CheckingAccount>(id, owner, start));
        return id;
    }

    bool deposit(int id, Money amount) {
        Account* a = find(id);
        if (a == nullptr || amount <= 0) return false;
        a->deposit(amount);
        return true;
    }

    bool withdraw(int id, Money amount) {
        Account* a = find(id);
        if (a == nullptr) return false;
        return a->withdraw(amount);
    }

    bool transfer(int fromId, int toId, Money amount) {
        Account* from = find(fromId);
        Account* to = find(toId);
        if (from == nullptr || to == nullptr || fromId == toId) return false;
        if (!from->withdraw(amount)) return false;
        to->deposit(amount);
        return true;
    }

    void listAccounts() const {
        if (accounts.empty()) {
            std::cout << "No accounts yet.\n";
            return;
        }
        for (const auto& a : accounts) {
            std::cout << a->getId() << " | " << a->typeName() << " | "
                      << a->getOwner() << " | balance: "
                      << formatMoney(a->getBalance()) << "\n";
        }
    }

    // File format: one account per line -> type;id;owner;balanceInCents
    bool save(const std::string& fileName) const {
        std::ofstream file(fileName);
        if (!file) return false;
        for (const auto& a : accounts)
            file << a->typeName() << ";" << a->getId() << ";" << a->getOwner()
                 << ";" << a->getBalance() << "\n";
        return true;
    }

    bool load(const std::string& fileName) {
        std::ifstream file(fileName);
        if (!file) return false;
        accounts.clear();
        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string type, idText, owner, balanceText;
            std::getline(ss, type, ';');
            std::getline(ss, idText, ';');
            std::getline(ss, owner, ';');
            std::getline(ss, balanceText, ';');
            if (type.empty() || idText.empty() || balanceText.empty()) continue;
            int id = std::stoi(idText);
            Money balance = std::stoll(balanceText);
            if (type == "savings")
                accounts.push_back(std::make_unique<SavingsAccount>(id, owner, balance));
            else
                accounts.push_back(std::make_unique<CheckingAccount>(id, owner, balance));
            if (id >= nextId) nextId = id + 1;
        }
        return true;
    }
};
