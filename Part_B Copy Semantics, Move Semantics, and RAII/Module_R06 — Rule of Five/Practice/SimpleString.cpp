#include <cstddef>
#include <cstring>
#include <iostream>
#include <utility>

class SimpleString
{
private:
    char* m_data{nullptr};
    std::size_t m_length{0};

public:
    explicit SimpleString(const char* p_text = "")
    {
        if (p_text == nullptr)
        {
            p_text = "";
        }

        m_length = std::strlen(p_text);
        m_data = new char[m_length + 1];
        std::memcpy(m_data, p_text, m_length + 1);
    }

    // 1. Deep-copy constructor.
    SimpleString(const SimpleString& other)
        : m_data(new char[other.m_length + 1]),
          m_length(other.m_length)
    {
        const char* source = other.m_data != nullptr ? other.m_data : "";
        std::memcpy(m_data, source, m_length + 1);
    }

    // 2. Copy assignment using copy-and-swap.
    SimpleString& operator=(const SimpleString& other)
    {
        if (this != &other)
        {
            SimpleString temporary(other);
            swap(temporary);
        }
        return *this;
    }

    // 3. Move constructor.
    SimpleString(SimpleString&& other) noexcept
        : m_data(std::exchange(other.m_data, nullptr)),
          m_length(std::exchange(other.m_length, 0))
    {
    }

    // 4. Move assignment.
    SimpleString& operator=(SimpleString&& other) noexcept
    {
        if (this != &other)
        {
            delete[] m_data;

            m_data = std::exchange(other.m_data, nullptr);
            m_length = std::exchange(other.m_length, 0);
        }
        return *this;
    }

    // 5. Destructor.
    ~SimpleString() noexcept
    {
        delete[] m_data;
    }

    void swap(SimpleString& other) noexcept
    {
        using std::swap;
        swap(m_data, other.m_data);
        swap(m_length, other.m_length);
    }

    friend void swap(SimpleString& left, SimpleString& right) noexcept
    {
        left.swap(right);
    }

    const char* c_str() const noexcept
    {
        return m_data != nullptr ? m_data : "";
    }

    std::size_t size() const noexcept
    {
        return m_length;
    }

    bool empty() const noexcept
    {
        return m_length == 0;
    }
};

int main()
{
    SimpleString first("C++ Rule of Five");
    SimpleString copied(first);

    SimpleString assigned("old text");
    assigned = first;

    SimpleString moved(std::move(first));
    std::cout << "first after move: '" << first.c_str() << "'\n";

    SimpleString moveAssigned("replace me");
    moveAssigned = std::move(moved);

    std::cout << "copied: " << copied.c_str() << '\n';
    std::cout << "assigned: " << assigned.c_str() << '\n';
    std::cout << "moveAssigned: " << moveAssigned.c_str() << '\n';
}