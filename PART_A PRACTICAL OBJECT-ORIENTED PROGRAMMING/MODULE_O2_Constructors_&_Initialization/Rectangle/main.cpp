#include "Rectangle.h"


int main()
{
    Rectangle r;
    r.DisplayDetails();
    Rectangle r1(10,20);
    r1.DisplayDetails();

    try
    {
        Rectangle r2(-10, 20);
        r2.DisplayDetails();
    }
    catch (const std::runtime_error &e)
    {
        std::cout << "Runtime Error: " << e.what() << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << "Standard Error: " << e.what() << std::endl;
    }

    return 0;
}