# Module 2 --- Rule of Three (Modern C++)

> **Goal:** Understand how a class safely manages a resource it owns,
> especially dynamically allocated memory, when objects are copied and
> destroyed.
>
> These notes cover theory and worked examples only. **Practice
> exercises and homework are intentionally excluded.**

------------------------------------------------------------------------

## 1. The Rule of Three at a glance

The **Rule of Three** is a C++ guideline:

> If a class needs to define any one of these three special member
> functions, it will often need to define all three:
>
> 1.  Destructor
> 2.  Copy constructor
> 3.  Copy-assignment operator

This guideline is especially important when a class directly manages a
resource such as memory allocated with `new`.

Why do the three belong together?

-   The **constructor** establishes ownership of a resource.
-   The **copy constructor** explains how a new object obtains its own
    resource when copied.
-   The **copy-assignment operator** explains how an already-existing
    object replaces its resource with a copy of another object's
    resource.
-   The **destructor** releases the resource when the object is
    destroyed.

### The ownership lifecycle

``` mermaid
flowchart TD
    A["Create object"] --> B["Acquire resource"]
    B --> C{"How is object used?"}
    C -->|"Copy construction"| D["Create independent resource"]
    C -->|"Copy assignment"| E["Replace destination resource safely"]
    D --> F["Each object owns its own resource"]
    E --> F
    F --> G["Object lifetime ends"]
    G --> H["Destructor releases owned resource"]
```

A useful mental model: **every owning object must know exactly which
resource it owns and must release that resource exactly once.**

```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Simple example --- why the Rule of Three
matters`</strong>`{=html}
```{=html}
</summary>
```
``` cpp
class Buffer
{
private:
    int* m_data;
    int m_size;

public:
    explicit Buffer(int size)
        : m_data(new int[size]), m_size(size)
    {
    }

    ~Buffer()
    {
        delete[] m_data;
    }
};
```

This class allocates memory and releases it. But what happens if we copy
it?

``` cpp
Buffer first(5);
Buffer second = first;
```

Without a custom copy constructor, the compiler-generated copy performs
member-wise copying. Both objects receive the same pointer value. They
now appear to own the same allocation.

When both destructors run, the same allocation can be deleted twice.
That is undefined behavior.

The destructor alone is therefore not enough. The class also needs
correct copying semantics---or it must prohibit copying.

```{=html}
</details>
```

------------------------------------------------------------------------

## 2. Destructor

A **destructor** is a special member function called automatically when
an object's lifetime ends. It is commonly used to release resources
owned by the object.

### Syntax and key rules

``` cpp
class Example
{
public:
    ~Example()
    {
        // Release resources owned by this object.
    }
};
```

-   Its name is the class name preceded by `~`.
-   It has no return type and takes no parameters.
-   A class has only one destructor.
-   It cannot be overloaded.
-   It is called automatically when an object is destroyed.
-   A destructor should generally not allow exceptions to escape.

### When does it run?

``` cpp
#include <iostream>

class Demo
{
public:
    Demo()
    {
        std::cout << "Constructor\n";
    }

    ~Demo()
    {
        std::cout << "Destructor\n";
    }
};

int main()
{
    Demo first;

    {
        Demo second;
    } // second is destroyed here

} // first is destroyed here
```

Output:

``` text
Constructor
Constructor
Destructor
Destructor
```

Local automatic objects are destroyed in the **reverse order of their
construction**.

### Dynamically allocated objects

``` cpp
Demo* ptr = new Demo;

delete ptr; // Calls the destructor, then releases the object's storage.
```

Important distinction:

-   A local pointer going out of scope does **not** automatically delete
    the object it points to.
-   `delete ptr` destroys one object created with `new`.
-   `delete[] ptr` destroys an array created with `new[]`.

  Allocation      Correct release
  --------------- -----------------
  `new int`       `delete`
  `new int[10]`   `delete[]`

Using the wrong form of delete is undefined behavior.

### Visual lifetime

``` mermaid
sequenceDiagram
    participant M as main()
    participant A as first
    participant B as second
    M->>A: Construct
    M->>B: Construct inside scope
    Note over B: Inner scope ends
    M->>B: Destructor
    Note over A: main() ends
    M->>A: Destructor
