#include <iostream>

class Money
{
    private:
    int m_amount;
    public:
    Money():m_amount(0)
    {
        std::cout<<"Money Constructor Called "<<this<<std::endl;
    }
    void SetAmount(int p_Amount)
    {
        m_amount = p_Amount;
    }
    int getAmount() const
    {
        return m_amount;
    }
};

    Money operator+(const Money& m1 , const Money& m2)
    {
        Money temp;
        temp.SetAmount(m1.getAmount() + m2.getAmount());
        return temp;
    }

int main()
{
    Money m1;
    Money m2;
    m1.SetAmount(100);
    m2.SetAmount(300);
    Money m3 = m1+m2;
    std::cout<<"Amount inside m3 Object is "<<m3.getAmount()<<std::endl;
    return 0;
}

