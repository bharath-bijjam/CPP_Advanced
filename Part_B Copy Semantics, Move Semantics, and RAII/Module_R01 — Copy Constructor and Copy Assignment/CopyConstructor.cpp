#include <iostream>
#include <string>

class Employee
{
private:
    std::string m_name;
    int m_id;
    double m_salary;

public:
    Employee(std::string p_name, int p_id, double p_salary) : m_name(p_name), m_id(p_id), m_salary(p_salary)
    {
        std::cout << "Iam Paremeterized Constructor Called " << std::endl;
    }
    Employee(const Employee &CopyingSourceObject) : m_name(CopyingSourceObject.m_name), m_id(CopyingSourceObject.m_id), m_salary(CopyingSourceObject.m_salary)
    {
        std::cout << "Iam Copy Constructor Called " << std::endl;
    }
    void display() const
    {
        std::cout << "Employee Name is " << m_name << " . ID is " << m_id << " & Salary is " << m_salary << std::endl;
    }
};

int main()
{
    Employee emp("Bharath", 10, 2000000);
    Employee emp1(emp);
    emp.display();
    emp1.display();
    return 0;
};
