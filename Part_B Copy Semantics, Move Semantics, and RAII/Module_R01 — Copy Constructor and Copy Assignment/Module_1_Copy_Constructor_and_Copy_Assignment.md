# Module 1 --- Copy Constructor & Copy Assignment

> **Goal:** Understand how C++ copies objects, when copying happens, and
> how to safely copy a class that owns dynamic memory.

## 1. Copy initialization

Copy initialization creates a **new object** from an existing object.

``` cpp
Employee first("Bharath");
Employee second = first;   // copy initialization
Employee third(first);     // direct initialization
```

Both `second` and `third` are newly constructed. In contrast:

``` cpp
Employee fourth("Alex");
fourth = first;             // assignment: fourth already exists
```

This calls copy assignment, not the copy constructor. Copy elision can
remove some copy operations in other situations, so don't assume every
apparent copy creates a visible constructor call.

## 2. Copy constructor

A copy constructor builds a new object from an existing object.

``` cpp
ClassName(const ClassName& other);
```

-   `const` allows copying from const objects and prevents changing the
    source through `other`.
-   `&` avoids passing the source by value. Passing by value would
    itself require a copy and recursively call the copy constructor.
-   It is used when a new object is initialized from another object.

## 3. Copy assignment operator

Copy assignment replaces the value of an **already-existing** object.

``` cpp
ClassName& operator=(const ClassName& other);
```

-   Copy the source's state into the destination.
-   Return `*this` by reference to support chaining, such as
    `a = b = c`.
-   Handle self-assignment safely when managing raw resources.

## 4. Construction vs assignment

  Expression        What happens
  ----------------- ----------------------
  `Buffer b = a;`   Copy constructor
  `Buffer b(a);`    Copy constructor
  `b = a;`          Copy assignment
  `b = b;`          Self-copy-assignment

**Remember:** construction creates an object; assignment changes an
object that already exists.

## 5. Compiler-generated copying

If you do not declare copy operations, the compiler may provide them
when the class's members allow it. They copy members individually
(member-wise copying).

Each member uses its own copy behaviour: - `int`, `double`: value is
copied. - `std::string`: string value is copied independently. - Raw
pointer: only the address is copied; the pointed-to resource is not
duplicated. - Reference member: the copied object refers to the same
referred-to object.

The compiler-generated operations can be unavailable/deleted if a member
cannot be copied or other special-member rules prevent them.

## 6. Shallow copy vs deep copy

**Shallow copy:** copies a pointer's address. Two objects then point to
the same allocation. If both believe they own it, this can cause double
deletion, dangling pointers, or unexpected shared changes.

**Deep copy:** allocates separate memory and copies the pointed-to
value. Each object owns its own allocation.

``` cpp
// Shallow copy — usually wrong for an owning raw pointer
m_data = other.m_data;

// Deep copy — independent allocation
m_data = new int[other.m_size];
for (int i = 0; i < other.m_size; ++i)
    m_data[i] = other.m_data[i];
```

Deep copying is not always the right design. Shared ownership,
non-owning pointers, or non-copyable ownership may be more appropriate.
Prefer standard resource-managing types such as `std::vector`,
`std::string`, and smart pointers where possible.

## 7. Self-assignment

`object = object;` is valid C++. A raw-pointer assignment operator that
deletes its current memory before reading the source can invalidate the
source when both refer to the same object.

A simple guard is:

``` cpp
if (this == &other)
    return *this;
```

For strong protection against allocation failure, allocate and copy the
replacement first; only then release the old allocation.

## 8. Deleted copy operations

Use `= delete` when copying must not be allowed:

``` cpp
class DatabaseConnection {
public:
    DatabaseConnection(const DatabaseConnection&) = delete;
    DatabaseConnection& operator=(const DatabaseConnection&) = delete;
};
```

Copy construction and copy assignment are separate operations; deleting
one does not automatically mean you explicitly deleted the other.

`= default` asks the compiler to provide that particular special member
when possible. `= delete` makes that operation unavailable.

## 9. Reference members

A reference member must be initialized in the constructor's
member-initializer list. Copy construction copies the reference binding,
so both objects refer to the same original variable. A reference cannot
be reseated.

The compiler-generated copy assignment operator is deleted for a class
with a reference data member. Assigning through a reference changes the
referred-to value; it does not rebind the reference.

------------------------------------------------------------------------

## UML class diagram --- owning dynamic buffer

``` mermaid
classDiagram
    class DynamicBuffer {
        -int* m_data
        -int m_size
        +DynamicBuffer(int size)
        +DynamicBuffer(const DynamicBuffer& other)
        +operator=(const DynamicBuffer& other) DynamicBuffer&
        +~DynamicBuffer()
        +setValue(int index, int value) void
        +getValue(int index) int
    }
```

## Complete example --- deep-copying `DynamicBuffer`

This single example demonstrates construction, copy construction, copy
assignment, self-assignment, independent memory, and cleanup.

