#include "iostream"

class Counter
{
private:
    int m_value = 0;
    static int m_liveObjects;

public:
    Counter()
    {
        m_liveObjects++;
        std::cout<<"Iam Counter Constructor Called"<<std::endl;
    }
    Counter &increment()
    {
        m_value++;
        std::cout<<"Value of Counter is "<<m_value<<std::endl;
        return *this;
    }
    Counter &decrement()
    {
        m_value--;
        std::cout<<"Value of Counter is "<<m_value<<std::endl;
        return *this;
    }
    Counter &reset()
    {
        m_value = 0;
        std::cout<<"Value of Counter is "<<m_value<<std::endl;
        return *this;
    }
    int getvalue() const
    {
        return m_value;
    }
    static int getCurrentLiveObjects()
    {
        return m_liveObjects;
    }
    ~Counter()
    {
        m_liveObjects--;
        std::cout<<"Iam Counter Destructor Called"<<std::endl;
    }
};

int Counter::m_liveObjects = 0;

int main()
{
    Counter c1,c2,c3;
    {
        Counter c4;
        std::cout<<"Live Objects Count is "<<Counter::getCurrentLiveObjects()<<std::endl;
    }
    c1.increment().increment().increment().decrement().reset().increment().increment();
    std::cout<<"Counter Value is "<<c1.getvalue()<<std::endl;
    std::cout<<"Live Objects Count is "<<Counter::getCurrentLiveObjects()<<std::endl;
    return 0;
}