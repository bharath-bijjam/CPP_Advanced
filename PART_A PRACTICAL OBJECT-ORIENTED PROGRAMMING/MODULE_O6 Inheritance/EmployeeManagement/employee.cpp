#include "iostream"

class Employee
{
protected:
    std::string m_employeeName = "";
    signed int m_employeeId = 0;
    signed int m_salary = 0;

public:
    Employee() = delete;
    Employee(std::string p_employeeName, signed int p_employeeId, signed int p_salary)
    {
        m_employeeName = p_employeeName;
        m_employeeId = p_employeeId;
        m_salary = p_salary;
        std::cout << "Iam Employee Constructor called " << std::endl;
    }

    void showDetails()
    {
        std::cout << "Employee Name is " << m_employeeName << "Employee Id is " << m_employeeId << " Salary is " << m_salary << "." << std::endl;
    }

    ~Employee()
    {
        std::cout << "Iam Employee Destructor called " << std::endl;
    }
};

class Developer : public Employee
{
public:
    Developer() : Employee("Bharath Bijjam", 3203, 35000)
    {
        std::cout << "Iam Developer Constructor" << std::endl;
    }
    ~Developer()
    {
        std::cout << "Iam Developer Destructor" << std::endl;
    }
    void WriteCode()
    {
        showDetails();
        std::cout << "I Will Write Code. " << std::endl;
    }
};

class Tester : public Employee
{
public:
    Tester() : Employee("Shashank", 3309, 35000)
    {
        std::cout << "Iam Tester Constructor" << std::endl;
    }
    ~Tester()
    {
        std::cout << "Iam Tester Destructor" << std::endl;
    }
    void testSoftware()
    {
        showDetails();
        std::cout << "I Will test Application . " << std::endl;
    }
};

class Manager : public Employee
{
public:
    Manager() : Employee("Arun Kumar", 1209, 300000)
    {
        std::cout << "Iam Manager Constructor" << std::endl;
    }
    ~Manager()
    {
        std::cout << "Iam Manager Destructor" << std::endl;
    }
    void manageTeam()
    {
        showDetails();
        std::cout << "I Will Write Code. " << std::endl;
    }
};

int main()
{
    Developer dev;
    Tester testing;
    Manager manager;
    return 0;
}