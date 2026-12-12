#include <iostream>
#include <string>

class Product
{
private:
    std::string m_name;
    double m_prize;
    int m_quantity;

public:
    Product(std::string p_name, double p_prize, int p_quantity) : m_name(p_name), m_prize(p_prize), m_quantity(p_quantity)
    {
        std::cout << "Parameterized Constructor Called" << std::endl;
    }
    Product& operator=(const Product& other)
    {
        std::cout << "Assignement Copy Constructor Called" << std::endl;
        m_name = other.m_name;
        m_prize = other.m_prize;
        m_quantity = other.m_quantity;
        return *this;
    }
    void display() const
    {
        std::cout << "Product Name is " << m_name << std::endl;
        std::cout << "Product Prize  is " << m_prize << std::endl;
        std::cout << "Product Quantity is " << m_quantity << std::endl;
    }
};
int main()
{
    Product p1("TissuePaper",8976,9898);
    Product p2("Normal Paper",85765,675);
    std::cout<<" Before Assignement Operator"<<std::endl;
    p1.display();
    p2.display();
    std::cout<<" After Assignement Operator"<<std::endl;
    p2 = p1;
    p1.display();
    p2.display();
    return 0;
}
