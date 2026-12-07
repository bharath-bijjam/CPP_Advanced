# 🔵 C++ MODULE O4 — `this`, Const-Correctness & Static Members

> **Complete study notes • Beginner-friendly explanations • Visual diagrams • Working C++ examples • Practicals • Interview questions**
>
> **Language version:** C++17 (the notes point out when a feature needs C++17)

---

## 🧭 How to use these notes

1. Read one topic at a time. Do not try to memorize all nine topics at once.
2. Type the examples yourself and compile them. Change values and predict the output before running.
3. Complete the practical tasks without looking at the solutions first.
4. Use the interview section for revision after you understand the examples.

### Module roadmap

```mermaid
flowchart TD
    A[O4.1 this pointer] --> B[O4.2 Return *this]
    B --> C[O4.3 Method chaining]
    C --> D[O4.4 Const member functions]
    D --> E[O4.5 Const overloading]
    E --> F[O4.6 Mutable members]
    F --> G[O4.7 Static data members]
    G --> H[O4.8 Static member functions]
    H --> I[O4.9 Inline static members]
    I --> J[Practicals + Interview revision]
```

### The big picture

| Topic | The question it answers |
|---|---|
| `this` pointer | Which object is currently running this member function? |
| Returning `*this` | How can a member function return the same object? |
| Method chaining | How can I call several member functions in one statement? |
| `const` member function | How can I promise not to change an object's ordinary state? |
| Const overloading | How can the correct function be selected for const and non-const objects? |
| `mutable` | How can one special member change inside a const member function? |
| Static data member | How can all objects share one variable? |
| Static member function | How can a function belong to the class rather than one object? |
| `inline static` | How can I define a shared static data member inside the class (C++17+)? |

---

# Part 1 — The nine topics

## 1. `this` pointer

### 1.1 What is `this`?

`this` is a special pointer available inside a **non-static member function**. It points to the object that is currently calling that function.

Think of two students:

```text
s1.setMarks(85)  ── this points to s1
s2.setMarks(92)  ── this points to s2
```

The same member function can work with different objects. `this` tells the function which object it is working on at that moment.

### 1.2 Example: resolving a name clash

```cpp
#include <iostream>

class Student
{
private:
    int m_marks = 0;

public:
    void setMarks(int m_marks)
    {
        this->m_marks = m_marks;
    }

    void display() const
    {
        std::cout << "Marks: " << this->m_marks << '\n';
    }
};

int main()
{
    Student s1;
    Student s2;

    s1.setMarks(85);
    s2.setMarks(92);

    s1.display();
    s2.display();
}
```

**Output**

```text
Marks: 85
Marks: 92
```

In `setMarks(int m_marks)`, the parameter and the data member have the same name:

- `m_marks` means the function parameter.
- `this->m_marks` means the data member belonging to the current object.

Therefore:

```cpp
this->m_marks = m_marks;
```

means: “Store the parameter value in the current object's `m_marks` member.”

### 1.3 `this` versus `*this`

| Expression | Meaning |
|---|---|
| `this` | Pointer to the current object (its address) |
| `*this` | The current object itself (an lvalue) |
| `this->m_marks` | The current object's `m_marks` member |

You can think of `this->member` as a convenient way of accessing a member through the current object's pointer.

### 1.4 Important rules

- `this` is available in non-static member functions.
- A static member function has no particular object, so it has no `this` pointer.
- You cannot assign a different address to `this`.
- In a `const` member function, the object cannot be modified through `this`.

**Memory hook:** `this` = “the object that called me.”

---

## 2. Returning `*this`

We know that `this` is a pointer to the current object and `*this` is the current object. A member function can return that object by reference.

### 2.1 Example

```cpp
class Counter
{
private:
    int m_value = 0;

public:
    Counter& increment()
    {
        ++m_value;
        return *this;
    }
};
```

Understand the two important lines:

```cpp
Counter& increment()
```

The return type `Counter&` means the function returns a **reference to a Counter object**.

```cpp
return *this;
```

This returns a reference to the object that called the function. It does not create a separate `Counter` object.

### 2.2 Reference return versus value return

