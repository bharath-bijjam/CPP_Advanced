
#include <iostream>
#include <stdexcept>

class DynamicMatrix
{
private:
    int* m_data;
    int m_rows;
    int m_columns;

public:
    DynamicMatrix(int p_rows, int p_columns)
        : m_data(nullptr),
          m_rows(p_rows > 0 ? p_rows : 0),
          m_columns(p_columns > 0 ? p_columns : 0)
    {
        if (m_rows > 0 && m_columns > 0)
        {
            m_data = new int[m_rows * m_columns]();
        }

        std::cout << "Parameter Constructor Called" << std::endl;
    }

    DynamicMatrix(const DynamicMatrix& other)
        : m_data(nullptr),
          m_rows(other.m_rows),
          m_columns(other.m_columns)
    {
        int totalElements = m_rows * m_columns;

        if (totalElements > 0)
        {
            m_data = new int[totalElements];

            for (int i = 0; i < totalElements; i++)
            {
                m_data[i] = other.m_data[i];
            }
        }

        std::cout << "Copy Constructor Called" << std::endl;
    }

    DynamicMatrix& operator=(const DynamicMatrix& other)
    {
        if (this == &other)
        {
            return *this;
        }

        int totalElements = other.m_rows * other.m_columns;

        int* newData = nullptr;

        if (totalElements > 0)
        {
            newData = new int[totalElements];

            for (int i = 0; i < totalElements; i++)
            {
                newData[i] = other.m_data[i];
            }
        }

        delete[] m_data;

        m_data = newData;
        m_rows = other.m_rows;
        m_columns = other.m_columns;

        std::cout << "Copy Assignment Called" << std::endl;

        return *this;
    }

    ~DynamicMatrix()
    {
        delete[] m_data;

        std::cout << "Destructor Called" << std::endl;
    }

    void setValue(int p_row, int p_column, int p_value)
    {
        if (p_row < 0 || p_row >= m_rows ||
            p_column < 0 || p_column >= m_columns)
        {
            throw std::out_of_range("Invalid matrix index");
        }

        int index = (p_row * m_columns) + p_column;

        m_data[index] = p_value;
    }

    int getValue(int p_row, int p_column) const
    {
        if (p_row < 0 || p_row >= m_rows ||
            p_column < 0 || p_column >= m_columns)
        {
            throw std::out_of_range("Invalid matrix index");
        }

        int index = (p_row * m_columns) + p_column;

        return m_data[index];
    }

    void display() const
    {
        for (int row = 0; row < m_rows; row++)
        {
            for (int column = 0; column < m_columns; column++)
            {
                int index = (row * m_columns) + column;

                std::cout << m_data[index] << " ";
            }

            std::cout << std::endl;
        }
    }

    int getRows() const
    {
        return m_rows;
    }

    int getColumns() const
    {
        return m_columns;
    }
};

int main()
{
    DynamicMatrix m1(2, 3);
    m1.setValue(0, 0, 10);
    m1.setValue(0, 1, 20);
    m1.setValue(0, 2, 30);
    m1.setValue(1, 0, 40);
    m1.setValue(1, 1, 50);
    m1.setValue(1, 2, 60);
    std::cout << "\nOriginal Matrix:\n";
    m1.display();
    DynamicMatrix m2 = m1;
    m2.setValue(0, 0, 999);
    std::cout << "\nAfter Modifying Copy:\n";
    std::cout << "Original:\n";
    m1.display();
    std::cout << "Copied:\n";
    m2.display();
    DynamicMatrix m3(3, 2);
    m3 = m1;
    std::cout << "\nAfter Copy Assignment:\n";
    m3.display();
    m3 = m3;
    DynamicMatrix m4(0, 0);

    return 0;
}
