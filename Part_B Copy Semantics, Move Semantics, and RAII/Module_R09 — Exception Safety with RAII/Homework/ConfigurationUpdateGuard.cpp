
#include <iostream>
#include <string>
#include <stdexcept>

class Configuration
{
private:
    std::string m_serverName;
    int m_port;
    int m_timeout;

public:
    Configuration(std::string p_serverName, int p_port, int p_timeout)
        : m_serverName(p_serverName),
          m_port(p_port),
          m_timeout(p_timeout)
    {
    }

    // Getters
    std::string getServerName() const
    {
        return m_serverName;
    }

    int getPort() const
    {
        return m_port;
    }

    int getTimeout() const
    {
        return m_timeout;
    }

    // Setters
    void setServerName(const std::string& p_serverName)
    {
        m_serverName = p_serverName;
    }

    void setPort(int p_port)
    {
        m_port = p_port;
    }

    void setTimeout(int p_timeout)
    {
        m_timeout = p_timeout;
    }

    void display() const
    {
        std::cout << "Server Name : " << m_serverName << std::endl;
        std::cout << "Port        : " << m_port << std::endl;
        std::cout << "Timeout     : " << m_timeout << std::endl;
        std::cout << "--------------------------" << std::endl;
    }
};


class ConfigurationUpdateGuard
{
private:
    Configuration& m_config;

    // Preserve original configuration
    std::string m_originalServerName;
    int m_originalPort;
    int m_originalTimeout;

    bool m_committed;

public:

    // Constructor: Save original configuration
    ConfigurationUpdateGuard(Configuration& p_config)
        : m_config(p_config),
          m_originalServerName(p_config.getServerName()),
          m_originalPort(p_config.getPort()),
          m_originalTimeout(p_config.getTimeout()),
          m_committed(false)
    {
        std::cout << "Configuration Guard Created" << std::endl;
    }

    // Prevent copying
    ConfigurationUpdateGuard(const ConfigurationUpdateGuard&) = delete;

    ConfigurationUpdateGuard& operator=(const ConfigurationUpdateGuard&) = delete;

    // Commit successful changes
    void commit() noexcept
    {
        m_committed = true;
        std::cout << "Configuration Update Committed" << std::endl;
    }

    // Automatic rollback
    ~ConfigurationUpdateGuard() noexcept
    {
        if (!m_committed)
        {
            m_config.setServerName(m_originalServerName);
            m_config.setPort(m_originalPort);
            m_config.setTimeout(m_originalTimeout);

            std::cout << "Configuration Update Failed" << std::endl;
            std::cout << "Original Configuration Restored" << std::endl;
        }
        else
        {
            std::cout << "Guard Destroyed - Changes Preserved" << std::endl;
        }
    }
};


// Test 1: Successful update
void SuccessfulUpdate(Configuration& config)
{
    std::cout << "\n===== SUCCESSFUL UPDATE =====\n";

    ConfigurationUpdateGuard guard(config);

    config.setServerName("new-server");
    config.setPort(9090);
    config.setTimeout(60);

    config.display();

    guard.commit();
}


// Test 2: Failed update
void FailedUpdate(Configuration& config)
{
    std::cout << "\n===== FAILED UPDATE =====\n";

    ConfigurationUpdateGuard guard(config);

    config.setServerName("temporary-server");
    config.setPort(7070);
    config.setTimeout(10);

    config.display();

    // Simulate an operation failure
    throw std::runtime_error("Configuration update failed!");
}


int main()
{
    Configuration config("old-server", 8080, 30);

    std::cout << "===== ORIGINAL CONFIGURATION =====\n";
    config.display();


    // Successful update
    try
    {
        SuccessfulUpdate(config);
    }
    catch (const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }

    std::cout << "\n===== AFTER SUCCESSFUL UPDATE =====\n";
    config.display();


    // Failed update
    try
    {
        FailedUpdate(config);
    }
    catch (const std::exception& e)
    {
        std::cout << "Caught Exception: " << e.what() << std::endl;
    }

    std::cout << "\n===== AFTER FAILED UPDATE =====\n";
    config.display();

    return 0;
}
