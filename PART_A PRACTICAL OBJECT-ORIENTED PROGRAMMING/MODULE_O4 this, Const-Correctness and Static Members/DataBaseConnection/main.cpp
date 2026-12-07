#include <iostream>
#include <string>

class ConnectionConfig
{
private:
    std::string m_host;
    int m_port;
    int m_timeout;
    int m_id;
    inline static int m_nextId = 0;
    inline static int m_liveObjects = 0;
    inline static int m_ObjectsCreated = 0;

public:
    ConnectionConfig() = delete;
    ConnectionConfig(std::string p_host, int p_port, int p_timeout) : m_host(p_host), m_port(p_port), m_timeout(p_timeout)
    {
        m_id = ++m_nextId;
        m_liveObjects++;
        m_ObjectsCreated++;
        std::cout << "Connection Config Created with ID " << m_id << std::endl;
    }
    ~ConnectionConfig()
    {
        m_liveObjects--;
        std::cout << "ConnectionConfig Destroyed with ID " << m_id << std::endl;
    }

    void getHost() const
    {
        std::cout << "Host is " << m_host << std::endl;
    }
    void getPort() const
    {
        std::cout << "Port is " << m_port << std::endl;
    }
    void setHost(std::string p_host)
    {
        this->m_host = p_host;
    }
    void setPort(int p_port)
    {
        this->m_port = p_port;
    }
    void getId() const
    {
        std::cout << "Object Unique ID is " << m_id << std::endl;
    }
    static void getLiveObjects()
    {
        std::cout << "Live Object Count is " << m_liveObjects << std::endl;
    }
    static void getTotalObjects()
    {
        std::cout << "Total Objects is " << m_ObjectsCreated << std::endl;
    }
};

int main()
{
    ConnectionConfig c1("localhost", 8080, 30);
    ConnectionConfig c2("192.168.1.10", 3306, 60);

    {
        ConnectionConfig c3("example.com", 443, 20);
        c3.getHost();
        c3.getPort();
        ConnectionConfig::getLiveObjects();
        ConnectionConfig::getTotalObjects();
    }
    c1.setHost("bharathbijjam.com");
    c2.setPort(7656);
    ConnectionConfig::getLiveObjects();
    ConnectionConfig::getTotalObjects();
    return 0;
}