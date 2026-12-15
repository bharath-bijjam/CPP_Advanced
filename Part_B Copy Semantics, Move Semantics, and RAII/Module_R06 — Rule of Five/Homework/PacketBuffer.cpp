#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

class PacketBuffer
{
private:
    std::byte* m_data{nullptr};
    std::size_t m_size{0};
    std::size_t m_capacity{0};

public:
    PacketBuffer() noexcept = default;

    explicit PacketBuffer(std::size_t p_capacity)
        : m_data(p_capacity > 0 ? new std::byte[p_capacity]{} : nullptr),
          m_size(0),
          m_capacity(p_capacity)
    {
    }

    // 1. Copy constructor: copy only the used bytes, preserve capacity.
    PacketBuffer(const PacketBuffer& other)
        : m_data(other.m_capacity > 0
                     ? new std::byte[other.m_capacity]
                     : nullptr),
          m_size(other.m_size),
          m_capacity(other.m_capacity)
    {
        if (m_size > 0)
        {
            std::memcpy(m_data, other.m_data, m_size);
        }
    }

    // 2. Copy assignment: make the copy first, then swap.
    PacketBuffer& operator=(const PacketBuffer& other)
    {
        if (this != &other)
        {
            PacketBuffer temporary(other);
            swap(temporary);
        }
        return *this;
    }

    // 3. Move constructor: take all three ownership-related values.
    PacketBuffer(PacketBuffer&& other) noexcept
        : m_data(std::exchange(other.m_data, nullptr)),
          m_size(std::exchange(other.m_size, 0)),
          m_capacity(std::exchange(other.m_capacity, 0))
    {
    }

    // 4. Move assignment: release destination, then take source.
    PacketBuffer& operator=(PacketBuffer&& other) noexcept
    {
        if (this != &other)
        {
            delete[] m_data;

            m_data = std::exchange(other.m_data, nullptr);
            m_size = std::exchange(other.m_size, 0);
            m_capacity = std::exchange(other.m_capacity, 0);
        }
        return *this;
    }

    // 5. Destructor.
    ~PacketBuffer() noexcept
    {
        delete[] m_data;
    }

    void swap(PacketBuffer& other) noexcept
    {
        using std::swap;
        swap(m_data, other.m_data);
        swap(m_size, other.m_size);
        swap(m_capacity, other.m_capacity);
    }

    friend void swap(PacketBuffer& left, PacketBuffer& right) noexcept
    {
        left.swap(right);
    }

    void reserve(std::size_t p_newCapacity)
    {
        if (p_newCapacity <= m_capacity)
        {
            return;
        }

        // Allocate first. If allocation throws, the current buffer is unchanged.
        std::byte* newData = new std::byte[p_newCapacity];

        if (m_size > 0)
        {
            std::memcpy(newData, m_data, m_size);
        }

        delete[] m_data;
        m_data = newData;
        m_capacity = p_newCapacity;
    }

    void append(const void* p_source, std::size_t p_byteCount)
    {
        if (p_byteCount == 0)
        {
            return;
        }

        if (p_source == nullptr)
        {
            throw std::invalid_argument("append source cannot be null");
        }

        const std::size_t maxSize = std::numeric_limits<std::size_t>::max();
        if (p_byteCount > maxSize - m_size)
        {
            throw std::length_error("PacketBuffer size overflow");
        }

        const std::size_t requiredSize = m_size + p_byteCount;

        if (requiredSize > m_capacity)
        {
            // Grow geometrically to avoid allocating for every append.
            std::size_t newCapacity = (m_capacity == 0) ? 1 : m_capacity;

            while (newCapacity < requiredSize)
            {
                if (newCapacity > maxSize / 2)
                {
                    newCapacity = requiredSize;
                    break;
                }
                newCapacity *= 2;
            }

            reserve(newCapacity);
        }

        auto* destination = m_data + m_size;
        std::memcpy(destination, p_source, p_byteCount);
        m_size = requiredSize;
    }

    // Make the buffer logically empty but keep its allocated storage.
    void clear() noexcept
    {
        m_size = 0;
    }

    // Release storage completely and restore the canonical empty state.
    void reset() noexcept
    {
        delete[] m_data;
        m_data = nullptr;
        m_size = 0;
        m_capacity = 0;
    }

    std::byte* data() noexcept { return m_data; }
    const std::byte* data() const noexcept { return m_data; }

    std::size_t size() const noexcept { return m_size; }
    std::size_t capacity() const noexcept { return m_capacity; }
    bool empty() const noexcept { return m_size == 0; }
};

int main()
{
    PacketBuffer first(4);

    const char packetA[] = {'P', 'I', 'N', 'G'};
    first.append(packetA, sizeof(packetA));

    PacketBuffer copied(first); // deep copy

    const char suffix[] = {'!'};
    copied.append(suffix, sizeof(suffix));

    PacketBuffer moved(std::move(first)); // move construction
    std::cout << "first after move: size=" << first.size()
              << ", capacity=" << first.capacity() << '\n';

    PacketBuffer destination(8);
    const char oldData[] = {'O', 'L', 'D'};
    destination.append(oldData, sizeof(oldData));

    destination = std::move(moved); // move assignment
    std::cout << "moved after move: size=" << moved.size()
              << ", capacity=" << moved.capacity() << '\n';

    std::cout << "destination size=" << destination.size()
              << ", capacity=" << destination.capacity() << '\n';

    destination.clear();
    std::cout << "after clear: size=" << destination.size()
              << ", capacity=" << destination.capacity() << '\n';

    destination.reset();
    std::cout << "after reset: size=" << destination.size()
              << ", capacity=" << destination.capacity() << '\n';
}