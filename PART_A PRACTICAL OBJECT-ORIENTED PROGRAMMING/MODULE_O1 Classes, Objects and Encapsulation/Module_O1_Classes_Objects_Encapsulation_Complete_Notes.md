# Module O1 --- Classes, Objects and Encapsulation

**C++ Practical Programming Notes \| Beginner to Advanced \| Reference
Edition**

------------------------------------------------------------------------

## Learning objectives

By the end of this module, you should be able to:

1.  Explain what a class and an object are.
2.  Declare a class and define its member functions.
3.  Distinguish data members from member functions.
4.  Use `public`, `private`, and `protected` appropriately.
5.  Explain encapsulation, information hiding, and class invariants.
6.  Validate input before changing an object's state.
7.  Separate declarations, implementations, and program entry points
    across `.hpp`, `.cpp`, and `main.cpp`.
8.  Compile and link a multi-file C++ program.
9.  Test valid and invalid operations.
10. Discuss common design and interview questions about classes and
    encapsulation.

> **Module scope:** The core syllabus covers class
> declaration/definition, objects, data members/member functions, access
> specifiers, encapsulation, class invariants, header/source separation,
> an `Employee` practical, and a `BankAccount` homework project. Later
> sections add closely related professional practices so you can
> understand the topic more deeply.

------------------------------------------------------------------------

# Part 1 --- Foundations

## 1. What is a class?

A **class** is a user-defined type that groups data and functions that
operate on that data.

For example, an employee has information such as an ID, name,
department, and salary. The class can keep that information together and
provide functions to validate, update, and display it.

``` cpp
class Employee
{
public:
    int employeeID;
    std::string name;
    double salary;
};
```

This is a simple class declaration. It describes a type; it does not, by
itself, create a particular employee object.

### Why do we need classes?

Without a class, related information may be stored in separate
variables:

``` cpp
int employeeID = 101;
std::string employeeName = "Bharath";
double employeeSalary = 50000.0;
```

As a program grows, keeping related data and operations together becomes
useful. A class gives that data and its related operations one defined
interface.

## 2. What is an object?

An **object** is an instance of a class. The class describes the type;
the object is a variable of that type.

``` cpp
Employee firstEmployee;
Employee secondEmployee;
```

These are two distinct objects. Each object has its own non-static data
members.

``` cpp
firstEmployee.employeeID = 101;
secondEmployee.employeeID = 102;
```

Changing `firstEmployee` does not change `secondEmployee`.

### Class versus object

  Class                                   Object
  --------------------------------------- -------------------------------
  Defines a type                          An instance of that type
  Describes possible state and behavior   Holds actual state
  Declared using `class` or `struct`      Created as a variable
  Example: `Employee`                     Example: `Employee employee;`

**Analogy:** A class is like a blueprint for a house. An object is a
house built from that blueprint.

## 3. Data members and member functions

A class commonly contains two kinds of members.

### Data members

Data members represent the object's state.

``` cpp
private:
    int employeeID;
    std::string name;
    double salary;
```

### Member functions

Member functions represent behavior or operations on the object.

``` cpp
public:
    void setSalary(double amount);
    double getSalary() const;
    void displayDetails() const;
```

A member function can access the private data members of the object on
which it operates.

## 4. A first complete class

``` cpp
#include <iostream>
#include <string>

class Employee
{
public:
    int employeeID;
    std::string name;

    void displayDetails()
    {
        std::cout << employeeID << '\n';
        std::cout << name << '\n';
    }
};

int main()
{
    Employee employee;

    employee.employeeID = 101;
    employee.name = "Bharath";

    employee.displayDetails();
}
```

This example introduces objects and member functions. However, the data
is public, so any caller can assign invalid values. We will improve that
design using encapsulation.

------------------------------------------------------------------------

# Part 2 --- Access control and encapsulation

## 5. Access specifiers

C++ provides three main access specifiers:

-   `public`
-   `private`
-   `protected`

### `public`

Public members can be accessed by code that can access the object.

``` cpp
class Example
{
public:
    int value;
};
```

Usage:

``` cpp
Example item;
item.value = 10;
```

### `private`

Private members can be accessed by the member functions and friends of
the class. Ordinary outside code cannot access them directly.

``` cpp
class Employee
{
private:
    double salary;
};
```

This is not allowed:

``` cpp
Employee employee;
// employee.salary = 50000; // Error: salary is private
```

Instead, provide a controlled public operation:

``` cpp
class Employee
{
private:
    double salary = 0.0;

public:
    void setSalary(double amount)
    {
        if (amount > 0.0)
        {
            salary = amount;
        }
    }

    double getSalary() const
    {
        return salary;
    }
};
```

### `protected`

Protected members can be accessed by the class itself, its friends, and
derived classes. Ordinary outside code cannot access them directly.

`protected` is especially relevant to inheritance. Do not use it
automatically for every data member; prefer `private` unless derived
classes genuinely need access.

### Access defaults: `class` versus `struct`

  Declaration   Default member access
  ------------- -----------------------
  `class`       `private`
  `struct`      `public`

``` cpp
class A
{
    int value; // private by default
};

struct B
{
    int value; // public by default
};
```

A `struct` in C++ can also have member functions, constructors, access
specifiers, and other class features. The main language-level default
difference is access (and default inheritance access).

## 6. What is encapsulation?

**Encapsulation** means bundling data and the operations that work on
that data into a class, while controlling access to the object's
internal state.

For example, a bank account should not allow outside code to set its
balance to an arbitrary negative value. Instead, callers use operations
such as `deposit()` and `withdraw()`.

``` cpp
class BankAccount
{
private:
    long double balance = 0.0L;

public:
    void deposit(long double amount);
    void withdraw(long double amount);
    long double getBalance() const;
};
```

The private balance is changed through the public interface.

### Encapsulation versus information hiding

These ideas are related, but not identical:

-   **Encapsulation:** Organizes related state and behavior into a class
    and provides a controlled interface.
-   **Information hiding:** Keeps implementation details inaccessible or
    undisclosed to callers unless they need to know them.

A class often uses encapsulation to achieve information hiding.

### Why encapsulation matters

1.  **Protects state:** Prevents uncontrolled direct assignments.
2.  **Centralizes validation:** Rules can be checked in one place.
3.  **Reduces coupling:** Callers depend on the public interface rather
    than internal representation.
4.  **Improves maintainability:** Internal implementation can change
    without necessarily changing callers.
5.  **Makes testing easier:** Operations can be tested through a clear
    interface.

## 7. Class invariants

A **class invariant** is a condition that should be true for every valid
object whenever an operation has completed.

Examples for `BankAccount`:

-   The account number is positive once an account has been opened.
-   The balance is never negative.
-   A successful deposit adds a positive amount.
-   A successful withdrawal does not exceed the available balance.

Examples for `Employee`:

-   Employee ID is positive.
-   Name is not empty.
-   Department is not empty.
-   Salary is greater than zero once a valid salary has been set.

### How to preserve an invariant

Use this order:

1.  Receive input.
2.  Validate all relevant conditions.
3.  If invalid, report failure and stop.
4.  Only then modify the object's state.

``` cpp
void setSalary(double amount)
{
    if (amount <= 0.0)
    {
        std::cout << "Salary must be greater than zero\n";
        return;
    }

    salary = amount;
}
```

**Important:** A validation block that prints an error but does not
`return` is incomplete. The function will continue and may still store
invalid data.

### Validate first, modify second

Incorrect:

``` cpp
void withdraw(long double amount)
{
    balance -= amount;

    if (balance < 0.0L)
    {
        std::cout << "Insufficient funds\n";
    }
}
```

This changes the balance before checking whether the withdrawal is
allowed.

Better:

``` cpp
void withdraw(long double amount)
{
    if (amount <= 0.0L)
    {
        std::cout << "Amount must be positive\n";
        return;
    }

    if (amount > balance)
    {
        std::cout << "Insufficient funds\n";
        return;
    }

    balance -= amount;
}
```

The failed operation leaves the balance unchanged.

------------------------------------------------------------------------

# Part 3 --- Member functions and good C++ habits

## 8. The `this` pointer

Inside a non-static member function, `this` is a pointer to the object
on which the function was called.

``` cpp
class Employee
{
private:
    int employeeID = 0;

public:
    void setEmployeeID(int employeeID)
    {
        this->employeeID = employeeID;
    }
};
```

Here:

-   `employeeID` refers to the function parameter.
-   `this->employeeID` refers to the object's data member.

You do not need to write `this->` every time. It is useful when names
are the same or when you need to refer explicitly to the current object.

## 9. Const member functions

A member function declared with `const` promises not to modify the
ordinary state of the object.

``` cpp
long double getBalance() const;
void displayAccountDetails() const;
```

The `const` after the parameter list is part of the member function's
type/signature. It allows the function to be called on const objects as
well.