```cpp
Counter increment();    // Returns a Counter by value (a result object)
Counter& increment();   // Returns the existing Counter by reference
```

For fluent member functions, returning `Counter&` is commonly useful because the next call can continue on the same object.

### 2.3 Why not return `this`?

`this` is a pointer. `*this` is the object.

```cpp
Counter& increment()   // Reference return
{
    ++m_value;
    return *this;
}
```

You could design a pointer-based API too:

```cpp
Counter* increment()
{
    ++m_value;
    return this;
}
```

But pointer-based chaining uses `->`:

```cpp
counter.increment()->increment();
```

Reference-based chaining uses the more familiar `.`:

```cpp
counter.increment().increment();
```

For ordinary fluent class interfaces, a reference is often the more convenient choice.

### 2.4 Important lifetime warning

Do not return a reference to a local variable:

```cpp
Counter& wrong()
{
    Counter local;
    return local; // WRONG: local is destroyed when the function ends
}
```

Returning `*this` is different: it refers to the object on which the member function was called. The caller must still respect that object's lifetime.

**Memory hook:** `return *this;` = “give back the same object.”

---

## 3. Method chaining

### 3.1 What is method chaining?

Method chaining means calling multiple member functions in one expression, with each function returning an object (often the same object) on which the next function can be called.

### 3.2 Complete example

```cpp
#include <iostream>

class Counter
{
private:
    int m_value = 0;

public:
    Counter& increment()
    {
        ++m_value;
        return *this;
    }

    Counter& add(int amount)
    {
        m_value += amount;
        return *this;
    }

    Counter& decrement()
    {
        --m_value;
        return *this;
    }

    void display() const
    {
        std::cout << "Value: " << m_value << '\n';
    }
};

int main()
{
    Counter counter;
    counter.increment().increment().add(10).decrement().display();
}
```

**Output**

```text
Value: 11
```

### 3.3 Follow the chain

```text
Start: counter.m_value = 0
             |
             v
increment()  -> 1  -> returns counter by reference
             |
             v
increment()  -> 2  -> returns counter by reference
             |
             v
add(10)      -> 12 -> returns counter by reference
             |
             v
decrement()  -> 11 -> returns counter by reference
             |
             v
display()    -> prints 11
```

Each mutating function changes the same `counter` object and returns it by reference.

### 3.4 What is required for chaining?

A common pattern is:

```cpp
ClassName& function()
{
    // Modify this object's members
    return *this;
}
```

A final query such as `display()` or `getValue()` does not have to return a reference. It can return `void` or a value if no further chaining is needed.

**Memory hook:** Chaining = “change the object, return the same object, continue.”

---

## 4. Const member functions

### 4.1 What does `const` mean here?

A `const` member function promises that it will not modify the object's **ordinary, non-`mutable` data members** through the current object.

The `const` is written after the parameter list:

```cpp
int getMarks() const;
```

### 4.2 Example

```cpp
#include <iostream>

class Student
{
private:
    int m_marks = 90;

public:
    int getMarks() const
    {
        return m_marks;
    }

    void setMarks(int marks)
    {
        m_marks = marks;
    }
};

int main()
{
    Student student;
    const Student fixedStudent;

    std::cout << student.getMarks() << '\n';
    std::cout << fixedStudent.getMarks() << '\n';

    student.setMarks(95); // OK: student is non-const
    // fixedStudent.setMarks(95); // ERROR: const object cannot call non-const function
}
```

### 4.3 What can a const member function do?

| Operation inside a `const` member function | Allowed? |
|---|---|
| Read an ordinary data member | ✅ Yes |
| Change an ordinary data member | ❌ No |
| Call another `const` member function | ✅ Yes |
| Call a non-const member function on the same object | ❌ No |
| Change a `mutable` data member | ✅ Yes |

### 4.4 Const object versus const member function

These are related, but they are not the same thing:

```cpp
const Student student;  // The object is const
int getMarks() const;    // The member function is const
```

- A **const object** cannot be modified through its normal interface after construction.
- A **const member function** promises not to modify ordinary state through the current object.

A const object can call const member functions. It cannot call non-const member functions.

A non-const object can call both const and non-const member functions.

