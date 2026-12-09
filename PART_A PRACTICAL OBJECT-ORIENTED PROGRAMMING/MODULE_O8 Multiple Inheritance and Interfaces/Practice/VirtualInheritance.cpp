#include <iostream>

class Device
{
    public:
    int m_id = 100;
};

class Printer : virtual public Device
{

};


class Scanner : virtual public Device
{

};

class AllInOne : public Printer , public Scanner
{

};

int main()
{
    AllInOne a;
    a.Printer::m_id = 200;
    a.Scanner::m_id = 300;

    std::cout<<"ID of printer is "<<a.Printer::m_id<<std::endl;
    std::cout<<"ID of Scanner is "<<a.Scanner::m_id<<std::endl;
    a.m_id = 100; 
    std::cout<<"ID of printer is "<<a.Printer::m_id<<std::endl;
    std::cout<<"ID of Scanner is "<<a.Scanner::m_id<<std::endl;
    return 0;
}