``` cpp
const BankAccount account;
// account.getBalance(); // Works if getBalance() is const
```

A getter or display function should usually be `const` if it does not
change the object.

## 10. Initialization and default values

Give data members known initial values when appropriate.

``` cpp
class Employee
{
private:
    int employeeID = 0;
    std::string name;
    double salary = 0.0;
};
```

-   `int` and floating-point members without initialization can have
    indeterminate values for ordinary default-initialized objects.
-   `std::string` default-constructs to an empty string.
-   In-class member initializers provide default values when no
    constructor initializer overrides them.

A more advanced and common approach is a constructor with a member
initializer list. Constructors are beyond the core checklist of this
module, but they are a natural next topic.

## 11. Pass-by-value and pass-by-const-reference

A function parameter declared as `std::string name` receives a copy
(unless optimized in certain contexts). For small strings or simple
exercises this is fine.

For read-only input strings, a common efficient interface is:

``` cpp
void setName(const std::string& newName);
```

-   `const` prevents the function from changing the caller's string
    through the reference.
-   `&` avoids making a copy just to read the string.

For this module, either by-value or `const std::string&` can work. Be
consistent between the header declaration and source definition.

## 12. Floating-point values and money

The syllabus uses salary and account balance as numeric values. `double`
and `long double` are floating-point types, and floating-point
arithmetic can represent some decimal fractions only approximately.

For learning exercises, they are acceptable if the assignment asks for
them. In real financial software, money is commonly represented using
integer minor units (for example, paise) or a carefully designed
decimal/fixed-point type, rather than relying on binary floating-point
equality.

Also consider overflow: a very large deposit can exceed the
representable range. A robust implementation should check that adding
the amount is safe before performing the addition.

------------------------------------------------------------------------

# Part 4 --- Header and source separation

## 13. Why split code across files?

A multi-file program separates the public interface from the
implementation.

A typical project:

``` text
EmployeeProject/
|
|-- Employee.hpp
|-- Employee.cpp
|-- main.cpp
```

### Header file: `.hpp` or `.h`

The header normally contains:

-   Class declaration.
-   Data member declarations.
-   Member function declarations.
-   Necessary type includes.
-   Include guards or `#pragma once`.

Example `Employee.hpp`:

``` cpp
#ifndef EMPLOYEE_HPP
#define EMPLOYEE_HPP

#include <string>

class Employee
{
private:
    int employeeID = 0;
    std::string name;
    std::string department;
    long double salary = 0.0L;

public:
    void setEmployeeDetails(
        int id,
        const std::string& employeeName,
        const std::string& employeeDepartment
    );

    void setSalary(long double amount);
    long double getSalary() const;
    void displayDetails() const;
};

#endif
```

`.h` and `.hpp` are both common header extensions. The extension itself
does not change how C++ works. Use the same filename in your `#include`.

### Source file: `.cpp`

The source file contains member function definitions.

Example `Employee.cpp`:

``` cpp
#include "Employee.hpp"
#include <iostream>

void Employee::setEmployeeDetails(
    int id,
    const std::string& employeeName,
    const std::string& employeeDepartment)
{
    if (id <= 0 ||
        employeeName.empty() ||
        employeeDepartment.empty())
    {
        std::cout << "Invalid employee details\n";
        return;
    }

    employeeID = id;
    name = employeeName;
    department = employeeDepartment;
}

void Employee::setSalary(long double amount)
{
    if (amount <= 0.0L)
    {
        std::cout << "Salary must be greater than zero\n";
        return;
    }

    salary = amount;
}

long double Employee::getSalary() const
{
    return salary;
}

void Employee::displayDetails() const
{
    std::cout << "Employee ID: " << employeeID << '\n';
    std::cout << "Name: " << name << '\n';
    std::cout << "Department: " << department << '\n';
    std::cout << "Salary: " << salary << '\n';
}
```

Notice the `Employee::` scope resolution operator. It tells the compiler
that these functions belong to the `Employee` class.

### Main file: `main.cpp`

The main file uses the class through its public interface.

``` cpp
#include <iostream>
#include "Employee.hpp"

int main()
{
    Employee employee;

    employee.setEmployeeDetails(
        101,
        "Bharath",
        "Developer & Performance Engineer"
    );

    employee.setSalary(50000.0L);
    employee.displayDetails();

    std::cout << "Salary from getter: "
              << employee.getSalary() << '\n';

    return 0;
}
```

`main.cpp` should not contain duplicate definitions of functions that
are already defined in `Employee.cpp`.

