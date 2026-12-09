# MODULE 08: Multiple Inheritance and Interfaces

> Detailed C++ notes • Intermediate level • Examples, diagrams,
> execution flow, interview questions, practice and homework

------------------------------------------------------------------------

## Learning Objectives

By the end of this module, you should be able to:

-   Use multiple inheritance to combine capabilities from more than one
    base class.
-   Model interfaces in C++ using abstract classes and pure virtual
    functions.
-   Understand and resolve ambiguity caused by multiple inheritance.
-   Explain the diamond inheritance problem.
-   Use virtual inheritance to share a common base-class subobject.
-   Apply the Interface Segregation Principle (ISP).
-   Choose composition as an alternative to inheritance and compare both
    designs.

------------------------------------------------------------------------

# 1. Multiple Inheritance

## 1.1 What is multiple inheritance?

Multiple inheritance allows one derived class to inherit from two or
more base classes.

A derived class can reuse the accessible members of each base class.

### Syntax

``` cpp
class Derived : public Base1, public Base2
{
    // ...
};
```

The inheritance access specifier can be `public`, `protected`, or
`private`.

### Example

``` cpp
#include <iostream>

class Camera
{
public:
    void takePhoto()
    {
        std::cout << "Taking photo\n";
    }
};

class MusicPlayer
{
public:
    void playMusic()
    {
        std::cout << "Playing music\n";
    }
};

class SmartPhone : public Camera, public MusicPlayer
{
public:
    void makeCall()
    {
        std::cout << "Making a call\n";
    }
};

int main()
{
    SmartPhone phone;

    phone.takePhoto();
    phone.playMusic();
    phone.makeCall();
}
```

`SmartPhone` inherits from both `Camera` and `MusicPlayer`. It can use
both public functions.

### Structure

``` text
       Camera          MusicPlayer
          \               /
           \             /
              SmartPhone
```

## 1.2 Constructor and destructor order

For a class declared as:

``` cpp
class Derived : public Base1, public Base2
{
};
```

Construction order:

1.  `Base1`
2.  `Base2`
3.  `Derived` members
4.  `Derived` constructor body

Destruction happens in reverse order:

1.  `Derived` destructor body
2.  `Derived` members
3.  `Base2`
4.  `Base1`

**Important:** Base construction order follows the order in the
inheritance list, not the order of the base initializers written in the
constructor.

------------------------------------------------------------------------

# 2. Pure Interface Inheritance

## 2.1 Does C++ have an `interface` keyword?

No. C++ does not have a dedicated `interface` keyword. A common way to
model an interface is with an abstract class containing pure virtual
functions.

A pure virtual function is declared using `= 0`.

``` cpp
class Printable
{
public:
    virtual void print() = 0;
    virtual ~Printable() = default;
};
```

This declares a contract: a concrete class derived from `Printable` must
provide an implementation of `print()`.

## 2.2 Implementing an interface

``` cpp
#include <iostream>

class Printable
{
public:
    virtual void print() = 0;
    virtual ~Printable() = default;
};

class Report : public Printable
{
public:
    void print() override
    {
        std::cout << "Printing report\n";
    }
};

int main()
{
    Report report;
    report.print();
}
```

`Printable` is abstract, so you cannot create a direct object of it:

``` cpp
// Printable p; // Error: abstract class
```

`Report` provides the required function, so it is concrete and can be
instantiated.

## 2.3 Multiple interface inheritance

A class can implement more than one interface.

``` cpp
#include <iostream>

class Printable
{
public:
    virtual void print() = 0;
    virtual ~Printable() = default;
};

class Serializable
{
public:
    virtual void serialize() = 0;
    virtual ~Serializable() = default;
};

class Report : public Printable, public Serializable
{
public:
    void print() override
    {
        std::cout << "Printing report\n";
    }

    void serialize() override
    {
        std::cout << "Serializing report\n";
    }
};
```

### Structure

``` text
 Printable             Serializable
     |                       |
     +----------+------------+
                |
              Report
          print() + serialize()
```

## 2.4 Why use a virtual destructor?

If an object may be deleted through a pointer to its interface/base
class, the base class should have a virtual destructor.

``` cpp
Printable* p = new Report;
delete p; // Safe because Printable has a virtual destructor
```

