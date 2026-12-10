
#include <iostream>
#include <stdexcept>

class Money
{
private:
    int m_amount;

public:
    Money() : m_amount(0)
    {
        std::cout << "Money Constructor Called " << this << std::endl;
    }
    void SetAmount(int p_Amount)
    {
        m_amount = p_Amount;
    }
    int getAmount() const
    {
        return m_amount;
    }

    Money operator+(const Money &other) const
    {
        Money temp;
        temp.m_amount = m_amount + other.getAmount();
        return temp;
    }
    Money operator-(const Money &other) const
    {
        Money temp;
        temp.m_amount = m_amount - other.getAmount();
        return temp;
    }
    Money operator*(int p_multiplier) const
    {
        Money temp;
        temp.m_amount = m_amount * p_multiplier;
        return temp;
    }
    Money operator/(int p_divide) const
    {
        if (p_divide == 0)
        {
            throw std::invalid_argument("Invalid Input Parameter");
        }
        Money temp;
        temp.m_amount = m_amount / p_divide;
        return temp;
    }
    Money operator%(int p_modulo) const
    {
        if (p_modulo == 0)
        {
            throw std::invalid_argument("Modulo by zero");
        }
        Money temp;
        temp.m_amount = m_amount % p_modulo;
        return temp;
    }
};

int main()
{
    Money m1;
    Money m2;
    m1.SetAmount(100);
    m2.SetAmount(300);
    Money m3 = m1 + m2;
    std::cout << "[Addition] Amount inside m3 Object is " << m3.getAmount() << std::endl;
    m3 = m2 - m1;
    std::cout << "[Subtraction] Amount inside m3 Object is " << m3.getAmount() << std::endl;
    m3 = m1 * 3;
    std::cout << "[Multiplication] Amount inside m3 Object is " << m3.getAmount() << std::endl;
    m3 = m1 / 2;
    // m3 = m1/0;    this will cause terminate exception
    std::cout << "[Divide] Amount inside m3 Object is " << m3.getAmount() << std::endl;
    m3 = m2 % 10;
    std::cout << "[Modulos] Amount inside m3 Object is " << m3.getAmount() << std::endl;
    return 0;
}
