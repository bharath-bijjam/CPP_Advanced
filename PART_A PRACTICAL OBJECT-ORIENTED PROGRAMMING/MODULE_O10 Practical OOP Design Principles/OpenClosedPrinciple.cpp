#include <iostream>

class PaymentMethod
{
public:
    virtual void pay() = 0;
    virtual ~PaymentMethod() = default;
};

class CashPayment : public PaymentMethod
{
public:
    void pay() override
    {
        std::cout << "Iam CashPayment" << std::endl;
    }
};
class CardPayment : public PaymentMethod
{
public:
    void pay() override
    {
        std::cout << "Iam CardPayment" << std::endl;
    }
};

class UpiPayment : public PaymentMethod
{
public:
    void pay() override
    {
        std::cout << "Iam UPIPayment" << std::endl;
    }
};

void PaymentProcessor(PaymentMethod &payment)
{
    payment.pay();
};

int main()
{
    UpiPayment upi;
    CardPayment card;
    CashPayment cash;
    PaymentProcessor(upi);
    PaymentProcessor(card);
    PaymentProcessor(cash);
    return 0;
}