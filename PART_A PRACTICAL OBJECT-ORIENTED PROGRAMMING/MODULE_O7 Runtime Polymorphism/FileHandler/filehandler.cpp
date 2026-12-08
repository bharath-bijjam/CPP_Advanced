#include "iostream"

class FileProcessor
{
public:
    FileProcessor()
    {
        std::cout << "File Processor Constructor Called" << std::endl;
    }
    virtual void ProcessMsg() = 0;

    virtual ~FileProcessor()
    {
        std::cout << "File Processor Destructor Called" << std::endl;
    }
};

class TextProcessor : public FileProcessor
{
public:
    TextProcessor()
    {
        std::cout << "Iam Text Processor Contructor" << std::endl;
    }
    ~TextProcessor()
    {
        std::cout << "Iam Text Processor Destructor" << std::endl;
    }
    void ProcessMsg() override
    {
        std::cout << "Iam Text Processor" << std::endl;
    }
};

class CSVProcessor : public FileProcessor
{
public:
    CSVProcessor()
    {
        std::cout << "Iam CSVProcessor Contructor" << std::endl;
    }
    ~CSVProcessor()
    {
        std::cout << "Iam CSVProcessor Destructor" << std::endl;
    }
    void ProcessMsg() override
    {
        std::cout << "Iam CSVProcessor" << std::endl;
    }
};

class BinaryProcessor : public FileProcessor
{
public:
    BinaryProcessor()
    {
        std::cout << "Iam BinaryProcessor Contructor" << std::endl;
    }
    ~BinaryProcessor()
    {
        std::cout << "Iam BinaryProcessor Destructor" << std::endl;
    }
    void ProcessMsg() override
    {
        std::cout << "Iam BinaryProcessor" << std::endl;
    }
};

void ProcessFile(FileProcessor& fileProcessor)
{
    fileProcessor.ProcessMsg();
}

int main()
{
    TextProcessor t;
    CSVProcessor c;
    BinaryProcessor b;
    ProcessFile(t);
    ProcessFile(c);
    ProcessFile(b);
    return 0;
}