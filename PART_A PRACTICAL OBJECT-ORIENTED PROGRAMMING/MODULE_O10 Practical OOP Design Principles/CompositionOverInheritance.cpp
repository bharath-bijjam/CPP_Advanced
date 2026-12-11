#include <iostream>

class Processor
{
public:
    void start()
    {
        std::cout << "Iam Processor" << std::endl;
    }
};
class RAM
{
public:
    void load()
    {
        std::cout << "Iam RAM" << std::endl;
    }
};
class Computer
{
private:
    Processor p;
    RAM r;

public:
    void startComputer()
    {
        p.start();
        r.load();
    }
};
int main()
{
    Computer c;
    c.startComputer();
    return 0;
};
