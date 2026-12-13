
# MODULE R3 — LVALUES, RVALUES AND REFERENCES

## Learning Objectives

By completing this module, you should understand:

1. Lvalues
2. Rvalues
3. Lvalue References (`T&`)
4. Const Lvalue References (`const T&`)
5. Rvalue References (`T&&`)
6. Temporary Objects
7. Reference Binding
8. Lifetime Extension
9. Named Rvalue References
10. `std::move`

---

# 1. LVALUES

## 1.1 What is an Lvalue?

An Lvalue is an expression that identifies a particular object or function.

A simple way to understand it:

**An Lvalue refers to an existing object that has an identity.**

Example:

```cpp
int number = 10;

number; // Lvalue
```

Here, `number` identifies the actual integer object.

## 1.2 Examples of Lvalues

```cpp
int a = 10;
int b = 20;

a;          // Lvalue
b;          // Lvalue

a = b;      // Lvalue expression
(a = b) = 50;

int* ptr = &a;

*ptr;       // Lvalue
a;          // Lvalue
```

Why is `(a = b) = 50` valid?

Because built-in assignment returns a reference to the left operand.

Therefore:

```cpp
(a = b) = 50;
```

First, `a` gets the value of `b`.

Then, 50 is assigned to `a`.

## 1.3 Lvalue Does Not Mean Modifiable

```cpp
const int value = 100;

value; // Lvalue
```

Even though `value` is an Lvalue, we cannot modify it.

Lvalue-ness and modifiability are different concepts.

## 1.4 Function Returning Lvalue Reference

```cpp
int& getNumber(int& value)
{
    return value;
}

int main()
{
    int number = 10;

    getNumber(number) = 100;

    // number becomes 100
}
```

The function returns an Lvalue reference, so its call expression is an Lvalue.

Never return a reference to a local variable that will be destroyed.

## 1.5 UML-Style Diagram

```text
       +------------------+
       | int number = 10  |
       +------------------+
                ^
                |
        Lvalue expression
             number
                |
                v
       +------------------+
       | Existing Object  |
       +------------------+
```

## 1.6 Key Points

- Named variable expressions are Lvalues.
- Lvalues identify objects.
- Lvalues can be modifiable or const.
- Pointer dereferencing produces an Lvalue.
- Built-in assignment expressions are Lvalues.

---

# 2. RVALUES

## 2.1 What is an Rvalue?

An Rvalue is an expression that is not an Lvalue.

Rvalues commonly represent temporary results or values that can be consumed.

Examples:

```cpp
10;         // Prvalue

20 + 30;    // Prvalue

int a = 10;
int b = 20;

a + b;      // Prvalue
```

## 2.2 Pre-Increment vs Post-Increment

```cpp
int number = 10;

++number; // Lvalue
number++; // Prvalue
```

### Pre-Increment

```cpp
++number;
```

- Increments the original object.
- Returns a reference to the original object.
- Therefore, it is an Lvalue.

```cpp
++number = 100; // Valid for built-in int
```

### Post-Increment

```cpp
number++;
```

- Produces the old value.
- Increments the original object.
- Returns the old value as a separate value.
- Therefore, it is a Prvalue.

```cpp
// number++ = 100; // Invalid for built-in int
```

## 2.3 Types of Rvalues

Rvalues are divided into two categories:

### A. Prvalue — Pure Rvalue

A Prvalue produces a value or initializes an object.

Examples:

```cpp
10;
20 + 30;

int getNumber()
{
    return 100;
}

getNumber();
```

Think of Prvalue as:

**A value is being produced.**

### B. Xvalue — Expiring Value

An Xvalue identifies an existing object that can be treated as expiring.

Example:

```cpp
#include <utility>

int number = 100;

std::move(number); // Xvalue
```

Think of Xvalue as:

**An existing object is being treated as eligible for moving from.**

## 2.4 Diagram

```text
             EXPRESSIONS
                  |
          +-------+-------+
          |               |
        LVALUE          RVALUE
                          |
                 +--------+--------+
                 |                 |
              PRVALUE            XVALUE
                 |                 |
           Produces a value   Identifies an existing
                              expiring object

              100             std::move(number)
              a + b
```

## 2.5 Key Points

- Rvalue includes Prvalue and Xvalue.
- `100` is a Prvalue.
- `a + b` is a Prvalue.
- `std::move(number)` is an Xvalue.
- Not every Rvalue represents a newly created temporary.