```

```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Easy example --- a class that owns an
array`</strong>`{=html}
```{=html}
</summary>
```
``` cpp
#include <iostream>

class NumberList
{
private:
    int* m_values;
    int m_size;

public:
    explicit NumberList(int size)
        : m_values(new int[size]), m_size(size)
    {
        std::cout << "Memory acquired\n";
    }

    ~NumberList()
    {
        delete[] m_values;
        std::cout << "Memory released\n";
    }
};

int main()
{
    NumberList numbers(4);
}
```

When `numbers` reaches the end of its scope, its destructor runs and
releases the array.

In modern C++, prefer `std::vector<int>` for this kind of ownership. It
manages the array automatically.

```{=html}
</details>
```

------------------------------------------------------------------------

## 3. Copy constructor

A **copy constructor** creates a new object using an existing object of
the same class.

### Syntax

``` cpp
ClassName(const ClassName& other);
```

The parameter is normally a `const` reference because:

-   Passing by reference avoids making another copy.
-   `const` prevents the source object from being modified.

### When is it called?

``` cpp
Buffer first(5);
Buffer second = first; // Copy construction
Buffer third(first);   // Copy construction
```

In both statements, a new object is being created from an existing
object.

### The shallow-copy problem

If the compiler-generated copy constructor is used, members are copied
individually. For a raw pointer, this copies the **address**, not the
dynamically allocated data.

``` mermaid
flowchart TD
    A["first.m_data"] --> M["One allocated memory block"]
    B["second.m_data"] --> M
    M --> C["Both objects point to the same allocation"]
    C --> D["Danger: two objects may try to delete it"]
```

### Deep copy

A deep-copy constructor allocates a separate block and copies the
values.

``` mermaid
flowchart TD
    A["first.m_data"] --> M1["Original memory: 10, 20, 30"]
    B["second.m_data"] --> M2["New memory: 10, 20, 30"]
    M1 -. "separate allocation" .- M2
```

```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Easy example --- deep-copy
constructor`</strong>`{=html}
```{=html}
</summary>
```
``` cpp
#include <algorithm>
#include <iostream>

class Buffer
{
private:
    int* m_data;
    int m_size;

public:
    explicit Buffer(int size)
        : m_data(size > 0 ? new int[size]{} : nullptr),
          m_size(size)
    {
    }

    // Deep-copy constructor
    Buffer(const Buffer& other)
        : m_data(other.m_size > 0 ? new int[other.m_size] : nullptr),
          m_size(other.m_size)
    {
        if (m_size > 0)
        {
            std::copy(other.m_data,
                      other.m_data + m_size,
                      m_data);
        }
    }

    ~Buffer()
    {
        delete[] m_data;
    }
};
```

For a non-empty source, the new object receives a separate allocation
containing the same values. For an empty source, it remains empty.

The important property is independence: changing one buffer's elements
does not change the other's elements.

```{=html}
</details>
```

------------------------------------------------------------------------

## 4. Copy-assignment operator

The **copy-assignment operator** copies the state of an existing object
into another object that already exists.

### Syntax

``` cpp
ClassName& operator=(const ClassName& other);
```

Example:

``` cpp
Buffer first(5);
Buffer second(3);

