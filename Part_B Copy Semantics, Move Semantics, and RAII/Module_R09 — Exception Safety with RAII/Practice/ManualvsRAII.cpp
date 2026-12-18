#include <iostream>

class ResourceGuard
{
private:
std::string m_resourceName;
public:
ResourceGuard(std::string p_resourceName):m_resourceName(p_resourceName)
{
    std::cout<<"Acquired Resource "<<m_resourceName<<std::endl;
}
~ResourceGuard()
{
    std::cout<<"Released  Resource "<<m_resourceName<<std::endl;
}
};



void CreateObjects()
{
    ResourceGuard r1("A");
    ResourceGuard r2("B");
    //throw std::runtime_error("Exception Caught");
}

int main()
{
    int* a;
    try
    {
        CreateObjects();
        a = new int(100);
        std::cout<<"Dynamic Memory Created "<<std::endl;
        throw std::runtime_error("Exception Caught");
        delete a;
        std::cout<<"Released Normally"<<std::endl;
        a = nullptr;
    }
    catch(const std::exception& e)
    {
        if(a !=nullptr)
        {
            delete a;
            std::cout<<"Released in Exception"<<std::endl;
            a = nullptr;
        }
        std::cout<<e.what()<<std::endl;
    }
    return 0;
}

