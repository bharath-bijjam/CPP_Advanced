
#include <iostream>
#include <cstdio>
#include <utility>

class FileHandle
{
private:
    FILE* m_file;

public:
    // Constructor
    FileHandle(const char* p_fileName)
    {
        m_file = std::fopen(p_fileName, "w");

        if (m_file != nullptr)
            std::cout << "File Opened\n";
        else
            std::cout << "File Open Failed\n";
    }

    // Delete copy constructor
    FileHandle(const FileHandle& other) = delete;

    // Delete copy assignment
    FileHandle& operator=(const FileHandle& other) = delete;

    // Move constructor
    FileHandle(FileHandle&& other) noexcept
        : m_file(other.m_file)
    {
        other.m_file = nullptr;
        std::cout << "Move Constructor Called\n";
    }

    // Move assignment
    FileHandle& operator=(FileHandle&& other) noexcept
    {
        if (this != &other)
        {
            if (m_file != nullptr)
                std::fclose(m_file);

            m_file = other.m_file;
            other.m_file = nullptr;

            std::cout << "Move Assignment Called\n";
        }

        return *this;
    }

    // Destructor
    ~FileHandle()
    {
        if (m_file != nullptr)
        {
            std::fclose(m_file);
            std::cout << "File Closed\n";
        }
    }

    bool isOpen() const
    {
        return m_file != nullptr;
    }
};

int main()
{
    FileHandle file1("example.txt");

    // Move construction
    FileHandle file2 = std::move(file1);

    std::cout << "File1 Open: " << file1.isOpen() << '\n';
    std::cout << "File2 Open: " << file2.isOpen() << '\n';

    // Move assignment
    FileHandle file3("second.txt");

    file3 = std::move(file2);

    std::cout << "File2 Open: " << file2.isOpen() << '\n';
    std::cout << "File3 Open: " << file3.isOpen() << '\n';

    return 0;
}