second = first; // Copy assignment
```

`second` already exists. Assignment must replace its current contents
with a copy of `first`.

### Copy construction vs copy assignment

  -----------------------------------------------------------------------
  Copy construction                   Copy assignment
  ----------------------------------- -----------------------------------
  Creates a new object                Updates an existing object

  `Buffer b = a;`                     `b = a;`

  Copy constructor runs               Copy-assignment operator runs

  No old destination resource to      Existing destination resource may
  replace                             need releasing
  -----------------------------------------------------------------------

### Safe assignment sequence

A manually managed resource needs careful handling:

1.  Check for self-assignment.
2.  Allocate replacement memory.
3.  Copy the source data into it.
4.  Release the destination's old memory.
5.  Store the new pointer and size.
6.  Return `*this` by reference.

Why allocate before deleting? If allocation fails, the destination still
owns its original resource.

```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Easy example --- safe copy assignment`</strong>`{=html}
```{=html}
</summary>
```
``` cpp
#include <algorithm>

class Buffer
{
private:
    int* m_data;
    int m_size;

public:
    explicit Buffer(int size)
        : m_data(size > 0 ? new int[size]{} : nullptr),
          m_size(size)
    {
    }

    Buffer(const Buffer& other)
        : m_data(other.m_size > 0 ? new int[other.m_size] : nullptr),
          m_size(other.m_size)
    {
        if (m_size > 0)
        {
            std::copy(other.m_data,
                      other.m_data + m_size,
                      m_data);
        }
    }

    Buffer& operator=(const Buffer& other)
    {
        if (this == &other)
        {
            return *this;
        }

        int* newData = nullptr;

        if (other.m_size > 0)
        {
            newData = new int[other.m_size];

            std::copy(other.m_data,
                      other.m_data + other.m_size,
                      newData);
        }

        delete[] m_data;

        m_data = newData;
        m_size = other.m_size;

        return *this;
    }

    ~Buffer()
    {
        delete[] m_data;
    }
};
```

This example demonstrates the core safety sequence. It handles
self-assignment and leaves the old destination data intact if the new
allocation throws.

```{=html}
</details>
```

------------------------------------------------------------------------

## 5. Resource-owning classes

A **resource-owning class** is a class responsible for acquiring,
managing, and releasing a resource.

Resources include:

-   Dynamically allocated memory.
-   Files and file handles.
-   Network connections.
-   Operating-system handles.
-   Locks and other exclusive system resources.

For example, a class that calls `new[]` and later calls `delete[]`
directly owns that allocation.

### Ownership responsibility

``` mermaid
flowchart TD
    A["Resource-owning object"] --> B["Acquire resource"]
    B --> C["Use resource"]
    C --> D{"Object copied?"}
    D -->|"Yes"| E["Define safe copy behavior or disable copying"]
    D -->|"No"| F["Continue using resource"]
    E --> G["Release each owned resource exactly once"]
    F --> G
```

A class containing only ordinary value members often does not need
custom copy operations. For example, `std::string` and `std::vector`
already manage their own resources and implement appropriate copying
behavior.

This is one reason modern C++ encourages using standard library
resource-managing types instead of directly managing raw resources.

```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Easy example --- direct ownership vs delegated
ownership`</strong>`{=html}
```{=html}
</summary>
```
**Direct raw-pointer ownership:**

``` cpp
class RawArray
{
private:
    int* m_data;

public:
    RawArray()
        : m_data(new int[10])
    {
    }

    ~RawArray()
    {
        delete[] m_data;
    }

    // Copy behavior must also be designed correctly.
};
```

**Using a standard library owner:**

``` cpp
#include <vector>

class SafeArray
{
private:
    std::vector<int> m_data;

public:
    SafeArray()
        : m_data(10)
    {
    }

    // The vector manages its own memory.
    // Compiler-generated copying is normally correct.
};
```

The second class delegates memory ownership to `std::vector`.

```{=html}
</details>
```

------------------------------------------------------------------------

## 6. Double deletion prevention

**Double deletion** happens when the same resource is released more than
once.

It often occurs when two objects hold the same raw pointer and both
believe they own it.

### How it happens

``` cpp
int* first = new int(42);
int* second = first;

delete first;
delete second; // Undefined behavior: same allocation is deleted again.
```

The second `delete` is invalid. Deleting memory does not automatically
set every pointer to that memory to `nullptr`.

### Why shallow copying causes it

``` mermaid
flowchart TD
    A["Object A owns pointer P"] --> R["Allocation P"]
    B["Shallow-copy Object B gets pointer P"] --> R
    A --> C["Destructor A: delete P"]
    B --> D["Destructor B: delete P again"]
    D --> E["Undefined behavior"]
