
#include <iostream>
#include <cstring>

class MyString
{
private:
    char* m_data;
    int m_length;

public:
    MyString(const char* p_text)
        : m_data(nullptr), m_length(0)
    {
        m_length = static_cast<int>(std::strlen(p_text));

        m_data = new char[m_length + 1];

        for (int i = 0; i <= m_length; i++)
        {
            m_data[i] = p_text[i];
        }

        std::cout << "Parameter Constructor Called" << std::endl;
    }

    MyString(const MyString& other)
        : m_data(nullptr), m_length(other.m_length)
    {
        m_data = new char[m_length + 1];

        for (int i = 0; i <= m_length; i++)
        {
            m_data[i] = other.m_data[i];
        }

        std::cout << "Copy Constructor Called" << std::endl;
    }

    MyString& operator=(const MyString& other)
    {
        if (this == &other)
        {
            return *this;
        }

        char* newData = new char[other.m_length + 1];

        for (int i = 0; i <= other.m_length; i++)
        {
            newData[i] = other.m_data[i];
        }

        delete[] m_data;

        m_data = newData;
        m_length = other.m_length;

        std::cout << "Copy Assignment Called" << std::endl;

        return *this;
    }

    ~MyString()
    {
        delete[] m_data;

        std::cout << "Destructor Called" << std::endl;
    }

    int length() const
    {
        return m_length;
    }

    void display() const
    {
        std::cout << m_data << std::endl;
    }
};

int main()
{
    MyString s1("Hello C++");
    MyString s2 = s1;
    MyString s3("Temporary");
    s3 = s1;
    s2.display();
    s3.display();
    s3 = s3;
    MyString s4("");
    std::cout << "Length: " << s1.length() << std::endl;
    std::cout << "Empty String Length: " << s4.length() << std::endl;
    return 0;
}