---

# 3. LVALUE REFERENCES (T&)

## 3.1 What is a Reference?

A reference is another name for an existing object.

It is also called an alias.

Example:

```cpp
int number = 10;

int& ref = number;
```

Now both `number` and `ref` refer to the same object.

## 3.2 Reference Rules

1. A reference must be initialized.
2. A non-const Lvalue reference binds to a compatible Lvalue.
3. It cannot bind directly to an Rvalue.
4. A reference cannot be reseated after initialization.
5. Assigning through a reference changes the original object.

## 3.3 Example

```cpp
int first = 10;
int second = 20;

int& ref = first;

ref = second;
```

Important:

`ref = second` does not change the reference to point to `second`.

It copies the value of `second` into `first`.

Now:

```text
first = 20
second = 20
ref refers to first
```

## 3.4 Invalid Examples

```cpp
// int& ref;       // Error: not initialized

// int& ref = 100; // Error: cannot bind non-const
                   // lvalue reference to an rvalue
```

## 3.5 Function Example

```cpp
#include <iostream>

void increase(int& value)
{
    value++;
}

int main()
{
    int number = 10;

    increase(number);

    std::cout << number; // 11
}
```

The function modifies the original object without copying it.

## 3.6 Reference vs Pointer

```text
REFERENCE                     POINTER
----------                    ----------

int& ref = number;            int* ptr = &number;

Alias of an object            Stores an address

Use: ref                      Use: *ptr

Cannot be reseated             Can point elsewhere

Must be initialized            Can be nullptr
```

## 3.7 Diagram

```text
+------------------+
| int number = 10  |
+------------------+
          ^
          |
          |
+------------------+
| int& ref         |
| Alias of number  |
+------------------+

Both refer to the same object.
```

## 3.8 Key Points

- Reference is an alias.
- `ref = 100` changes the referred object.
- Non-const `T&` binds to Lvalues.
- References must be initialized.

---

# 4. CONST LVALUE REFERENCES (const T&)

## 4.1 What is a Const Lvalue Reference?

A const Lvalue reference allows us to access an object without modifying it through that reference.

Example:

```cpp
int number = 100;

const int& ref = number;
```

This is valid.

But:

```cpp
// ref = 200; // Error
```

Because modification through `ref` is not allowed.

However:

```cpp
number = 200; // Valid
```

The original object is not const.

Only access through `ref` is read-only.

## 4.2 Const Reference Can Bind to Lvalues

```cpp
int number = 100;

const int& ref = number;
```

## 4.3 Const Reference Can Bind to Rvalues

```cpp
const int& ref = 100;
```

This is valid.

C++ creates a temporary integer and extends its lifetime because of this direct local reference binding.

## 4.4 Function Example

```cpp
#include <iostream>
#include <string>

void displayName(const std::string& name)
{
    std::cout << name;
}

int main()
{
    std::string employee = "Bharath";

    displayName(employee);
    displayName("John");
}
```

Advantages:

- Avoids copying the string.
- Allows reading the object.
- Prevents modification through the parameter.
- Can accept temporary arguments.

## 4.5 Diagram

```text
       +------------------+
       | int number = 100 |
       +------------------+
                ^
                |
                |
        +----------------+
        | const int& ref |
        +----------------+
                |
                v
         Read-only access

ref = 200;    // Not allowed
number = 200; // Allowed
```

## 4.6 Key Points

- `const T&` can bind to Lvalues and Rvalues.
- It prevents modification through that reference.
- It avoids unnecessary copying.
- Commonly used for read-only function parameters.

---

# 5. RVALUE REFERENCES (T&&)

## 5.1 What is an Rvalue Reference?

An Rvalue reference is declared using `&&`.

It can bind to compatible Rvalues.

Example:

```cpp
int&& ref = 100;
```

Here, `ref` is an Rvalue reference.

## 5.2 Rvalue Reference Can Modify the Object

```cpp
int&& ref = 100;

ref = 200;
```

This is valid.

The reference can modify the temporary object it refers to.

## 5.3 Rvalue Reference Cannot Directly Bind to a Named Lvalue

```cpp
int number = 100;

// int&& ref = number; // Error
```

Why?

Because `number` is a named variable, and its expression is an Lvalue.

But:

```cpp
#include <utility>

int number = 100;

int&& ref = std::move(number);
```

