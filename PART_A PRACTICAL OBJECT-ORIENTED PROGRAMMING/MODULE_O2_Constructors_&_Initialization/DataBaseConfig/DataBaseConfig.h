#pragma once
#include <string.h>
#include "iostream"

class DataBaseConfig
{
private:
    std::string host;
    int port;
    int timeout;
    int retryCount;

public:
    DataBaseConfig();
    DataBaseConfig(std::string p_host, int p_port, int p_timeout, int p_retryCount);
    void displayConfig() const;
    std::string getHost() const;
    int getPort() const;
    int getTimeout() const;
    int getRetryCount() const;
};