Without a virtual destructor, deleting a derived object through a base
pointer does not have the required safe polymorphic destruction
behavior.

Prefer `std::unique_ptr` or other RAII ownership in modern C++ rather
than raw owning pointers:

``` cpp
#include <memory>

std::unique_ptr<Printable> p = std::make_unique<Report>();
```

## 2.5 Interface function with the same signature in two interfaces

Consider:

``` cpp
class Printable
{
public:
    virtual void print() = 0;
    virtual ~Printable() = default;
};

class Previewable
{
public:
    virtual void print() = 0;
    virtual ~Previewable() = default;
};

class Report : public Printable, public Previewable
{
public:
    void print() override
    {
        std::cout << "Report print\n";
    }
};
```

One `Report::print()` implementation can override both inherited pure
virtual functions because the function signatures match.

``` cpp
Report r;
r.print();

Printable& p = r;
p.print(); // Calls Report::print() through virtual dispatch

Previewable& v = r;
v.print(); // Also calls Report::print()
```

The derived class provides the final overrider for both base interfaces.

------------------------------------------------------------------------

# 3. Ambiguous Members

## 3.1 What causes ambiguity?

Ambiguity occurs when a derived class receives multiple inherited
members with the same name and the compiler cannot determine which one
an unqualified expression refers to.

``` cpp
#include <iostream>

class Printer
{
public:
    void start()
    {
        std::cout << "Printer started\n";
    }
};

class Scanner
{
public:
    void start()
    {
        std::cout << "Scanner started\n";
    }
};

class Machine : public Printer, public Scanner
{
};

int main()
{
    Machine m;

    // m.start(); // Error: ambiguous
    m.Printer::start();
    m.Scanner::start();
}
```

Both base classes provide `start()`. The expression `m.start()` does not
specify which one is intended.

## 3.2 Resolve ambiguity using scope resolution

Use the base-class name and scope resolution operator `::`.

``` cpp
m.Printer::start();
m.Scanner::start();
```

This explicitly selects the intended base-class member.

## 3.3 Resolve function ambiguity with a derived function

A derived class can provide its own function:

``` cpp
class Machine : public Printer, public Scanner
{
public:
    void start()
    {
        std::cout << "Machine started\n";
    }
};
```

Now:

``` cpp
Machine m;
m.start(); // Calls Machine::start()
```

If the base functions are virtual and have matching signatures, the
derived function can override both.

## 3.4 Data-member ambiguity

The same issue can happen with data members:

``` cpp
class A
{
public:
    int value = 10;
};

class B
{
public:
    int value = 20;
};

class C : public A, public B
{
};

int main()
{
    C obj;

    // obj.value = 30; // Ambiguous
    obj.A::value = 30;
    obj.B::value = 40;
}
```

## 3.5 Important distinction: ambiguity vs overriding

-   **Ambiguity:** the compiler cannot choose between inherited members.
-   **Overriding:** a derived class provides a new implementation of a
    matching virtual function.
-   `virtual` alone does not resolve every name ambiguity.
-   Scope resolution explicitly selects a base-class member.

------------------------------------------------------------------------

# 4. Diamond Inheritance

## 4.1 What is the diamond problem?

A diamond hierarchy occurs when:

1.  A base class is inherited by two intermediate classes.
2.  A final derived class inherits from both intermediate classes.

``` text
             Device
             /    \
            /      \
        Printer    Scanner
            \      /
             \    /
            AllInOne
```

## 4.2 Diamond without virtual inheritance

``` cpp
#include <iostream>

class Device
{
public:
    int id = 100;
};

class Printer : public Device
{
};

class Scanner : public Device
{
};

class AllInOne : public Printer, public Scanner
{
};

int main()
{
    AllInOne a;

    a.Printer::id = 200;
    a.Scanner::id = 300;

    std::cout << a.Printer::id << '\n';
    std::cout << a.Scanner::id << '\n';

    // std::cout << a.id; // Error: ambiguous
}
```

Without virtual inheritance, `AllInOne` contains two separate `Device`
subobjects:

-   One `Device` subobject through `Printer`.
-   Another `Device` subobject through `Scanner`.

