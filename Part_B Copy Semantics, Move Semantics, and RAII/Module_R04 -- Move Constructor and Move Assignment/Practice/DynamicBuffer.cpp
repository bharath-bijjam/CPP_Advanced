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

    DynamicBuffer(const DynamicBuffer &other)
    {
        if (other.m_data != nullptr)
        {
            m_data = new int[other.m_size];
            for (int i = 0; i < other.m_size; i++)
            {
                m_data[i] = other.m_data[i];
            }
            m_size = other.m_size;
        }
        else
        {
            m_data = nullptr;
            m_size = 0;
        }
        std::cout << "Move Construtor Called" << std::endl;
    }
    DynamicBuffer &operator=(const DynamicBuffer &other)
    {
        if (this != &other)
        {
            int *newData = nullptr;

            if (other.m_size > 0)
            {
                newData = new int[other.m_size];

                for (int i = 0; i < other.m_size; i++)
                {
                    newData[i] = other.m_data[i];
                }
            }

            delete[] m_data;

            m_data = newData;
            m_size = other.m_size;
        }
        return *this;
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

    // Copy construction
    DynamicBuffer buffer2 = buffer1;

    // Copy assignment
    DynamicBuffer buffer3(10);
    buffer3 = buffer1;

    // Move construction
    DynamicBuffer buffer4 = std::move(buffer1);

    // Move assignment
    buffer3 = std::move(buffer2);

    return 0;
}