This is valid because `std::move(number)` is an Xvalue.

## 5.4 Why Were Rvalue References Introduced?

Rvalue references enable move semantics.

They allow classes to transfer resources instead of always copying them.

Example:

```cpp
class Employee
{
public:
    Employee(Employee&& other)
    {
        // Move constructor
    }
};
```

## 5.5 Reference Binding Table

| Reference | Lvalue | Prvalue | Xvalue |
|---|---|---|---|
| `T&` | Yes | No | No |
| `const T&` | Yes | Yes | Yes |
| `T&&` | No | Yes | Yes |

## 5.6 Diagram

```text
            Rvalue Reference
                   |
                  T&&
                   |
          +--------+--------+
          |                 |
        Prvalue           Xvalue
          |                 |
       int&& a=10      int&& b=std::move(x)
```

## 5.7 Key Points

- `T&&` is an Rvalue reference.
- It binds to compatible Prvalues and Xvalues.
- It enables move semantics.
- A named Rvalue reference expression is an Lvalue.

---

# 6. TEMPORARY OBJECTS

## 6.1 What is a Temporary Object?

A temporary object is an object created during expression evaluation, usually without a lasting variable name.

Example:

```cpp
int result = 10 + 20;
```

Another example:

```cpp
#include <string>

std::string message = std::string("Hello");
```

The temporary string is used to initialize `message`.

## 6.2 Temporary Object in Function Calls

```cpp
#include <iostream>
#include <string>

void display(const std::string& value)
{
    std::cout << value;
}

int main()
{
    display(std::string("Hello"));
}
```

A temporary string is created and passed to the function.

## 6.3 When Are Temporary Objects Destroyed?

Normally, a temporary is destroyed at the end of the full-expression in which it was created.

A full-expression commonly ends at the semicolon.

Example:

```cpp
std::string result = std::string("Hello");

// The temporary used for initialization
// is normally destroyed by this point.
```

The object `result` itself remains alive.

## 6.4 Temporary Lifetime Extension

A temporary can have its lifetime extended by directly binding it to a local reference.

```cpp
const std::string& text = std::string("Hello");
```

The temporary remains alive until the lifetime of `text` ends.

This also works with a local Rvalue reference:

```cpp
std::string&& text = std::string("Hello");
```

## 6.5 Diagram

```text
NORMAL TEMPORARY

Creation
   |
   v
+----------------+
| Temporary      |
| Object Alive   |
+----------------+
   |
   v
Semicolon
   |
   v
Destroyed


LIFETIME EXTENSION

Reference Initialization
   |
   v
+----------------------+
| Temporary Object     |
| Remains Alive        |
+----------------------+
   |
   v
Reference Scope Ends
   |
   v
Destroyed
```

## 6.6 Key Points

- Temporary objects are usually unnamed.
- Many temporaries are destroyed at the end of a full-expression.
- Direct local reference binding can extend their lifetime.
- An Xvalue can refer to an existing object rather than a temporary.

---

# 7. REFERENCE BINDING

## 7.1 What is Reference Binding?

Reference binding means connecting a reference to an object or temporary.

Whether binding is allowed depends on:

- Reference type.
- Expression value category.
- Type compatibility.
- Const qualification.

## 7.2 Binding Rules

| Reference Type | Lvalue | Prvalue | Xvalue |
|---|---|---|---|
| `int&` | Yes | No | No |
| `const int&` | Yes | Yes | Yes |
| `int&&` | No | Yes | Yes |

## 7.3 Example

```cpp
#include <utility>

int number = 10;

int& first = number;

const int& second = number;

const int& third = 100;

int&& fourth = 200;

int&& fifth = std::move(number);
```

All declarations above are valid.

## 7.4 Function Overloading Example

```cpp
#include <iostream>
#include <utility>

void display(int& value)
{
    std::cout << "Lvalue\n";
}

void display(const int& value)
{
    std::cout << "Const Lvalue Reference\n";
}

void display(int&& value)
{
    std::cout << "Rvalue Reference\n";
}

int main()
{
    int number = 10;

    display(number);
    display(100);
    display(std::move(number));
}
```

Output:

```text
Lvalue
Rvalue Reference
Rvalue Reference
```

## 7.5 Why?

```cpp
display(number);
```

`number` is an Lvalue, so `int&` is the best match.

```cpp
display(100);
```

