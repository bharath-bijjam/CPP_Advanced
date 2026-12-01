# PART A --- MODULE O2

# Constructors and Initialization

> **Learning goal:** Learn how C++ objects receive their initial values,
> how constructors can be reused safely, and how to prevent invalid
> objects from being created.

![Construction flow](constructor_flow.png)

## 1. What is a constructor?

A **constructor** is a special member function that runs automatically
when an object is created. Its job is to initialize the object's data
members and establish a valid starting state.

Key rules: - Its name is the same as the class name. - It has no return
type --- not even `void`. - It is usually declared `public`. -
Constructors can be overloaded.

``` cpp
class Student {
public:
    Student() { }       // constructor
};
Student s;              // constructor runs here
```

## 2. Default constructor

A **default constructor** can be called without providing arguments.

``` cpp
class Student {
    int id;
public:
    Student() : id(0) { }
};

Student first;       // calls default constructor
Student second{};    // also calls default constructor
```

If you declare no constructors, the compiler can implicitly provide a
default constructor. But once you declare a constructor with parameters,
the compiler does not automatically provide the usual no-argument
constructor.

``` cpp
class Student {
public:
    Student(int value) { }
};

// Student s;       // error: no default constructor
Student s{10};      // valid
```

**Remember:** If your class needs both default and custom creation,
declare both constructors.

## 3. Parameterized constructor

A **parameterized constructor** accepts values from the caller and uses
them to initialize the object.

``` cpp
class Student {
    int id;
    std::string name;
public:
    Student(int studentId, const std::string& studentName)
        : id(studentId), name(studentName) { }
};

Student s{101, "Anu"};
```

This lets each object start with caller-provided data.

## 4. Constructor overloading

**Constructor overloading** means defining multiple constructors in one
class with different parameter lists.

``` cpp
class Rectangle {
    double length;
    double width;
public:
    Rectangle() : length(1), width(1) { }
    Rectangle(double side) : length(side), width(side) { }
    Rectangle(double l, double w) : length(l), width(w) { }
};

Rectangle a;          // 1 x 1
Rectangle b{5};       // 5 x 5
Rectangle c{5, 3};    // 5 x 3
```

The compiler selects the matching constructor from the arguments. The
parameter lists must be distinguishable; changing only the return type
is not enough.

## 5. Member initializer list

The part after the constructor's colon is the **member initializer
list**.

``` cpp
class Rectangle {
    double length;
    double width;
public:
    Rectangle(double l, double w)
        : length(l), width(w) { }
};
```

It initializes members **before the constructor body runs**.

Why prefer it? - It initializes members directly instead of
default-initializing them and assigning later. - It is required for
reference members and `const` data members. - It is required when a
member has no accessible default constructor. - It makes the
initialization intent clear.

### Initialization versus assignment

``` cpp
// Initialization
Rectangle(double l, double w) : length(l), width(w) { }

// Assignment after members have already been initialized
Rectangle(double l, double w) {
    length = l;
    width = w;
}
```

These are not the same operation. In the second example, the members are
initialized first (for fundamental types, they may have indeterminate
values if not otherwise initialized), then assigned in the body.

## 6. Default member initializers

You can provide a default value directly where a data member is
declared.

``` cpp
class Server {
    int port = 3306;
    int timeout = 30;
public:
    Server() = default;
    Server(int p) : port(p) { }
};
```

If a constructor does not explicitly initialize a member, its default
member initializer is used. An explicit member initializer in the
constructor takes precedence.

## 7. Delegating constructors

A **delegating constructor** calls another constructor of the same class
using its member initializer list. This avoids repeating initialization
and validation logic.

![Delegating constructor](delegation_flow.png)

``` cpp
class Rectangle {
    double length;
    double width;
public:
    Rectangle() : Rectangle(1.0, 1.0) { }

    Rectangle(double l, double w)
        : length(l), width(w) {
        if (l <= 0 || w <= 0)
            throw std::invalid_argument("Dimensions must be positive");
    }
};
```

The default constructor delegates to the two-argument constructor.

**Common mistake:** Writing `Rectangle(1.0, 1.0);` inside the
constructor body creates a temporary `Rectangle`; it does not initialize
the current object.

## 8. `explicit` constructors

A one-argument constructor can sometimes be used by the compiler for an
implicit conversion. Mark it `explicit` when that conversion should
require the programmer's intention.

``` cpp
class Port {
    int value;
public:
    explicit Port(int p) : value(p) { }
};

Port p1{8080};       // direct-list initialization: valid
Port p2(8080);       // direct initialization: valid
// Port p3 = 8080;   // error: implicit conversion blocked
```