### 4.5 Why mark getters `const`?

A getter normally reads data without changing the object:

```cpp
int getAge() const
{
    return m_age;
}
```

Marking it `const` allows the getter to be used with const objects and documents its read-only behavior.

**Memory hook:** `const` after the function's `)` = “this function will not change ordinary state of this object.”

---

## 5. Const overloading

### 5.1 What is const overloading?

A class can have two member functions with the same name and parameter list, where one is non-const and the other is const.

```cpp
void display();        // Non-const overload
void display() const;  // Const overload
```

The trailing `const` makes these different member-function overloads.

### 5.2 Example

```cpp
#include <iostream>

class Student
{
public:
    void display()
    {
        std::cout << "Non-const display\n";
    }

    void display() const
    {
        std::cout << "Const display\n";
    }
};

int main()
{
    Student normalStudent;
    const Student fixedStudent;

    normalStudent.display(); // Prefers non-const overload
    fixedStudent.display();  // Must use const overload
}
```

**Output**

```text
Non-const display
Const display
```

### 5.3 Which overload is selected?

| Calling object | Available overloads | Selected overload |
|---|---|---|
| Non-const object | Non-const and const | Non-const is preferred |
| Const object | Const only | Const |

A non-const object is allowed to call a const member function too, but when both versions are otherwise equally viable, the non-const overload is preferred.

### 5.4 Important use: safe accessors

This pattern is common when returning a reference to a data member:

```cpp
class DataBox
{
private:
    int m_value = 10;

public:
    int& getValue()
    {
        return m_value;
    }

    const int& getValue() const
    {
        return m_value;
    }
};
```

Use it like this:

```cpp
DataBox box;
box.getValue() = 50; // OK: non-const object gets int&

const DataBox fixedBox;
int value = fixedBox.getValue(); // OK: gets const int&
// fixedBox.getValue() = 50;     // ERROR: cannot modify through const int&
```

Why two overloads?

- A non-const object can provide a modifiable reference (`int&`).
- A const object provides a read-only reference (`const int&`).

### 5.5 Common interview trap

Functions cannot be overloaded **only by changing their return type**:

```cpp
int getValue();
double getValue(); // ERROR if the parameter lists are identical
```

But a member function can be overloaded by its trailing `const` qualification:

```cpp
int& getValue();
const int& getValue() const; // Valid const overload
```

**Memory hook:** Const overloading = “same function name, different permission level of the calling object.”

---

## 6. `mutable` members

### 6.1 Why do we need `mutable`?

A const member function cannot normally modify ordinary data members. Sometimes, however, the object needs to update internal bookkeeping without changing its logical value.

C++ provides `mutable` for this purpose.

### 6.2 Example: count display calls

```cpp
#include <iostream>

class Student
{
private:
    int m_marks = 90;
    mutable int m_displayCount = 0;

public:
    void display() const
    {
        ++m_displayCount; // OK: member is mutable
        std::cout << "Marks: " << m_marks << '\n';
        std::cout << "Display calls: " << m_displayCount << '\n';
    }
};

int main()
{
    const Student student;
    student.display();
    student.display();
}
```

**Output**

```text
Marks: 90
Display calls: 1
Marks: 90
Display calls: 2
```

`m_displayCount` changes even though `display()` is const, because it is declared `mutable`.

This would still be an error inside `display() const`:

```cpp
m_marks++; // ERROR: m_marks is not mutable
```

### 6.3 Common uses

- A cache that stores a calculated result.
- A counter used for diagnostics or logging.
- A mutex used to protect data in a const operation.

### 6.4 Use it carefully

`mutable` is not a way to ignore const-correctness everywhere. Use it for internal details that do not change the object's externally observable logical value.

**Memory hook:** `mutable` = “this particular member may change even in a const object/function.”

---

## 7. Static data members

### 7.1 What is a static data member?

A normal data member belongs to each object. A static data member belongs to the class and is shared by all objects of that class.

Visualize it:

```text
             Student class
             static count = 2
                   ▲
             shared by both
              /       \
          Student s1  Student s2
          own data    own data
```

### 7.2 Traditional declaration and definition