Therefore, the two `id` values are independent.

### Memory idea

``` text
AllInOne object
|
+-- Printer subobject
|   |
|   +-- Device subobject (id = 200)
|
+-- Scanner subobject
    |
    +-- Device subobject (id = 300)
```

The compiler cannot infer which `Device::id` you mean when you write
`a.id`.

------------------------------------------------------------------------

# 5. Virtual Inheritance

## 5.1 What is virtual inheritance?

Virtual inheritance ensures that a common virtual base class is shared
by derived classes that reach it through multiple inheritance paths.

### Syntax

``` cpp
class Printer : virtual public Device
{
};

class Scanner : virtual public Device
{
};

class AllInOne : public Printer, public Scanner
{
};
```

The keyword `virtual` in this context prevents duplicate `Device`
subobjects in the final derived object.

## 5.2 Complete example

``` cpp
#include <iostream>

class Device
{
public:
    int id = 100;
};

class Printer : virtual public Device
{
};

class Scanner : virtual public Device
{
};

class AllInOne : public Printer, public Scanner
{
};

int main()
{
    AllInOne a;

    a.Printer::id = 200;
    a.Scanner::id = 300;

    std::cout << a.id << '\n';
    std::cout << a.Printer::id << '\n';
    std::cout << a.Scanner::id << '\n';
}
```

All three expressions refer to the same shared `Device::id`. After the
assignments, the value is `300`.

If you then execute:

``` cpp
a.id = 100;
```

All three access paths observe `100`.

### Memory idea

``` text
          AllInOne
          /      \
      Printer    Scanner
          \      /
           \    /
       One shared Device
          (id = 300)
```

## 5.3 Both inheritance paths must be virtual

For a single shared virtual base subobject, both intermediate classes
must inherit `Device` virtually.

If only one path is virtual and the other is non-virtual, the final
object still contains two `Device` subobjects: one virtual and one
non-virtual.

## 5.4 Who constructs the virtual base?

The **most-derived class** is responsible for initializing a virtual
base.

Example:

``` cpp
#include <iostream>

class Device
{
public:
    Device(int id)
    {
        std::cout << "Device: " << id << '\n';
    }
};

class Printer : virtual public Device
{
public:
    Printer() : Device(100)
    {
        std::cout << "Printer constructor\n";
    }
};

class Scanner : virtual public Device
{
public:
    Scanner() : Device(200)
    {
        std::cout << "Scanner constructor\n";
    }
};

class AllInOne : public Printer, public Scanner
{
public:
    AllInOne() : Device(500)
    {
        std::cout << "AllInOne constructor\n";
    }
};

int main()
{
    AllInOne a;
}
```

When constructing an `AllInOne`, `Device(500)` is used. The
`Device(100)` and `Device(200)` initializers in the intermediate classes
are ignored for this construction.

But if you create a standalone `Printer`, its `Printer` constructor
initializes its virtual `Device` base. Likewise for a standalone
`Scanner`.

If the most-derived class does not explicitly initialize the virtual
base, that base is default-initialized. If no suitable default
constructor exists, the program fails to compile.

## 5.5 Construction and destruction order

For a most-derived object:

1.  Virtual base classes are constructed first.
2.  Direct non-virtual base classes are constructed in the order listed
    in the inheritance declaration.
3.  Data members are constructed in their declaration order.
4.  The derived constructor body executes.

Destruction occurs in reverse order.

**Remember:** Virtual inheritance is about sharing a base-class
subobject. It is different from virtual functions and runtime
polymorphism.

------------------------------------------------------------------------

# 6. Interface Segregation Principle (ISP)

## 6.1 What is ISP?

The Interface Segregation Principle is one of the SOLID design
principles.

> A class should not be forced to depend on methods it does not use.

In practical terms, prefer several small, focused interfaces over one
large interface containing unrelated operations.

## 6.2 Problem: A large interface

``` cpp
class Machine
{
public:
    virtual void print() = 0;
    virtual void scan() = 0;
    virtual void fax() = 0;

    virtual ~Machine() = default;
};
```

A basic printer supports only printing, but this interface forces it to
provide `scan()` and `fax()` implementations too. Empty or fake
implementations are a sign that the interface may be too broad.

