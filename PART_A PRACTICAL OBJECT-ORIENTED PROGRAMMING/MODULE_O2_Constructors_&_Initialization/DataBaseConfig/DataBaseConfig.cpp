#include "DataBaseConfig.h"


DataBaseConfig::DataBaseConfig(): DataBaseConfig("localhost",3306,30,3)
{

}

DataBaseConfig::DataBaseConfig(std::string p_host,int p_port, int p_timeout, int p_retryCount)
{
    if(p_host.empty() || p_port < 1 || p_port > 65535 || p_timeout <= 0 || p_retryCount <0)
    {
        throw std::invalid_argument("Invalid Configurations host should not be empty . port should be between 1 and 65535. timeout should be greater than 0. retryCount should be 0 or more than 0");
    }
    host = p_host;
    port = p_port;
    timeout = p_timeout;
    retryCount = p_retryCount;
    
}

std::string DataBaseConfig::getHost() const
{
    return host;
}

int DataBaseConfig::getPort() const
{
    return port;
}


int DataBaseConfig::getTimeout() const
{
    return timeout;
}

int DataBaseConfig::getRetryCount() const
{
    return retryCount;
}


void DataBaseConfig::displayConfig() const
{
    std::cout<<" Application Host is "<<getHost()<<" Port is "<<getPort()<<" Timeout is "<<getTimeout()<<" RetryCount is "<<getRetryCount()<<std::endl;
}