`explicit` helps prevent accidental conversions. It is written in the
class declaration, as part of the constructor declaration.

An `explicit` conversion function can similarly prevent implicit
conversion *out of* a class:

``` cpp
class Meter {
    double value;
public:
    explicit operator double() const { return value; }
};
```

Use `static_cast<double>(m)` when you intentionally want that
conversion.

## 9. Defaulted constructors (`= default`)

Use `= default` to request the compiler-provided implementation of a
special member function.

``` cpp
class Device {
public:
    Device() = default;
};
```

This does **not** automatically mean every data member receives a
meaningful business value. Use default member initializers when
appropriate.

## 10. Deleted constructors (`= delete`)

Use `= delete` to explicitly prohibit an operation.

``` cpp
class DatabaseConfig {
public:
    DatabaseConfig() = delete;
    explicit DatabaseConfig(const std::string& host) { }
};

// DatabaseConfig config;       // error: default construction is forbidden
```

A deleted constructor can enforce a design rule: the caller must supply
required information.

## 11. Member initialization order

Members are initialized in the **order they are declared in the class**,
not the order written in the constructor's initializer list.

![Declaration order](initialization_order.png)

``` cpp
class Example {
    int first;
    int second;
public:
    Example() : second(20), first(10) { }
};
```

Even though `second` appears first in the initializer list, `first` is
initialized first because it is declared first.

**Best practice:** Write the initializer list in the same order as the
member declarations. This avoids confusion and compiler warnings.

## 12. Exceptions and valid object construction

A constructor can reject invalid input by throwing an exception. If
construction throws, the object is not successfully created and the
caller cannot use it as a normal completed object.

``` cpp
#include <stdexcept>
#include <string>

class DatabaseConfig {
    std::string host;
    int port;
public:
    DatabaseConfig(const std::string& h, int p)
        : host(h), port(p) {
        if (host.empty() || p < 1 || p > 65535)
            throw std::invalid_argument("Invalid database configuration");
    }
};
```

Catch the exception at an appropriate boundary:

``` cpp
try {
    DatabaseConfig config{"localhost", 70000};
}
catch (const std::invalid_argument& e) {
    std::cout << e.what() << '\n';
}
```

## 13. Header, source and compilation recap

A common project layout:

``` text
Rectangle/
├── Rectangle.h       // class declaration
├── Rectangle.cpp     // member-function definitions
└── main.cpp          // program entry point and usage
```

-   Put the class declaration in the header.
-   Put non-inline member-function definitions in the `.cpp` file.
-   Use `#pragma once` (or include guards) in the header to prevent
    repeated inclusion.
-   Do not put `#pragma once` in an ordinary `.cpp` file.
-   Include the headers each file directly needs.
-   Include `"Rectangle.h"` for your own project header; use `<string>`
    and `<iostream>` for standard library headers.

Compile both implementation files:

``` powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp Rectangle.cpp -o app
```

Do not compile the header as a separate source file. The header is
included by the `.cpp` files during preprocessing.

------------------------------------------------------------------------

# Quick visual revision

  -----------------------------------------------------------------------
  Concept                             Main idea
  ----------------------------------- -----------------------------------
  Default constructor                 Can create an object without
                                      arguments

  Parameterized constructor           Receives values to initialize an
                                      object

  Overloading                         Multiple constructors with
                                      different parameter lists

  Initializer list                    Initializes members before the
                                      constructor body

  Default member initializer          Supplies a member's fallback
                                      initial value

  Delegating constructor              Reuses another constructor in the
                                      same class

  `explicit`                          Blocks unwanted implicit
                                      conversions

  `= default`                         Requests compiler-generated
                                      behavior

  `= delete`                          Makes an operation unavailable

  Initialization order                Follows member declaration order
  -----------------------------------------------------------------------

## Common mistakes to avoid

1.  Giving a constructor a return type.
2.  Assuming a parameterized constructor automatically leaves a default
    constructor available.
3.  Assigning members in the constructor body when direct initialization
    is appropriate.
4.  Creating a temporary object instead of delegating with
    `: ClassName(args)`.
5.  Assuming initializer-list order controls member initialization
    order.
6.  Forgetting that `explicit` blocks copy-initialization through an
    implicit conversion.
7.  Putting `#pragma once` in a `.cpp` file.
8.  Including a `.cpp` file instead of compiling it with the other
    source files.

------------------------------------------------------------------------

