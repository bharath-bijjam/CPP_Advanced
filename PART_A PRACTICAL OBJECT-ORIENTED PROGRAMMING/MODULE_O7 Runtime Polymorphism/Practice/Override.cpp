#include "iostream"

class Notification
{
public:
    //Abstract with atleast one pure virtual function
    virtual void SendNotification() =0;
    
};

class SMSNotification : public Notification
{
public:
    void SendNotification() override
    {
        std::cout << "Sending SMS Notification" << std::endl;
    }
};

class EmailNotification : public Notification
{
public:
    void SendNotification() override
    {
        std::cout << "Sending Email Notification" << std::endl;
    }
};

int main()
{
    Notification* notify = new SMSNotification();
    notify->SendNotification();
    return 0;
}