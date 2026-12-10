#include <iostream>

class Money
{
private:
    int m_amount;

public:
    Money(int amount) : m_amount(amount)
    {
    }

    bool operator==(const Money& other) const
    {
        return m_amount == other.m_amount;
    }

    bool operator!=(const Money& other) const
    {
        return m_amount != other.m_amount;
    }

    bool operator>(const Money& other) const
    {
        return m_amount > other.m_amount;
    }

    bool operator<(const Money& other) const
    {
        return m_amount < other.m_amount;
    }

    bool operator>=(const Money& other) const
    {
        return m_amount >= other.m_amount;
    }

    bool operator<=(const Money& other) const
    {
        return m_amount <= other.m_amount;
    }
};

int main()
{
    Money m1(500);
    Money m2(300);

    std::cout << std::boolalpha;

    std::cout << (m1 == m2) << std::endl;
    std::cout << (m1 != m2) << std::endl;
    std::cout << (m1 > m2) << std::endl;
    std::cout << (m1 < m2) << std::endl;
    std::cout << (m1 >= m2) << std::endl;
    std::cout << (m1 <= m2) << std::endl;

    return 0;
}