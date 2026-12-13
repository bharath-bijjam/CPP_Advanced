#include <iostream>
#include <string>
#include <utility>

class Student {
private:
    std::string m_name;
    int m_rollNumber;

public:
    Student(std::string name, int rollNumber)
        : m_name(name), m_rollNumber(rollNumber) {}

    void display() const {
        std::cout << "Name: " << m_name << std::endl;
        std::cout << "Roll Number: " << m_rollNumber << std::endl;
    }
};

void process(Student& s) {
    std::cout << "Lvalue reference function called" << std::endl;
    s.display();
}

void process(Student&& s) {
    std::cout << "Rvalue reference function called" << std::endl;
    s.display();
}

int main() {
    Student s1("Arun", 101);

    Student& ref = s1;
    ref = Student("Rahul", 102);

    std::cout << "1. Named Student object through Student&:" << std::endl;
    ref.display();

    const Student& constRef = s1;

    std::cout << "\n2. Const Student reference:" << std::endl;
    constRef.display();

    Student&& rref = Student("Kumar", 103);

    std::cout << "\n3. Temporary Student through Student&&:" << std::endl;
    rref.display();

    std::cout << "\n4. Calling overloaded process functions:" << std::endl;

    process(rref);
    process(std::move(rref));

    const Student& lifetimeRef = Student("Vijay", 104);

    std::cout << "\n5. Temporary bound to const Student&:" << std::endl;
    lifetimeRef.display();

    return 0;
}