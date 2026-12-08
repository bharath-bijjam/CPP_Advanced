#include "iostream"

class Notification
{
public:
    virtual void SendNotification()
    {
        std::cout << "Normal Implementation" << std::endl;
    }
};

class SMSNotification : public Notification
{
public:
    void SendNotification()
    {
        std::cout << "Sending SMS Notification" << std::endl;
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


    //Using Pointers
    std::cout<<"Virtual using pointers"<<std::endl;
    Notification* notification  = nullptr;
    SMSNotification SMSNotification;
    notification = &SMSNotification;
    notification->SendNotification();
    EmailNotification EmailNotification;
    notification = &EmailNotification;
    notification->SendNotification();
    std::cout<<"Virtual using References "<<std::endl;
    Notification& notify = SMSNotification;
    notify.SendNotification();
    return 0;
}