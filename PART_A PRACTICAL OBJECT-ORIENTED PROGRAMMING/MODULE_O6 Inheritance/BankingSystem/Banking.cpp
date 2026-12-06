#include "iostream"

class Account
{
public:
    std::string m_AccountHolderName = "";
    signed int m_AccountNumber = 0;
    signed int m_Balance = 0;
    Account() = delete;
    Account(std::string p_AccountHolderName, signed int p_AccountNumber, signed int p_Balance)
    {
        m_AccountHolderName = p_AccountHolderName;
        m_AccountNumber = p_AccountNumber;
        m_Balance = p_Balance;
        std::cout << "Iam Account Class Constructed " << std::endl;
    }
    ~Account()
    {
        std::cout << "Iam Account Class Destructor " << std::endl;
    }
    void displayBalance()
    {
        std::cout << "Account Holder Balance is " << m_Balance << std::endl;
    }
};

class SavingsAccount : public Account
{
public:
    SavingsAccount() : Account("Bharath Bijjam", 87865, 903747688)
    {
        std::cout << "Iam SavingsAccount Class Constructed " << std::endl;
    }
    void CalculateIntrest(int p_noOfDays)
    {
        std::cout << "Intrest Amount is " << ((m_Balance * 2.0 * p_noOfDays) / 100) << std::endl;
    }
    ~SavingsAccount()
    {
        std::cout << "SavingAccount Destructor Called " << std::endl;
    }
};
class CurrentAccount : public Account
{
public:
    CurrentAccount() : Account("Balu", 4567, 876576477)
    {
        std::cout << "Iam CreateAccount Class Constructed " << std::endl;
    }
    void Withdrawl(signed int p_Balance)
    {
        if (p_Balance <= m_Balance)
        {
            m_Balance -= p_Balance;
            std::cout << "Withdrawl SuccessFull" << std::endl;
        }
        else
        {
            std::cout << "Insufficient Funds" << std::endl;
        }
    }

    ~CurrentAccount()
    {
        std::cout << "CurrentAccount Destructor Called " << std::endl;
    }
};
class FixedDepositAccount : public Account
{
public:
    FixedDepositAccount() : Account("Bharath", 4567886, 10000000)
    {
        std::cout << "Iam FixedDepositAccount Class Constructed " << std::endl;
    }
        void calculateMaturity(int p_noOfDays)
    {
        std::cout<< "Total Amount is " << m_Balance+((m_Balance * 2.0 * p_noOfDays) / 100) << std::endl;
    }
    ~FixedDepositAccount()
    {
        std::cout << "FixedDepositAccount Destructor Called " << std::endl;
    }
};

int main()
{
    SavingsAccount s;
    s.CalculateIntrest(10);
    CurrentAccount c;
    c.Withdrawl(100000000);
    FixedDepositAccount f;
    f.calculateMaturity(100);

    return 0;
}