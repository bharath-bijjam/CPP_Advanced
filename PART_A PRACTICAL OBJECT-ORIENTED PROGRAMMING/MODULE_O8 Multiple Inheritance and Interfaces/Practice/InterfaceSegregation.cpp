#include <iostream>

class Printable
{
public:
    virtual void print() = 0;
    virtual ~Printable() = default;
};

class Scannable
{
public:
    virtual void scan() = 0;
    virtual ~Scannable() = default;
};

class MultiFunctionDevice : public Printable, public Scannable
{
public:
    void print() override
    {
        std::cout << "Iam Printer from MultiFunctionDevice" << std::endl;
    }
    void scan() override
    {
        std::cout << "Iam Scanner from MultiFunctionDevice" << std::endl;
    }
};

class BasicPrinter : public Printable
{
public:
    void print() override
    {
        std::cout << "Iam Printing" << std::endl;
    }
};

int main()
{
    MultiFunctionDevice m;
    m.print();
    m.scan();
    BasicPrinter b;
    b.print();
    return 0;
}