## 14. Include guards

An include guard prevents the same header from being processed more than
once in a single translation unit.

``` cpp
#ifndef EMPLOYEE_HPP
#define EMPLOYEE_HPP

// declarations

#endif
```

The macro name should be unique to the header. `#pragma once` is another
widely supported option:

``` cpp
#pragma once
```

Use one approach consistently.

## 15. Declaration versus definition

-   A **declaration** tells the compiler that something exists and
    describes its type or interface.
-   A **definition** provides the actual implementation or creates the
    entity.

Example declaration:

``` cpp
void setSalary(double amount);
```

Example definition:

``` cpp
void Employee::setSalary(double amount)
{
    if (amount > 0.0)
    {
        salary = amount;
    }
}
```

The declaration belongs in the class interface. The out-of-class
definition belongs in the `.cpp` file.

## 16. Compilation and linking

When you compile a multi-file program, the toolchain performs several
stages:

1.  **Preprocessing:** Processes `#include` and macros.
2.  **Compilation:** Translates each source file into object code.
3.  **Assembly:** Produces machine-code object files (often handled by
    the compiler driver).
4.  **Linking:** Combines object files and resolves references between
    them.

With GCC, this command compiles and links both source files:

``` powershell
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp Employee.cpp -o employee.exe
```

Run it in PowerShell:

``` powershell
.\employee.exe
```

Useful warning flags:

-   `-std=c++20`: use the C++20 language standard.
-   `-Wall`: enable many useful warnings.
-   `-Wextra`: enable additional warnings.
-   `-Wpedantic`: warn about non-standard language extensions.
-   `-o employee.exe`: choose the output executable name.

### Common build mistakes

  -----------------------------------------------------------------------
  Error                               Likely cause
  ----------------------------------- -----------------------------------
  `undefined reference`               A declared function has no matching
                                      definition linked into the program

  `multiple definition`               The same non-inline function or
                                      object is defined more than once

  `No such file or directory`         Wrong filename, include path, or
                                      current directory

  `not declared in this scope`        Missing include, misspelled name,
                                      or declaration not visible

  Signature mismatch                  Header declaration and source
                                      definition do not match
  -----------------------------------------------------------------------

### Understanding a multiple-definition linker error

A common mistake is placing a function's full definition in both
`main.cpp` and `Employee.cpp`, or including a `.cpp` file into another
`.cpp` file.

Correct separation:

-   `Employee.hpp`: declarations.
-   `Employee.cpp`: one definition of each non-inline member function.
-   `main.cpp`: creates objects and calls functions.

Compile both `.cpp` files together. Do not normally
`#include "Employee.cpp"`.

------------------------------------------------------------------------

# Part 5 --- Practical 1: Employee class

## 17. Requirements

Create an `Employee` class with:

**Private data members**

-   Employee ID
-   Name
-   Department
-   Salary

**Public member functions**

-   `setEmployeeDetails()`
-   `setSalary()`
-   `getSalary() const`
-   `displayDetails() const`

**Validation rules**

1.  Employee ID must be greater than zero.
2.  Name must not be empty.
3.  Department must not be empty.
4.  Salary must be greater than zero.
5.  Invalid input must not overwrite previously valid data.
6.  Two different Employee objects must maintain independent data.

## 18. Suggested file layout

``` text
EmployeeManagement/
|
|-- Employee.hpp
|-- Employee.cpp
|-- main.cpp
```

You may use `Employee.h` instead. Just keep the include filename
consistent.

## 19. Reference implementation

### Employee.hpp

``` cpp
#ifndef EMPLOYEE_HPP
#define EMPLOYEE_HPP

#include <string>

class Employee
{
private:
    int employeeID = 0;
    std::string name;
    std::string department;
    long double salary = 0.0L;

public:
    void setEmployeeDetails(
        int id,
        const std::string& employeeName,
        const std::string& employeeDepartment
    );

    void setSalary(long double amount);
    long double getSalary() const;
    void displayDetails() const;
};

#endif
```

### Employee.cpp

