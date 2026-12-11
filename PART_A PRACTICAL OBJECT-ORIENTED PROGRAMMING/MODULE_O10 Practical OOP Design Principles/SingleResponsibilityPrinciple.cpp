#include <iostream>

/*
    Single Repository Principle will follow only one responsibility 
*/
class FileReader
{
public:
    void readFile()
    {
        std::cout << "Iam Reading File" << std::endl;
    }
};

class FileValidator
{
public:
    void ValidateFile()
    {
        std::cout << "Validating File" << std::endl;
    }
};
class Logger
{
public:
    void writelog()
    {
        std::cout << "Writing log" << std::endl;
    }
};

int main()
{
    FileReader fr;
    FileValidator fv;
    Logger l;
    fr.readFile();
    fv.ValidateFile();
    l.writelog();
    return 0;
}
