#include <iostream>

class Device
{
public:
    int m_id = 100;
};

class Printer : virtual public Device
{
public:
    void print()
    {
        std::cout << "Printer Called" << std::endl;
    }
};

class Scanner : virtual public Device
{
public:
    void Scan()
    {
        std::cout << "Scanner Called" << std::endl;
    }
};

class AllInOne : public Printer, public Scanner
{
};

class DeviceComposition
{
public:
    int m_id = 100;
};

class PrinterComposition
{
public:
    void print()
    {
        std::cout << "Printer Called" << std::endl;
    }
};

class ScannerComposition
{
public:
    void Scan()
    {
        std::cout << "Scanner Called" << std::endl;
    }
};

class AllInOneComposition
{
private:
    PrinterComposition p;
    ScannerComposition s;
    DeviceComposition d;

public:
    void AllDevices()
    {
        p.print();
        s.Scan();
        std::cout << "Device Id is " << d.m_id << std::endl;
    }
};

int main()
{
    AllInOne a;
    a.Printer::m_id = 200;
    a.Scanner::m_id = 300;

    std::cout << "ID of printer is " << a.Printer::m_id << std::endl;
    std::cout << "ID of Scanner is " << a.Scanner::m_id << std::endl;
    a.m_id = 100;
    std::cout << "ID of printer is " << a.Printer::m_id << std::endl;
    std::cout << "ID of Scanner is " << a.Scanner::m_id << std::endl;

    AllInOneComposition a1;
    a1.AllDevices();

    return 0;
}
