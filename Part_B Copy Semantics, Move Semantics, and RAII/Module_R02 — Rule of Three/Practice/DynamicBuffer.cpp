#include <iostream>
#include <stdexcept>

class DynamicBuffer
{
private:
    int *m_data;
    int m_size;

public:
    DynamicBuffer(int p_size)
    {
        if (p_size <= 0)
        {
            m_data = nullptr;
            m_size = 0;
        }
        else
        {
            m_data = new int[p_size]();
            m_size = p_size;
        }
        std::cout << "Parameter Constructor Called" << std::endl;
    }
    DynamicBuffer(const DynamicBuffer &other)
    {
        if (other.m_data != nullptr && other.m_size > 0)
        {
            m_data = new int[other.m_size];
            m_size = other.m_size;
            for (int i = 0; i < m_size; i++)
            {
                m_data[i] = other.getValue(i);
            }
        }
        else
        {
            m_data = nullptr;
            m_size = 0;
        }
        std::cout << "Copy Constructor Called" << std::endl;
    }
    DynamicBuffer &operator=(const DynamicBuffer &other)
    {
        if (this == &other)
        {
            return *this;
        }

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

        std::cout << "Copy Assignment Called" << std::endl;

        return *this;
    }
    ~DynamicBuffer()
    {
        if (m_data != nullptr)
        {
            delete[] m_data;
            m_data = nullptr;
        }
        std::cout << "Destructor Called" << std::endl;
    }
    int getValue(int p_index) const
    {
        if (p_index >= 0 && p_index < m_size)
        {
            return m_data[p_index];
        }
        throw std::out_of_range("Index is invalid");
    }
    void setValue(int p_index, int p_value)
    {
        if (p_index >= 0 && p_index < m_size)
        {
            m_data[p_index] = p_value;
        }
        else
        {
            throw std::out_of_range("Index is invalid");
        }
    }
    void display() const
    {
        for (int i = 0; i < m_size; i++)
        {
            std::cout << " " << m_data[i] << " ";
        }
        std::cout << std::endl;
    }
};

int main()
{
    DynamicBuffer b1(3);

    b1.setValue(0, 100);
    b1.setValue(1, 200);
    b1.setValue(2, 300);

    DynamicBuffer b2 = b1;

    b2.setValue(0, 999);
    b1.display();
    b2.display();

    DynamicBuffer b3(2);
    b3 = b1;
    b3 = b3;
    b3.display();
    DynamicBuffer b4(0);

    return 0;

}