``` cpp
#include <iostream>
#include <stdexcept>

class DynamicBuffer {
private:
    int* m_data;
    int m_size;

public:
    explicit DynamicBuffer(int size)
        : m_data(size > 0 ? new int[size]{} : nullptr),
          m_size(size > 0 ? size : 0) {}

    // Copy constructor: create a separate allocation.
    DynamicBuffer(const DynamicBuffer& other)
        : m_data(other.m_size > 0 ? new int[other.m_size] : nullptr),
          m_size(other.m_size) {
        for (int i = 0; i < m_size; ++i)
            m_data[i] = other.m_data[i];
    }

    // Copy assignment: replace an existing object's contents.
    DynamicBuffer& operator=(const DynamicBuffer& other) {
        if (this == &other)
            return *this;

        int* replacement =
            other.m_size > 0 ? new int[other.m_size] : nullptr;

        for (int i = 0; i < other.m_size; ++i)
            replacement[i] = other.m_data[i];

        delete[] m_data;
        m_data = replacement;
        m_size = other.m_size;
        return *this;
    }

    ~DynamicBuffer() {
        delete[] m_data; // delete[] nullptr is safe
    }

    void setValue(int index, int value) {
        if (index < 0 || index >= m_size)
            throw std::out_of_range("Invalid buffer index");
        m_data[index] = value;
    }

    int getValue(int index) const {
        if (index < 0 || index >= m_size)
            throw std::out_of_range("Invalid buffer index");
        return m_data[index];
    }

    int size() const { return m_size; }
};

int main() {
    DynamicBuffer first(3);
    first.setValue(0, 10);

    DynamicBuffer second = first; // copy constructor
    second.setValue(0, 99);

    DynamicBuffer third(2);
    third = first;                // copy assignment
    third = third;                // self-assignment: safe

    std::cout << first.getValue(0) << '\n';  // 10
    std::cout << second.getValue(0) << '\n'; // 99
    std::cout << third.getValue(0) << '\n';  // 10
}
```

### How the important parts work

1.  **Constructor:** allocates an array for this object.
2.  **Copy constructor:** allocates a different array and copies each
    element. The new object does not share the source's allocation.
3.  **Copy assignment:** checks self-assignment, prepares the new
    allocation first, then releases the old allocation and adopts the
    replacement.
4.  **Destructor:** releases the array exactly once for each object.
5.  **Result:** changing `second` does not change `first` or `third`.

Because the elements are `int`, copying them cannot throw. If allocation
fails during assignment, the old destination allocation has not yet been
deleted.

------------------------------------------------------------------------

## Practice --- `DynamicBuffer`

Implement or review a buffer class with: - A dynamic `int` array and a
size. - A constructor and destructor. - A deep-copy constructor. - A
deep-copy assignment operator with self-assignment protection. -
`setValue()` and `getValue()` with bounds checking.

**Tests:** copy a non-empty buffer, change the copy, assign into an
existing buffer, self-assign, and copy an empty buffer.

### Practice class diagram

``` mermaid
classDiagram
    class DynamicBuffer {
        -int* m_data
        -int m_size
        +DynamicBuffer(int size)
        +DynamicBuffer(const DynamicBuffer& other)
        +operator=(const DynamicBuffer& other) DynamicBuffer&
        +~DynamicBuffer()
        +setValue(int index, int value) void
        +getValue(int index) int
    }
```

## Homework --- `SimpleString`

Build a small string class that owns a dynamically allocated character
array.

**Requirements** - Store `char* m_data` and `int m_length`. - Construct
from `const char*`. - Implement destructor, deep-copy constructor, and
deep-copy assignment. - Implement `getLength()`. - Overload `operator[]`
with mutable and const versions. - Check indexes and throw
`std::out_of_range`. - Test copy independence, assignment, and
self-assignment.

### Homework class diagram

``` mermaid
classDiagram
    class SimpleString {
        -char* m_data
        -int m_length
        +SimpleString(const char* text)
        +SimpleString(const SimpleString& other)
        +operator=(const SimpleString& other) SimpleString&
        +~SimpleString()
        +getLength() int
        +operator[](int index) char&
        +operator[](int index) const char&
    }
```

**Important:** allocate `m_length + 1` characters because a C-style
string ends with the null character `\\0`. Copy that terminator too.

## Module 1 checklist

-   [x] Distinguish copy construction from copy assignment.
-   [x] Explain compiler-generated member-wise copying.
-   [x] Identify shallow-copy risks for owning raw pointers.
-   [x] Implement deep copy and safe self-assignment.
-   [x] Know when copying should be deleted.
-   [x] Understand reference-member copy behaviour.

**Key takeaway:** If a class manually owns a resource, its copy
behaviour must match its ownership policy. Correct copying means
deciding whether to duplicate, share, observe, or forbid ownership---not
blindly copying an address.