`100` is a Prvalue, so `int&&` is the best match.

```cpp
display(std::move(number));
```

`std::move(number)` is an Xvalue, so `int&&` is the best match.

## 7.6 Decision Diagram

```text
          Identify Expression
                  |
          +-------+-------+
          |       |       |
        Lvalue Prvalue Xvalue
          |       |       |
          v       v       v
         T&    const T&  const T&
       const T&  or T&&  or T&&
```

## 7.7 Key Points

- Identify the value category first.
- `T&` accepts compatible Lvalues.
- `const T&` accepts compatible Lvalues and Rvalues.
- `T&&` accepts compatible Prvalues and Xvalues.

---

# 8. LIFETIME EXTENSION

## 8.1 What is Object Lifetime?

Object lifetime is the period during which an object exists and can be safely used.

Using an object after its lifetime ends is dangerous.

This often happens with dangling references.

## 8.2 Direct Local Reference Binding

```cpp
#include <string>

int main()
{
    const std::string& first = std::string("Hello");

    std::string&& second = std::string("World");
}
```

Both temporary strings have their lifetimes extended to the lifetimes of their respective local references.

## 8.3 Invalid Reference Binding

```cpp
// std::string& text = std::string("Hello");
```

A non-const Lvalue reference cannot bind directly to a temporary.

## 8.4 Returning a Reference to a Local Object

```cpp
#include <string>

const std::string& getName()
{
    std::string name = "Bharath";

    return name;
}
```

This is dangerous.

Why?

1. `name` is created inside the function.
2. The function returns a reference to `name`.
3. The function ends.
4. `name` is destroyed.
5. The returned reference is dangling.

## 8.5 Returning a Reference to a Temporary

```cpp
const std::string& getName()
{
    return std::string("Hello");
}
```

This is also dangerous.

Returning a reference does not extend the lifetime of the temporary.

## 8.6 Reference Parameter Trap

```cpp
#include <string>

const std::string& identity(const std::string& value)
{
    return value;
}

int main()
{
    const std::string& result = identity(std::string("Hello"));

    // The temporary argument is destroyed at the end
    // of this full-expression (the semicolon).
    // result now dangles.
}
```

A temporary bound to a reference parameter survives only until the end of the full-expression containing the call.

## 8.7 Safe Alternative: Return by Value

```cpp
#include <string>

std::string getName()
{
    return "Bharath";
}

int main()
{
    std::string name = getName();
}
```

Returning by value is safe and modern C++ can optimize the return using copy elision.

## 8.8 Lifetime Diagram

```text
DIRECT LOCAL BINDING

Temporary Created
       |
       v
Reference Initialized
       |
       v
+-----------------------+
| Temporary Alive       |
| While Reference Lives |
+-----------------------+
       |
       v
Reference Scope Ends
       |
       v
Temporary Destroyed


FUNCTION PARAMETER

Temporary Argument Created
       |
       v
Function Called
       |
       v
Function Returns
       |
       v
Full-Expression Ends (;)
       |
       v
Temporary Destroyed
       |
       v
Returned Reference Dangles
```

## 8.9 Key Points

- Direct local reference binding can extend temporary lifetime.
- Returning a reference does not extend lifetime.
- Reference parameters do not extend a temporary beyond the full-expression containing the call.
- Never return references to local objects or short-lived temporaries.

---

# 9. NAMED RVALUE REFERENCES

## 9.1 The Most Important Rule

**A named Rvalue reference variable is an Lvalue expression when used by its name.**

Example:

```cpp
int&& ref = 100;
```

There are two separate concepts:

| Concept | Result |
|---|---|
| Declared type of `ref` | `int&&` |
| Expression `ref` | Lvalue |

This is extremely important in move semantics.

## 9.2 Example

```cpp
#include <iostream>
#include <utility>

void display(int& value)
{
    std::cout << "Lvalue\n";
}

void display(int&& value)
{
    std::cout << "Rvalue\n";
}

int main()
{
    int&& ref = 100;

    display(ref);

    display(std::move(ref));
}
```

Output:

```text
Lvalue
Rvalue
```

## 9.3 Why Does This Happen?

Because `ref` is a named variable.

Whenever we use a variable's name as an expression, it is an Lvalue.

The declaration `int&&` does not change that rule.

## 9.4 Diagram

