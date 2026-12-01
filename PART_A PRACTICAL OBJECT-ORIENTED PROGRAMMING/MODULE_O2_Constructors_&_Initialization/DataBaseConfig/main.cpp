#include "DataBaseConfig.h"

int main()
{
    try
    {
        DataBaseConfig d;
        d.displayConfig();
        DataBaseConfig d1("bharathbijjam.com",9876,90,5);
        d1.displayConfig();
        DataBaseConfig d2("bharath.com",0,12,5);
        d2.displayConfig();

    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    return 0;
}