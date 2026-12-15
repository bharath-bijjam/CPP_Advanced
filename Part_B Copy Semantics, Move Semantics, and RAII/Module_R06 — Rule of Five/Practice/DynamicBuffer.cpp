#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

class DynamicBuffer
{
private:
    int* m_data{nullptr};
    std::size_t m_size{0};

public:
    DynamicBuffer() noexcept = default;

    explicit DynamicBuffer(std::size_t p_size)
        : m_data(p_size > 0 ? new int[p_size]{} : nullptr),
          m_size(p_size)
    {
    }

    // 1. Copy constructor: create a separate allocation.
    DynamicBuffer(const DynamicBuffer& other)
        : m_data(other.m_size > 0 ? new int[other.m_size] : nullptr),
          m_size(other.m_size)
    {
        if (m_size > 0)
        {
            std::copy_n(other.m_data, m_size, m_data);
        }
    }

    // 2. Copy assignment: build a copy first, then exchange resources.
    DynamicBuffer& operator=(const DynamicBuffer& other)
    {
        if (this != &other)
        {
            DynamicBuffer temporary(other);
            swap(temporary);
        }
        return *this;
    }

    // 3. Move constructor: take the allocation and empty the source.
    DynamicBuffer(DynamicBuffer&& other) noexcept
        : m_data(std::exchange(other.m_data, nullptr)),
          m_size(std::exchange(other.m_size, 0))
    {
    }

    // 4. Move assignment: release old memory, then take source memory.
    DynamicBuffer& operator=(DynamicBuffer&& other) noexcept
    {
        if (this != &other)
        {
            delete[] m_data;

            m_data = std::exchange(other.m_data, nullptr);
            m_size = std::exchange(other.m_size, 0);
        }
        return *this;
    }

    // 5. Destructor: release the allocation currently owned by this object.
    ~DynamicBuffer() noexcept
    {
        delete[] m_data;
    }

    void swap(DynamicBuffer& other) noexcept
    {
        using std::swap;
        swap(m_data, other.m_data);
        swap(m_size, other.m_size);
    }

    friend void swap(DynamicBuffer& left, DynamicBuffer& right) noexcept
    {
        left.swap(right);
    }

    std::size_t size() const noexcept
    {
        return m_size;
    }

    bool empty() const noexcept
    {
        return m_size == 0;
    }

    int& at(std::size_t p_index)
    {
        if (p_index >= m_size)
        {
            throw std::out_of_range("DynamicBuffer index out of range");
        }
        return m_data[p_index];
    }

    const int& at(std::size_t p_index) const
    {
        if (p_index >= m_size)
        {
            throw std::out_of_range("DynamicBuffer index out of range");
        }
        return m_data[p_index];
    }
};

int main()
{
    DynamicBuffer first(3);
    first.at(0) = 10;
    first.at(1) = 20;
    first.at(2) = 30;

    DynamicBuffer copied(first); // copy constructor
    copied.at(0) = 999;          // does not change first

    DynamicBuffer assigned(2);
    assigned = first;            // copy assignment

    DynamicBuffer moved(std::move(first)); // move constructor
    std::cout << "first empty after move: " << first.empty() << '\n';

    DynamicBuffer moveAssigned(1);
    moveAssigned = std::move(moved);       // move assignment
    std::cout << "moved empty after move: " << moved.empty() << '\n';

    std::cout << "copied[0]: " << copied.at(0) << '\n';
    std::cout << "assigned[0]: " << assigned.at(0) << '\n';
    std::cout << "moveAssigned[0]: " << moveAssigned.at(0) << '\n';
}