#include "Rectangle.h"

Rectangle::Rectangle():Rectangle(1.0,1.0)
{
}

Rectangle::Rectangle(double p_length, double p_width)
{
    if(p_length <= 0 || p_width <= 0)
    {
        std::cout<<"Constructor Creation failure"<<std::endl;
        throw std::invalid_argument("length and width should be greater than zero");
    }
    length = p_length;
    width  = p_width;
}

void Rectangle::CalculateArea()
{
    double area = length * width;
    std::cout<<"Area of Rectangle is "<<area<<std::endl;
}

void Rectangle::CalculatePerimeter()
{
    double perimeter = 2 * (length + width);
    std::cout<<"Perimeter of Rectangle is "<<perimeter<<std::endl;
}

void Rectangle::DisplayDetails()
{
    std::cout <<"Rectangle length "<<length<<" width "<<width<<std::endl;
    CalculateArea();
    CalculatePerimeter();
}