# Interview questions and answers

### 1. What is a constructor in C++?

A constructor is a special member function that runs automatically when
an object is created. It initializes the object's members. It has the
same name as the class and no return type.

``` cpp
class User {
    int id;
public:
    User() : id(0) { }
};
```

### 2. What is the difference between a default and parameterized constructor?

A default constructor can be called without arguments. A parameterized
constructor receives arguments from the caller.

``` cpp
class Box {
    int size;
public:
    Box() : size(1) { }
    Box(int s) : size(s) { }
};

Box a;       // default
Box b{10};   // parameterized
```

### 3. What happens if we define a parameterized constructor but no default constructor?

The compiler does not provide the usual implicit default constructor.
Creating an object without arguments then causes a compile-time error.

``` cpp
class Item {
public:
    Item(int id) { }
};

// Item x;       // error
Item y{10};      // valid
```

### 4. What is constructor overloading?

It is defining multiple constructors in the same class with different
parameter lists. The compiler chooses the matching overload based on the
arguments.

``` cpp
class Point {
public:
    Point() { }
    Point(int x) { }
    Point(int x, int y) { }
};
```

### 5. What is a member initializer list, and why is it useful?

It initializes data members before the constructor body executes. It
avoids unnecessary default initialization followed by assignment, and it
is necessary for reference members, `const` members, and members without
a usable default constructor.

``` cpp
class Account {
    const int id;
public:
    Account(int value) : id(value) { }
};
```

### 6. What is the difference between initialization and assignment?

Initialization gives an object or member its initial value when it is
created. Assignment changes the value of an object or member that
already exists.

``` cpp
int a{10};  // initialization
a = 20;     // assignment
```

### 7. What is a delegating constructor?

A constructor that calls another constructor of the same class through
its initializer list. It helps reuse setup and validation logic.

``` cpp
class User {
    int age;
public:
    User() : User(18) { }
    User(int a) : age(a) { }
};
```

### 8. Why is `explicit` used?

It prevents a constructor from being used for unintended implicit
conversions.

``` cpp
class Distance {
public:
    explicit Distance(double value) { }
};

Distance d{5.5};     // valid
// Distance d2 = 5.5; // error
```

### 9. What is the difference between `= default` and `= delete`?

`= default` requests the compiler-generated implementation. `= delete`
prohibits that operation.

``` cpp
class Example {
public:
    Example() = default;
    Example(const Example&) = delete;
};
```

This class can be default-constructed but cannot be copied.

### 10. In what order are class members initialized?

They are initialized in the order in which they are declared in the
class, regardless of the order in the initializer list. Write the
initializer list in declaration order to make the code clear and avoid
warnings.

### 11. Can a constructor throw an exception?

Yes. A constructor can throw when it cannot establish a valid object
state. The object is not considered successfully constructed, and the
exception must be handled by the caller or a higher-level function.

``` cpp
if (port < 1 || port > 65535)
    throw std::invalid_argument("Invalid port");
```

### 12. Can constructors be overloaded?

Yes. Constructors can have different parameter lists. They cannot be
overloaded only by changing a return type because constructors have no
return type.

### 13. Can a constructor be private?

Yes. A private constructor prevents ordinary outside code from directly
creating objects. It is useful in controlled-creation designs such as
factory patterns and singleton-style designs.

### 14. Can a constructor be `const` or `virtual`?

No. Constructors cannot be declared `const` or `virtual`. A constructor
creates and initializes an object; virtual dispatch applies to
member-function calls on an already constructed object.

### 15. Why should invalid objects be prevented?

A class should maintain its invariants: rules that must always be true
for a valid object. Validating constructor inputs prevents an object
from entering normal use with an invalid state.

------------------------------------------------------------------------

# Final understanding checklist

You have completed Module O2 when you can explain and implement these
without copying examples:

-   [ ] Create a default constructor.
-   [ ] Create a parameterized constructor.
-   [ ] Overload constructors.
-   [ ] Initialize members using initializer lists.
-   [ ] Explain initialization versus assignment.
-   [ ] Use default member initializers.
-   [ ] Delegate one constructor to another.
-   [ ] Explain and use `explicit`.
-   [ ] Use `= default` and `= delete`.
-   [ ] Explain declaration-order initialization.
-   [ ] Reject invalid configuration using exceptions.
-   [ ] Separate a class into `.h`, `.cpp`, and `main.cpp`.

**Module O2 completion target:** You should be able to design a class
whose objects always begin in a valid state, while choosing the correct
constructor for each creation scenario.

