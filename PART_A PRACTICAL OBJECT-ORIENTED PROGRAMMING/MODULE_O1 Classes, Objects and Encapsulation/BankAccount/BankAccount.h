#pragma once
#include <string>

class BankAccount
{
private:
    int accountNumber = 0;
    double balance = 0;
    std::string accountHolderName = "";

public:
    void openAccount(int p_AccountNumber, double p_balance, std::string p_AccountHolderName);
    void deposit(double p_balance);
    void withdraw(double p_AmountToWithdraw);
    double getBalance() const;
    void displayAccountDetails() const;
};