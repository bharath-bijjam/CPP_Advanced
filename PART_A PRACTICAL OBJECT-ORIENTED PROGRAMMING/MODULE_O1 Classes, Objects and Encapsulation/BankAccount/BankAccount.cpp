#include "BankAccount.h"
#include "iostream"

void BankAccount::openAccount(int p_AccountNumber, double p_balance, std::string p_AccountHolderName)
{
    if (p_AccountNumber <= 0 || p_balance < 0 || p_AccountHolderName.empty())
    {
        std::cout << "Account Number Shoulbe be greater than 0 or Deposit should not be negative and Account Holder Name should not empty" << std::endl;
        return;
    }
    accountNumber = p_AccountNumber;
    accountHolderName = p_AccountHolderName;
    balance = p_balance;
}

void BankAccount::deposit(double p_balance)
{
    if(p_balance <=0 )
    {
        std::cout<<"Amount you should deposit should be greater than 0"<<std::endl;
        return;
    }
    balance += p_balance;
}

void BankAccount::withdraw(double p_AmountToWithdraw)
{
    if(p_AmountToWithdraw <=0)
    {
        std::cout<<"Amount Withdrawl should not be zero or negative"<<std::endl;
    }
    if(balance < p_AmountToWithdraw)
    {
        std::cout<<"Amount is Insufficient to withdraw"<<std::endl;
        return;
    }
    balance -= p_AmountToWithdraw;
}

double BankAccount::getBalance() const
{
    return balance;
}

void BankAccount::displayAccountDetails() const
{
    std::cout<<"Bank Account ID is "<< accountNumber<<std::endl;
    std::cout<<"Bank Account Holder Name is "<<accountHolderName<<std::endl;
}