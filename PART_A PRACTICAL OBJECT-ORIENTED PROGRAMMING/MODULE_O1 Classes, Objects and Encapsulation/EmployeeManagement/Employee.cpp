#include "Employee.h"


void Employee::setEmployeeDetails(int p_employeeID , std::string p_name , std::string p_department)
{
    if(p_employeeID <= 0 || p_name.empty() || p_department.empty())
    {
        std::cout<<"Employee Should not be zero or name and department should not Empty"<<std::endl;
        return;
    }
    employeeID = p_employeeID;
    name       = p_name;
    department = p_department; 
}

void Employee::setSalary(double p_salary)
{
    if(p_salary > 0)
    {
        salary = p_salary;
        return;
    }
    else
    {
        std::cout<<"Salary Should Not Be Less than or Zero"<<std::endl;
    }
}

long double Employee::getSalary() const
{
    return salary;
}


void Employee::displayDetails() const
{
    std::cout<<"Employee Name is "<<name<<std::endl;
    std::cout<<"Employee ID is "<<employeeID<<std::endl;
    std::cout<<"Department is "<<department<<std::endl;
}