```cpp
#include <iostream>

class Student
{
public:
    static int count; // Declaration inside the class
};

int Student::count = 0; // Definition outside the class

int main()
{
    Student first;
    Student second;

    first.count++;
    second.count++;

    std::cout << Student::count << '\n';
}
```

**Output**

```text
2
```

Both objects access the same `count` variable. Prefer the class-qualified form when accessing a static member:

```cpp
Student::count;
```

### 7.3 Normal member versus static member

| Normal data member | Static data member |
|---|---|
| Each object has its own copy | One shared class-level variable |
| Part of each object's state | Not a separate copy in each object |
| Access through an object | Prefer `ClassName::member` |
| Initialized as part of each object's construction | Has one class-level definition (traditional form) |

### 7.4 Common uses

- Counting how many objects are currently alive.
- Tracking how many objects have ever been created.
- Shared configuration or class-wide counters.
- Assigning unique IDs to objects.

### 7.5 Static data members can be private

A static member follows the class's access rules just like other members:

```cpp
class Counter
{
private:
    static int s_count;

public:
    static int getCount()
    {
        return s_count;
    }
};

int Counter::s_count = 0;
```

**Memory hook:** `static` data member = “one shared variable for the whole class.”

---

## 8. Static member functions

### 8.1 What is a static member function?

A static member function belongs to the class rather than to a particular object. You can call it using the class name, without creating an object.

```cpp
ClassName::functionName();
```

### 8.2 Example

```cpp
#include <iostream>

class Student
{
private:
    inline static int s_count = 0;

public:
    Student()
    {
        ++s_count;
    }

    static void showCount()
    {
        std::cout << "Student objects created: " << s_count << '\n';
    }
};

int main()
{
    Student first;
    Student second;

    Student::showCount();
}
```

**Output**

```text
Student objects created: 2
```

This example uses `inline static`, so it requires C++17 or later.

### 8.3 What can a static member function access?

| Operation | Allowed directly? |
|---|---|
| Access a static data member | ✅ Yes |
| Call another static member function | ✅ Yes |
| Access a non-static data member | ❌ No |
| Call a non-static member function without an object | ❌ No |
| Use `this` | ❌ No |

Why? A non-static member belongs to a particular object. A static member function has no current object and therefore no `this` pointer.

### 8.4 Can a static function access a non-static member at all?

It can access one when you explicitly give it an object to work with:

```cpp
#include <iostream>

class Student
{
private:
    int m_marks = 90;

public:
    static void showMarks(const Student& student)
    {
        std::cout << student.m_marks << '\n';
    }
};

int main()
{
    Student s;
    Student::showMarks(s);
}
```

The function is static, but the caller explicitly passes a `Student` object. The function accesses that object's member through the parameter.

### 8.5 Why use static member functions?

They are useful for class-level operations, such as:

```cpp
Student::showCount();
```

Other common examples include factories, utility operations that belong to a class, and access functions for private static data.

**Memory hook:** Static function = “a class function with no hidden current object.”

---

## 9. Inline static data members (C++17 and later)

### 9.1 The traditional approach

Before C++17, a common approach was to declare a static member inside the class and define it in one source file:

```cpp
class Counter
{
public:
    static int count;
};

int Counter::count = 0;
```

### 9.2 The C++17 approach

C++17 introduced inline variables. An inline static data member can be declared and initialized inside the class:

```cpp
class Counter
{
public:
    inline static int count = 0;
};
```

No separate out-of-class definition is needed for this inline static member.

### 9.3 Full example

```cpp
#include <iostream>

class Counter
{
public:
    inline static int count = 0;
};

int main()
{
    Counter first;
    Counter second;

    ++first.count;
    ++second.count;

    std::cout << Counter::count << '\n';
}
```

**Output**

```text
2
```

There is still just **one shared `count` variable**. `inline` does not create one copy per object.

### 9.4 Why is it useful?

It is especially convenient when a class is defined in a header file included by multiple `.cpp` files. The inline variable rules allow the same inline static definition to appear in multiple translation units without causing the usual multiple-definition problem.

### 9.5 Important distinction: `inline` does not mean “make a function faster”

