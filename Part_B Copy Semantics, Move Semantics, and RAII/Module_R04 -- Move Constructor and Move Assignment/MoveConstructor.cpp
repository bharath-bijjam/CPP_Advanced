#include <iostream>

class DynamicBuffer
{
private:
    int *m_data;
    int m_size;

public:
    DynamicBuffer(int p_size)
    {
        if (p_size > 0)
        {
            m_size = p_size;
            m_data = new int[m_size]();
        }
        else
        {
            m_data = nullptr;
            m_size = 0;
            std::cout << "Invalid Arguments Passed so Default values " << std::endl;
        }
        std::cout << "Parameterized Constructor Called" << std::endl;
    }
    DynamicBuffer(DynamicBuffer &&other)
    {
        if (other.m_data != nullptr)
        {
            m_data = other.m_data;
            m_size = other.m_size;
            other.m_data = nullptr;
            other.m_size = 0;
        }
        else
        {
            m_data = nullptr;
            m_size = 0;
        }
        std::cout << "Move Construtor Called" << std::endl;
    }

    int getSize() const
    {
        return m_size;
    }

    ~DynamicBuffer()
    {
        delete[] m_data;
        std::cout << "Destructor Called" << std::endl;
    }
};

int main()
{
    DynamicBuffer buffer1(5);
    std::cout << "Buffer1 Size Before Move " << buffer1.getSize() << std::endl;
    DynamicBuffer buffer2 = std::move(buffer1);
    std::cout << "Buffer1 Size After Move " << buffer1.getSize() << std::endl;
    std::cout << "Buffer2 Size After Move " << buffer2.getSize() << std::endl;

    return 0;
}