``` cpp
#include "Employee.hpp"
#include <iostream>

void Employee::setEmployeeDetails(
    int id,
    const std::string& employeeName,
    const std::string& employeeDepartment)
{
    if (id <= 0 ||
        employeeName.empty() ||
        employeeDepartment.empty())
    {
        std::cout << "Invalid employee details\n";
        return;
    }

    employeeID = id;
    name = employeeName;
    department = employeeDepartment;
}

void Employee::setSalary(long double amount)
{
    if (amount <= 0.0L)
    {
        std::cout << "Salary must be greater than zero\n";
        return;
    }

    salary = amount;
}

long double Employee::getSalary() const
{
    return salary;
}

void Employee::displayDetails() const
{
    std::cout << "Employee ID: " << employeeID << '\n';
    std::cout << "Employee Name: " << name << '\n';
    std::cout << "Department: " << department << '\n';
    std::cout << "Salary: " << salary << '\n';
}
```

### main.cpp

``` cpp
#include <iostream>
#include "Employee.hpp"

int main()
{
    Employee firstEmployee;
    Employee secondEmployee;

    firstEmployee.setEmployeeDetails(
        101, "Bharath", "Engineering"
    );
    firstEmployee.setSalary(50000.0L);

    secondEmployee.setEmployeeDetails(
        102, "Alex", "Testing"
    );
    secondEmployee.setSalary(45000.0L);

    firstEmployee.displayDetails();
    std::cout << '\n';

    secondEmployee.displayDetails();

    return 0;
}
```

### Compile and run

``` powershell
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp Employee.cpp -o employee.exe
.\employee.exe
```

## 20. Employee test plan

  -----------------------------------------------------------------------
  Test                    Input                   Expected result
  ----------------------- ----------------------- -----------------------
  Valid details           ID 101, non-empty name  Accept
                          and department          

  Invalid ID              0                       Reject

  Invalid ID              -1                      Reject

  Empty name              `""`                    Reject

  Empty department        `""`                    Reject

  Valid salary            50000                   Accept

  Zero salary             0                       Reject

  Negative salary         -5000                   Reject

  Independent objects     Two employees with      Each retains its own
                          different data          values

  State preservation      Set valid details, then Original details remain
                          submit invalid details  
  -----------------------------------------------------------------------

**Important limitation of this simple interface:** These setter
functions return `void`, so callers cannot programmatically tell whether
an operation succeeded except by inspecting state or output. In a more
advanced design, consider returning `bool` or an error/result type. That
is a useful improvement exercise.

------------------------------------------------------------------------

# Part 6 --- Practical 2: BankAccount homework

## 21. Requirements

Create a `BankAccount` class.

**Private data members**

``` cpp
int accountNumber;
std::string accountHolderName;
long double balance;
```

**Public member functions**

``` cpp
void openAccount(
    int accountNumber,
    std::string name,
    long double initialBalance
);

void deposit(long double amount);
void withdraw(long double amount);
long double getBalance() const;
void displayAccountDetails() const;
```

## 22. Business rules and invariants

1.  Account number must be positive.
2.  Account holder name must not be empty.
3.  Initial balance must not be negative.
4.  Deposit amount must be positive.
5.  Withdrawal amount must be positive.
6.  Withdrawal must not exceed available balance.
7.  Failed operations must leave the balance unchanged.
8.  Balance must never become negative.

A useful invariant is:

``` text
balance >= 0
```

For an opened account, also require a positive account number and a
non-empty account holder name.

## 23. Suggested file layout

``` text
BankAccount/
|
|-- BankAccount.hpp
|-- BankAccount.cpp
|-- main.cpp
```

### BankAccount.hpp --- class declaration

``` cpp
#ifndef BANKACCOUNT_HPP
#define BANKACCOUNT_HPP

#include <string>

class BankAccount
{
private:
    int accountNumber = 0;
    std::string accountHolderName;
    long double balance = 0.0L;

public:
    void openAccount(
        int number,
        const std::string& name,
        long double initialBalance
    );

    void deposit(long double amount);
    void withdraw(long double amount);
    long double getBalance() const;
    void displayAccountDetails() const;
};

#endif
```

## 24. Your implementation tasks

Write these definitions in `BankAccount.cpp`.

### Task A --- `openAccount()`

Pseudocode:

``` text
IF account number <= 0
    reject and return

IF name is empty
    reject and return

IF initial balance < 0
    reject and return

Assign account number
Assign account holder name
Assign initial balance
```

Do not modify any member until all three input validations pass.

### Task B --- `deposit()`

Pseudocode:

``` text
IF amount <= 0
    reject and return

IF adding amount would overflow the chosen numeric type
    reject and return

balance = balance + amount
```

The overflow check is an advanced requirement. For a finite positive
floating-point balance and amount, one possible check is whether
`amount > max_value - balance`, where `max_value` is the maximum finite
value for the chosen type. Use `std::numeric_limits<long double>::max()`
from `<limits>`.

