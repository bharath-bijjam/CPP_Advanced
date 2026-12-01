#pragma once
#include "iostream"
#include <stdexcept>

class Rectangle
{
    private:
    double length;
    double width;
    public:
    Rectangle();
    Rectangle(double p_length, double p_width);
    void CalculateArea();
    void CalculatePerimeter();
    void DisplayDetails();
};