# Module O5: Composition and Object Relationships

> **Part A — Practical Object-Oriented Programming**  
> Detailed learning notes with explanations, diagrams, C++ examples, common mistakes, revision points, and interview questions.

## Learning goals

By the end of this module, you should be able to:

- Explain association, aggregation, composition, and dependency.
- Identify the owner of an object and describe its lifetime.
- Choose between value, pointer, and reference members.
- Decide when composition is better than inheritance.
- Use forward declarations safely in multi-file C++ programs.

## Module map

![Overview of the four object relationships](images/01_relationships_overview.png)

---

# 1. Association

## 1.1 Definition

**Association is a general relationship in which objects of two classes communicate or interact.** The relationship alone does not say that either object owns the other.

Think of a doctor and a patient:

- A doctor treats a patient.
- A patient visits a doctor.
- A doctor can exist without that particular patient.
- A patient can exist without that particular doctor.

They interact, but each has an independent lifetime.

## 1.2 C++ example

```cpp
#include <iostream>

class Doctor
{
public:
    void treat()
    {
        std::cout << "Doctor is treating the patient.\\n";
    }
};

class Patient
{
public:
    void visitDoctor(Doctor& doctor)
    {
        doctor.treat();
        std::cout << "Patient visited the doctor.\\n";
    }
};

int main()
{
    Doctor doctor;
    Patient patient;

    patient.visitDoctor(doctor);
}
```

### Understand the important line

```cpp
void visitDoctor(Doctor& doctor)
```

`Doctor&` is a reference parameter. The function receives access to an already-existing `Doctor` object.

- `Patient` does not create the `Doctor`.
- `Patient` does not destroy the `Doctor`.
- The function simply uses the object.

The reference is borrowed access, not ownership.

## 1.3 When is association useful?

Use an association when objects need to communicate, but there is no whole–part ownership relationship.

Examples:

- Doctor and Patient
- Customer and SupportAgent
- Player and Coach
- User and ChatRoom

## 1.4 Key points

- Association is the broad, general relationship.
- Objects can have independent lifetimes.
- Association can be represented by parameters, references, pointers, or member links.
- The exact representation depends on how long the relationship must last.

---

# 2. Aggregation

## 2.1 Definition

**Aggregation is a whole–part relationship in which the whole refers to or groups parts that can exist independently of it.**

Example: a Department has Teachers.

- A department groups teachers.
- A teacher can exist before the department relationship is created.
- A teacher can continue to exist after a department is removed.
- The department does not control the teacher's lifetime in this design.

Aggregation is a specialized form of association.

## 2.2 C++ example: non-owning pointer

```cpp
#include <iostream>

class Teacher
{
public:
    void teach()
    {
        std::cout << "Teacher is teaching.\\n";
    }
};

class Department
{
private:
    Teacher* teacher; // Non-owning pointer

public:
    explicit Department(Teacher* t)
        : teacher(t)
    {
    }

    void conductClass() const
    {
        if (teacher != nullptr)
        {
            teacher->teach();
        }
    }
};

int main()
{
    Teacher teacher;                 // Teacher is created first.

    {
        Department department(&teacher);
        department.conductClass();
    }                                // Department is destroyed.

    teacher.teach();                 // Teacher is still alive.
}
```

### What happens?

1. `teacher` is created in `main`.
2. Its address is passed to `Department`.
3. `Department` stores that address.
4. `Department` uses the teacher.
5. `Department` is destroyed at the end of the inner block.
6. `Teacher` remains alive until the end of `main`.

**Important:** This example uses a non-owning pointer. The pointer does not delete the teacher. The program must ensure the teacher outlives every use of the department's pointer.

## 2.3 Aggregation is about design, not just pointer syntax

A pointer does not automatically make a relationship aggregation. A pointer could represent ownership too, if the class is designed to own and delete the pointed-to object.

Likewise, aggregation can be represented in different ways. The important idea is independent lifetime and non-ownership.

## 2.4 When is aggregation useful?

- A team groups players who can exist independently.
- A department groups teachers.
- A playlist refers to songs that are stored elsewhere.
- A project refers to employees managed by another system.

---

# 3. Composition

## 3.1 Definition

**Composition is a strong whole–part relationship in which the whole owns its parts and controls their lifetime.**

Example: a `Car` contains an `Engine` as a value member.

- The engine is part of the car object in this design.
- The engine is constructed as part of the car.
- When the car is destroyed, its engine member is destroyed automatically.

