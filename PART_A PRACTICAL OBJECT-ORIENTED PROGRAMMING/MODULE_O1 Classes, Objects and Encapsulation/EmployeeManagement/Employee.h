#ifndef EMPLOYEE_H
#define EMPLOYEE_H
#include <string>
#include "iostream"


class Employee
{
private:
    int employeeID = 0;
    std::string name = "";
    std::string department = "";
    long double salary = 0.0;
public:
void setEmployeeDetails(int p_employeeID , std::string p_name , std::string p_department);
void setSalary(double p_salary);
long double getSalary() const;
void displayDetails() const;
};
#endif