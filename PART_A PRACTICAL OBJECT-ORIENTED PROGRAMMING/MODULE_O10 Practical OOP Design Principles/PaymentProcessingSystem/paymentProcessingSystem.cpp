
#include <iostream>
#include <string>

class PaymentMethod
{
public:
    virtual void pay(double amount) = 0;
    virtual ~PaymentMethod() = default;
};

class CardPayment : public PaymentMethod
{
public:
    void pay(double amount) override
    {
        std::cout << "Card Payment Successful: "
                  << amount << std::endl;
    }
};

class BankTransfer : public PaymentMethod
{
public:
    void pay(double amount) override
    {
        std::cout << "Bank Transfer Successful: "
                  << amount << std::endl;
    }
};

class PaymentValidator
{
public:
    bool validate(double amount)
    {
        std::cout << "Validating Payment..." << std::endl;

        return amount > 0;
    }
};

class AuditLogger
{
public:
    void log(const std::string &message)
    {
        std::cout << "Audit: " << message << std::endl;
    }
};

class PaymentProcessor
{
private:
    PaymentMethod &m_paymentMethod;
    PaymentValidator &m_validator;
    AuditLogger &m_logger;

public:
    PaymentProcessor(
        PaymentMethod &paymentMethod,
        PaymentValidator &validator,
        AuditLogger &logger)
        : m_paymentMethod(paymentMethod),
          m_validator(validator),
          m_logger(logger)
    {
    }

    void processPayment(double amount)
    {
        if (!m_validator.validate(amount))
        {
            std::cout << "Invalid Payment Amount" << std::endl;
            m_logger.log("Payment Failed");
            return;
        }

        m_paymentMethod.pay(amount);
        m_logger.log("Payment Successful");
    }
};

int main()
{
    PaymentValidator validator;
    AuditLogger logger;

    CardPayment card;
    PaymentProcessor cardProcessor(card, validator, logger);
    cardProcessor.processPayment(5000);

    std::cout << "------------------------" << std::endl;

    BankTransfer bank;
    PaymentProcessor bankProcessor(bank, validator, logger);
    bankProcessor.processPayment(2500);

    std::cout << "------------------------" << std::endl;

    cardProcessor.processPayment(-100);

    return 0;
}