In this context, `inline` is primarily about allowing an inline variable definition to appear in multiple translation units under the One Definition Rule. It is not a promise that the compiler will perform a particular machine-code optimization.

### 9.6 Important quiz correction: `static`, `const static`, and `inline static`

These declarations are not interchangeable:

```cpp
class Example
{
    static int a;                    // Declaration; define outside the class
    static const int b = 10;         // Allowed special case for integral/enum constant
    inline static int c = 20;        // C++17+: inline static definition
};

int Example::a = 0;
// A separate definition for b may be required if it is odr-used in pre-C++17 code.
```

- `static int a = 0;` is **not generally allowed** as an in-class initializer for a non-const static data member in the traditional form.
- `static const int b = 10;` is a special permitted case when the type and initializer meet the language rules; pre-C++17 code can still require an out-of-class definition if the member is odr-used.
- `inline static int c = 20;` is the convenient C++17-and-later form for an in-class initialized static data member.

**Memory hook:** `inline static` = “one shared static variable, defined in the class, using C++17 or later.”

---

# Part 2 — Put the concepts together

## Quick comparison table

| Feature | Belongs to | Has `this`? | Main purpose |
|---|---|---:|---|
| Non-static data member | Each object | N/A | Store per-object state |
| `this` pointer | Current object in a non-static function | It is `this` | Identify the calling object |
| Const member function | An object | Yes, points to const object | Read without modifying ordinary state |
| Mutable data member | Each object | N/A | Permit a specific internal change in const context |
| Static data member | Class | N/A | Shared class-level state |
| Static member function | Class | No | Class-level operation |
| Inline static member | Class | N/A | In-class static definition (C++17+) |

## The three most important differences

### A. `this` versus `*this`

```text
this    -> address / pointer to the current object
*this   -> the current object itself
```

### B. Const object versus const member function

```text
const Student s;       -> this particular object is const
void show() const;     -> this function promises not to change ordinary state
```

### C. Static data member versus static member function

```text
static int count;      -> shared variable
static void show();    -> class-level function; no this pointer
```

---

# Part 3 — Practicals

> **Practice rule:** First try each task yourself. Then compare your code with the worked solution. Compile using C++17 and warnings enabled.

Suggested PowerShell command:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o main
.\main
```

## Practical 1 — Build a chainable `Counter`

### Requirements

Create a class named `Counter` with:

- A private integer `m_value`, initially `0`.
- `increment()` to increase the value by one.
- `decrement()` to decrease the value by one.
- `add(int amount)` to add an amount.
- `reset()` to set the value to zero.
- Every modifying function must return `Counter&` and use `return *this;`.
- `getValue() const` to read the value.
- `display() const` to print the value.

### Try this statement

```cpp
Counter counter;
counter.increment().increment().add(10).decrement().display();
```

Expected result: `Value: 11`

### Worked solution

```cpp
#include <iostream>

class Counter
{
private:
    int m_value = 0;

public:
    Counter& increment()
    {
        ++m_value;
        return *this;
    }

    Counter& decrement()
    {
        --m_value;
        return *this;
    }

    Counter& add(int amount)
    {
        m_value += amount;
        return *this;
    }

    Counter& reset()
    {
        m_value = 0;
        return *this;
    }

    int getValue() const
    {
        return m_value;
    }

    void display() const
    {
        std::cout << "Value: " << m_value << '\n';
    }
};

int main()
{
    Counter counter;

    counter.increment().increment().add(10).decrement().display();

    std::cout << "Read using getter: " << counter.getValue() << '\n';
}
```

### Check your understanding

1. Why do the modifying functions return `Counter&`?
2. What does `return *this;` return?
3. Why is `getValue()` const?
4. Why does `display()` not need to return `Counter&` in this example?

---

## Practical 2 — Track live objects and total objects created

This practical combines constructors, destructors, static data members, static member functions, and const member functions.

### Requirements

Create a class named `ObjectTracker` that:

- Gives every newly constructed object a unique ID.
- Tracks how many objects are currently alive.
- Tracks how many objects have been created in total.
- Increases the live and total counters in its constructor.
- Decreases the live counter in its destructor.
- Provides const access to an object's ID.
- Provides static functions to display class-wide statistics.

### Worked solution (C++17)

```cpp
#include <iostream>