```

### Prevention strategies

1.  Use a deep copy so each copied object owns a separate allocation.
2.  Use `= delete` to prohibit copying when ownership must remain
    exclusive.
3.  Prefer `std::vector`, `std::string`, `std::unique_ptr`, or other
    RAII types where appropriate.
4.  Never delete the same owned resource twice.

Setting one pointer to `nullptr` after deletion can prevent accidental
reuse through that pointer, but it does not repair other aliases that
still contain the old address.

```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Easy example --- safe independent
copies`</strong>`{=html}
```{=html}
</summary>
```
``` cpp
#include <iostream>

class Value
{
private:
    int* m_data;

public:
    explicit Value(int number)
        : m_data(new int(number))
    {
    }

    Value(const Value& other)
        : m_data(new int(*other.m_data))
    {
    }

    ~Value()
    {
        delete m_data;
    }

    int get() const
    {
        return *m_data;
    }
};

int main()
{
    Value first(42);
    Value second = first;

    std::cout << first.get() << '\n';
    std::cout << second.get() << '\n';
}
```

The copy constructor allocates a separate integer. Each object therefore
releases its own allocation.

```{=html}
</details>
```

------------------------------------------------------------------------

## 7. Memory leak prevention

A **memory leak** occurs when dynamically allocated memory is no longer
reachable through the program's ownership logic and cannot be released.

### A common leak

``` cpp
void process()
{
    int* data = new int[100];

    data = new int[200]; // First allocation's address is lost.
    delete[] data;       // Releases only the second allocation.
}
```

The first allocation is leaked because its address was overwritten.

### Leak vs double deletion vs dangling pointer

  -----------------------------------------------------------------------
  Problem                             Meaning
  ----------------------------------- -----------------------------------
  Memory leak                         Allocated resource is not released

  Double deletion                     Same allocation is released more
                                      than once

  Dangling pointer                    Pointer refers to an object or
                                      allocation whose lifetime has ended
  -----------------------------------------------------------------------

### How to prevent leaks

-   Pair every raw `new` with the correct `delete` or `delete[]`.
-   Ensure every exit path releases manually owned resources.
-   Avoid overwriting the only pointer to an allocation.
-   Prefer RAII types such as `std::vector`, `std::string`, and smart
    pointers.
-   In copy assignment, prepare replacement data safely before releasing
    the old resource.

```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Easy example --- raw allocation vs
RAII`</strong>`{=html}
```{=html}
</summary>
```
**Manual management:**

``` cpp
void process()
{
    int* values = new int[100];

    // Work with values...

    delete[] values;
}
```

This is easy to get wrong if the function gains early returns or
operations that throw exceptions.

**RAII management:**

``` cpp
#include <vector>

void process()
{
    std::vector<int> values(100);

    // Work with values...

} // vector automatically releases its memory
```

The vector's destructor releases its allocation, including when the
function exits early or stack unwinding occurs.

```{=html}
</details>
```

------------------------------------------------------------------------

## 8. Copy-and-swap introduction

**Copy-and-swap** is an idiom for implementing copy assignment safely.

The idea:

1.  Receive the source object by value. This creates a temporary copy.
2.  Swap the temporary's resources with the destination's resources.
3.  Let the temporary be destroyed. It now owns and releases the
    destination's old resources.

### Visual flow

``` mermaid
flowchart TD
    A["destination owns OLD data"] --> B["Create temporary COPY of source"]
    B --> C["Swap destination and temporary resources"]
    C --> D["destination owns NEW copied data"]
    C --> E["temporary owns OLD destination data"]
    E --> F["Temporary destructor releases OLD data"]
