#include "iostream"
#include "string"
#include "vector"

class Trace
{
private:
    std::string m_logMsg = "";

public:
    Trace(const std::string &p_log)
    {
        m_logMsg = p_log;
        std::cout << "CTOR Called " << p_log << std::endl;
    }
    ~Trace()
    {
        std::cout << "[DTOR Called]" << m_logMsg << std::endl;
    }
};
int main()
{
    Trace t("Outer Object");
    {
        Trace t1("Nested First Object");
        Trace t2("Nested Second Object");
    }
    Trace arr[3] = {
        Trace("array-0"),
        Trace("array-1"),
        Trace("array-2")};

    std::cout<<"Iam Returning"<<std::endl;
    return 0;
}