#include <iostream>

int main()
{
    int a = 10;
    int b = a;
    (a = b) = 50;
    int *ptr = &a;
    int c = 1000;
    ptr = &c;
    std::cout << "Value of A is " << a << std::endl;
    std::cout << "Value of B is " << b << std::endl;
    std::cout << "Value of c is " << c << " Address of C is " << &c << std::endl;
    std::cout << "Value of ptr is " << *ptr << " Address of ptr is " << ptr << std::endl;
    return 0;
}
