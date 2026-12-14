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

    DynamicBuffer &operator=(DynamicBuffer &&other)
    {
        if (this != &other)
        {
            delete[] m_data;
            m_data = nullptr;
            m_data = other.m_data;
            m_size = other.m_size;
            other.m_data = nullptr;
            other.m_size = 0;
        }
        return *this;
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
    DynamicBuffer buffer2(10);

    std::cout << "Before Move Assignment\n";

    std::cout << "Buffer1 Size: " << buffer1.getSize() << '\n';
    std::cout << "Buffer2 Size: " << buffer2.getSize() << '\n';

    buffer2 = std::move(buffer1);

    std::cout << "After Move Assignment\n";

    std::cout << "Buffer1 Size: " << buffer1.getSize() << '\n';
    std::cout << "Buffer2 Size: " << buffer2.getSize() << '\n';

    return 0;
}