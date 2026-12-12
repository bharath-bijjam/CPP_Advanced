
#include <iostream>
#include <cstring>
#include <stdexcept>

class SimpleString
{
private:
    char* m_data;
    int m_length;

public:
    SimpleString(const char* p_string)
    {
        if (p_string == nullptr)
        {
            m_length = 0;
            m_data = new char[1];
            m_data[0] = '\0';
        }
        else
        {
            m_length = std::strlen(p_string);
            m_data = new char[m_length + 1];
            std::strcpy(m_data, p_string);
        }

        std::cout << "Parameterized Constructor Called\n";
    }

    SimpleString(const SimpleString& other)
    {
        m_length = other.m_length;
        m_data = new char[m_length + 1];
        std::strcpy(m_data, other.m_data);
        std::cout << "Copy Constructor Called\n";
    }

    SimpleString& operator=(const SimpleString& other)
    {
        if (this == &other)
        {
            return *this;
        }
        char* newData = new char[other.m_length + 1];
        std::strcpy(newData, other.m_data);
        delete[] m_data;
        m_data = newData;
        m_length = other.m_length;
        std::cout << "Copy Assignment Called\n";
        return *this;
    }

    ~SimpleString()
    {
        delete[] m_data;
        std::cout << "Destructor Called\n";
    }

    int getLength() const
    {
        return m_length;
    }

    char& operator[](int p_index)
    {
        if (p_index < 0 || p_index >= m_length)
        {
            throw std::out_of_range("Invalid string index");
        }
        return m_data[p_index];
    }

    const char& operator[](int p_index) const
    {
        if (p_index < 0 || p_index >= m_length)
        {
            throw std::out_of_range("Invalid string index");
        }

        return m_data[p_index];
    }

    void display() const
    {
        std::cout << m_data << '\n';
    }
};

int main()
{
    SimpleString s1("Hello");
    SimpleString s2 = s1;
    s2[0] = 'Y';
    std::cout << "Original: ";
    s1.display();
    std::cout << "Copied: ";
    s2.display();
    SimpleString s3("World");
    s3 = s1;
    std::cout << "After assignment: ";
    s3.display();
    s1 = s1;
    std::cout << "After self-assignment: ";
    s1.display();
    std::cout << "Length: " << s1.getLength() << '\n';
    return 0;
}
