#include <iostream>


//The Order of Destruction is reverse order of Creation.
//Because one object created can be dependent of another object after created.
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
    throw std::runtime_error("Exception Caught");
}

int main()
{
    try
    {
        CreateObjects();
    }
    catch(const std::exception& e)
    {
        std::cout<<e.what()<<std::endl;
    }
    return 0;
}

