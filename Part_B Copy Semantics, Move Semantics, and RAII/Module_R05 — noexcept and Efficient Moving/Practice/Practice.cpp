
#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>

// ==================================================
// Practice 1: Move operations marked noexcept
// ==================================================

class DynamicBuffer
{
private:
    int* m_data;
    int m_size;

public:
    // Constructor
    DynamicBuffer(int p_size)
        : m_data(nullptr), m_size(p_size)
    {
        if (m_size > 0)
        {
            m_data = new int[m_size]();
        }

        std::cout << "DynamicBuffer Created\n";
    }

    // Copy constructor
    DynamicBuffer(const DynamicBuffer& other)
        : m_data(nullptr), m_size(other.m_size)
    {
        if (m_size > 0)
        {
            m_data = new int[m_size];

            for (int i = 0; i < m_size; ++i)
            {
                m_data[i] = other.m_data[i];
            }
        }

        std::cout << "Copy Constructor Called\n";
    }

    // Move constructor
    DynamicBuffer(DynamicBuffer&& other) noexcept
        : m_data(other.m_data),
          m_size(other.m_size)
    {
        other.m_data = nullptr;
        other.m_size = 0;

        std::cout << "Noexcept Move Constructor Called\n";
    }

    // Move assignment
    DynamicBuffer& operator=(DynamicBuffer&& other) noexcept
    {
        if (this != &other)
        {
            delete[] m_data;

            m_data = other.m_data;
            m_size = other.m_size;

            other.m_data = nullptr;
            other.m_size = 0;
        }

        std::cout << "Noexcept Move Assignment Called\n";

        return *this;
    }

    // Non-throwing swap
    void swap(DynamicBuffer& other) noexcept
    {
        std::swap(m_data, other.m_data);
        std::swap(m_size, other.m_size);

        std::cout << "Swap Called\n";
    }

    // Display
    void display() const
    {
        std::cout << "Size: " << m_size << std::endl;

        for (int i = 0; i < m_size; ++i)
        {
            std::cout << m_data[i] << " ";
        }

        std::cout << std::endl;
    }

    // Destructor
    ~DynamicBuffer() noexcept
    {
        delete[] m_data;
        std::cout << "DynamicBuffer Destroyed\n";
    }
};


// ==================================================
// Practice 2: Implement swap
// ==================================================

void testSwap()
{
    std::cout << "\n===== PRACTICE 2: SWAP =====\n";

    DynamicBuffer first(3);
    DynamicBuffer second(2);

    first.swap(second);

    std::cout << "First Buffer:\n";
    first.display();

    std::cout << "Second Buffer:\n";
    second.display();
}


// ==================================================
// Practice 3: Throwing move type
// ==================================================

class ThrowingMove
{
public:
    ThrowingMove() = default;

    ThrowingMove(const ThrowingMove&)
    {
        std::cout << "ThrowingMove Copy Constructor\n";
    }

    ThrowingMove(ThrowingMove&&)
    {
        std::cout << "ThrowingMove Move Constructor (May Throw)\n";
    }
};


// Non-throwing move type
class NoThrowMove
{
public:
    NoThrowMove() = default;

    NoThrowMove(const NoThrowMove&)
    {
        std::cout << "NoThrowMove Copy Constructor\n";
    }

    NoThrowMove(NoThrowMove&&) noexcept
    {
        std::cout << "NoThrowMove Move Constructor (noexcept)\n";
    }
};


// ==================================================
// Compare vector behavior
// ==================================================

void compareMoveTypes()
{
    std::cout << "\n===== PRACTICE 3: THROWING MOVE =====\n";

    std::vector<ThrowingMove> first;

    first.reserve(1);
    first.emplace_back();

    std::cout << "Adding second object:\n";

    first.emplace_back();


    std::cout << "\n===== PRACTICE 3: NOEXCEPT MOVE =====\n";

    std::vector<NoThrowMove> second;

    second.reserve(1);
    second.emplace_back();

    std::cout << "Adding second object:\n";

    second.emplace_back();
}


// ==================================================
// MAIN
// ==================================================

int main()
{
    std::cout << "\n===== PRACTICE 1: NOEXCEPT MOVE =====\n";

    DynamicBuffer buffer1(3);

    DynamicBuffer buffer2(std::move(buffer1));

    buffer2.display();


    std::cout << "\n===== PRACTICE 2: SWAP =====\n";

    testSwap();


    std::cout << "\n===== PRACTICE 3: MOVE COMPARISON =====\n";

    compareMoveTypes();

    return 0;
}