## 6.3 Solution: Segregate interfaces

``` cpp
class IPrinter
{
public:
    virtual void print() = 0;
    virtual ~IPrinter() = default;
};

class IScanner
{
public:
    virtual void scan() = 0;
    virtual ~IScanner() = default;
};

class IFax
{
public:
    virtual void fax() = 0;
    virtual ~IFax() = default;
};
```

A basic printer implements only what it supports:

``` cpp
class BasicPrinter : public IPrinter
{
public:
    void print() override
    {
        std::cout << "Printing\n";
    }
};
```

A multifunction machine can implement several capabilities:

``` cpp
class MultiFunctionDevice : public IPrinter,
                            public IScanner,
                            public IFax
{
public:
    void print() override
    {
        std::cout << "Printing\n";
    }

    void scan() override
    {
        std::cout << "Scanning\n";
    }

    void fax() override
    {
        std::cout << "Faxing\n";
    }
};
```

### Benefits

-   Classes implement only relevant operations.
-   Interfaces are easier to understand.
-   Changes to unrelated capabilities are less likely to affect clients.
-   Components can be combined flexibly.

**Important:** ISP is a design principle, not a C++ language keyword.

------------------------------------------------------------------------

# 7. Composition Alternative

## 7.1 What is composition?

Composition means a class contains objects of other classes as its data
members.

-   Inheritance: an **IS-A** relationship.
-   Composition: a **HAS-A** relationship.

Examples:

-   `Car` IS-A `Vehicle` --- inheritance may be appropriate.
-   `Car` HAS-A `Engine` --- composition is appropriate.

## 7.2 Composition example

``` cpp
#include <iostream>

class Engine
{
public:
    void start()
    {
        std::cout << "Engine started\n";
    }
};

class Car
{
private:
    Engine engine;

public:
    void startCar()
    {
        engine.start();
    }
};

int main()
{
    Car car;
    car.startCar();
}
```

`Car` contains an `Engine` object. Calling `startCar()` delegates the
work to the contained object.

## 7.3 Composition version of the multifunction device

``` cpp
#include <iostream>

class Printer
{
public:
    void print()
    {
        std::cout << "Printer called\n";
    }
};

class Scanner
{
public:
    void scan()
    {
        std::cout << "Scanner called\n";
    }
};

class DeviceInfo
{
public:
    int id = 100;
};

class AllInOne
{
private:
    Printer printer;
    Scanner scanner;
    DeviceInfo device;

public:
    void print()
    {
        printer.print();
    }

    void scan()
    {
        scanner.scan();
    }

    void showDeviceId() const
    {
        std::cout << "Device ID: " << device.id << '\n';
    }
};

int main()
{
    AllInOne machine;

    machine.print();
    machine.scan();
    machine.showDeviceId();
}
```

Here `AllInOne` contains three independent objects. The `DeviceInfo`
object's `id` is not automatically shared with `Printer` or `Scanner`.
Composition does not create a shared-base relationship.

## 7.4 Object lifetime in composition

For ordinary value members:

-   Member objects are constructed as part of the containing object.
-   Members are constructed in the order they are declared in the class.
-   Members are destroyed in reverse declaration order.
-   Their lifetimes are tied to the containing object's lifetime.

This is often called a strong ownership relationship.

## 7.5 Inheritance vs composition

  -----------------------------------------------------------------------
  Aspect                  Inheritance             Composition
  ----------------------- ----------------------- -----------------------
  Relationship            IS-A                    HAS-A

  Reuse                   Inherited members       Contained objects

  Main use                Specialization and      Combining components
                          polymorphic             
                          substitution            

  Coupling                Often tighter           Often more flexible

  Behavior reuse          Inherit or override     Delegate calls

  Diamond issue           Can occur with multiple Avoids inheritance
                          inheritance             diamond

  Shared state            Virtual inheritance can State must be
                          share a base            explicitly designed
  -----------------------------------------------------------------------

### When to choose which?

Choose inheritance when the derived type genuinely represents a
specialized form of its base and can be used where the base is expected.

Choose composition when an object is built from other components, or
when you want to reuse behavior without claiming an IS-A relationship.

Neither approach is universally better. Choose based on the relationship
and design requirements.