class ObjectTracker
{
private:
    int m_id;

    inline static int s_nextId = 1;
    inline static int s_liveCount = 0;
    inline static int s_totalCreated = 0;

public:
    ObjectTracker()
        : m_id(s_nextId++)
    {
        ++s_liveCount;
        ++s_totalCreated;

        std::cout << "Constructed object " << m_id << '\n';
    }

    // A copied object is also a newly created object, so it gets a new ID.
    ObjectTracker(const ObjectTracker&)
        : m_id(s_nextId++)
    {
        ++s_liveCount;
        ++s_totalCreated;

        std::cout << "Copy-constructed object " << m_id << '\n';
    }

    // Keep IDs unique: do not copy one object's identity onto another.
    ObjectTracker& operator=(const ObjectTracker&) = delete;

    ~ObjectTracker()
    {
        std::cout << "Destroyed object " << m_id << '\n';
        --s_liveCount;
    }

    int getId() const
    {
        return m_id;
    }

    static int getLiveCount()
    {
        return s_liveCount;
    }

    static int getTotalCreated()
    {
        return s_totalCreated;
    }

    static void showStatistics()
    {
        std::cout << "Currently alive: " << s_liveCount << '\n';
        std::cout << "Total created:   " << s_totalCreated << '\n';
    }
};

int main()
{
    std::cout << "-- Enter outer scope --\n";
    {
        ObjectTracker first;
        ObjectTracker second;

        ObjectTracker::showStatistics();

        std::cout << "-- Enter inner scope --\n";
        {
            ObjectTracker third = first; // Calls the copy constructor
            std::cout << "Third object's ID: " << third.getId() << '\n';
            ObjectTracker::showStatistics();
        } // third is destroyed here

        std::cout << "-- After inner scope --\n";
        ObjectTracker::showStatistics();
    } // first and second are destroyed here

    std::cout << "-- After outer scope --\n";
    ObjectTracker::showStatistics();
}
```

### What should happen?

- `first` is created: live = 1, total = 1.
- `second` is created: live = 2, total = 2.
- `third` is copy-constructed: live = 3, total = 3. It receives its own ID.
- At the end of the inner scope, `third` is destroyed: live = 2, total remains 3.
- At the end of the outer scope, `second` and `first` are destroyed: live = 0, total remains 3.

The total-created count does not decrease when objects are destroyed. The live count does.

### Interview-level observation

`getLiveCount()`, `getTotalCreated()`, and `showStatistics()` are static because they report information shared by the whole class. `getId()` is non-static and const because it reports the ID of one particular object without modifying it.

---

## Practical 3 — `ConnectionConfig` challenge

Try this without looking at a solution first. This is a good mini-project for the whole module.

### Requirements

Create a `ConnectionConfig` class with:

- `m_host` and `m_port` as ordinary private data members.
- A unique ID for each object.
- Static counters for currently alive objects and total objects created.
- A constructor that accepts a host and port.
- A destructor that updates the live count.
- `getId() const`, `getHost() const`, and `getPort() const`.
- A non-const and const overload of `getHost()`:
  - Non-const version returns `std::string&`.
  - Const version returns `const std::string&`.
- A static `showStatistics()` function.
- Use `inline static` members (C++17+).

### Suggested class outline

```cpp
#include <iostream>
#include <string>

class ConnectionConfig
{
private:
    int m_id;
    std::string m_host;
    int m_port;

    inline static int s_nextId = 1;
    inline static int s_liveCount = 0;
    inline static int s_totalCreated = 0;

public:
    // Add constructor
    // Add destructor
    // Add const and non-const getHost() overloads
    // Add getId() const and getPort() const
    // Add static showStatistics()
};
```

### Test idea

```cpp
ConnectionConfig config("localhost", 8080);
config.getHost() = "127.0.0.1"; // Allowed on a non-const object

