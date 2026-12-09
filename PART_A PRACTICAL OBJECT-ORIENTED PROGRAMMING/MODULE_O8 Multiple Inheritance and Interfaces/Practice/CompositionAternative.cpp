#include <iostream>

class Engine
{
public:
    void start()
    {
        std::cout << "Started" << std::endl;
    }
};

class Car
{
private:
    Engine e;

public:
    void StartCar()
    {
        e.start();
    }
};

int main()
{
    Car c;
    c.StartCar();
    return 0;
}