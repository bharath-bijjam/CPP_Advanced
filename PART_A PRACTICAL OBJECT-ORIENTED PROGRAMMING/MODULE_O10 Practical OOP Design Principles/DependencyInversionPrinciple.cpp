#include <iostream>

class IpaymentMethod
{
public:
    virtual void pay() = 0;
    virtual ~IpaymentMethod() = default;
};

class CardPayment : public IpaymentMethod
{
public:
    void pay() override
    {
        std::cout << "Card Payment Called" << std::endl;
    }
};

class UpiPayment : public IpaymentMethod
{
public:
    void pay() override
    {
        std::cout << "UPI Payment Called" << std::endl;
    }
};

class NetBankingPayment : public IpaymentMethod
{
public:
    void pay() override
    {
        std::cout << "NetBanking Payment Called" << std::endl;
    }
};

class PaymentProcessor
{
public:
    void processPayment(IpaymentMethod &IpaymentMethod)
    {
        IpaymentMethod.pay();
    }
};

int main()
{

    CardPayment cp;
    UpiPayment up;
    NetBankingPayment np;
    PaymentProcessor pp;
    pp.processPayment(cp);
    pp.processPayment(up);
    pp.processPayment(np);
    return 0;
}
