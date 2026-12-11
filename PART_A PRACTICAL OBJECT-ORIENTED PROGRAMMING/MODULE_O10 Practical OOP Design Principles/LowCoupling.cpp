#include <iostream>

class DataBase
{
public:
    virtual void ConnectDB() = 0;
    virtual void save() = 0;

    virtual ~DataBase() = default;
};

class MySQLConnection : public DataBase
{
public:
    void ConnectDB() override
    {
        std::cout << "MySQL Connected\n";
    }

    void save() override
    {
        std::cout << "Saved to MySQL\n";
    }
};

class MongoDBDatabase : public DataBase
{
public:
    void ConnectDB() override
    {
        std::cout << "MongoDB Connected\n";
    }

    void save() override
    {
        std::cout << "Saved to MongoDB\n";
    }
};

class UserService
{
private:
    DataBase& m_db;

public:
    explicit UserService(DataBase& db)
        : m_db(db)
    {
        m_db.ConnectDB();
    }

    void SaveInDb()
    {
        m_db.save();
    }
};

int main()
{
    MySQLConnection mysql;
    MongoDBDatabase mongo;

    UserService mysqlService(mysql);
    UserService mongoService(mongo);

    mysqlService.SaveInDb();
    mongoService.SaveInDb();

    return 0;
}