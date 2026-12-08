# MODULE O7: Runtime Polymorphism in C++

> **Learning goal:** Understand how C++ selects the correct
> derived-class behavior at runtime through base-class pointers and
> references, and how to design safe polymorphic class hierarchies.

------------------------------------------------------------------------

## Table of Contents

1.  [What Is Runtime Polymorphism?](#1-what-is-runtime-polymorphism)
2.  [Virtual Functions](#2-virtual-functions)
3.  [Function Overriding](#3-function-overriding)
4.  [Dynamic Dispatch](#4-dynamic-dispatch)
5.  [Abstract Classes](#5-abstract-classes)
6.  [Pure Virtual Functions](#6-pure-virtual-functions)
7.  [`override` Keyword](#7-override-keyword)
8.  [`final` Keyword](#8-final-keyword)
9.  [Virtual Destructors](#9-virtual-destructors)
10. [Object Slicing](#10-object-slicing)
11. [Base-Class Pointers and
    References](#11-base-class-pointers-and-references)
12. [Complete Example](#12-complete-example)
13. [Module O7 Homework Review](#13-module-o7-homework-review)
14. [Common Mistakes](#14-common-mistakes)
15. [Interview Questions and
    Answers](#15-interview-questions-and-answers)
16. [Quick Revision Sheet](#16-quick-revision-sheet)

------------------------------------------------------------------------

## 1. What Is Runtime Polymorphism?

**Polymorphism** means one interface can represent different forms of
behavior.

In runtime polymorphism, a call to an overridden virtual function is
resolved at runtime based on the **actual object type**, rather than
only the type of the pointer or reference used to access it.

Example:

``` cpp
#include <iostream>

class Notification
{
public:
    virtual void send()
    {
        std::cout << "Sending a notification\n";
    }

    virtual ~Notification() = default;
};

class EmailNotification : public Notification
{
public:
    void send() override
    {
        std::cout << "Sending an email\n";
    }
};

class SMSNotification : public Notification
{
public:
    void send() override
    {
        std::cout << "Sending an SMS\n";
    }
};

int main()
{
    EmailNotification email;
    SMSNotification sms;

    Notification* notification = &email;
    notification->send(); // Sending an email

    notification = &sms;
    notification->send(); // Sending an SMS
}
```

The pointer type stays `Notification*`, but the actual object changes.
Because `send()` is virtual, the matching derived implementation is
called.

### Static type versus dynamic type

  -----------------------------------------------------------------------
  Term                    Meaning                 Example
  ----------------------- ----------------------- -----------------------
  Static type             The declared type of an `Notification*`
                          expression              

  Dynamic type            The actual type of the  `EmailNotification`
                          object being referred   
                          to                      
  -----------------------------------------------------------------------

``` cpp
Notification* ptr = new EmailNotification();
// Static type of ptr: Notification*
// Dynamic type of the pointed-to object: EmailNotification
```

### Concept flow

``` mermaid
flowchart TD
    A["Call virtual function through base pointer/reference"] --> B["Identify actual object type"]
    B --> C["Find the final overrider"]
    C --> D["Execute the matching derived implementation"]
```

**Remember:** Runtime polymorphism requires a virtual function call
through a base-class pointer or reference. Merely declaring derived
classes does not automatically make every call polymorphic.

------------------------------------------------------------------------

## 2. Virtual Functions

A **virtual function** is a member function declared with the `virtual`
keyword in a base class. It allows derived classes to override the
function and enables runtime dispatch through base pointers and
references.

### Without a virtual function

``` cpp
#include <iostream>

class Employee
{
public:
    void work()
    {
        std::cout << "Employee is working\n";
    }
};

class Developer : public Employee
{
public:
    void work()
    {
        std::cout << "Developer is writing code\n";
    }
};

int main()
{
    Developer developer;
    Employee* ptr = &developer;

    ptr->work(); // Employee is working
}
```

`work()` is not virtual. The call through `Employee*` uses the
base-class function.

### With a virtual function

``` cpp
class Employee
{
public:
    virtual void work()
    {
        std::cout << "Employee is working\n";
    }
};
```

Now the same call:

``` cpp
Developer developer;
Employee* ptr = &developer;

ptr->work(); // Developer is writing code
```

The actual object is a `Developer`, so the overridden
`Developer::work()` is selected.

### Visual comparison

  -----------------------------------------------------------------------
  Non-virtual function                Virtual function
  ----------------------------------- -----------------------------------
  Call through base pointer uses the  Call uses the final overrider for
  base member selected by the static  the actual object
  type                                

  No runtime polymorphic dispatch     Supports runtime polymorphic
                                      dispatch
  -----------------------------------------------------------------------

**Important:** A virtual function can also be called on an ordinary
object. In that case, the object's own type determines the
implementation. The special runtime behavior becomes important when
using a base pointer or reference to refer to a derived object.

------------------------------------------------------------------------

## 3. Function Overriding

**Function overriding** happens when a derived class provides its own
implementation of a virtual function inherited from a base class.

``` cpp
class Employee
{
public:
    virtual void calculatePay()
    {
        std::cout << "General employee pay\n";
    }
};

class Developer : public Employee
{
public:
    void calculatePay() override
    {
        std::cout << "Developer pay calculation\n";
    }
};
```

### What should match?

For a function to override a base virtual function, the function name
and parameter list must match, and the member-function cv-qualification
and ref-qualification must be compatible. The return type must be the
same or a permitted covariant return type.

For example, `const` matters:

``` cpp
class Base
{
public:
    virtual void display() const
    {
    }
};

class Derived : public Base
{
public:
    void display() const override
    {
    }
};
```

If the derived function omits `const`, it does not override this
function.

### Overriding versus overloading

  -----------------------------------------------------------------------
  Overriding                          Overloading
  ----------------------------------- -----------------------------------
  Usually involves inheritance        Can happen in the same class

  Replaces the inherited virtual      Same function name with different
  behavior                            parameter lists

  Supports runtime polymorphism when  Usually resolved from the available
  called virtually                    signatures at compile time
  -----------------------------------------------------------------------

``` cpp
class Printer
{
public:
    void print(int value);       // overload
    void print(double value);    // overload
};

class Base
{
public:
    virtual void show();
};

class Derived : public Base
{
public:
    void show() override;        // override
};
```

------------------------------------------------------------------------

## 4. Dynamic Dispatch

**Dynamic dispatch** is the runtime selection of the final overrider of
a virtual function based on the actual object.

``` cpp
class Shape
{
public:
    virtual void draw()
    {
        std::cout << "Drawing a shape\n";
    }

    virtual ~Shape() = default;
};

class Circle : public Shape
{
public:
    void draw() override
    {
        std::cout << "Drawing a circle\n";
    }
};

class Rectangle : public Shape
{
public:
    void draw() override
    {
        std::cout << "Drawing a rectangle\n";
    }
};

void render(const Shape& shape)
{
    shape.draw();
}
```

Calls:

``` cpp
Circle circle;
Rectangle rectangle;

render(circle);    // Drawing a circle
render(rectangle); // Drawing a rectangle
```

The same function, `render`, works with different derived types.

### Flowchart

``` mermaid
flowchart TD
    A["render(shape)"] --> B["shape.draw()"]
    B --> C{"Actual object type?"}
    C -->|Circle| D["Circle::draw()"]
    C -->|Rectangle| E["Rectangle::draw()"]
```

### Key points

-   The base function must be virtual.
-   The call must be made through a base pointer or reference to get the
    polymorphic behavior.
-   The actual object determines the final overrider.
-   A derived class can inherit a virtual function without overriding
    it; the nearest inherited final overrider is then used.

------------------------------------------------------------------------

## 5. Abstract Classes

An **abstract class** is a class that cannot be instantiated directly. A
class is abstract if it has at least one pure virtual function for which
it has no final overrider in that class.

``` cpp
class Shape
{
public:
    virtual void draw() = 0;
};
```

This is not allowed:

``` cpp
Shape shape; // ERROR: Shape is abstract
```

But pointers and references to an abstract base class are allowed:

``` cpp
Shape* ptr = nullptr;
Shape& ref = circle; // if circle is a concrete Shape-derived object
```

### Abstract base class with a concrete derived class

``` cpp
#include <iostream>

class Shape
{
public:
    virtual void draw() = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape
{
public:
    void draw() override
    {
        std::cout << "Drawing circle\n";
    }
};

int main()
{
    Circle circle;
    Shape& shape = circle;

    shape.draw();
}
```

### An abstract class can still contain

-   Data members
-   Constructors
-   Destructors
-   Ordinary member functions
-   Static members and static functions
-   Virtual functions with implementations
-   Pure virtual functions

An abstract class is useful when you want to define a common interface
and shared behavior, while requiring concrete derived classes to provide
certain operations.

### Abstract-class flow

``` mermaid
flowchart TD
    A["Abstract base class"] --> B["Declares pure virtual operation"]
    B --> C["Derived class"]
    C --> D{"Implements every inherited pure virtual function?"}
    D -->|Yes| E["Concrete class: objects can be created"]
    D -->|No| F["Still abstract: cannot instantiate"]
```

------------------------------------------------------------------------

## 6. Pure Virtual Functions

A **pure virtual function** is declared by adding `= 0` to a virtual
function declaration.

``` cpp
class FileProcessor
{
public:
    virtual void process() = 0;
};
```

This means `FileProcessor` requires concrete derived classes to provide
an implementation of `process()`.

``` cpp
class TextProcessor : public FileProcessor
{
public:
    void process() override
    {
        std::cout << "Processing text file\n";
    }
};
```

### Pure virtual function versus ordinary virtual function

``` cpp
class Base
{
public:
    virtual void first()
    {
        std::cout << "Base first\n";
    }

    virtual void second() = 0;
};
```

-   `first()` is virtual but not pure. A derived class may override it,
    but does not have to.
-   `second()` is pure. A concrete derived class must provide a final
    overrider.

### Can a pure virtual function have a definition?

Yes. A pure virtual function may have an out-of-class definition, but
the class remains abstract.

``` cpp
class Base
{
public:
    virtual void show() = 0;
};

void Base::show()
{
    std::cout << "Base implementation\n";
}
```

A derived class still needs to override `show()` to become concrete. It
may call `Base::show()` from its own implementation.

------------------------------------------------------------------------

## 7. `override` Keyword

The `override` specifier tells the compiler that a derived member
function is intended to override a virtual function from a base class.

``` cpp
class Base
{
public:
    virtual void display() const
    {
    }
};

class Derived : public Base
{
public:
    void display() const override
    {
    }
};
```

### Why use `override`?

It catches accidental signature mismatches.

``` cpp
class Base
{
public:
    virtual void display() const
    {
    }
};

class Derived : public Base
{
public:
    void display() override // ERROR: missing const; does not override
    {
    }
};
```

Without `override`, this could compile as a separate function and lead
to confusing behavior.

### Best practice

Use `override` on derived functions intended to override base virtual
functions.

``` cpp
void process() override;
```

You do not need to repeat `virtual` in the derived declaration. The
function remains virtual because it overrides a virtual function.

------------------------------------------------------------------------

## 8. `final` Keyword

The `final` specifier prevents further overriding or inheritance,
depending on where it is used.

### A. `final` on a virtual function

``` cpp
class Base
{
public:
    virtual void show()
    {
    }
};

class Derived : public Base
{
public:
    void show() final
    {
    }
};

class FurtherDerived : public Derived
{
public:
    // void show() override; // ERROR: show() is final
};
```

The function can still be inherited and called. It simply cannot be
overridden further.

### B. `final` on a class

``` cpp
class SecurityManager final
{
};

// class CustomSecurityManager : public SecurityManager
// {
// }; // ERROR: cannot derive from a final class
```

### `override` and `final` together

``` cpp
void show() override final
{
}
```

This means the function overrides a base virtual function and cannot be
overridden in further derived classes.

------------------------------------------------------------------------

## 9. Virtual Destructors

This is essential when deleting a derived object through a base-class
pointer.

### The problem

``` cpp
#include <iostream>

class Base
{
public:
    ~Base()
    {
        std::cout << "Base destructor\n";
    }
};

class Derived : public Base
{
public:
    ~Derived()
    {
        std::cout << "Derived destructor\n";
    }
};

int main()
{
    Base* ptr = new Derived();
    delete ptr; // Undefined behavior
}
```

**Important:** If an object whose dynamic type is derived is deleted
through a base pointer, the base class must have a virtual destructor.
If it does not, the behavior is undefined. Do not rely on observing only
the base destructor or any other particular output.

### The correct solution

``` cpp
class Base
{
public:
    virtual ~Base()
    {
        std::cout << "Base destructor\n";
    }
};

class Derived : public Base
{
public:
    ~Derived() override
    {
        std::cout << "Derived destructor\n";
    }
};

int main()
{
    Base* ptr = new Derived();
    delete ptr;
}
```

Expected destructor order:

``` text
Derived destructor
Base destructor
```

### Why does this matter?

The actual object is `Derived`, but deletion is performed through a
`Base*`.

The virtual destructor ensures the complete derived object is destroyed
correctly:

1.  The derived destructor runs.
2.  The base destructor runs.
3.  The object's storage is released.

### Construction and destruction order

For a derived object:

``` text
Construction:
Base constructor
Derived constructor

Destruction:
Derived destructor
Base destructor
```

Destruction reverses the order of construction.

### A useful rule

If a class is intended to be used polymorphically and objects may be
deleted through base pointers, give it a public virtual destructor.

A concise form is:

``` cpp
virtual ~Base() = default;
```

If deleting through a base pointer should not be allowed, another design
is a protected non-virtual destructor. That prevents callers from
deleting through the base interface.

### Does every class need a virtual destructor?

No.

-   A simple class not intended for polymorphic deletion generally does
    not need one.
-   A polymorphic base class that permits deletion through base pointers
    generally should have one.

### Virtual destructor visual

``` mermaid
flowchart TD
    A["Base* ptr = new Derived()"] --> B["delete ptr"]
    B --> C["Virtual base destructor dispatch"]
    C --> D["Derived destructor"]
    D --> E["Base destructor"]
    E --> F["Release complete object storage"]
```

------------------------------------------------------------------------

## 10. Object Slicing

**Object slicing** occurs when a derived object is copied into a
separate base-class object by value. The derived-specific portion is not
part of the new base object.

### Example

``` cpp
#include <iostream>

class Employee
{
public:
    int id = 100;
};

class Developer : public Employee
{
public:
    int salary = 50000;
};

int main()
{
    Developer developer;

    Employee employee = developer; // Object slicing
}
```

The original `developer` still contains both `id` and `salary`.

The new `employee` object contains only the `Employee` portion.

### Visual representation

``` text
Original Developer object:
+--------------------------+
| Developer portion       |
| salary = 50000           |
+--------------------------+
| Employee portion        |
| id = 100                 |
+--------------------------+

Copy into Employee by value:

New Employee object:
+--------------------------+
| Employee portion        |
| id = 100                 |
+--------------------------+

Developer-specific portion is not copied into the Base object.
```

### Slicing can affect virtual behavior

``` cpp
#include <iostream>

class Employee
{
public:
    virtual void work()
    {
        std::cout << "Employee working\n";
    }

    virtual ~Employee() = default;
};

class Developer : public Employee
{
public:
    void work() override
    {
        std::cout << "Developer writing code\n";
    }
};

int main()
{
    Developer developer;

    Employee employee = developer; // Slicing
    employee.work();               // Employee working
}
```

The copied object is an actual `Employee`, so its dynamic type is
`Employee`.

### How to avoid slicing

Use a base-class reference or pointer:

``` cpp
Developer developer;

Employee& ref = developer;   // No slicing
Employee* ptr = &developer;  // No slicing

ref.work();
ptr->work();
```

### Quick comparison

  ----------------------------------------------------------------------------------
  Declaration                        Slicing?                Why
  ---------------------------------- ----------------------- -----------------------
  `Employee employee = developer;`   Yes                     Creates a separate Base
                                                             object

  `Employee& ref = developer;`       No                      Refers to the original
                                                             object

  `Employee* ptr = &developer;`      No                      Points to the original
                                                             object
  ----------------------------------------------------------------------------------

**Remember:** Passing a derived object to a function that accepts a base
object by value can also cause slicing. Prefer a base reference or
pointer when polymorphic behavior must be preserved.

------------------------------------------------------------------------

## 11. Base-Class Pointers and References

A public base-class pointer or reference can refer to an object of a
publicly derived class.

### A. Base-class pointer

``` cpp
Developer developer;

Employee* ptr = &developer;

ptr->work();
```

-   `ptr` has static type `Employee*`.
-   The object it points to has dynamic type `Developer`.
-   No object is copied.
-   Virtual calls use the actual object type.

A pointer can be reassigned to point to another compatible object:

``` cpp
Developer developer;
Tester tester;

Employee* ptr = &developer;
ptr->work();

ptr = &tester;
ptr->work();
```

### B. Base-class reference

``` cpp
Developer developer;

Employee& ref = developer;

ref.work();
```

-   `ref` has reference type `Employee&`.
-   It refers to the original `Developer` object.
-   It cannot be reseated to refer to a different object after
    initialization.
-   A valid reference cannot be null.

### Pointer versus reference

  Feature                       Pointer           Reference
  ----------------------------- ----------------- -----------------
  Syntax                        `Employee* ptr`   `Employee& ref`
  Can refer to derived object   Yes               Yes
  Can be null                   Yes               No
  Can be reassigned             Yes               No
  Member access                 `ptr->work()`     `ref.work()`
  Copies the object?            No                No

### C. Passing polymorphic objects to functions

Reference version:

``` cpp
void process(Employee& employee)
{
    employee.work();
}
```

Pointer version:

``` cpp
void process(Employee* employee)
{
    if (employee != nullptr)
    {
        employee->work();
    }
}
```

Use a reference when an object is required. Use a pointer when absence
(`nullptr`) is a meaningful possibility or when pointer semantics are
needed.

### Important note about inheritance access

The examples above use **public inheritance**:

``` cpp
class Developer : public Employee
{
};
```

The usual implicit conversion from `Developer*` to `Employee*` and from
`Developer&` to `Employee&` is available with public inheritance.
Private and protected inheritance have different access and conversion
rules.

------------------------------------------------------------------------

## 12. Complete Example

This example brings together abstract classes, pure virtual functions,
overriding, dynamic dispatch, base references, and virtual destructors.

``` cpp
#include <iostream>

class FileProcessor
{
public:
    virtual void process() = 0;

    virtual ~FileProcessor() = default;
};

class TextProcessor : public FileProcessor
{
public:
    void process() override
    {
        std::cout << "Processing text file\n";
    }

    ~TextProcessor() override
    {
        std::cout << "TextProcessor destroyed\n";
    }
};

class CSVProcessor : public FileProcessor
{
public:
    void process() override
    {
        std::cout << "Processing CSV file\n";
    }

    ~CSVProcessor() override
    {
        std::cout << "CSVProcessor destroyed\n";
    }
};

class BinaryProcessor : public FileProcessor
{
public:
    void process() override
    {
        std::cout << "Processing binary file\n";
    }

    ~BinaryProcessor() override
    {
        std::cout << "BinaryProcessor destroyed\n";
    }
};

void processFile(FileProcessor& processor)
{
    processor.process();
}

int main()
{
    TextProcessor text;
    CSVProcessor csv;
    BinaryProcessor binary;

    processFile(text);
    processFile(csv);
    processFile(binary);

    return 0;
}
```

### What this example demonstrates

1.  `FileProcessor` is abstract because `process()` is pure virtual.
2.  Each derived class implements `process()`.
3.  `override` asks the compiler to verify each override.
4.  `processFile()` accepts a base reference.
5.  Each call dispatches to the correct derived implementation.
6.  No slicing occurs because the parameter is a reference.
7.  The virtual destructor supports safe polymorphic destruction.

------------------------------------------------------------------------

## 13. Module O7 Homework Review

The completed homework used:

-   Base class: `FileProcessor`
-   Derived classes: `TextProcessor`, `CSVProcessor`, `BinaryProcessor`
-   Pure virtual function: `ProcessMsg()`
-   Common processing function:
    `ProcessFile(FileProcessor& fileProcessor)`
-   Virtual base destructor

The core design was correct.

### Homework structure

``` text
FileProcessor (abstract base)
    |
    +-- TextProcessor
    |
    +-- CSVProcessor
    |
    +-- BinaryProcessor

ProcessFile(FileProcessor&)
    |
    +-- TextProcessor object
    +-- CSVProcessor object
    +-- BinaryProcessor object
```

### Small improvements from the review

1.  Prefer the standard header form:

    ``` cpp
    #include <iostream>
    ```

2.  Use descriptive, consistent naming, for example `processFile()`
    rather than `ProcessMsg()` if the function processes files.

3.  Derived destructors may use `override`:

    ``` cpp
    ~TextProcessor() override
    {
        std::cout << "TextProcessor destroyed\n";
    }
    ```

These were improvements, not fundamental correctness fixes. The homework
satisfied its main requirements.

------------------------------------------------------------------------

## 14. Common Mistakes

### Mistake 1: Forgetting `virtual` in the base function

``` cpp
class Base
{
public:
    void show();
};
```

A same-named derived function does not create runtime dispatch through a
base pointer. Declare the base function virtual when runtime
polymorphism is intended.

### Mistake 2: Accidentally changing the signature

``` cpp
class Base
{
public:
    virtual void show() const;
};

class Derived : public Base
{
public:
    void show(); // Does not override: const is missing
};
```

Use `override` so the compiler catches this.

### Mistake 3: Instantiating an abstract class

``` cpp
class Shape
{
public:
    virtual void draw() = 0;
};

// Shape shape; // Not allowed
```

Create an object of a concrete derived class instead.

### Mistake 4: Deleting through a base pointer without a virtual destructor

``` cpp
Base* ptr = new Derived();
delete ptr; // Undefined behavior if Base destructor is non-virtual
```

Give the polymorphic base class a virtual destructor when deletion
through the base pointer is supported.

### Mistake 5: Passing polymorphic objects by value

``` cpp
void process(Base object); // Can slice a derived object
```

Prefer:

``` cpp
void process(const Base& object);
```

Use a non-const reference if the function needs to modify the object.

### Mistake 6: Thinking a base pointer changes the object's type

``` cpp
Base* ptr = &derived;
```

The object does not become a Base object. The pointer simply views the
derived object through its Base interface.

------------------------------------------------------------------------

## 15. Interview Questions and Answers

### Beginner to intermediate

**Q1. What is runtime polymorphism in C++?**

Runtime polymorphism is the ability to call an overridden virtual
function through a base pointer or reference and have the implementation
selected according to the actual object type at runtime.

**Q2. What is a virtual function?**

A virtual function is a base-class member function declared with
`virtual`. It supports dynamic dispatch when called through a base
pointer or reference.

**Q3. What is function overriding?**

Overriding occurs when a derived class provides an implementation of an
inherited virtual function with a matching signature and compatible
return type.

**Q4. What is the difference between overloading and overriding?**

Overloading uses the same function name with different parameter lists.
Overriding replaces inherited virtual behavior in a derived class.

**Q5. What is dynamic dispatch?**

Dynamic dispatch is runtime selection of the final overrider based on
the actual object type.

**Q6. What is an abstract class?**

A class that cannot be instantiated directly because it has at least one
pure virtual function without a final overrider.

**Q7. What is a pure virtual function?**

A virtual function declared with `= 0`, such as:

``` cpp
virtual void run() = 0;
```

It makes the class abstract unless a final overrider is supplied in that
class.

**Q8. Can an abstract class have a constructor?**

Yes. Its constructor runs as part of constructing a concrete derived
object.

**Q9. Can an abstract class have normal functions and data members?**

Yes. It can contain data, constructors, destructors, implemented
functions, static members, and virtual functions.

**Q10. Why use the `override` keyword?**

It tells the compiler that a function is intended to override a base
virtual function. It catches mistakes such as mismatched parameters or
missing `const`.

### Intermediate

**Q11. Is it necessary to write `virtual` again in a derived class?**

No. Once a function is virtual in a base class, its overrides remain
virtual. Writing `override` is recommended to verify the intention.

**Q12. What is the purpose of `final` on a virtual function?**

It prevents further derived classes from overriding that function.

**Q13. What is the purpose of `final` on a class?**

It prevents any class from deriving from that class.

**Q14. What is a virtual destructor?**

A destructor declared with `virtual` in a base class. It enables correct
destruction when a derived object is deleted through a base pointer.

**Q15. What happens if a derived object is deleted through a base
pointer whose destructor is non-virtual?**

The behavior is undefined. The base class should have a virtual
destructor when polymorphic deletion through base pointers is supported.

**Q16. What is the destructor order for a derived object?**

The derived destructor runs first, then the base destructor.

**Q17. Does a derived destructor need to repeat `virtual`?**

No. It is virtual automatically if it overrides a virtual base
destructor. Writing `override` is useful.

**Q18. What is object slicing?**

Object slicing occurs when a derived object is copied by value into a
base object. The new object contains only the base portion.

**Q19. How can object slicing be avoided?**

Use base-class references or pointers instead of copying derived objects
into base objects by value.

**Q20. Can a base-class pointer point to a derived-class object?**

Yes, for the usual public inheritance relationship.

**Q21. Can a base-class reference refer to a derived-class object?**

Yes. It refers to the base subobject within the existing derived object.

**Q22. What is the difference between a pointer and a reference?**

A pointer can be null and reassigned. A reference must be initialized to
refer to an object and cannot later be reseated.

**Q23. Does a virtual function call through a base reference use dynamic
dispatch?**

Yes. If the reference refers to a derived object, the final overrider
for that object is called.

**Q24. Does passing a derived object by value to a function accepting a
base object cause slicing?**

Yes. The function parameter is a separate base object. Pass by reference
or pointer to preserve polymorphic behavior.

### In-depth and scenario-based

**Q25. What is the difference between static type and dynamic type?**

The static type is the type known from the declaration of an expression.
The dynamic type is the actual type of the object being referred to. For
example:

``` cpp
Base* ptr = new Derived();
```

The pointer's static type is `Base*`; the pointed-to object's dynamic
type is `Derived`.

**Q26. If a derived class does not override a virtual function, what
happens?**

The derived class inherits the nearest final overrider from its base
classes. A call through a base pointer or reference invokes that
inherited implementation.

**Q27. Can a pure virtual function have a definition?**

Yes. A pure virtual function can have an out-of-class definition. The
class remains abstract, and a concrete derived class must still provide
a final overrider.

**Q28. Can a constructor be virtual?**

No. Constructors cannot be virtual because the object is still being
constructed and its final derived type is not yet established in the way
required for virtual dispatch. Destructors can be virtual.

**Q29. Can a static member function be virtual?**

No. Virtual dispatch requires an object and a `this` pointer. Static
member functions do not have a `this` pointer.

**Q30. Why is a virtual destructor important even if the base class has
no data members?**

The need is about correct destruction of the complete derived object,
not simply about whether the base class owns data. A derived class may
need cleanup, and deleting it through a non-virtual base destructor is
undefined behavior.

**Q31. Does using a base pointer cause object slicing?**

No. A pointer refers to an object; it does not copy the object. Slicing
occurs when a derived object is copied into a base object by value.

**Q32. Why is a base reference often preferred for a required
polymorphic function argument?**

A reference cannot be null and avoids copying. It preserves the dynamic
type of the original object and therefore supports virtual dispatch.

**Q33. When would you choose a pointer instead of a reference?**

Choose a pointer when the object may be absent (`nullptr`), when the
pointer must be reseated, or when pointer semantics are otherwise
appropriate. For ownership, prefer suitable smart pointers.

**Q34. Is every function in a class with a virtual function
automatically virtual?**

No. Only functions declared virtual in the base class, and their
overrides, are virtual. Other member functions remain non-virtual.

**Q35. Does `override` itself make a function virtual?**

No. It verifies that the function overrides an inherited virtual
function. The virtual nature comes from the base declaration.

**Q36. What is a final overrider?**

The final overrider is the virtual function implementation selected for
a particular most-derived object. It is the implementation invoked by a
virtual call through a base interface.

**Q37. Can an abstract class pointer be declared?**

Yes. You cannot instantiate the abstract class itself, but you can
declare pointers and references to it and use them to refer to concrete
derived objects.

**Q38. What is the difference between these two declarations?**

``` cpp
Base object = derived;
Base& reference = derived;
```

The first creates a separate Base object and slices away the derived
portion. The second refers to the original derived object and preserves
its dynamic type.

**Q39. What should a polymorphic base class destructor look like?**

A common design is:

``` cpp
class Interface
{
public:
    virtual ~Interface() = default;
};
```

This is appropriate when objects may be destroyed through base pointers.

**Q40. How does runtime polymorphism improve extensibility?**

Code can depend on a common base interface rather than knowing every
concrete derived type. New derived implementations can be added while
existing code that uses the interface often remains unchanged.

------------------------------------------------------------------------

## 16. Quick Revision Sheet

  Topic                   Remember
  ----------------------- ------------------------------------------------------
  Runtime polymorphism    Runtime selection based on actual object type
  Virtual function        Enables dynamic dispatch
  Overriding              Derived implementation of inherited virtual function
  Dynamic dispatch        Calls the final overrider
  Abstract class          Cannot be instantiated directly
  Pure virtual function   `virtual void run() = 0;`
  `override`              Compiler verifies intended override
  `final` function        Cannot be overridden further
  `final` class           Cannot be inherited from
  Virtual destructor      Safe polymorphic deletion through base pointer
  Object slicing          Derived object copied into base object by value
  Base pointer            Can refer to a derived object
  Base reference          Can refer to a derived object without copying

### The five rules worth remembering

1.  Declare a base function `virtual` when derived behavior should be
    selected dynamically.
2.  Use `override` on derived functions intended to override.
3.  Use abstract classes and pure virtual functions to define required
    interfaces.
4.  Give a polymorphic base class a virtual destructor when deleting
    derived objects through base pointers.
5.  Use base references or pointers---not base objects by value---when
    you need to preserve polymorphic behavior.

------------------------------------------------------------------------

**End of Module O7 -- Runtime Polymorphism**

You have completed the theory, practice, and FileProcessor homework for
this module. Revisit the code examples and interview questions to
strengthen your understanding before starting the next module.