### Task C --- `withdraw()`

Pseudocode:

``` text
IF amount <= 0
    reject and return

IF amount > balance
    reject and return

balance = balance - amount
```

This function must never make the balance negative.

### Task D --- `getBalance()`

Return the current balance without changing it.

### Task E --- `displayAccountDetails()`

Display the account number, holder name, and balance.

## 25. BankAccount main test scenario

``` cpp
#include <iostream>
#include "BankAccount.hpp"

int main()
{
    BankAccount account;

    account.openAccount(101, "Bharath", 10000.0L);

    account.deposit(5000.0L);
    account.withdraw(3000.0L);
    account.withdraw(20000.0L);

    account.displayAccountDetails();

    std::cout << "Final balance: "
              << account.getBalance() << '\n';

    return 0;
}
```

Expected transaction results:

  Operation        Amount   Balance after operation
  -------------- -------- -------------------------
  Open account      10000                     10000
  Deposit            5000                     15000
  Withdraw           3000                     12000
  Withdraw          20000          12000 (rejected)

Expected final balance: **12000**.

Compile:

``` powershell
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp BankAccount.cpp -o bank.exe
.\bank.exe
```

## 26. Additional BankAccount tests

  -----------------------------------------------------------------------
  Test                                Expected behavior
  ----------------------------------- -----------------------------------
  Account number is zero              Reject account opening

  Account number is negative          Reject account opening

  Name is empty                       Reject account opening

  Initial balance is negative         Reject account opening

  Initial balance is zero             Accept if zero-balance accounts are
                                      allowed by the requirements

  Deposit is zero                     Reject

  Deposit is negative                 Reject

  Withdrawal is zero                  Reject

  Withdrawal is negative              Reject

  Withdrawal equals balance           Accept; balance becomes zero

  Withdrawal exceeds balance          Reject; balance unchanged

  Very large deposit                  Reject safely if it would overflow

  Failed account opening after a      Preserve the previous valid account
  valid opening                       data
  -----------------------------------------------------------------------

------------------------------------------------------------------------

# Part 7 --- Advanced understanding

## 27. Object state and object behavior

Think of an object as having:

-   **State:** values held in its data members.
-   **Behavior:** operations provided by its member functions.
-   **Identity:** the particular object instance, distinct from other
    instances even if their data is equal.

For example, two Employee objects can have the same name and salary but
still be two separate objects.

## 28. Public interface versus private implementation

The public interface is what callers are allowed to use. The private
implementation is how the class achieves its behavior.

A caller should be able to use:

``` cpp
account.deposit(500.0L);
```

without needing to know how the class stores the balance or checks the
amount.

This separation reduces dependencies between the caller and the class
implementation.

## 29. Avoid exposing data just to make code easier

This is weak design:

``` cpp
class BankAccount
{
public:
    long double balance;
};
```

Any caller can modify the balance without validation.

Prefer:

``` cpp
class BankAccount
{
private:
    long double balance = 0.0L;

public:
    void deposit(long double amount);
    void withdraw(long double amount);
    long double getBalance() const;
};
```

The goal is not to make everything private blindly. The goal is to
expose only operations that make sense for the type.

## 30. What about constructors?

A constructor is a special member function that initializes an object
when it is created.

Example:

``` cpp
class Employee
{
private:
    int employeeID;
    std::string name;

public:
    Employee(int id, const std::string& employeeName)
        : employeeID(id), name(employeeName)
    {
    }
};
```

Usage:

``` cpp
Employee employee(101, "Bharath");
```

Constructors are the natural next topic after this module. They can help
ensure that an object starts life in a valid state. This module's
required setter-based exercises are still useful for learning validation
and encapsulation.

## 31. Design improvement: report success or failure

A `void` setter can print an error, but the caller cannot directly check
its result.

An improved interface might be:

``` cpp
bool setSalary(long double amount);
```

Implementation:

``` cpp
bool Employee::setSalary(long double amount)
{
    if (amount <= 0.0L)
    {
        return false;
    }

    salary = amount;
    return true;
}
```

Usage:

``` cpp
if (!employee.setSalary(50000.0L))
{
    std::cout << "Salary update failed\n";
}
```

This separates the class's business logic from the user interface. A
class is often better designed when it reports results and lets the
caller decide how to display errors.

## 32. Common beginner mistakes checklist