```text
DECLARATION

int&& ref = 100;
     |
     v
Declared Type = int&&


USING THE NAME

ref
 |
 v
Lvalue Expression


USING std::move

std::move(ref)
       |
       v
Xvalue Expression
```

## 9.5 Why Is This Important?

Consider a move constructor:

```cpp
class Employee
{
public:

    Employee(Employee&& other)
    {
        // other is a named variable.

        // other itself is an Lvalue expression.
    }
};
```

To move a member from `other`, we generally write:

```cpp
std::move(other.member);
```

This casts the member expression to an Xvalue so its move operation can be considered.

## 9.6 Key Points

- `int&& ref = 100;` declares an Rvalue reference.
- `ref` is an Lvalue expression.
- `std::move(ref)` is an Xvalue.
- This rule is essential for understanding move constructors.

---

# 10. STD::MOVE

## 10.1 What is std::move?

`std::move` is a utility provided by the C++ standard library.

Header:

```cpp
#include <utility>
```

Its purpose is to cast an expression into an Rvalue-reference form, producing an Xvalue for ordinary object expressions.

**Important: std::move does not move resources by itself.**

It only allows the compiler to select a move operation if one is available.

## 10.2 Why Do We Need std::move?

Consider:

```cpp
#include <string>

int main()
{
    std::string name = "Bharath";

    std::string anotherName = name;
}
```

Here:

- `name` is an Lvalue.
- The copy constructor is selected.
- The string is copied.

Now:

```cpp
#include <string>
#include <utility>

int main()
{
    std::string name = "Bharath";

    std::string anotherName = std::move(name);
}
```

Here:

- `name` is an Lvalue.
- `std::move(name)` is an Xvalue.
- The move constructor can be selected.
- Resources can be transferred rather than copied.

## 10.3 Copy vs Move Diagram

```text
COPY

+------------------+
| Original Object  |
| Owns Data A      |
+------------------+
         |
         | Copy
         v
+------------------+
| New Object       |
| Owns Its Own Data|
+------------------+


MOVE (CONCEPTUAL)

+------------------+
| Original Object  |
| Owns Data A      |
+------------------+
         |
         | Move
         v
+------------------+
| Destination      |
| Owns Data A      |
+------------------+

Original object remains alive,
but is in a valid moved-from state.
```

## 10.4 What Happens to the Original Object?

After moving:

```cpp
std::string name = "Bharath";

std::string anotherName = std::move(name);
```

The original object `name` still exists.

For standard-library types, a moved-from object is generally valid but has an unspecified value unless the type documents a stronger guarantee.

You can safely assign a new value:

```cpp
name = "Hello";
```

Do not assume it must be empty.

## 10.5 Move Constructor Example

```cpp
#include <iostream>
#include <string>
#include <utility>

class Employee
{
private:

    std::string m_name;

public:

    Employee(std::string name)
        : m_name(std::move(name))
    {
        std::cout << "Constructor\n";
    }

    Employee(const Employee& other)
        : m_name(other.m_name)
    {
        std::cout << "Copy Constructor\n";
    }

    Employee(Employee&& other)
        : m_name(std::move(other.m_name))
    {
        std::cout << "Move Constructor\n";
    }
};

int main()
{
    Employee emp1("Bharath");

    Employee emp2 = std::move(emp1);
}
```

Output:

```text
Constructor
Move Constructor
```

Why?

1. `emp1` is a named Lvalue.
2. `std::move(emp1)` converts it to an Xvalue.
3. The move constructor accepts `Employee&&`.
4. The move constructor is selected.

Notice:

```cpp
Employee(Employee&& other)
```

`other` is a named variable.

Therefore, `other` is an Lvalue expression.

That is why we write:

```cpp
std::move(other.m_name)
```

## 10.6 Move Assignment

A move assignment operator moves resources into an already-existing object.

Simplified example:

```cpp
class Buffer
{
public:

    Buffer& operator=(Buffer&& other)
    {
        // Release existing resources if necessary.
        // Transfer resources from other.

        return *this;
    }
};
```

Real resource-owning classes must handle resource cleanup and maintain valid object states correctly.

## 10.7 Why Moving a Const Object Usually Copies

```cpp
#include <string>
#include <utility>

int main()
{
    const std::string name = "Bharath";

    std::string anotherName = std::move(name);
}
```

Why does this usually copy?

Because:

- `name` is const.
- `std::move(name)` produces a const Xvalue.
- A normal move constructor expects a non-const Rvalue reference.
- It cannot accept the const source.
- The copy constructor can accept it.

