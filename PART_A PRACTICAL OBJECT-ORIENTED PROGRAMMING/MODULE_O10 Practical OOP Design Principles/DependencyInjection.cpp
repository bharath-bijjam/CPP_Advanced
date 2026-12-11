#include <iostream>

class INotification
{
public:
    virtual void notification() = 0;

    virtual ~INotification() = default;
};
class SMSNotification : public INotification
{
public:
    void notification() override
    {
        std::cout << "SMS Notification Sending" << std::endl;
    }
};
class EmailNotification : public INotification
{
public:
    void notification() override
    {
        std::cout << "Email Notification Sending" << std::endl;
    }
};

class NotificationService
{
private:
INotification& m_notification;
public:
    NotificationService(INotification &inotify):m_notification(inotify)
    {
    }
    void SendNotification()
    {
        m_notification.notification();
    }
};

int main()
{
    SMSNotification s;
    EmailNotification e;
    NotificationService n(s);
    NotificationService n1(e);
    n.SendNotification();
    n1.SendNotification();
    return 0;
}
