#pragma once
#include <iostream>

class DynamicBuffer
{
private:
    int* m_data;
    std::size_t m_size;

public:
    // Constructor
    explicit DynamicBuffer(std::size_t size);

    // Destructor
    ~DynamicBuffer();

    // Write a value
    void set(std::size_t index, int value);

    // Read a value
    int get(std::size_t index) const;

    // Return buffer size
    std::size_t getSize() const;
};