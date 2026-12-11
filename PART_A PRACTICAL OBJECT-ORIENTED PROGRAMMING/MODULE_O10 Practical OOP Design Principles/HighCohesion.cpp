#include <iostream>

class BookManager
{
public:
    void addBook()
    {
        std::cout << "Added Book" << std::endl;
    }
    void removeBook()
    {
        std::cout << "Remove Book" << std::endl;
    }
    void searchBook()
    {
        std::cout << "Searching Book" << std::endl;
    }
};

class FineCalculator
{
public:
    void calculateFine()
    {
        std::cout << "Calculating Fine" << std::endl;
    }
};

class NotificationService
{
public:
    void sendNotification()
    {
        std::cout << "Sending Notification" << std::endl;
    }
};

class DatabaseConnection
{
public:
    void connectDatabase()
    {
        std::cout << "Connecting DataBase" << std::endl;
    }
};

int main()
{
    BookManager b;
    b.addBook();
    b.removeBook();
    b.searchBook();
    FineCalculator f;
    f.calculateFine();
    NotificationService n;
    n.sendNotification();
    DatabaseConnection d;
    d.connectDatabase();
    return 0;
}
