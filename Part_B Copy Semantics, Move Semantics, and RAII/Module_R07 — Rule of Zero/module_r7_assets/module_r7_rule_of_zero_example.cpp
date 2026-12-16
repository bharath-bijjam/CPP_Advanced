#include <cstddef>
#include <iostream>
#include <string>
#include <stdexcept>
#include <utility>
#include <vector>

// Rule-of-Zero example: every data member manages its own lifetime.
class Message
{
private:
    std::string m_sender;
    std::vector<std::byte> m_payload;

public:
    Message(std::string p_sender, std::size_t p_payloadSize)
        : m_sender(std::move(p_sender)), m_payload(p_payloadSize)
    {
    }

    void setByte(std::size_t p_index, std::byte p_value)
    {
        if (p_index >= m_payload.size())
            throw std::out_of_range("Payload index is out of range");

        m_payload[p_index] = p_value;
    }

    std::byte getByte(std::size_t p_index) const
    {
        if (p_index >= m_payload.size())
            throw std::out_of_range("Payload index is out of range");

        return m_payload[p_index];
    }

    std::size_t size() const noexcept
    {
        return m_payload.size();
    }

    const std::string& sender() const noexcept
    {
        return m_sender;
    }
};

int main()
{
    Message original("Server-A", 4);
    original.setByte(0, std::byte{0x2A});

    // The compiler-generated copy constructor copies string and vector.
    // The payload is independent: changing the copy does not change original.
    Message copied = original;
    copied.setByte(0, std::byte{0x7F});

    std::cout << "Original first byte: "
              << std::to_integer<int>(original.getByte(0)) << '\n';
    std::cout << "Copied first byte:   "
              << std::to_integer<int>(copied.getByte(0)) << '\n';

    // The compiler-generated move constructor uses the move operations
    // of std::string and std::vector. The source remains valid but its
    // exact state is unspecified; do not assume its size is zero.
    Message received = std::move(copied);
    std::cout << "Received from: " << received.sender() << '\n';
    std::cout << "Received size: " << received.size() << '\n';

    // No user-written destructor, copy constructor, copy assignment,
    // move constructor, or move assignment is required.
}