![Car and Engine composition relationship](images/02_composition_lifetime.png)

## 3.2 C++ example

```cpp
#include <iostream>

class Engine
{
public:
    Engine()
    {
        std::cout << "Engine constructed\\n";
    }

    ~Engine()
    {
        std::cout << "Engine destroyed\\n";
    }

    void start() const
    {
        std::cout << "Engine started\\n";
    }
};

class Car
{
private:
    Engine engine; // Car owns this Engine subobject.

public:
    Car()
    {
        std::cout << "Car constructed\\n";
    }

    ~Car()
    {
        std::cout << "Car destroyed\\n";
    }

    void startCar() const
    {
        engine.start();
    }
};

int main()
{
    {
        Car car;
        car.startCar();
    }
}
```

Output:

```text
Engine constructed
Car constructed
Engine started
Car destroyed
Engine destroyed
```

## 3.3 Why does this order happen?

### Construction order

1. Base-class subobjects are constructed first, if any.
2. Data members are constructed in the order they are declared in the class.
3. The constructor body executes.

So `Engine` is constructed before the body of `Car`'s constructor.

### Destruction order

Destruction happens in reverse order:

1. The destructor body of `Car` executes.
2. Members are destroyed in reverse declaration order.
3. Base-class subobjects are destroyed afterward.

That is why `Engine` is destroyed after the `Car` destructor body.

## 3.4 Why is composition useful?

- It makes ownership clear.
- It avoids manual `new` and `delete` for ordinary member objects.
- It allows a class to be built from smaller reusable components.
- It makes object lifetime easier to reason about.

Examples:

- Car has an Engine.
- Computer has a Motherboard.
- House has Rooms.
- Order has OrderItems.

These are design examples; the exact ownership rule should match the application's requirements.

---

# 4. Dependency

## 4.1 Definition

**Dependency means one class uses another class to perform a task.** The use is often temporary, such as during a member-function call.

Example: an employee uses a printer to print a document.

- Employee needs access to Printer for printing.
- Employee does not necessarily own Printer.
- The printer is passed into the operation.

## 4.2 C++ example

```cpp
#include <iostream>

class Printer
{
public:
    void print() const
    {
        std::cout << "Printing document\\n";
    }
};

class Employee
{
public:
    void printDocument(const Printer& printer) const
    {
        printer.print();
    }
};

int main()
{
    Printer printer;
    Employee employee;

    employee.printDocument(printer);
}
```

### Understand this line

```cpp
void printDocument(const Printer& printer) const
```

- `const Printer&` borrows an existing printer.
- `const` means this function cannot modify the printer through this reference.
- The parameter is used for the duration of the call.
- Employee does not store or own the printer.

## 4.3 Association versus dependency

| Association | Dependency |
|---|---|
| General relationship between objects | One class relies on another for a task |
| Can be long-lived | Often temporary |
| May be stored as a member | Often appears as a function parameter or local variable |

A dependency can be one way an association appears in code. These terms describe design relationships, not rigid C++ syntax rules.

---

# 5. Ownership

## 5.1 What is ownership?

Ownership answers:

1. Who is responsible for the object's lifetime?
2. Who is responsible for releasing its resources?
3. Can another object merely use it without owning it?

A class can own an object, borrow it, or share ownership with other objects.

## 5.2 Owning a value member

```cpp
class Engine
{
};

class Car
{
private:
    Engine engine;
};
```

`Car` directly contains an `Engine` subobject. The compiler automatically manages its construction and destruction as part of the `Car` object's lifetime.

## 5.3 Non-owning pointer

```cpp
class Teacher
{
};

class Department
{
private:
    Teacher* teacher; // Borrowed; does not delete it.
};
```

A pointer stores an address. It does not tell us whether the class owns the object.

If the pointed-to object is destroyed first, the pointer becomes dangling. Do not dereference it afterward.

## 5.4 Ownership questions to ask during design

For every relationship, ask:

- Who creates the object?
- Who owns it?
- Who is allowed to use it?
- Can it be absent?
- Who destroys it?
- Must it outlive another object?

These questions prevent dangling pointers, double deletion, and unclear lifetime rules.

---

# 6. Value, pointer, and reference members

These are three common ways to represent another object in a class.

![Value, pointer, and reference member comparison](images/03_value_pointer_reference.png)

## 6.1 Value member

```cpp
class Engine
{
};

class Car
{
private:
    Engine engine;
};
```