```

### Why pass the parameter by value?

``` cpp
Buffer& operator=(Buffer other)
{
    swap(*this, other);
    return *this;
}
```

The by-value parameter `other` is a separate temporary object. When an
lvalue is assigned, it is copy-constructed from the source. If that copy
fails, the function body is never entered and the destination remains
unchanged.

### Strong exception guarantee

If creating the temporary copy throws an exception, the destination has
not yet been modified. A properly implemented `swap` should be
`noexcept`, so exchanging the resources does not introduce another
failure point.

```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Easy example --- copy-and-swap Buffer`</strong>`{=html}
```{=html}
</summary>
```
``` cpp
#include <algorithm>

class Buffer
{
private:
    int* m_data;
    int m_size;

public:
    explicit Buffer(int size)
        : m_data(size > 0 ? new int[size]{} : nullptr),
          m_size(size)
    {
    }

    Buffer(const Buffer& other)
        : m_data(other.m_size > 0 ? new int[other.m_size] : nullptr),
          m_size(other.m_size)
    {
        if (m_size > 0)
        {
            std::copy(other.m_data,
                      other.m_data + m_size,
                      m_data);
        }
    }

    friend void swap(Buffer& left, Buffer& right) noexcept
    {
        using std::swap;
        swap(left.m_data, right.m_data);
        swap(left.m_size, right.m_size);
    }

    Buffer& operator=(Buffer other)
    {
        swap(*this, other);
        return *this;
    }

    ~Buffer()
    {
        delete[] m_data;
    }
};
```

After the swap, `*this` owns the copied data. The local parameter
`other` owns the destination's former data. When `other` goes out of
scope, its destructor releases that old allocation.

**Self-assignment:** `buffer = buffer;` is safe. The temporary is a deep
copy of the object; swapping it with the original leaves the original
valid, and the temporary releases the old allocation.

**Trade-off:** For lvalue assignment, making the temporary requires a
copy and allocation. Copy-and-swap is clear and robust, but it is not
automatically the fastest possible assignment implementation.

```{=html}
</details>
```

------------------------------------------------------------------------

## 9. When copying should be disabled

Not every class should be copyable.

Copying is inappropriate when two objects cannot safely or meaningfully
share or duplicate the same resource. Examples include:

-   A wrapper that represents one exclusive database connection.
-   A mutex.
-   An object that owns a unique operating-system resource.
-   A type whose identity must remain unique.

C++ allows copy operations to be explicitly deleted with `= delete`.

### Syntax

``` cpp
ClassName(const ClassName&) = delete;
ClassName& operator=(const ClassName&) = delete;
```

These declarations prevent copy construction and copy assignment.

```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Easy example --- non-copyable
connection`</strong>`{=html}
```{=html}
</summary>
```
``` cpp
#include <iostream>

class DatabaseConnection
{
public:
    DatabaseConnection()
    {
        std::cout << "Connection opened\n";
    }

    ~DatabaseConnection()
    {
        std::cout << "Connection closed\n";
    }

    DatabaseConnection(const DatabaseConnection&) = delete;
    DatabaseConnection& operator=(const DatabaseConnection&) = delete;
};

int main()
{
    DatabaseConnection first;

    // DatabaseConnection second = first; // Compile-time error
    // DatabaseConnection third;
    // third = first;                      // Compile-time error
}
```

The class explicitly says that its connection must not be duplicated
through copying.

```{=html}
</details>
```
### Copying and moving are separate capabilities

Deleting copy operations does **not** mean moving must also be disabled.

A type can prohibit copying while allowing ownership to be transferred
through move operations. For example, `std::unique_ptr` is move-only: it
cannot be copied, but it can be moved.

Also remember:

-   `= delete` explicitly disables a function.
-   `= default` asks the compiler to provide its normal implementation
    where possible.
-   `= 0` declares a pure virtual function; it is unrelated to deleting
    copy operations.

------------------------------------------------------------------------

## 10. Putting the Rule of Three together

Here is a compact example combining a destructor, deep-copy constructor,
and safe copy assignment.

```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Complete example --- DynamicBuffer using the Rule of
Three`</strong>`{=html}
```{=html}
</summary>
```
``` cpp
#include <algorithm>
#include <iostream>

class DynamicBuffer
{
private:
    int* m_data;
    int m_size;

public:
    explicit DynamicBuffer(int size)
        : m_data(size > 0 ? new int[size]{} : nullptr),
          m_size(size)
    {
        std::cout << "Constructor\n";
    }

    // 1. Copy constructor: create an independent allocation.
    DynamicBuffer(const DynamicBuffer& other)
        : m_data(other.m_size > 0 ? new int[other.m_size] : nullptr),
          m_size(other.m_size)
    {
        if (m_size > 0)
        {
            std::copy(other.m_data,
                      other.m_data + m_size,
                      m_data);
        }

        std::cout << "Copy constructor\n";
    }

    // 2. Copy assignment: safely replace the current allocation.
    DynamicBuffer& operator=(const DynamicBuffer& other)
    {
        if (this == &other)
        {
            return *this;
        }

        int* newData = nullptr;

        if (other.m_size > 0)
        {
            newData = new int[other.m_size];

            std::copy(other.m_data,
                      other.m_data + other.m_size,
                      newData);
        }

        delete[] m_data;

        m_data = newData;
        m_size = other.m_size;

        std::cout << "Copy assignment\n";
        return *this;
    }

    // 3. Destructor: release the owned allocation.
    ~DynamicBuffer()
    {
        delete[] m_data;
        std::cout << "Destructor\n";
    }

    void setValue(int index, int value)
    {
        if (index < 0 || index >= m_size)
        {
            return;
        }

        m_data[index] = value;
    }

    int getValue(int index) const
    {
        if (index < 0 || index >= m_size)
        {
            return 0;
        }

        return m_data[index];
    }

    int size() const
    {
        return m_size;
    }
};

int main()
{
    DynamicBuffer first(3);
    first.setValue(0, 100);

    DynamicBuffer second = first; // Copy constructor
    second.setValue(0, 500);

    std::cout << first.getValue(0) << '\n';  // 100
    std::cout << second.getValue(0) << '\n'; // 500

    DynamicBuffer third(2);
    third = first; // Copy assignment

    third = third; // Self-assignment: safe

    std::cout << third.getValue(0) << '\n'; // 100
}
```

