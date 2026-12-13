#include <iostream>
class Employee
{
private:
    std::string m_name;
    int m_id;

public:
    Employee(std::string p_name, int p_id) : m_name(p_name), m_id(p_id)
    {
        std::cout << "Constructor Called" << std::endl;
    }
    void display() const
    {
        std::cout << "Employee ID: " << m_id << ". Employee Name is " << m_name << "." << std::endl;
    }
};

void process(Employee &emp)
{
    std::cout << "lValue Reference Called " << std::endl;
}
void process(const Employee &emp)
{
    std::cout << "Const LValue Reference Called" << std::endl;
}
void process(Employee &&emp)
{
    std::cout << "RValue Reference Move called" << std::endl;
}

int main()
{
    Employee emp1("Bharath", 101);
    process(emp1);
    const Employee emp2("John", 102);
    process(emp2);
    process(Employee("David", 103));
    process(std::move(emp1));
}