Meaning:

- The `Engine` object is directly contained inside `Car`.
- It is constructed automatically with `Car`.
- It is destroyed automatically with `Car`.
- It cannot be absent.

Use a value member when the object is a required part owned by the containing object.

## 6.2 Pointer member

```cpp
class Teacher
{
};

class Department
{
private:
    Teacher* teacher = nullptr;
};
```

Meaning:

- Stores an address.
- Can be `nullptr`.
- Can be changed to point somewhere else.
- Does not automatically own the pointed-to object.

Use a pointer when the relationship may be optional or reseatable. Clearly document whether it owns or borrows the object.

## 6.3 Reference member

```cpp
class Teacher
{
};

class Student
{
private:
    Teacher& teacher;

public:
    explicit Student(Teacher& t)
        : teacher(t)
    {
    }
};
```

Meaning:

- Must be initialized when the `Student` is constructed.
- Cannot be null.
- Cannot be reseated to refer to a different teacher.
- Does not own the teacher.
- The referred-to teacher must remain alive while the student uses it.

## 6.4 Comparison

| Feature | Value member | Pointer member | Reference member |
|---|---|---|---|
| Represents | Direct object | Address | Alias |
| Can be null? | No | Yes | No |
| Can be reseated? | Assignment changes value, not identity | Yes | No |
| Owns automatically? | Yes, its subobject lifetime is managed by owner | No | No |
| Requires initialization? | Default/member initialization | Can be initialized to `nullptr` | Yes |
| Typical use | Required owned part | Optional or reseatable link | Required borrowed object |

### Common mistake

Do not assume:

```cpp
Teacher* teacher;
```

means the class owns the teacher.

The pointer's ownership policy must be designed separately.

---

# 7. Composition versus inheritance

![Composition and inheritance comparison](images/04_composition_vs_inheritance.png)

## 7.1 Composition: HAS-A

A car **has an** engine.

```cpp
class Engine
{
public:
    void start() const
    {
        std::cout << "Engine started\\n";
    }
};

class Car
{
private:
    Engine engine;

public:
    void startCar() const
    {
        engine.start();
    }
};
```

`Car` contains an `Engine` object and delegates engine work to it.

## 7.2 Inheritance: IS-A

A dog **is an** animal.

```cpp
class Animal
{
public:
    void eat() const
    {
        std::cout << "Animal is eating\\n";
    }
};

class Dog : public Animal
{
public:
    void bark() const
    {
        std::cout << "Dog is barking\\n";
    }
};
```

`Dog` is a specialized `Animal` and inherits its accessible interface.

## 7.3 Comparison

| Composition | Inheritance |
|---|---|
| HAS-A | IS-A |
| Contains another object | Derives from a base class |
| Builds behavior from components | Specializes a base type |
| Components can often be replaced | Base relationship is fixed in the type |
| Often reduces coupling | Can create tighter coupling |

## 7.4 When should you choose each?

Choose composition when:
- One object contains another.
- You want to reuse behavior without claiming a subtype relationship.
- You want components to be replaceable.
- The relationship is naturally HAS-A.

Choose inheritance when:
- The derived class genuinely is a kind of base class.
- A derived object can be used where a base object is expected.
- The base class is designed to support extension.

**Rule of thumb:** Prefer composition over inheritance when there is no genuine IS-A relationship.

---

# 8. Forward declarations

## 8.1 Definition

A forward declaration tells the compiler that a class name exists, without giving its complete definition.

```cpp
class Engine;
```

This is useful when a header only needs to mention a class through a pointer or reference.

## 8.2 Why use forward declarations?

They can:
- Reduce unnecessary header inclusions.
- Reduce compilation dependencies.
- Help prevent circular include problems.
- Keep public headers smaller.

## 8.3 Complete multi-file example

### Engine.h

```cpp
#pragma once

class Engine
{
public:
    void start() const;
};
```

### Engine.cpp

```cpp
#include "Engine.h"
#include <iostream>

void Engine::start() const
{
    std::cout << "Engine started\\n";
}
```

### Car.h

```cpp
#pragma once

class Engine; // Forward declaration.

class Car
{
private:
    Engine* engine; // Pointer declaration is allowed.

public:
    explicit Car(Engine* e);
    void startCar() const;
};
```

### Car.cpp

```cpp
#include "Car.h"
#include "Engine.h"

Car::Car(Engine* e)
    : engine(e)
{
}

void Car::startCar() const
{
    if (engine != nullptr)
    {
        engine->start();
    }
}
```

