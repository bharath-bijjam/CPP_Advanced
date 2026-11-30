#include "BankAccount.h"
#include "iostream"

int main()
{
    BankAccount bankAccount;
    bankAccount.openAccount(1000,10000000,"Bharath Bijjam");
    bankAccount.deposit(5000);
    bankAccount.withdraw(3000);
    std::cout<<"Balance in Account is "<<bankAccount.getBalance()<<std::endl;
    bankAccount.withdraw(20000);
    bankAccount.displayAccountDetails();
    bankAccount.withdraw(-100);
    return 0;
}