#include "iostream"

class Notification
{
public:
    virtual void SendNotification()
    {

    }
    virtual ~Notification()
    {
        std::cout<<"Notification Destructor"<<std::endl;
    }
    
};

class SMSNotification : public Notification
{
public:
    void SendNotification() 
    {
        std::cout << "Sending SMS Notification" << std::endl;
    }
     ~SMSNotification()
    {
        std::cout<<"SMS Destructor"<<std::endl;
    }
};

class EmailNotification : public Notification
{
public:
    void SendNotification() 
    {
        std::cout << "Sending Email Notification" << std::endl;
    }
};

int main()
{
    Notification* notify = new SMSNotification();
    notify->SendNotification();
    delete notify;
    return 0;
}