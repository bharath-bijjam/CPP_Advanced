# C++ Module O6 — Inheritance

> **Goal:** Understand how a derived class can reuse and extend another class, how access changes through inheritance, and how C++ constructs and destroys inherited objects.

![Animated visual guide to C++ inheritance](module-06-inheritance-visual-guide.gif)

---

## Contents

1. [What is inheritance?](#1-what-is-inheritance)
2. [Base class and derived class](#2-base-class-and-derived-class)
3. [Public inheritance](#3-public-inheritance)
4. [Protected members](#4-protected-members)
5. [Protected inheritance](#5-protected-inheritance)
6. [Base-class initialization](#6-base-class-initialization)
7. [Construction and destruction order](#7-construction-and-destruction-order)
8. [Function hiding](#8-function-hiding)
9. [`using` declarations](#9-using-declarations)
10. [Inheritance versus composition](#10-inheritance-versus-composition)
11. [Common mistakes and good practices](#11-common-mistakes-and-good-practices)
12. [Quick revision sheet](#12-quick-revision-sheet)
13. [Interview questions and detailed answers](#13-interview-questions-and-detailed-answers)

---

## 1. What is inheritance?

**Inheritance** is an object-oriented programming feature that allows a new class (the **derived class**) to acquire accessible data members and member functions from an existing class (the **base class**).

It helps model an **IS-A relationship**, reuse common functionality, and add specialised behaviour without repeating the common implementation.

### Everyday example

- A `Developer` **is an** `Employee`.
- A `Tester` **is an** `Employee`.
- A `Manager` **is an** `Employee`.

The common employee information and operations can live in `Employee`; each derived class can add its own responsibilities.

```text
                 Employee
               (base class)
                    |
          +---------+---------+
          |         |         |
       Developer  Tester   Manager
        (derived classes)
```

Inheritance is not simply a way to avoid typing code. Use it when the derived type really can be treated as a kind of the base type.

---

## 2. Base class and derived class

- **Base class:** the class whose accessible members are inherited.
- **Derived class:** the class that inherits from the base class.
- **Inheritance relationship:** written after the derived class name using `:`.

```cpp
#include <iostream>
#include <string>

class Employee
{
public:
    void showCompany()
    {
        std::cout << "Works for the company\n";
    }
};

class Developer : public Employee
{
public:
    void writeCode()
    {
        std::cout << "Developer writes code\n";
    }
};

int main()
{
    Developer dev;

    dev.showCompany(); // inherited from Employee
    dev.writeCode();   // declared in Developer
}
```

`Developer` can use the accessible `showCompany()` function inherited from `Employee`, as well as its own `writeCode()` function.

### Important distinction

Inheritance does not mean that the derived class gets direct access to every member of the base class:

- `public` members are accessible subject to the inheritance mode.
- `protected` members are accessible inside derived-class member functions.
- `private` members cannot be accessed directly by derived-class code.

A base class's private state still belongs to the base-class part of the derived object. It should normally be accessed through the base class's public or protected interface.

---

## 3. Public inheritance

Syntax:

```cpp
class Derived : public Base
{
    // ...
};
```

With **public inheritance**:

| Base member access | Access through the derived class |
|---|---|
| `public` | remains `public` |
| `protected` | remains `protected` |
| `private` | not directly accessible in the derived class |

Example:

```cpp
class Employee
{
public:
    void login() { std::cout << "Employee login\n"; }

protected:
    int employeeId = 1001;

private:
    int passwordCode = 1234;
};

class Developer : public Employee
{
public:
    void displayId()
    {
        std::cout << employeeId << '\n'; // OK: protected base member
        // std::cout << passwordCode;    // ERROR: private in Employee
    }
};

int main()
{
    Developer dev;
    dev.login();       // OK: public remains public
    // dev.employeeId; // ERROR: protected is not public
}
```

### Why is public inheritance useful?

It expresses an IS-A relationship. A `Developer` can be used in places where an `Employee` is expected, provided the design follows the base class's contract.

---

## 4. Protected members

A `protected` member is accessible:

1. Inside member functions of the class that declares it.
2. Inside member functions of derived classes, subject to C++ access rules.

It is **not** directly accessible through an ordinary object from outside the class hierarchy.

```cpp
class Account
{
protected:
    double balance = 5000.0;
};

class SavingsAccount : public Account
{
public:
    void addInterest(double amount)
    {
        balance += amount; // OK: derived class can access protected member
    }

    void showBalance()
    {
        std::cout << balance << '\n';
    }
};

int main()
{
    SavingsAccount savings;
    savings.addInterest(250.0);
    savings.showBalance();

    // savings.balance = 1000; // ERROR: protected outside the class
}
```

### `private` versus `protected` versus `public`

| Access specifier | Same class | Derived class | Outside code |
|---|---:|---:|---:|
| `private` | Yes | No, not directly | No |
| `protected` | Yes | Yes | No |
| `public` | Yes | Yes | Yes |

**Design note:** Do not make every data member `protected` automatically. Keeping data `private` and exposing controlled functions often protects class invariants better. Use `protected` when derived classes genuinely need direct access.

---

## 5. Protected inheritance

Syntax:

```cpp
class Developer : protected Employee
{
    // ...
};
```

Protected inheritance changes how the base class's public and protected members are exposed through the derived class.

| Original access in `Employee` | `public` inheritance | `protected` inheritance | `private` inheritance |
|---|---|---|---|
| `public` | public | protected | private |
| `protected` | protected | protected | private |
| `private` | not directly accessible | not directly accessible | not directly accessible |

Example:

```cpp
class Employee
{
public:
    void companyPolicy() {}

protected:
    int employeeId = 10;
};

class Developer : protected Employee
{
public:
    void useEmployeeFeatures()
    {
        companyPolicy(); // OK inside Developer
        employeeId = 20; // OK inside Developer
    }
};

int main()
{
    Developer dev;
    dev.useEmployeeFeatures();

    // dev.companyPolicy(); // ERROR: inherited as protected
}
```

**Meaning:** `Developer` can use the inherited interface internally, but outside code cannot treat a `Developer` object as a publicly accessible `Employee` through that inheritance relationship.

Protected inheritance is less common than public inheritance. Choose it only when that restricted exposure is intentional.

---

## 6. Base-class initialization

When a derived object is created, its base-class subobject must be constructed first.

Use the **member-initializer list** to choose which base-class constructor receives the initial values.

```cpp
#include <iostream>
#include <string>

class Employee
{
protected:
    std::string name;
    int employeeId;

public:
    Employee(const std::string& employeeName, int id)
        : name(employeeName), employeeId(id)
    {
        std::cout << "Employee constructor\n";
    }
};

class Developer : public Employee
{
private:
    std::string language;

public:
    Developer(const std::string& employeeName, int id,
              const std::string& programmingLanguage)
        : Employee(employeeName, id), // initialize base class
          language(programmingLanguage) // initialize derived member
    {
        std::cout << "Developer constructor\n";
    }

    void display()
    {
        std::cout << name << " (" << employeeId
                  << ") uses " << language << '\n';
    }
};

int main()
{
    Developer dev("Asha", 3203, "C++");
    dev.display();
}
```

### Why is the initializer list important?

- It initializes the base-class subobject before the derived constructor body runs.
- It allows you to call a parameterized base constructor.
- It is required when the base class has no accessible default constructor.
- It directly initializes members instead of default-constructing them and assigning later.

### What if the base class has no default constructor?

```cpp
class Base
{
public:
    Base(int value) {}
};

class Derived : public Base
{
public:
    Derived() : Base(10) {} // required
};
```

If `Derived` does not explicitly initialize `Base`, C++ attempts to use a default constructor for `Base`. If no accessible default constructor exists, the program is ill-formed and compilation fails.

### Member initialization order

Members are initialized in the order they are **declared in the class**, not the order in which they appear in the initializer list. The base-class subobject is initialized before the derived class's data members.

---

## 7. Construction and destruction order

For a simple single-inheritance relationship:

**Construction: base first, then derived.**

**Destruction: derived first, then base.**

```cpp
#include <iostream>

class Base
{
public:
    Base()  { std::cout << "Base constructor\n"; }
    ~Base() { std::cout << "Base destructor\n"; }
};

class Derived : public Base
{
public:
    Derived()  { std::cout << "Derived constructor\n"; }
    ~Derived() { std::cout << "Derived destructor\n"; }
};

int main()
{
    Derived object;
}
```

Output:

```text
Base constructor
Derived constructor
Derived destructor
Base destructor
```

### Visual order

```text
OBJECT CREATION
      |
      v
Base constructor
      |
      v
Derived constructor

      ... object is used ...

OBJECT DESTRUCTION
      |
      v
Derived destructor
      |
      v
Base destructor
```

### Why this order?

The derived part may depend on the base part being ready, so the base is constructed first. During destruction, the derived part is cleaned up while its base part still exists; then the base is destroyed.

### Multiple objects

Local automatic objects are destroyed in the reverse order of their completed construction. If `main()` creates `a`, then `b`, then `c`, they are normally destroyed as `c`, `b`, then `a`.

### Virtual destructors

If a class is intended to be used polymorphically and an object may be deleted through a base-class pointer, give the base class a **virtual destructor**:

```cpp
class Base
{
public:
    virtual ~Base() = default;
};
```

Without a virtual destructor, deleting a derived object through a base pointer is undefined behaviour when the base destructor is non-virtual.

---

## 8. Function hiding

A derived-class declaration with the same function name as a base-class function hides the base-class functions of that name during ordinary name lookup in the derived class.

This happens even if the parameter lists differ.

```cpp
#include <iostream>

class Base
{
public:
    void show()
    {
        std::cout << "Base show()\n";
    }

    void show(int value)
    {
        std::cout << "Base show(int): " << value << '\n';
    }
};

class Derived : public Base
{
public:
    void show(double value)
    {
        std::cout << "Derived show(double): " << value << '\n';
    }
};

int main()
{
    Derived obj;

    obj.show(3.14); // calls Derived::show(double)

    // obj.show();    // ERROR: Base::show() is hidden
    // obj.show(10);  // Derived name hides Base overload set

    obj.Base::show();    // explicitly calls base version
    obj.Base::show(10);  // explicitly calls base overload
}
```

### Two ways to access the base function

1. Qualify the call:

```cpp
obj.Base::show();
```

2. Bring the base overload set into the derived scope with a `using` declaration (next section).

**Remember:** Function hiding is a name-lookup rule. It is different from virtual-function overriding, which is about runtime polymorphic dispatch.

---

## 9. `using` declarations

A `using` declaration can make base-class functions with a given name visible in the derived class's scope.

```cpp
#include <iostream>

class Base
{
public:
    void show()
    {
        std::cout << "Base show()\n";
    }

    void show(int value)
    {
        std::cout << "Base show(int): " << value << '\n';
    }
};

class Derived : public Base
{
public:
    using Base::show; // bring Base's show overloads into this scope

    void show(double value)
    {
        std::cout << "Derived show(double): " << value << '\n';
    }
};

int main()
{
    Derived obj;

    obj.show();       // Base::show()
    obj.show(10);     // Base::show(int)
    obj.show(3.14);   // Derived::show(double)
}
```

### What does `using Base::show;` do?

- It makes the base class's `show` overloads visible in the derived class's scope.
- It does not copy or reimplement those functions.
- The derived class can still declare its own overload.
- Access rules still apply; a `using` declaration does not grant access to a private base member.

---

## 10. Inheritance versus composition

Both techniques help reuse functionality, but they model different relationships.

### Inheritance — IS-A

```text
          Employee
              |
          Developer

A Developer IS AN Employee
```

```cpp
class Employee
{
public:
    void login() {}
};

class Developer : public Employee
{
public:
    void writeCode() {}
};
```

### Composition — HAS-A

```text
       Car
        |
      HAS-A
        |
      Engine

A Car HAS AN Engine
```

```cpp
class Engine
{
public:
    void start() {}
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
```

### Comparison

| Inheritance | Composition |
|---|---|
| Models an IS-A relationship | Models a HAS-A relationship |
| Derived class inherits an interface and implementation | One class contains or owns another object |
| Creates a class hierarchy | Combines objects as building blocks |
| Useful for genuine substitutability | Useful when a component is part of another object |

**Rule of thumb:** If a `Developer` can genuinely be treated as an `Employee`, inheritance may fit. A `Car` is not an `Engine`; it has an `Engine`, so composition is the natural model.

---

## 11. Common mistakes and good practices

1. **Forgetting to initialize a base class:** If the base has no default constructor, explicitly call an available base constructor in the derived initializer list.
2. **Trying to access private base data directly:** Use the base class's public/protected functions, or redesign access intentionally.
3. **Confusing protected inheritance with protected members:** `protected` inheritance changes how inherited public/protected members are exposed; a `protected` member is an access level declared inside a class.
4. **Assuming a derived overload automatically preserves base overloads:** Same-name declarations can hide the base overload set. Use `using Base::functionName;` when appropriate.
5. **Confusing hiding with overriding:** Hiding is name lookup; overriding requires a virtual base function with a matching virtual function signature.
6. **Using inheritance only to reuse code:** First check whether the relationship is genuinely IS-A. Composition may be cleaner.
7. **Forgetting a virtual base destructor:** Use one when polymorphic deletion through a base pointer is supported.
8. **Relying on initializer-list visual order:** Actual member initialization follows declaration order.

---

## 12. Quick revision sheet

| Topic | Remember |
|---|---|
| Inheritance | A derived class inherits accessible base-class members |
| Base class | Existing class being inherited from |
| Derived class | New class that inherits |
| Public inheritance | Base public stays public; base protected stays protected |
| Protected member | Accessible inside the class and derived-class member functions |
| Protected inheritance | Base public and protected become protected in the derived class |
| Base initialization | Use `: Base(arguments)` |
| Construction | Base before derived |
| Destruction | Derived before base |
| Function hiding | Same-name derived declaration hides base overloads in lookup |
| `using` declaration | Makes a base overload set visible in derived scope |
| Inheritance | IS-A |
| Composition | HAS-A |

### Syntax at a glance

```cpp
class Derived : public Base { };
class Derived : protected Base { };
class Derived : private Base { };

Derived() : Base(arguments) { }

using Base::functionName;
```

---

## 13. Interview questions and detailed answers

### Beginner-level questions

**Q1. What is inheritance in C++?**

Inheritance is an OOP feature in which a derived class acquires accessible members of a base class. It supports code reuse and models an IS-A relationship. For example, `Developer` can inherit from `Employee`.

**Q2. What are a base class and a derived class?**

The base class is the class being inherited from. The derived class is the class that inherits from it. In `class Developer : public Employee`, `Employee` is the base and `Developer` is the derived class.

**Q3. Why do we use inheritance?**

To represent genuine type relationships, reuse common behaviour, and extend a common interface with specialised behaviour. It can reduce duplication, but should not be used when composition is a better model.

**Q4. What is the syntax for public inheritance?**

```cpp
class Derived : public Base
{
};
```

**Q5. Does a derived class inherit private members?**

The base-class part of the object still contains its private state, but derived-class code cannot access those private members directly. The base class can provide public or protected functions to work with that state.

**Q6. What is the difference between public and protected members?**

Public members are accessible to outside code through an object, subject to the object's type and other rules. Protected members are accessible within the declaring class and derived-class member functions, but not directly from ordinary outside code.

### Intermediate-level questions

**Q7. What happens to access levels in public inheritance?**

Base `public` remains `public`; base `protected` remains `protected`; base `private` is not directly accessible in the derived class.

**Q8. What is protected inheritance?**

It is inheritance written as `class Derived : protected Base`. The base's public and protected members become protected when accessed through the derived class. The derived class can use them internally, but outside code cannot access them as public inherited members.

**Q9. What is the difference between a protected member and protected inheritance?**

A protected member is an access specifier for a member declared inside a class. Protected inheritance is an access mode written after the colon in the derived-class declaration. One controls access to a member; the other changes the accessibility of inherited members.

**Q10. How do you initialize a base class constructor?**

Use the derived class's member-initializer list:

```cpp
Derived() : Base(10)
{
}
```

The base subobject is initialized before the derived constructor body executes.

**Q11. What if the base class has only a parameterized constructor?**

The derived class must initialize it explicitly with suitable arguments. Otherwise, the compiler attempts to find a default constructor and compilation fails if none is available.

**Q12. What is the order of constructor calls in inheritance?**

The base constructor runs before the derived constructor. For a chain `A -> B -> C`, construction is `A`, then `B`, then `C`.

**Q13. What is the order of destructor calls?**

The reverse of construction. For `A -> B -> C`, destruction is `C`, then `B`, then `A`.

**Q14. What is function hiding?**

When a derived class declares a function with the same name as a base-class function, the base functions with that name are hidden during ordinary lookup in the derived scope, even if their parameter lists differ.

**Q15. How can you call a hidden base-class function?**

Use a qualified call:

```cpp
object.Base::show();
```

Or bring the base overloads into scope with:

```cpp
using Base::show;
```

**Q16. What is the purpose of a `using` declaration in inheritance?**

It makes a base-class member or overload set visible in the derived class's scope. It is commonly used to prevent a derived same-name declaration from hiding all base overloads.

### Advanced-level questions

**Q17. Is function hiding the same as function overriding?**

No. Hiding is a name-lookup effect caused by a same-name declaration in the derived class. Overriding occurs when a derived class provides a matching implementation for a virtual base-class function. Overriding enables runtime polymorphism through base pointers or references.

**Q18. What is the difference between inheritance and composition?**

Inheritance models IS-A: a `Developer` is an `Employee`. Composition models HAS-A: a `Car` has an `Engine`. Prefer composition when the relationship is about using or owning a component rather than being a specialised form of another type.

**Q19. Why should a polymorphic base class have a virtual destructor?**

If a derived object is deleted through a base-class pointer, a virtual base destructor ensures the derived destructor runs before the base destructor. Without it, that deletion has undefined behaviour.

**Q20. Can a derived class access private members of its base class?**

Not directly. The private members remain part of the base subobject, but derived-class member functions cannot name or access them directly. The base can expose controlled access through functions.

**Q21. In what order are data members initialized?**

After base classes are initialized, non-static data members are initialized in the order they are declared in the class, regardless of their order in the member-initializer list. Destruction happens in reverse order.

**Q22. Why might composition be preferred over inheritance?**

Composition avoids unnecessary class hierarchies and tight coupling. It lets a class delegate work to components and change those components more flexibly. Use inheritance when substitutability and a genuine IS-A relationship make sense.

**Q23. What is the diamond problem?**

It can occur in multiple inheritance when two intermediate classes inherit from the same base and a final class inherits from both. The final class may contain two separate base subobjects, creating ambiguity. C++ virtual inheritance can make the shared base a single virtual base subobject.

```text
       A
      / \
     B   C
      \ /
       D
```

**Q24. What is virtual inheritance?**

Virtual inheritance is a way to share a common base subobject in a diamond-shaped multiple-inheritance hierarchy.

```cpp
class A { };

class B : virtual public A { };
class C : virtual public A { };

class D : public B, public C { };
```

`D` contains one shared virtual `A` base subobject.

**Q25. Can constructors be virtual?**

No. Constructors cannot be virtual because an object is not yet fully constructed when its constructor is running. Destructors can be virtual.

**Q26. Are constructors inherited automatically?**

Not in the ordinary sense of member functions. C++ provides inherited-constructor syntax using a `using Base::Base;` declaration, but constructors have special rules and the derived class may still need its own constructors.

**Q27. Can a derived class change the access level of an inherited public member?**

A `using` declaration can redeclare an accessible base member in the derived class with a different access section, for example placing `using Base::show;` under `private:`. This affects access through the derived class; it does not change the original member's access in the base class.

**Q28. What does `final` mean in inheritance?**

A class declared `final` cannot be used as a base class. A virtual function declared `final` cannot be overridden further in a derived class.

```cpp
class Base final { };
// class Derived : public Base { }; // ERROR
```

---

## Final checklist

Before considering this module complete, make sure you can:

- [ ] Explain base and derived classes.
- [ ] Write public inheritance syntax.
- [ ] Explain `public`, `protected`, and `private` access.
- [ ] Explain protected inheritance with an example.
- [ ] Initialize a base class using an initializer list.
- [ ] Predict constructor and destructor order.
- [ ] Explain function hiding and resolve it.
- [ ] Use `using Base::functionName;`.
- [ ] Decide between inheritance and composition.
- [ ] Explain virtual destructors and the diamond problem at a high level.

**Practice completed in this module:** `Employee -> Developer / Tester / Manager` and `Account -> SavingsAccount / CurrentAccount / FixedDepositAccount`.

> **Core takeaway:** Inheritance should express a meaningful IS-A relationship. Understand access, initialization, and object lifetime before building larger class hierarchies.