### main.cpp

```cpp
#include "Car.h"
#include "Engine.h"

int main()
{
    Engine engine;
    Car car(&engine);

    car.startCar();
}
```

### Compile using MSYS2 UCRT64 / PowerShell

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp Car.cpp Engine.cpp -o app
.\app
```

Output:

```text
Engine started
```

## 8.4 What can a forward declaration do?

With only:

```cpp
class Engine;
```

You can declare:

```cpp
Engine* ptr;
Engine& ref = existingEngine;
void useEngine(Engine& engine);
```

You cannot use the incomplete type where its full size or members are required:

```cpp
Engine engine;          // Needs complete definition.
engine.start();         // Needs complete definition.
sizeof(Engine);         // Needs complete definition.
```

Include `Engine.h` in the source file before using its members or creating a complete object.

## 8.5 Important destructor note

If a class owns an incomplete type through `std::unique_ptr<Engine>`, its destructor is generally defined out of line in a `.cpp` file that includes `Engine.h`. This is a common PImpl technique and will be covered more deeply later.

---

# 9. Common mistakes to avoid

1. **Assuming every pointer owns its object.** A pointer only stores an address.
2. **Deleting a borrowed object.** Never delete an object you do not own.
3. **Using a dangling pointer.** The pointed-to object must still be alive.
4. **Using a reference after its object is destroyed.** References do not extend ordinary object lifetimes automatically.
5. **Confusing aggregation and composition.** Focus on ownership and lifetime, not just whether a pointer or value is used.
6. **Using inheritance for every reuse problem.** Reuse alone does not establish an IS-A relationship.
7. **Using an incomplete type as a complete object.** Include its definition when needed.
8. **Forgetting member construction order.** Members are constructed in declaration order, not initializer-list order.

---

# 10. Interview questions and answers

## Fundamentals

**Q1. What is association?**

Association is a relationship in which objects of different classes interact without the relationship itself implying ownership.

**Q2. What is aggregation?**

Aggregation is a whole–part relationship where the parts can exist independently of the whole.

**Q3. What is composition?**

Composition is a strong ownership relationship where the owner's lifetime controls the lifetime of its parts.

**Q4. What is dependency?**

Dependency occurs when one class uses another class to perform a task, often temporarily.

## Ownership and lifetime

**Q5. Does a raw pointer indicate ownership?**

No. It stores an address. Ownership must be established by the design.

**Q6. What happens to a value member when its owner is destroyed?**

The value member's destructor is automatically called.

**Q7. Can a reference member be null?**

No. A reference must be initialized to refer to an object.

**Q8. What is a dangling pointer?**

A pointer that refers to an object whose lifetime has ended or whose storage is no longer valid.

## Design

**Q9. What is the difference between HAS-A and IS-A?**

HAS-A generally describes composition or containment. IS-A describes inheritance and specialization.

**Q10. Why prefer composition over inheritance?**

Composition allows behavior to be assembled from components without creating an unnecessary subtype relationship.

**Q11. Can aggregation be implemented using a pointer?**

Yes, a non-owning pointer is one possible implementation. The essential idea is independent lifetimes.

**Q12. Can a reference member be changed to refer to another object?**

No. A reference cannot be reseated after initialization.

## Forward declarations

**Q13. What is a forward declaration?**

A declaration that introduces a class name without providing its full definition.

**Q14. Why use forward declarations?**

To reduce header dependencies and compilation work.

**Q15. Can we call a member function through a pointer using only a forward declaration?**

No. The complete class definition must be visible where the member is accessed.

---

# 11. Final revision sheet

| Topic | One-line memory trick |
|---|---|
| Association | Objects interact |
| Aggregation | Whole groups independent parts |
| Composition | Whole owns parts |
| Dependency | One class temporarily uses another |
| Ownership | Responsibility for lifetime |
| Value member | Directly contained object |
| Pointer member | Address; may be null |
| Reference member | Required alias |
| Composition | HAS-A |
| Inheritance | IS-A |
| Forward declaration | Class name known, definition later |

## Before moving to the next module, make sure you can:

- Explain all four relationships without memorizing.
- Write one small program for each relationship.
- Explain why a pointer is not automatically an owner.
- Compare value, pointer, and reference members.
- Identify HAS-A and IS-A relationships.
- Split two related classes into `.h` and `.cpp` files using a forward declaration.

**End of Module O5 Notes.**
