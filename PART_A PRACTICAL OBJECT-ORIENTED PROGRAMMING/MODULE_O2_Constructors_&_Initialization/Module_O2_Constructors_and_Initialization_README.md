# Module O2 --- Constructors and Initialization

> **Goal:** Learn how C++ objects are initialized, how constructors
> control an object's starting state, and how to prevent accidental or
> invalid object creation.

## 1. What is a constructor?

A **constructor** is a special member function that runs automatically
when an object is created. Its job is to initialize the object's data
members.

Key rules: - Its name is the same as the class name. - It has no return
type, not even `void`. - It is usually declared `public`. - It can be
overloaded. - It runs during object construction, not when you call an
ordinary member function.

``` cpp
class Employee {
public:
    Employee() {
        // Initialization work
    }
};

Employee employee; // Constructor runs automatically
```

## 2. Default constructor

A **default constructor** can be called without arguments. It gives an
object a sensible starting state.

``` cpp
class Employee {
private:
    int id;
public:
    Employee() : id(0) {}
};

Employee first; // Calls the default constructor
```

If you declare **no constructors**, the compiler can implicitly declare
a default constructor. But if you declare a constructor yourself (for
example, a parameterized constructor), the compiler does not also
provide the usual implicit default constructor.

Use a default constructor when an object should be creatable without the
caller supplying initial values.

## 3. Parameterized constructor

A **parameterized constructor** accepts arguments so an object can start
with caller-provided values.

``` cpp
class Employee {
private:
    int id;
public:
    Employee(int employeeId) : id(employeeId) {}
};

Employee employee(101);
```

It is useful when an object needs important information at creation
time. Validate inputs when necessary so the object cannot begin in an
invalid state.

## 4. Constructor overloading

**Constructor overloading** means defining multiple constructors in one
class with different parameter lists. C++ chooses the matching
constructor from the arguments used.

``` cpp
class Employee {
public:
    Employee();                         // No arguments
    Employee(int id);                   // One argument
    Employee(int id, double salary);    // Two arguments
};
```

The parameter lists must differ. You cannot overload constructors only
by changing a return type; constructors have no return type.

## 5. Member initializer lists

A **member initializer list** initializes data members directly, before
the constructor body runs.

``` cpp
class Employee {
private:
    int id;
    double salary;
public:
    Employee(int employeeId, double employeeSalary)
        : id(employeeId), salary(employeeSalary) {}
};
```

The colon (`:`) starts the initializer list. Each `member(value)`
initializes that member.

Prefer initializer lists because they initialize members directly rather
than default-constructing and then assigning. They are required for
`const` members, reference members, and members whose types cannot be
default-constructed.

## 6. Delegating constructors

A **delegating constructor** calls another constructor of the same
class. It lets constructors share one initialization path and avoids
duplicated logic.

``` cpp
class Rectangle {
private:
    double length;
    double width;
public:
    Rectangle(double l, double w) : length(l), width(w) {}
    Rectangle() : Rectangle(1.0, 1.0) {}
};
```

The default constructor delegates to the two-parameter constructor. The
target constructor initializes the members. A constructor must not
delegate to itself, directly or indirectly.

**Important:** Calling `Rectangle(1.0, 1.0);` inside the body does not
delegate. It creates a separate temporary object. Delegation belongs in
the member initializer list.

## 7. `explicit`

A constructor with one argument can allow an automatic conversion from
that argument's type to the class type.

``` cpp
class BankAccount {
public:
    explicit BankAccount(int accountNumber) {}
};

BankAccount a(1001);       // Allowed: direct construction
BankAccount b{1001};       // Allowed: direct-list construction
// BankAccount c = 1001;   // Error: copy-initialization would convert implicitly
```

`explicit` tells the compiler not to use that constructor for implicit
conversions. The compiler knows because `explicit` is part of the
declaration and the language's overload/conversion rules enforce it.

Why use it? It prevents surprising conversions and accidental object
creation. For example, without `explicit`, a function taking
`BankAccount` might accept an integer and silently construct an account
from it.

### `explicit` conversion functions

A conversion function converts an object of your class to another type:

