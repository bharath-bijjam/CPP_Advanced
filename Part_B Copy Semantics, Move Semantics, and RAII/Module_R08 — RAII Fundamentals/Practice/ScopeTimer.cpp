#include "iostream"


class ScopeTimer
{
    public:
    ScopeTimer()
    {
        std::cout<<"Timer Started"<<std::endl;
    }
    ~ScopeTimer()
    {
        std::cout<<"Timer Stopped"<<std::endl;
    }
};
int main()
{
    {
       std::cout<<"Inside Scope"<<std::endl;
        ScopeTimer scopetimer;
    }
    std::cout<<"OutSide Scope"<<std::endl;
    return 0;
}
