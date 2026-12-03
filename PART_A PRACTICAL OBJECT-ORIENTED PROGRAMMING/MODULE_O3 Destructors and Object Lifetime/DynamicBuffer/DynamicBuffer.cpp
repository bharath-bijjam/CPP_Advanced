#include "DynamicBuffer.h"

DynamicBuffer::DynamicBuffer(std::size_t p_size)
{
    m_data = new int[p_size];
    m_size = p_size;
    for (std::size_t i = 0; i < p_size; i++)
    {
        m_data[i] = 0;
    }
}

DynamicBuffer::~DynamicBuffer()
{
    delete[] m_data;
}

std::size_t DynamicBuffer::getSize() const
{
    return m_size;
}

int DynamicBuffer::get(size_t p_index) const
{
    if (p_index >= m_size)
    {
        throw std::out_of_range("Index Out Of Range");
    }
    return m_data[p_index];
}

void DynamicBuffer::set(std::size_t p_index, int value)
{
    if (p_index >= m_size)
    {
        throw std::out_of_range("Index Out Of Range");
    }
    m_data[p_index] = value;
}