## 10.8 Do Not Use std::move Unnecessarily When Returning

```cpp
#include <string>

std::string getName()
{
    std::string name = "Bharath";

    return name;
}
```

This is generally preferred.

The compiler can apply NRVO (Named Return Value Optimization).

Adding `std::move` unnecessarily can prevent NRVO.

## 10.9 When Should We Use std::move?

Use it when:

- You intentionally want to allow a move from an object.
- You no longer need its original value in that role.
- You are implementing a move constructor or move assignment operator.
- You need to move from a named member or parameter.

Avoid it when:

- You still need the original value unchanged.
- The source is const and you expect a normal move.
- You are returning a local variable by value without a specific reason to move explicitly.

## 10.10 Key Points

- `std::move` is a cast.
- It produces an Xvalue for ordinary object expressions.
- It does not transfer resources itself.
- Move constructors and move assignment operators perform the actual move.
- A moved-from object remains alive.
- Moving a const object usually results in copying.
- Include `<utility>`.

---

# FINAL MODULE REVISION

## 1. All Ten Topics — Quick Summary

| Topic | Main Concept |
|---|---|
| 1. Lvalues | Expressions that identify objects |
| 2. Rvalues | Includes Prvalues and Xvalues |
| 3. T& | Non-const Lvalue reference |
| 4. const T& | Read-only reference |
| 5. T&& | Rvalue reference |
| 6. Temporary Objects | Usually unnamed objects with short lifetimes |
| 7. Reference Binding | Rules for connecting references to expressions |
| 8. Lifetime Extension | Extending a temporary's lifetime |
| 9. Named Rvalue References | A named T&& expression is an Lvalue |
| 10. std::move | Converts an expression to an Xvalue |

## 2. Important Value Category Examples

```cpp
int number = 10;

// Lvalue
number;

// Prvalue
100;
number + 10;

// Xvalue
std::move(number);
```

## 3. Important Reference Examples

```cpp
int number = 10;

// Lvalue reference
int& first = number;

// Const Lvalue reference
const int& second = number;

// Const reference to temporary
const int& third = 100;

// Rvalue reference
int&& fourth = 200;

// Rvalue reference to existing object
int&& fifth = std::move(number);
```

## 4. Reference Binding Table

| Reference | Lvalue | Prvalue | Xvalue |
|---|---|---|---|
| `T&` | Yes | No | No |
| `const T&` | Yes | Yes | Yes |
| `T&&` | No | Yes | Yes |

## 5. Important Interview Questions

1. What is an Lvalue?
2. What is an Rvalue?
3. What is the difference between Prvalue and Xvalue?
4. Why is pre-increment an Lvalue?
5. Why is post-increment a Prvalue for built-in integers?
6. What is an Lvalue reference?
7. What is the difference between a reference and a pointer?
8. What is a const Lvalue reference?
9. Can a const Lvalue reference bind to a temporary?
10. What is an Rvalue reference?
11. Why were Rvalue references introduced?
12. What is a temporary object?
13. What is a full-expression?
14. What is reference binding?
15. Explain the reference binding rules.
16. What is lifetime extension?
17. Can a function return a reference to a local variable?
18. Why does a reference parameter not extend a temporary's lifetime beyond the full-expression?
19. Why is a named Rvalue reference an Lvalue expression?
20. What does std::move do?
21. Does std::move itself move resources?
22. What is a move constructor?
23. What is a move assignment operator?
24. What is a moved-from object?
25. Why does moving a const object usually result in copying?
26. What is NRVO?
27. Why should we avoid unnecessary std::move in return statements?

---

# FINAL MENTAL MODEL

```text
                 C++ EXPRESSIONS
                        |
             +----------+----------+
             |                     |
           LVALUE                RVALUE
                                   |
                         +---------+---------+
                         |                   |
                      PRVALUE             XVALUE


                 REFERENCE TYPES
                        |
             +----------+----------+
             |          |          |
            T&       const T&     T&&


                 MOVE SEMANTICS
                        |
                  std::move()
                        |
                     XVALUE
                        |
             +----------+----------+
             |                     |
        Move Constructor     Move Assignment
             |                     |
             +----------+----------+
                        |
                Resource Transfer
```

**MODULE R3 COMPLETED**

Next: Combined Practice Assignment and Homework.
