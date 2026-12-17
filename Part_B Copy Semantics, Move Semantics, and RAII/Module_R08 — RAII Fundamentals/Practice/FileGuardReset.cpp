
#include <iostream>

class FlagResetGuard
{
private:
    bool& m_flag;

public:

    // Constructor: Activate the flag
    FlagResetGuard(bool& p_flag)
        : m_flag(p_flag)
    {
        m_flag = true;
        std::cout << "Flag Activated" << std::endl;
    }

    // Destructor: Reset the flag
    ~FlagResetGuard()
    {
        m_flag = false;
        std::cout << "Flag Reset" << std::endl;
    }
};

int main()
{
    bool isBusy = false;

    std::cout << "Initial Flag: " << isBusy << std::endl;

    {
        FlagResetGuard guard(isBusy);

        std::cout << "Inside Scope: " << isBusy << std::endl;
    }

    std::cout << "Outside Scope: " << isBusy << std::endl;

    return 0;
}
