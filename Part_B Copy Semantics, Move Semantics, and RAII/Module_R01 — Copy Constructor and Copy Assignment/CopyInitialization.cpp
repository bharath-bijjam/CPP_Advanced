#include <iostream>

class Product
{
private:
    std::string m_productName = "";
    int m_productID = 0;
    double m_price = 0;

public:
    Product(std::string p_productName, int p_prodcutID, double p_Price) : m_productName(p_productName), m_productID(p_prodcutID), m_price(p_Price)
    {
    }
    Product() = default;
    void display() const
    {
        std::cout << "Product Name is " << m_productName << std::endl;
        std::cout << "Product ID is " << m_productID << std::endl;
        std::cout << "Product Price is " << m_price << std::endl;
    }
};

int main()
{
    Product shampoo("Shampoo",0001,987.20);
    Product DoveShampoo = shampoo;
    Product DandruffShampoo(shampoo);
    shampoo.display();
    DoveShampoo.display();
    DandruffShampoo.display();
    return 0;
}
