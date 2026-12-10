#include <iostream>

class Money
{
private:
    int m_amount;

public:
    Money(int amount) : m_amount(amount)
    {
    }

    Money &operator+=(const Money &other)
    {
        m_amount += other.m_amount;
        return *this;
    }
    Money &operator-=(const Money &other)
    {
        m_amount -= other.m_amount;
        return *this;
    }
    Money &operator/=(int p_divide)
    {
        m_amount /= p_divide;
        return *this;
    }
    Money &operator*=(int p_multiply)
    {
        m_amount *= p_multiply;
        return *this;
    }
    Money &operator%=(int p_modulo)
    {
        m_amount %= p_modulo;
        return *this;
    }
    int getAmount() const
    {
        return m_amount;
    }
};

int main()
{
    Money m1(500);
    Money m2(300);
    m1 += m2;
    std::cout << m1.getAmount() << std::endl;
    m1 -= m2;
    std::cout << m1.getAmount() << std::endl;
    m1 *= 3;
    std::cout << m1.getAmount() << std::endl;
    m1 /= 3;
    std::cout << m1.getAmount() << std::endl;
    m1 %= 3;
    std::cout << m1.getAmount() << std::endl;

    return 0;
}