------------------------------------------------------------------------

# 8. Practice

## Practice task: Multiple interface implementation

Create:

1.  An abstract class `Printable` with pure virtual function `print()`.
2.  An abstract class `Serializable` with pure virtual function
    `serialize()`.
3.  A class `Report` inheriting publicly from both.
4.  Implement both functions using `override`.
5.  Create a `Report` object and call both functions.

### Expected structure

``` text
Printable          Serializable
    |                    |
    +---------+----------+
              |
            Report
       print() + serialize()
```

------------------------------------------------------------------------

# 9. Module 8 Homework

## Part A: Diamond hierarchy

Create this hierarchy:

``` text
             Device
             /    \
            /      \
        Printer    Scanner
            \      /
             \    /
            AllInOne
```

Requirements:

1.  `Device` contains an integer member `m_id`.
2.  `Printer` and `Scanner` inherit publicly from `Device` without
    virtual inheritance.
3.  `AllInOne` inherits from both.
4.  Show that `AllInOne` has two separate `Device` subobjects.
5.  Access both using scope resolution, such as `obj.Printer::m_id` and
    `obj.Scanner::m_id`.
6.  Explain why `obj.m_id` is ambiguous.

## Part B: Resolve using virtual inheritance

Modify the same hierarchy:

1.  Make both `Printer` and `Scanner` inherit `virtual public Device`.
2.  Create an `AllInOne` object.
3.  Access `m_id` directly.
4.  Assign through both inheritance paths and demonstrate that both
    paths refer to the same shared value.

## Part C: Redesign using composition

Create separate component classes:

-   `DeviceInfo`
-   `Printer`
-   `Scanner`
-   `AllInOneComposition`

Requirements:

1.  `AllInOneComposition` must contain a `DeviceInfo` object.
2.  It must contain a `Printer` object.
3.  It must contain a `Scanner` object.
4.  Provide public functions that delegate to the contained objects.
5.  Demonstrate that the objects are independent components.

## Part D: Compare both designs

Explain in your own words:

1.  How does virtual inheritance solve the diamond problem?
2.  How many `Device` subobjects exist with and without virtual
    inheritance?
3.  Does composition automatically share a common base object?
4.  What is the difference between IS-A and HAS-A?
5.  When would you prefer composition over inheritance?

------------------------------------------------------------------------

# 10. Interview Questions --- In Depth

## Fundamentals

**1. What is multiple inheritance in C++?**

Multiple inheritance allows a derived class to inherit from more than
one base class. It is useful when a class needs to combine behavior or
interfaces from multiple sources.

**2. What is the syntax for multiple inheritance?**

``` cpp
class Derived : public Base1, public Base2
{
};
```

**3. What is an interface in C++?**

C++ has no dedicated interface keyword. An interface is commonly
represented by an abstract class containing pure virtual functions and
usually a public virtual destructor.

**4. What is a pure virtual function?**

A virtual function declared with `= 0`. A derived class generally needs
to override all inherited pure virtual functions to become concrete.

``` cpp
virtual void execute() = 0;
```

**5. Why should an interface have a virtual destructor?**

So an object can be safely destroyed through a pointer to the
interface/base class.

## Ambiguity and diamond inheritance

**6. What is ambiguity in multiple inheritance?**

It occurs when a derived class inherits multiple members with the same
name and an unqualified access does not identify which member is
intended.

**7. How can you resolve ambiguity?**

Use scope resolution:

``` cpp
obj.Base1::show();
obj.Base2::show();
```

Or provide an appropriate derived-class member to resolve unqualified
access.

**8. What is the diamond problem?**

It occurs when a class inherits from two classes that both inherit from
the same common base. Without virtual inheritance, the final object can
contain two copies of that common base subobject.

**9. What happens if virtual inheritance is not used?**

The final derived object has separate base subobjects along the two
inheritance paths. Common member access can be ambiguous, and the copies
can hold different state.

**10. How does virtual inheritance solve the diamond problem?**

It makes the common base a virtual base, so the most-derived object
contains one shared virtual base subobject for those virtual inheritance
paths.

**11. Must both intermediate classes inherit virtually?**

Yes, if the intention is to have one shared common virtual base through
both paths. A non-virtual path still contributes a separate base
subobject.