-   [ ] Making all data members public.
-   [ ] Forgetting to initialize numeric members.
-   [ ] Checking the class member instead of the input parameter.
-   [ ] Reversing a validation condition.
-   [ ] Printing an error but forgetting `return`.
-   [ ] Modifying the object before validation is complete.
-   [ ] Forgetting `Employee::` or `BankAccount::` in out-of-class
    definitions.
-   [ ] Mismatching a declaration and definition's parameter types or
    `const` qualification.
-   [ ] Defining the same non-inline function in multiple `.cpp` files.
-   [ ] Including a `.cpp` file instead of compiling it separately.
-   [ ] Forgetting to compile and link all required `.cpp` files.
-   [ ] Assuming that a successful compilation proves the program's
    logic is correct.
-   [ ] Testing only valid input and never testing failure cases.

------------------------------------------------------------------------

# Part 8 --- Interview preparation

## 33. Beginner interview questions

### Q1. What is a class in C++?

A class is a user-defined type that combines data members and member
functions into one unit.

### Q2. What is an object?

An object is an instance of a class. It has its own state represented by
its non-static data members.

### Q3. What is the difference between a class and an object?

A class defines a type and its structure/behavior. An object is a
concrete instance of that type.

### Q4. What are data members?

Data members are variables declared inside a class that represent the
state of an object.

### Q5. What are member functions?

Member functions are functions declared as members of a class. They
define operations associated with objects of that class.

### Q6. What are access specifiers?

They control access to class members. C++ provides `public`, `private`,
and `protected`.

### Q7. What is the default access level of a class?

`private`.

### Q8. What is the default access level of a struct?

`public`.

### Q9. Can a class contain both variables and functions?

Yes. A class can contain data members, member functions, constructors,
nested types, and other members.

### Q10. Can we create multiple objects from one class?

Yes. Each object is a separate instance with its own non-static data
members.

## 34. Intermediate interview questions

### Q11. What is encapsulation?

Encapsulation bundles related data and operations into a class and
controls access to its internal state through an interface.

### Q12. Why should data members often be private?

Private data members prevent uncontrolled external modification and
allow the class to enforce its rules.

### Q13. What is information hiding?

Information hiding means concealing implementation details from callers
and exposing only what they need.

### Q14. What is a class invariant?

A class invariant is a condition that should remain true for every valid
object whenever an operation has completed.

### Q15. What is the difference between `private` and `protected`?

Both prevent ordinary outside access. `protected` also permits access
from derived classes; `private` does not.

### Q16. What does `const` after a member function mean?

It promises that the function will not modify the object's ordinary
non-mutable data members.

### Q17. What is the purpose of a getter?

A getter provides controlled read access to a value without exposing the
data member directly.

### Q18. What is the purpose of a setter?

A setter provides a controlled way to update a value, often after
validating the proposed new value.

### Q19. What is the `this` pointer?

It is a pointer available in non-static member functions that refers to
the current object.

### Q20. Why should validation happen before assignment?

So invalid input cannot partially or incorrectly change the object's
state.

## 35. Advanced interview questions

### Q21. What is the difference between a declaration and a definition?

A declaration introduces an entity and describes its type or interface.
A definition provides the implementation or creates the entity.

### Q22. Why separate header and source files?

Headers expose declarations to other translation units. Source files
hold implementation details and are compiled separately.

### Q23. What is an include guard?

A preprocessor pattern that prevents a header from being processed more
than once in a translation unit.

### Q24. What is the purpose of the scope resolution operator `::`?

It qualifies a name with its scope. For example, `Employee::setSalary`
identifies a member function belonging to `Employee`.

### Q25. What is a linker error?

A problem that occurs while combining object files and resolving symbol
references, such as an undefined reference or multiple definition.

### Q26. What causes a multiple-definition error?

Often, the same non-inline function or global object has been defined in
more than one translation unit, violating the One Definition Rule.

### Q27. What is the One Definition Rule (ODR)?

The ODR is a set of C++ language rules that generally requires entities
such as functions and variables to have only one definition across the
program, subject to specific exceptions.

### Q28. Why should a `.cpp` file generally not be included in another `.cpp` file?

It can cause the same definitions to be compiled more than once.
Normally, include the header and compile each source file separately.

### Q29. Why might a setter return `bool` instead of `void`?

A `bool` result lets the caller know whether the requested update
succeeded, without relying on printed messages or inspecting state
afterward.

### Q30. How would you prevent a bank account from having a negative balance?

Keep the balance private. In `withdraw()`, reject non-positive amounts
and amounts greater than the current balance before subtracting.