const ConnectionConfig secureConfig("example.com", 443);
std::cout << secureConfig.getHost() << '\n';
// secureConfig.getHost() = "changed.com"; // Must fail: const reference
```

Also create objects inside nested scopes and check that the live count falls as each scope ends.

---

# Part 4 — Interview questions and answers

These are common C++ interview-style questions on this module. The exact questions asked vary by company and experience level; focus on understanding the answers rather than memorizing sentences.

## A. `this` pointer and method chaining

### 1. What is the `this` pointer?

**Answer:** `this` is a pointer available inside a non-static member function. It points to the object that called that function.

### 2. Is `this` available inside a static member function?

**Answer:** No. A static member function is not called on a particular object, so it has no current object and no `this` pointer.

### 3. What is the difference between `this` and `*this`?

**Answer:** `this` is a pointer to the current object. `*this` is the current object itself.

### 4. Why do we write `this->member`?

**Answer:** It explicitly accesses a member through the current object. It is especially useful when a parameter has the same name as a data member.

### 5. What does `return *this;` do?

**Answer:** It returns the current object. When the function's return type is `ClassName&`, it returns that object by reference.

### 6. What is method chaining?

**Answer:** It is calling several member functions in one expression. A common way to enable it is to return `*this` by reference from each function in the chain.

### 7. Why is returning a reference useful for method chaining?

**Answer:** It lets the next function call continue on the same object without making a copy at each step.

### 8. What is the difference between returning `this` and returning `*this`?

**Answer:** `this` is a pointer, so a function returning it needs a pointer return type such as `ClassName*`. `*this` is the object, so a function returning it by reference uses `ClassName&`.

### 9. Can a constructor return `*this`?

**Answer:** No. A constructor has no return type and cannot return a value. A normal member function can return `*this`.

## B. Const member functions and const overloading

### 10. What is a const member function?

**Answer:** It is a member function with `const` after its parameter list. It promises not to modify the object's ordinary, non-mutable data members through the current object.

### 11. Why should getter functions usually be const?

**Answer:** Getters normally read data without changing the object. Making them const allows them to be called on const objects and communicates their read-only behavior.

### 12. Can a const object call a non-const member function?

**Answer:** No. A const object can call const member functions, but it cannot call a non-const member function through its normal interface.

### 13. Can a non-const object call a const member function?

**Answer:** Yes. A non-const object can call both const and non-const member functions.

### 14. What is const overloading?

**Answer:** It is providing const and non-const versions of a member function with the same name and parameter list. The version selected depends on the constness of the object.

### 15. Can functions be overloaded only by return type?

**Answer:** No. The return type alone does not distinguish overloads. However, a member function's trailing `const` qualification can distinguish const and non-const overloads.

### 16. Which `display()` is called for a non-const object if both versions exist?

**Answer:** The non-const overload is preferred when both are otherwise equally viable.

### 17. Which overload can a const object call?

**Answer:** It can call the const overload. The non-const overload is not viable for a const object.

### 18. What does `mutable` do?

**Answer:** It allows a particular non-static data member to be modified even inside a const member function or through a const object.

### 19. Give a practical use of `mutable`.

**Answer:** A cache, diagnostic counter, or mutex may need to change internally while a logically read-only operation is running.

## C. Static members

### 20. What is a static data member?

**Answer:** It is a class-level data member shared by all objects of the class, rather than a separate data member in every object.

### 21. How do you access a static data member?

**Answer:** Prefer `ClassName::memberName`, for example `Student::count`.

### 22. How is a traditional static data member declared and defined?

**Answer:** Declare it in the class, then provide one definition outside the class in a source file, for example:

```cpp
class Counter { public: static int count; };
int Counter::count = 0;
```

### 23. What is a static member function?

**Answer:** It is a class-level function that can be called without an object. It has no `this` pointer.

### 24. Can a static member function directly access a non-static data member?

**Answer:** No. It has no current object. It can access a non-static member if an object is explicitly passed to it.

### 25. Can a static member function access private static data?

**Answer:** Yes. A static member function is still a member of the class and follows the class's access permissions.

### 26. Can a static member function be declared `const`?

**Answer:** No. The trailing member-function `const` qualification applies to the implicit object parameter, but a static member function has no implicit object parameter.

### 27. What is an inline static data member?

**Answer:** It is a static data member declared with `inline`, which can be initialized inside the class. This feature is available from C++17.

### 28. Does `inline static` create one copy per object?

**Answer:** No. It is still one shared static data member for the class.

### 29. Does `inline` guarantee that the compiler will insert code directly at every call?

**Answer:** No. For inline variables, the important language feature is that the same inline definition can appear in multiple translation units under the One Definition Rule. It is not a promise of a particular optimization.

### 30. What is the difference between a static data member and a normal data member?

**Answer:** A normal data member has a separate value in each object. A static data member has one shared class-level value.

## D. Small code-output interview questions

### 31. What is printed?

```cpp
#include <iostream>