``` cpp
class Employee {
    int id;
public:
    Employee(int value) : id(value) {}
    explicit operator int() const { return id; }
};

Employee e(101);
int id = static_cast<int>(e); // Explicit conversion is allowed
// int other = e;             // Implicit conversion is rejected
```

`explicit` is valid on constructors and conversion functions, not
ordinary functions such as `void display()`.

## 8. Defaulted constructors --- `= default`

`= default` asks the compiler to generate the normal default
implementation of a special member function.

``` cpp
class Employee {
private:
    int id = 0;
public:
    Employee() = default;
    Employee(int value) : id(value) {}
};

Employee a;      // Default construction is available
Employee b(101); // Parameterized construction
```

This is useful when you want a default constructor even though you have
declared other constructors, without writing an empty implementation
yourself. A defaulted constructor is not a promise that every member
automatically gets a meaningful business value: use member initializers
or suitable member constructors.

## 9. Deleted constructors --- `= delete`

`= delete` makes a function unavailable. Calling it causes a
compile-time error.

``` cpp
class DatabaseConfig {
public:
    DatabaseConfig() = delete;
    DatabaseConfig(const char* host, int port) {}
};

// DatabaseConfig config;           // Error: default constructor deleted
DatabaseConfig config("localhost", 5432); // Allowed
```

Use it when a particular way of creating an object must be prohibited.
Deleted functions can also prevent unwanted copying or conversions.

## 10. Member initialization order

C++ initializes members in the order they are **declared in the class**,
not the order written in the initializer list.

``` cpp
class Example {
private:
    int first;
    int second;
public:
    Example() : second(20), first(10) {}
};
```

The actual order is `first`, then `second`, because that is the
declaration order. The initializer list's written order does not change
it.

This matters when one member's initializer depends on another. Reading a
later-declared member before it has been initialized can cause undefined
behavior.

**Best practice:** Write the initializer list in exactly the same order
as the member declarations.

## 11. Header files, source files, and compilation

A typical small C++ project separates the class interface from its
implementation:

``` text
Rectangle/
├── Rectangle.h    // Class declaration
├── Rectangle.cpp  // Member-function definitions
└── main.cpp       // Creates and uses objects
```

-   **Header (`.h`):** Declares the class and its public interface. Put
    `#pragma once` at the top (or use traditional include guards) to
    prevent repeated inclusion within one translation unit.
-   **Implementation (`.cpp`):** Includes its own header and defines the
    member functions. Do not put `#pragma once` here.
-   **Main (`.cpp`):** Includes the header to know the class declaration
    and uses the class.

`#include "Rectangle.h"` asks the preprocessor to include the header's
contents in that source file. The header is not normally listed as a
separate compilation input because it is included by the `.cpp` files.

Compile both implementation source files:

``` powershell
g++ -Wall -Wextra -std=c++17 .\main.cpp .\Rectangle.cpp -o Rectangle
```

At a high level, the preprocessor handles includes, the compiler
compiles each `.cpp` translation unit, and the linker combines the
resulting object code into an executable. If a member function is
defined in `Rectangle.cpp`, that `.cpp` must be compiled and linked.

## 12. Design checklist

Before considering a class complete, ask: - Does every constructor
establish a valid initial state? - Are required values validated? - Can
an object be created accidentally through an implicit conversion? Should
a constructor be `explicit`? - Can constructors delegate to share
initialization? - Are members initialized in declaration order? - Are
declarations in the header and definitions in the correct `.cpp` file?

------------------------------------------------------------------------

# Important C++ Interview Questions and Answers

### 1. What is a constructor, and why is it used?

A constructor is a special class member function that runs automatically
when an object is created. It initializes the object's data members and
helps establish a valid starting state. It has the same name as the
class and no return type.

### 2. What is the difference between a default and a parameterized constructor?

A default constructor can be called without arguments and supplies
default initial values. A parameterized constructor accepts arguments so
the caller can provide initial values. Both initialize an object, but
they offer different creation choices.

### 3. Does the compiler always generate a default constructor?