## Virtual inheritance details

**12. What does the `virtual` keyword mean in virtual inheritance?**

It indicates that the base is a virtual base shared across the relevant
inheritance paths. It is distinct from declaring a virtual function.

**13. Who initializes a virtual base class?**

The most-derived class is responsible for initializing its virtual
bases. Initializers written by intermediate classes are ignored when
those classes are constructed as base subobjects of a more-derived
object.

**14. What if the most-derived class does not initialize the virtual
base?**

The virtual base is default-initialized. If no usable default
constructor is available, compilation fails.

**15. What is the order of construction with virtual inheritance?**

Virtual bases first, then direct non-virtual bases in declaration order,
then members in declaration order, and finally the constructor body.
Destruction reverses the order.

## Interfaces and design principles

**16. Can one function override pure virtual functions from two
interfaces?**

Yes, if the inherited virtual functions have matching signatures and the
derived function is a valid override for both. One final overrider can
satisfy both interface requirements.

**17. What is the Interface Segregation Principle?**

Clients should not be forced to depend on operations they do not use.
Prefer smaller, focused interfaces over one large interface.

**18. Is Interface Segregation a C++ feature?**

No. It is an object-oriented design principle that can be implemented
using C++ abstract classes and interfaces.

**19. What is the difference between overriding and overloading?**

Overriding provides a derived implementation of a virtual function with
a matching signature. Overloading defines multiple functions with the
same name but different parameter lists.

## Composition and design decisions

**20. What is composition?**

Composition is a HAS-A relationship where a class contains objects of
other classes as members.

**21. What is the difference between inheritance and composition?**

Inheritance models an IS-A relationship and allows substitutability
through a base type. Composition models HAS-A and reuses behavior by
containing objects and delegating work to them.

**22. Can composition solve the diamond problem?**

Composition avoids that inheritance diamond because the containing class
has explicit member objects rather than inheriting the same common base
along multiple paths. It does not automatically share state between
those objects.

**23. Why is composition often preferred over multiple inheritance?**

It can reduce coupling to base-class hierarchies, make dependencies
explicit, and allow components to be changed or replaced more easily.
Multiple inheritance remains useful, especially for combining small
interfaces.

**24. Is multiple inheritance always bad?**

No. It is useful when the relationships are meaningful, such as
implementing multiple independent interfaces. Care is needed when
inheriting implementation and state from multiple classes.

**25. When should you use virtual inheritance?**

Use it when a hierarchy genuinely requires multiple inheritance paths to
share one common base-class subobject.

------------------------------------------------------------------------

# 11. Quick Revision

  Concept                 Remember
  ----------------------- ------------------------------------------------------
  Multiple inheritance    One class inherits from multiple base classes
  Interface               Commonly modeled with an abstract class
  Pure virtual function   `virtual void f() = 0;`
  Ambiguity               Multiple inherited members match an unqualified name
  Scope resolution        Selects a particular base-class member
  Diamond problem         Duplicate common base subobjects can occur
  Virtual inheritance     Shares a common virtual base subobject
  Most-derived class      Initializes virtual bases
  Interface Segregation   Small, focused interfaces
  Composition             HAS-A relationship using member objects

## Final mental model

``` text
MULTIPLE INHERITANCE
    |
    +-- Combine multiple base classes
    |
    +-- Interfaces
    |      |
    |      +-- Abstract classes
    |      +-- Pure virtual functions
    |
    +-- Ambiguity
    |      |
    |      +-- Scope resolution
    |      +-- Derived override
    |
    +-- Diamond inheritance
    |      |
    |      +-- Duplicate base subobjects
    |      +-- Virtual inheritance
    |             |
    |             +-- One shared virtual base
    |
    +-- Interface Segregation
    |      |
    |      +-- Small focused interfaces
    |
    +-- Composition
           |
           +-- HAS-A
           +-- Member objects
           +-- Delegation
```

**Module 08 complete:** You have studied multiple inheritance,
interfaces, ambiguity, diamond inheritance, virtual inheritance,
interface segregation, and composition. Make sure you can explain the
difference between a duplicated base subobject and a shared virtual base
subobject, and can justify when composition is the better design.
