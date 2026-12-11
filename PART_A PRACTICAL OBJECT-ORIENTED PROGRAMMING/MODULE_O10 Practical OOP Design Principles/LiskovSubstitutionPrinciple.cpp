#include <iostream>

class Bird
{
public:
    virtual void eat()
    {
        std::cout << "Bird Is Eating" << std::endl;
    }
    virtual ~Bird() = default;
};

class FlyingBird : public Bird
{
public:
    virtual void fly() = 0;
    virtual ~FlyingBird() = default;
};

class Sparrow : public FlyingBird
{
public:
    void fly() override
    {
        std::cout << "Sparrow is Flying" << std::endl;
    }
};

class Eagle : public FlyingBird
{
public:
    void fly() override
    {
        std::cout << "Eagle is Flying" << std::endl;
    }
};

class Penguin : public Bird
{
};

void makeBirdEat(Bird &bird)
{
    bird.eat();
}
void makeBirdFly(FlyingBird &fly)
{
    fly.fly();
}

int main()
{
    Penguin p;
    Sparrow s;
    Eagle e;
    makeBirdEat(p);
    makeBirdEat(s);
    makeBirdEat(e);
    makeBirdFly(s);
    makeBirdFly(e);
    return 0;
}
