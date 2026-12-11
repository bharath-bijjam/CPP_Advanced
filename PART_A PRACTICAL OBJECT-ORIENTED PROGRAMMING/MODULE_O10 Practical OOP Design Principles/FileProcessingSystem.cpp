#include <iostream>

class FileReader
{
public:
    void readFile()
    {
        std::cout << "File is Reading" << std::endl;
    }
};
class Parser
{
public:
    void parse()
    {
        std::cout << "File is Parsing" << std::endl;
    }
};
class Validator
{
public:
    void validate()
    {
        std::cout << "File is Validating" << std::endl;
    }
};
class Processor
{
public:
    void process()
    {
        std::cout << "File is Processing" << std::endl;
    }
};
class OutputWriter
{
public:
    void write()
    {
        std::cout << "File is Writing" << std::endl;
    }
};

class Logger
{
public:
    void log()
    {
        std::cout << "File is Logging" << std::endl;
    }
};

int main()
{
    FileReader f;
    Parser p;
    Validator v;
    Processor pr;
    OutputWriter ow;
    Logger l;
    f.readFile();
    p.parse();
    v.validate();
    pr.process();
    ow.write();
    l.log();
    return 0;
}