### Q31. Is a class with all public members encapsulated?

It is a class syntactically, but it provides little protection of its
internal state. Encapsulation is about controlling and organizing
access, not merely using the `class` keyword.

### Q32. Is a getter always necessary for every private data member?

No. Provide only the operations that make sense for the class's public
interface. Exposing every internal value can weaken information hiding.

### Q33. Can a const object call a non-const member function?

No, not through an ordinary const object. A const object can call member
functions that are themselves const-qualified (and certain other
permitted functions such as constructors are handled separately).

### Q34. Why is `std::string` preferable to a raw character array for a beginner's name field?

`std::string` manages its own storage and provides convenient
operations, reducing manual memory-management and buffer-size mistakes.

### Q35. Why are floating-point types not ideal for production money calculations?

Binary floating-point cannot exactly represent every decimal fraction.
Financial systems commonly use integer minor units or a suitable
decimal/fixed-point representation.

------------------------------------------------------------------------

# Part 9 --- Practical interview coding exercises

Try to solve these without looking at the reference implementations.

## Exercise 1 --- Student class

Create a `Student` class with:

-   Private roll number, name, and marks.
-   A function to set student details.
-   A function to validate marks between 0 and 100.
-   A const display function.
-   A getter for marks.

Test invalid roll numbers, empty names, and marks outside the allowed
range.

## Exercise 2 --- Product class

Create a `Product` class with:

-   Private product ID, product name, and price.
-   A function to set product details.
-   A function to update price.
-   Reject zero or negative prices.
-   A const function to display details.

Test that invalid updates preserve the previous valid price.

## Exercise 3 --- BankAccount extension

Extend your BankAccount class:

-   Add a function to transfer money to another account.
-   Reject transfers with invalid amounts.
-   Reject transfers when the source account has insufficient funds.
-   Ensure neither account changes if the transfer fails.
-   Ensure both balances change correctly if it succeeds.

Think carefully about how to preserve both objects' invariants.

## Exercise 4 --- Explain the code

Given:

``` cpp
class Counter
{
private:
    int value = 0;

public:
    void increment()
    {
        ++value;
    }

    int getValue() const
    {
        return value;
    }
};
```

Explain:

1.  Why is `value` private?
2.  What does `increment()` do?
3.  Why is `getValue()` const?
4.  Can code outside the class directly change `value`?
5.  Can two Counter objects hold different values?

------------------------------------------------------------------------

# Part 10 --- Revision sheet

## 36. Important syntax to remember

  Concept                       Syntax
  ----------------------------- ----------------------------------------
  Declare a class               `class Employee { };`
  Create an object              `Employee employee;`
  Public member                 `public:`
  Private member                `private:`
  Protected member              `protected:`
  Define member outside class   `void Employee::display() { }`
  Call member function          `employee.display();`
  Const getter                  `double getValue() const;`
  Include a header              `#include "Employee.hpp"`
  Compile multiple files        `g++ main.cpp Employee.cpp -o app.exe`

## 37. The five rules to remember

1.  A class defines a type; an object is an instance of that type.
2.  Keep internal state private when callers should not modify it
    directly.
3.  Expose meaningful public operations.
4.  Validate input before changing state.
5.  Keep declarations in headers and non-inline definitions in source
    files; compile all required source files together.

## 38. Self-assessment checklist

After completing this module, you should be able to check every item
below confidently.

-   [ ] I can explain class and object with an example.
-   [ ] I can create multiple independent objects.
-   [ ] I understand data members and member functions.
-   [ ] I understand `public`, `private`, and `protected`.
-   [ ] I can explain encapsulation and information hiding.
-   [ ] I can define and preserve a class invariant.
-   [ ] I initialize data members safely.
-   [ ] I can write and use const member functions.
-   [ ] I can separate a class into `.hpp`, `.cpp`, and `main.cpp`.
-   [ ] I understand declarations, definitions, compilation, and
    linking.
-   [ ] I can identify common linker errors.
-   [ ] I can implement and test the Employee practical.
-   [ ] I can implement and test the BankAccount homework.
-   [ ] I test invalid inputs and verify that failed operations preserve
    state.

------------------------------------------------------------------------

## Final study advice

Do not memorize only the code. For every class you write, ask:

1.  What state does this object own?
2.  Which state must be protected?
3.  What operations should callers be allowed to perform?
4.  What conditions must always remain true?
5.  What should happen when an operation receives invalid input?
6.  How will I prove that a failed operation did not corrupt the object?


