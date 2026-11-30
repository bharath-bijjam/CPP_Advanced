#include <iostream>
#include "Employee.h"


int main(){
    Employee emp;
    emp.setEmployeeDetails(1,"Bharath","Developer & Performance Engineer");
    emp.setSalary(10000000);
    emp.displayDetails();
    std::cout<<"Employee Salary is " <<emp.getSalary()<<std::endl;
    return 0;
}