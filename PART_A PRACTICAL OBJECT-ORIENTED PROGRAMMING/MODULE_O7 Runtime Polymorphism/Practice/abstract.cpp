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
    // Notification n;  Normal object cannot be created for abstract class 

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