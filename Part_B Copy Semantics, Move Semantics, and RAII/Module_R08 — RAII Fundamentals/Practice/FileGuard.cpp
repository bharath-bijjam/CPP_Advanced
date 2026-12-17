
#include <iostream>
#include <cstdio>
#include <cstring>

class FileGuard
{
private:
    FILE* m_file;

public:
    // Constructor: Acquire resource
    FileGuard()
    {
        m_file = std::fopen("practice.txt", "w");

        if (m_file != nullptr)
        {
            std::cout << "File Opened" << std::endl;
        }
        else
        {
            std::cout << "File Opening Failed" << std::endl;
        }
    }

    // Write data into the file
    void write(const char* p_text)
    {
        if (m_file != nullptr)
        {
            std::fwrite(
                p_text,
                sizeof(char),
                std::strlen(p_text),
                m_file
            );
        }
    }

    // Destructor: Release resource
    ~FileGuard()
    {
        if (m_file != nullptr)
        {
            std::fclose(m_file);
            std::cout << "File Closed" << std::endl;
        }
    }
};

int main()
{
    {
        FileGuard file;

        file.write("Learning RAII in C++");

        std::cout << "Inside Scope" << std::endl;
    }

    std::cout << "Outside Scope" << std::endl;

    return 0;
}