class Counter
{
public:
    inline static int count = 0;
};

int main()
{
    Counter a;
    Counter b;
    ++a.count;
    ++b.count;
    std::cout << Counter::count;
}
```

**Answer:** `2`. Both objects access the same static variable.

### 32. Which line causes an error?

```cpp
class Sample
{
private:
    int value = 10;
    mutable int calls = 0;

public:
    void show() const
    {
        ++calls;
        // ++value;
    }
};
```

**Answer:** `++value;` would cause an error if uncommented. `calls` is mutable, but `value` is not.

### 33. Which function is selected?

```cpp
class Demo
{
public:
    void print()       { }
    void print() const { }
};

int main()
{
    Demo a;
    const Demo b;
    a.print();
    b.print();
}
```

**Answer:** `a.print()` selects the non-const overload. `b.print()` selects the const overload.

### 34. What is wrong with this code?

```cpp
class Counter
{
    int value = 0;

public:
    static void show()
    {
        std::cout << value;
    }
};
```

**Answer:** `show()` is static and has no current object, so it cannot directly access the non-static member `value`. Include `<iostream>` as well if compiling the snippet by itself.

### 35. Is this in-class declaration valid for a regular non-const static integer?

```cpp
class Example
{
    static int count = 0;
};
```

**Answer:** No, not as a traditional in-class definition. Use `static int count;` in the class and define it once outside, or use `inline static int count = 0;` in C++17 or later.

---

# Part 5 — Final revision sheet

## Syntax you should recognize immediately

```cpp
// Current object
this->m_value = value;

// Return the same object by reference
Counter& increment()
{
    ++m_value;
    return *this;
}

// Const member function
int getValue() const
{
    return m_value;
}

// Const and non-const overloads
int& getValue();
const int& getValue() const;

// Mutable member
mutable int m_callCount = 0;

// Traditional static data member
static int s_count;  // Inside class
// int ClassName::s_count = 0; // One definition outside class

// Static member function
static int getCount();

// C++17 inline static data member
inline static int s_count = 0;
```

## Common mistakes to avoid

| Mistake | Correct understanding |
|---|---|
| Using `this` in a static function | Static functions have no current object and no `this` |
| Returning `this` with a `ClassName&` return type | `this` is a pointer; use `*this` for a reference to the object |
| Forgetting `return *this;` in a chainable function | The next function call needs an object/reference to continue on |
| Forgetting `const` on a getter | A const object then cannot call that getter |
| Trying to modify an ordinary member in a const function | Only a `mutable` member can be changed in that const context |
| Assuming a static member is copied into every object | One static data member is shared by the class |
| Accessing a non-static member directly in a static function | Pass an object explicitly if that function needs an instance |
| Writing `static int count = 0;` as a normal in-class static definition | Use an out-of-class definition, or `inline static` in C++17+ |
| Thinking `inline static` creates a separate variable per object | It is still one shared variable |

## Final self-check checklist

You are ready to move on when you can explain these without looking:

- [ ] What `this` points to and the difference between `this` and `*this`.
- [ ] Why `return *this;` is commonly paired with a `ClassName&` return type.
- [ ] How method chaining works from one call to the next.
- [ ] What the `const` after a member function's parameter list guarantees.
- [ ] Which overload a const or non-const object selects.
- [ ] Why and when a data member should be `mutable`.
- [ ] Why all objects share a static data member.
- [ ] Why a static member function has no `this` pointer.
- [ ] How `inline static` simplifies static data member definitions in C++17+.
- [ ] How to implement a live-object counter using constructors and destructors.

---
