#include <iostream>
class IPrinter
{
public:
    virtual void print() = 0;
    virtual ~IPrinter() = default;
};
class IScanner
{
public:
    virtual void scan() = 0;
    virtual ~IScanner() = default;
};

class SimplePrinter : public IPrinter
{
public:
    void print() override
    {
        std::cout << "Iam from Printer Class" << std::endl;
    }
};

class SimpleScanner : public IScanner
{
public:
    void scan() override
    {
        std::cout << "Iam from Scanner Class" << std::endl;
    }
};

class MultiFunctionPrinter : public IPrinter, public IScanner
{
public:
    void scan() override
    {
        std::cout << "Iam from MultiFunction Scanner Class" << std::endl;
    }
    void print() override
    {
        std::cout << "Iam from MultiFunction Printer Class" << std::endl;
    }
};

int main()
{
    SimplePrinter sp;
    sp.print();
    SimpleScanner ss;
    ss.scan();
    MultiFunctionPrinter mfp;
    mfp.print();
    mfp.scan();
    return 0;
}
