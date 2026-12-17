#include "iostream"
#include "mutex"

class MutexGuard
{
private:
    std::mutex& m_mtx;

public:
    MutexGuard(std::mutex& p_mtx):m_mtx(p_mtx)
    {
        std::cout<<"Mutex lock is Aquired"<<std::endl;
        m_mtx.lock();
    }
    MutexGuard(const MutexGuard& other) = delete;
    MutexGuard& operator=(const MutexGuard& other) = delete;
    ~MutexGuard()
    {
        std::cout<<"Mutex lock Released"<<std::endl;
        m_mtx.unlock();
    }
};

int main()
{
    std::mutex mutex;
    {
        MutexGuard m(mutex);
    }
    return 0;
};