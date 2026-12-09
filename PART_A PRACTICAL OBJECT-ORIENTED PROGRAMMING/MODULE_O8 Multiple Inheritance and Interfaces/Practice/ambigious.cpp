#include <iostream>

class Printable
{
public:
    virtual void print() = 0;
    virtual ~Printable() = default;
};

class Serialize
{
public:
    virtual void serialize() = 0;
    virtual void print() =0;
    virtual ~Serialize() = default;
};

class Report : public Printable, public Serialize
{
public:
    void print() override
    {
        std::cout << "Iam Printing" << std::endl;
    }
    void serialize() override
    {
        std::cout << "Iam serialize" << std::endl;
    }
};

int main()
{
    Report r;
    r.print();
    r.serialize();
    Printable& p = r;
    p.print();
    return 0;
}