### What this example guarantees

-   Each non-empty object owns its own allocation.
-   Copy construction performs a deep copy.
-   Copy assignment protects against self-assignment.
-   Replacement memory is allocated before the old memory is released.
-   Each object's destructor releases its own allocation.
-   Empty buffers are represented by `nullptr` and size `0`.

```{=html}
</details>
```

------------------------------------------------------------------------

## 11. Common mistakes to remember

  -----------------------------------------------------------------------
  Mistake                 Why it is dangerous     Better approach
  ----------------------- ----------------------- -----------------------
  Relying on shallow      Multiple objects may    Implement deep copying
  copying for an owning   delete the same         or disable copying
  raw pointer             allocation              

  Forgetting the          Owned resources leak    Release the resource or
  destructor                                      use RAII

  Deleting destination    Allocation failure can  Allocate and copy first
  memory before           leave the object        
  allocating replacement  damaged                 

  Forgetting              Can destroy data before Check `this == &other`
  self-assignment         copying it              
  handling in manual                              
  assignment                                      

  Using `delete` for an   Undefined behavior      Use `delete[]`
  array                                           

  Assuming a pointer is   The pointer remains     Do not reuse it;
  null after `delete`     dangling                optionally set it to
                                                  `nullptr`

  Copying an exclusive    Two objects may claim   Delete copy operations
  resource                one unique resource     
  -----------------------------------------------------------------------

------------------------------------------------------------------------

## 12. Final summary

The Rule of Three is about **resource ownership and object lifetime**.

  -----------------------------------------------------------------------
  Special member                      Responsibility
  ----------------------------------- -----------------------------------
  Destructor                          Release the resource owned by this
                                      object

  Copy constructor                    Create a new object with its own
                                      appropriate copy of the resource

  Copy-assignment operator            Safely replace an existing object's
                                      resource and state
  -----------------------------------------------------------------------

Keep these ideas in mind:

1.  A raw pointer does not automatically communicate ownership.
2.  A shallow copy copies a pointer value, not the allocation it points
    to.
3.  Deep copying gives each object independent ownership.
4.  Copy assignment must account for the destination's old resource and
    self-assignment.
5.  Copy-and-swap is a useful technique for safe assignment.
6.  If copying has no valid meaning, explicitly delete the copy
    operations.
7.  Prefer RAII types such as `std::vector`, `std::string`, and smart
    pointers in modern C++.

> **Modern C++ note:** The Rule of Three is an important foundation. In
> modern C++, the Rule of Five adds move construction and move
> assignment, while the Rule of Zero encourages designing classes so
> resource management is delegated to well-designed member types.
