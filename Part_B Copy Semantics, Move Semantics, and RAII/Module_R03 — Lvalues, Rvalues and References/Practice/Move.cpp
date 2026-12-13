#include "iostream"


int main()
{
    std::string m_name = "Bharath Bijjam";
    std::cout<<"Name is "<<m_name<<"Address of Name is "<<&m_name<<std::endl;
    std::string m_AnotherName = std::move(m_name);
    std::cout<<"After Transfering owner ship"<<std::endl;
    std::cout<<"Name is "<<m_name<<"Address of Name is "<<&m_name<<" . Another Name is "<<m_AnotherName<<"Address of Another Name is "<<&m_AnotherName<<std::endl;
    return 0;
}