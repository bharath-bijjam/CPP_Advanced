#include "iostream"
class Engine
{
    private:
    int engineNumber = 8656;
    public:
    Engine()
    {
        std::cout<<"Iam Car Engine"<<std::endl;
    }
    ~Engine()
    {
        std::cout<<"Iam Car Engine Destroyed"<<std::endl;
    }
};
class Car
{
    public:
    Engine e;
    Car()
    {
        std::cout<<"Iam Car Constructed"<<std::endl;
    }
    ~Car()
    {
        std::cout<<"Iam Car Destructor"<<std::endl;
    }
};

class Address
{
public:
    std::string m_name;
    std::string m_address;
    Address(std::string p_name)
    {
        m_name = p_name;
        m_address = "India";
        std::cout<<"Iam Address Constructor"<<std::endl;
    }
    ~Address()
    {
        std::cout<<"Iam Address Destructor"<<std::endl;
    }
};


class Employee
{
    public:
    Employee(Address& a)
    {
        std::cout<<"Iam Employee COnstructor "<<std::endl;
        std::cout<<"Employee Name is "<<a.m_name<<" Address is "<<a.m_address<<std::endl;
    }
    ~Employee()
    {
        std::cout<<"Iam Employee Destructor"<<std::endl;
    }
    
};


int main()
{
    Car c;  // composition
    Address a("Bharath Bijjam");
    Employee s(a); // Aggregation 
    return 0;
}