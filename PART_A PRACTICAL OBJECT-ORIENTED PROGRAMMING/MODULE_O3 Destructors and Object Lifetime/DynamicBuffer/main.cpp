#include <iostream>
#include "DynamicBuffer.h"

int main()
{
    try
    {
        DynamicBuffer b(10);
        std::cout << "The Values of Emply array is " << std::endl;
        for (int i = 0; i < 10; i++)
        {
            std::cout << b.get(i) << " ";
        }
        std::cout << std::endl;
        std::cout << "Size of Array is " << b.getSize() << std::endl;
        for (std::size_t i = 0; i < 10; i++)
        {
            b.set(i, (i + 1) * 5);
        }
        std::cout << "The Values of array is " << std::endl;
        for (int i = 0; i < 10; i++)
        {
            std::cout << b.get(i) << " ";
        }
        std::cout<<std::endl;
        b.set(30,100); //out of range to test
        b.get(11); // out of range to test
    }
    catch (const std::out_of_range &e)
    {
        std::cerr << e.what() << '\n';
    }

    return 0;
}