#include "iostream"
#include "string"

// this Pointer
class Student
{
private:
    std::string m_name;

public:
    void setStudentName(std::string p_name)
    {
        this->m_name = p_name;
    }
    void printStudentName() const
    {
        std::cout << "This pointer Address is " << this << " Student name is " << m_name << std::endl;
    }
};

class Counter
{
    private:
    int counter =0;
    public:
    Counter* Increment()
    {
        counter++;
        return &this;
    }
    Counter* display()
    {
        std::cout<<"Value of counter is "<<counter<<std::endl;
        return &this;
    }
};


int main()
{

    Counter c;
    c.Increment()->Increment()->Increment()->display();
    /*
    Student s,s1;
    std::cout<<"S Object Address is "<<&s<<std::endl;
    std::cout<<"S1 Object Address is "<<&s1<<std::endl;
    s.setStudentName("Bharath Bijam");
    s1.setStudentName("Balu");
    s.printStudentName();
    s1.printStudentName();
    */
    return 0;
}