No. If a class declares no constructors, the compiler can implicitly
declare a default constructor. If the class declares a constructor, such
as a parameterized one, the compiler does not also implicitly declare
the usual default constructor. You can request one with
`ClassName() = default;` if it is valid.

### 4. What is constructor overloading?

It is defining multiple constructors in one class with different
parameter lists. The compiler selects the appropriate overload based on
the arguments used to create the object. Constructors cannot be
overloaded by return type.

### 5. What is a member initializer list?

It is the part after the constructor's colon that initializes members
before the constructor body runs. It directly initializes members and is
necessary for `const` members, reference members, and members without an
accessible default constructor. It is generally preferred to assigning
values in the constructor body.

### 6. What is the difference between initialization and assignment in a constructor?

Initialization establishes a member's value as the member is created.
Assignment changes the value of a member that has already been
initialized. An initializer list performs initialization; assigning in
the constructor body happens after member initialization.

### 7. What is a delegating constructor?

A delegating constructor uses its initializer list to call another
constructor of the same class. This lets several constructors reuse one
initialization implementation and reduces duplicated code. The target
constructor initializes the members.

### 8. Why is `explicit` used?

`explicit` prevents a constructor from being used for implicit
conversions to the class type. It helps avoid accidental conversions and
surprising function calls. Direct construction remains possible, such as
`BankAccount account(1001);`.

### 9. Can `explicit` be used with conversion functions?

Yes. An explicit conversion function, such as
`explicit operator int() const`, prevents the class object from being
implicitly converted to that target type. The caller can still request a
conversion explicitly, for example with `static_cast<int>(object)`.

### 10. Can `explicit` be used with an ordinary member function?

No. It is used with constructors, conversion functions, and certain
deduction guides---not ordinary functions such as `void display()`.

### 11. What is the meaning of `= default`?

It asks the compiler to generate the default implementation of a special
member function, provided that implementation is valid. For example,
`Employee() = default;` explicitly requests a default constructor.

### 12. What is the meaning of `= delete`?

It declares a function as unavailable. Any attempt to call it is
rejected at compile time. A class can use `ClassName() = delete;` to
prevent default construction.

### 13. In what order are class members initialized?

Members are initialized in the order they are declared inside the class,
regardless of their order in the member initializer list. Writing the
initializer list in declaration order makes the code clear and avoids
mistakes.

### 14. What happens if a constructor throws an exception?

Construction fails and the object is not created. Fully constructed base
classes and members are destroyed automatically during stack unwinding.
The caller can handle the exception with an appropriate `try`/`catch`
block.

### 15. Why should constructors validate input?

Validation prevents an object from starting in an invalid state. A
constructor can reject invalid input by throwing an exception, so the
caller knows construction failed instead of receiving an invalid object.

### 16. What is the difference between `()` and `{}` during object initialization?

Parentheses perform direct-initialization. Braces perform
direct-list-initialization and prevent narrowing conversions; they can
also prefer an `std::initializer_list` constructor when one is
available. Both can call constructors, but overload resolution can
differ.

### 17. Why should a constructor not return a value?

A constructor is a special initialization operation, not an ordinary
function. Its purpose is to create and initialize an object, so the
language does not allow it to declare a return type.

### 18. What is the difference between a declaration and a definition?

A declaration tells the compiler that a class member or function exists
and describes its type and parameters. A definition provides the
implementation. In a multi-file project, the header commonly contains
declarations and a `.cpp` file contains definitions.

------------------------------------------------------------------------

## Final revision

  -----------------------------------------------------------------------
  Feature                             Remember
  ----------------------------------- -----------------------------------
  Default constructor                 Can be called with no arguments

  Parameterized constructor           Accepts initialization values

  Overloading                         Multiple constructors with
                                      different parameter lists

  Initializer list                    Directly initializes members

  Delegating constructor              Reuses another constructor in the
                                      same class

  `explicit`                          Blocks implicit conversions

  `= default`                         Requests compiler-generated
                                      behavior

  `= delete`                          Prohibits a function call

  Initialization order                Follows member declaration order
  -----------------------------------------------------------------------

**Core principle:** A well-designed constructor should make it easy to
create valid objects and difficult to create invalid ones.
