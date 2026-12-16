# MODULE R6 — Rule of Five

> **Goal:** Learn how a C++ class safely manages a resource that it owns, such as a dynamic array, character buffer, image pixels, file handle, or packet data.
>
> **Main idea:** When a class owns a resource manually, its destructor, copy operations, and move operations must agree about who owns that resource and who is responsible for releasing it.

These notes use C++17. Each complete class example is independent. Do not paste all examples into one file unchanged because each example has its own class and some have their own `main()` function.

---

## 1. What exactly is the Rule of Five?

C++ gives a class five important special member functions for managing the lifetime and transfer of objects.

| Special member | Typical declaration | When it is used |
|---|---|---|
| Destructor | `~T()` | When an object is destroyed |
| Copy constructor | `T(const T& other)` | When a new object is created as a copy of another object |
| Copy assignment | `T& operator=(const T& other)` | When an existing object is assigned from another object |
| Move constructor | `T(T&& other)` | When a new object takes resources from an expiring object |
| Move assignment | `T& operator=(T&& other)` | When an existing object takes resources from an expiring object |

The **Rule of Five** says:

> If a class needs to define or manage one of these five operations because it manually owns a resource, it will usually need to consider all five.

It does not mean every class must manually write all five functions. It means you must think about all five whenever your class manages ownership itself.

### Why do we need five functions?

Imagine this class:

```cpp
class Buffer
{
private:
    int* m_data;
};
```

`m_data` is only a pointer. It stores an address. It does not automatically manage the memory at that address.

Suppose a `Buffer` object allocates an array using `new[]`:

```cpp
m_data = new int[5];
```

Now the object owns a resource: the allocated array. It must release that array exactly once.

But what should happen when the object is copied? What happens when it is moved? What happens when the destination already owns another array? The five special members answer these questions.

---

## 2. The most important concept: ownership

Before learning the five functions separately, understand this rule:

**For every allocated resource, exactly one live owner should be responsible for releasing it.**

For the raw-pointer examples in this module, we will use this invariant:

```text
Normal owning object:
    m_data points to its own allocation
    m_size tells how many elements belong to the allocation

Empty object:
    m_data == nullptr
    m_size == 0

Moved-from object:
    m_data == nullptr
    m_size == 0
```

A moved-from object is still a valid object. It is simply empty and no longer owns the resource it transferred.

### Shallow copy — the dangerous default for an owning pointer

Suppose `first.m_data` points to one allocated array. A normal pointer copy copies only the address:

```text
first.m_data  -----------+
                         |
                         v
                    [10][20][30]
                         ^
                         |
second.m_data  ----------+
```

Now both objects believe they own the same allocation. When both destructors call `delete[]`, the program has undefined behavior (commonly a double-free error).

This is called a **shallow copy**: the pointer value is copied, not the resource itself.

### Deep copy — each object receives its own allocation

A deep copy allocates another array and copies the values:

```text
first.m_data  --------> [10][20][30]

second.m_data --------> [10][20][30]
                         separate allocation
```

Now each object owns a different allocation. Each destructor can safely release its own memory.

### Copy versus move at a glance

| Operation | What happens to memory? | What happens to source? |
|---|---|---|
| Deep copy | A new allocation is created and values are duplicated | Source remains unchanged |
| Move | The pointer/address is transferred; no duplicate allocation is needed | Source is reset to an empty valid state |

![Animated Rule of Five resource lifecycle](module_r6_assets/rule_of_five_animation.gif)

*The animation walks through copying, moving, assignment, and destruction. The source object becomes empty after a move, but remains valid.*

---

## 3. The five special member functions, one by one

We will use a dynamic integer buffer as the running example.

### 3.1 Destructor — release what the object owns

The destructor runs when an object is destroyed, for example when it goes out of scope or when it is deleted through a pointer.

```cpp
~DynamicBuffer() noexcept
{
    delete[] m_data;
}
```

Important points:

- Use `delete[]` for memory allocated with `new[]`.
- Use `delete` for memory allocated with a single-object `new`.
- `delete[] nullptr` is safe, so the destructor does not need an `if` check.
- The destructor must not allow an exception to escape. Resource cleanup should not throw.
- A moved-from object has `m_data == nullptr`; its destructor is still safe.

**Think of the destructor as the cleanup responsibility of the current owner.** It must not release memory owned by another object.

### 3.2 Copy constructor — create a separate resource for the new object

Signature:

```cpp
DynamicBuffer(const DynamicBuffer& other);
```

Example use:

```cpp
DynamicBuffer first(5);
DynamicBuffer second(first); // copy constructor
```

The new object does not already own a resource. The copy constructor must create one for it.

Typical steps:

1. Read the source size.
2. Allocate a new array of that size.
3. Copy the elements into the new array.
4. Store the new pointer and size in the destination object.
5. Do not change the source.

```cpp
DynamicBuffer(const DynamicBuffer& other)
    : m_data(other.m_size > 0 ? new int[other.m_size] : nullptr),
      m_size(other.m_size)
{
    if (m_size > 0)
    {
        std::copy_n(other.m_data, m_size, m_data);
    }
}
```

This is a deep copy because `new int[...]` creates a different allocation.

**Why is the parameter `const DynamicBuffer&`?** The source should not be modified, and a reference avoids making another copy just to call the copy constructor.

### 3.3 Copy assignment — replace a resource the destination already owns

Signature:

```cpp
DynamicBuffer& operator=(const DynamicBuffer& other);
```

Example:

```cpp
DynamicBuffer first(3);
DynamicBuffer second(8);
second = first; // copy assignment
```

This is different from copy construction. `second` already exists and may already own an array. We must not overwrite its pointer before releasing or safely replacing its old allocation.

A reliable pattern is **copy-and-swap**:

```cpp
DynamicBuffer& operator=(const DynamicBuffer& other)
{
    if (this != &other)
    {
        DynamicBuffer temporary(other); // may throw; *this is unchanged
        swap(temporary);                // exchange ownership
    }
    return *this;
}
```

What happens?

1. `temporary` is deep-copied from `other`.
2. If allocation fails, construction of `temporary` fails and the destination remains unchanged.
3. `swap` gives the destination the copied allocation.
4. `temporary` now owns the destination's old allocation.
5. At the end of the function, `temporary` is destroyed and releases that old allocation.

This gives the **strong exception guarantee**: if the copy cannot be completed, the original destination remains unchanged.

The `this != &other` check makes self-copy assignment explicit. Copy-and-swap can also handle self-copy correctly without the check, but the check avoids an unnecessary allocation.

### 3.4 Move constructor — transfer ownership into a new object

Signature:

```cpp
DynamicBuffer(DynamicBuffer&& other) noexcept;
```

Example:

```cpp
DynamicBuffer first(5);
DynamicBuffer second(std::move(first)); // move constructor
```

`std::move(first)` does not move anything by itself. It converts `first` into an expression that can bind to a move constructor. The move constructor performs the transfer.

Typical steps:

1. Give the destination the source pointer.
2. Give the destination the source size.
3. Reset the source pointer to `nullptr`.
4. Reset the source size to `0`.

```cpp
DynamicBuffer(DynamicBuffer&& other) noexcept
    : m_data(std::exchange(other.m_data, nullptr)),
      m_size(std::exchange(other.m_size, 0))
{
}
```

`std::exchange(oldValue, replacement)` returns the old value and stores the replacement in the original variable. Here it transfers the pointer and resets the source in one expression.

Why is `noexcept` appropriate here?

- Moving an `int*` pointer cannot throw.
- Moving a `std::size_t` value cannot throw.
- Resetting those values cannot throw.
- There is no allocation during this operation.

Only mark an operation `noexcept` when its implementation really cannot let an exception escape. This connects to Module R5: standard containers such as `std::vector` can use a non-throwing move more confidently during reallocation.

### 3.5 Move assignment — release destination's old resource, then take source's resource

Signature:

```cpp
DynamicBuffer& operator=(DynamicBuffer&& other) noexcept;
```

Example:

```cpp
DynamicBuffer first(5);
DynamicBuffer second(10);
second = std::move(first); // move assignment
```

The destination `second` already owns memory. We must release that old memory before replacing its pointer.

```cpp
DynamicBuffer& operator=(DynamicBuffer&& other) noexcept
{
    if (this != &other)
    {
        delete[] m_data; // release destination's old allocation

        m_data = std::exchange(other.m_data, nullptr);
        m_size = std::exchange(other.m_size, 0);
    }

    return *this;
}
```

The self-move check matters. Without it, an expression such as `buffer = std::move(buffer)` could delete the resource and then try to take it from the same object.

After a successful move assignment:

- Destination owns the resource that previously belonged to the source.
- Source is empty (`nullptr`, `0`).
- Destination's old resource has been released.

### One-minute memory rule

```text
COPY:
    allocate a second resource
    duplicate the values
    keep source unchanged

MOVE:
    transfer the resource address
    reset source to empty
    do not duplicate the resource

DESTROY:
    release the resource currently owned by this object
```

---

## 4. Why copy construction and copy assignment are different

This distinction is extremely important in interviews and in real code.

| Copy constructor | Copy assignment |
|---|---|
| Creates a new object | Works with an already-existing object |
| Destination has no previous resource | Destination may already own a resource |
| Example: `Buffer b(a);` | Example: `b = a;` |
| Must allocate/copy for the new object | Must safely replace destination's old contents |

Likewise:

| Move constructor | Move assignment |
|---|---|
| Creates a new object by taking ownership | Existing destination takes ownership |
| Example: `Buffer b(std::move(a));` | Example: `b = std::move(a);` |
| No previous destination resource to release | Must release destination's old resource first |

---

## 5. Rule of Three, Rule of Five, and Rule of Zero

### Rule of Three

Before move semantics were introduced, the common guideline was:

> If a class needs a custom destructor, copy constructor, or copy assignment operator, it probably needs all three.

Why? A custom destructor often means the class owns a resource. A default copy would copy only a raw pointer, which is unsafe. Deep-copy behavior must then be defined for both copying a new object and assigning to an existing object.

### Rule of Five

C++11 introduced move operations. When a class manually manages ownership, also consider:

- Move constructor
- Move assignment operator

That gives the five special members.

### Rule of Zero

The best modern C++ design is often to avoid manually managing raw resources at all. Use a standard RAII type that already manages the resource:

- `std::vector<int>` for a dynamic array of integers
- `std::string` for text
- `std::unique_ptr<T[]>` for exclusive ownership of a dynamic array
- `std::unique_ptr<T>` for exclusive ownership of one object
- `std::shared_ptr<T>` only when shared ownership is truly needed

Then your class may not need to write any of the five functions. The member types already know how to copy, move, and destroy themselves.

Example:

```cpp
#include <vector>

class ModernBuffer
{
private:
    std::vector<int> m_data;

public:
    explicit ModernBuffer(std::size_t size)
        : m_data(size)
    {
    }

    // No custom destructor, copy, or move operations required.
};
```

This is the **Rule of Zero**. In this module, we still implement the five functions manually because the goal is to understand ownership mechanics.

---

## 6. How C++ generates or suppresses special member functions

C++ can generate some special members automatically, but declaring one operation can affect the others. This is a common source of confusion.

### Practical rules to remember

- A default constructor is implicitly declared only when you have not declared any constructor yourself.
- A copy constructor and copy assignment operator are normally available implicitly, unless the class's members or bases make them unavailable.
- If you declare a move constructor or move assignment operator, the compiler does not automatically provide the ordinary copy operations for you; implicitly declared copy operations are defined as deleted in this situation.
- The compiler implicitly declares move operations only when you have not user-declared a copy constructor, move constructor, copy assignment operator, move assignment operator, or destructor.
- Therefore, declaring your own destructor is enough to stop the compiler from implicitly declaring move operations.

The practical lesson is simple: **once you start manually defining ownership-related special members, explicitly decide what should happen to the remaining operations.**

### `= default`

Use `= default` to request the compiler-generated implementation.

```cpp
class Point
{
public:
    Point() = default;
    Point(const Point&) = default;
    Point& operator=(const Point&) = default;
};
```

This is useful when you want to state your intention clearly or when another declaration has suppressed an operation you still want.

Be careful: defaulting a copy operation for a class containing a raw owning pointer still performs a memberwise pointer copy. `= default` does not magically make a raw pointer deep-copy its allocation.

### `= delete`

Use `= delete` to explicitly forbid an operation.

```cpp
class NoCopy
{
public:
    NoCopy() = default;

    NoCopy(const NoCopy&) = delete;
    NoCopy& operator=(const NoCopy&) = delete;
};
```

A deleted function is known to the compiler, but calling it is a compile-time error.

---

## 7. Copyable, movable, move-only, and immovable classes

### 7.1 Copyable and movable

A class is designed to support both copying and moving when both operations make sense.

Example: a value-like buffer that deep-copies its contents but can also transfer its allocation efficiently.

```cpp
DynamicBuffer a(10);
DynamicBuffer b = a;            // independent deep copy
DynamicBuffer c = std::move(a); // transfer ownership
```

### 7.2 Move-only

Some resources should have only one owner. Copying them would either be meaningless or would create an unsafe duplicate owner.

`std::unique_ptr` is a familiar move-only type:

```cpp
#include <memory>
#include <utility>

int main()
{
    std::unique_ptr<int> first = std::make_unique<int>(42);

    // std::unique_ptr<int> second = first; // ERROR: copying is deleted

    std::unique_ptr<int> second = std::move(first);
    // first is empty; second owns the integer
}
```

A move-only class usually deletes copying and provides moving:

```cpp
class MoveOnlyExample
{
public:
    MoveOnlyExample() = default;

    MoveOnlyExample(const MoveOnlyExample&) = delete;
    MoveOnlyExample& operator=(const MoveOnlyExample&) = delete;

    MoveOnlyExample(MoveOnlyExample&&) noexcept = default;
    MoveOnlyExample& operator=(MoveOnlyExample&&) noexcept = default;
};
```

This example has no raw resource of its own, so defaulted moves are appropriate. If it contained a raw owning pointer, a defaulted move would merely copy the pointer value and would not reset the source. Raw owning pointers need custom transfer logic or, preferably, a suitable RAII member.

### 7.3 Immovable

Some objects must stay at the same identity or location and should neither be copied nor moved.

```cpp
class Immovable
{
public:
    Immovable() = default;

    Immovable(const Immovable&) = delete;
    Immovable& operator=(const Immovable&) = delete;

    Immovable(Immovable&&) = delete;
    Immovable& operator=(Immovable&&) = delete;
};
```

A `std::mutex` is a familiar example of a standard-library type that cannot be copied or moved.

---

## 8. UML and flow diagrams

### 8.1 UML class diagram for an owning buffer

```mermaid
classDiagram
    class DynamicBuffer {
      -int* m_data
      -size_t m_size
      +DynamicBuffer()
      +DynamicBuffer(size_t size)
      +DynamicBuffer(const DynamicBuffer& other)
      +operator=(const DynamicBuffer& other) DynamicBuffer&
      +DynamicBuffer(DynamicBuffer&& other) noexcept
      +operator=(DynamicBuffer&& other) DynamicBuffer&
      +~DynamicBuffer()
      +swap(DynamicBuffer& other) noexcept void
      +size() const size_t
      +at(size_t index) int&
    }
```

### 8.2 Copy constructor flow

```mermaid
flowchart TD
    A[Start copy construction] --> B[Read source size]
    B --> C{Is size greater than zero?}
    C -- No --> D[Set destination pointer to nullptr]
    C -- Yes --> E[Allocate a new array]
    E --> F[Copy source values into new array]
    D --> G[Finish destination object]
    F --> G
    G --> H[Source remains unchanged]
```

### 8.3 Move constructor flow

```mermaid
flowchart TD
    A[Start move construction] --> B[Take source pointer]
    B --> C[Take source size]
    C --> D[Set source pointer to nullptr]
    D --> E[Set source size to zero]
    E --> F[Finish: destination owns resource]
```

### 8.4 Move assignment flow

```mermaid
flowchart TD
    A[Start move assignment] --> B{Are source and destination same object?}
    B -- Yes --> C[Do nothing]
    B -- No --> D[Release destination's old resource]
    D --> E[Take source pointer and size]
    E --> F[Reset source to empty]
    C --> G[Return destination reference]
    F --> G
```

### 8.5 Object lifecycle summary

```mermaid
stateDiagram-v2
    [*] --> Empty
    Empty --> OwnsResource: allocate / construct with size
    OwnsResource --> OwnsResource: deep copy creates another owner
    OwnsResource --> Empty: move source is reset
    OwnsResource --> Destroyed: destructor releases resource
    Empty --> Destroyed: destructor of empty object
    Destroyed --> [*]
```

These diagrams are static Mermaid diagrams. The GIF near the beginning provides the animated walkthrough.

---

## 9. Practice 1 — Implement all five for `DynamicBuffer`

### Requirements

Create a class that owns a dynamic integer array.

- Store `int* m_data` and `std::size_t m_size`.
- Support a default empty object.
- Allocate and value-initialize an array when a positive size is requested.
- Deep-copy the array in the copy constructor.
- Safely replace existing contents in copy assignment.
- Transfer ownership in the move constructor and move assignment.
- Leave moved-from objects in the state `{nullptr, 0}`.
- Implement a non-throwing `swap`.
- Release the allocation in the destructor.

### Complete reference implementation

```cpp
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

class DynamicBuffer
{
private:
    int* m_data{nullptr};
    std::size_t m_size{0};

public:
    DynamicBuffer() noexcept = default;

    explicit DynamicBuffer(std::size_t p_size)
        : m_data(p_size > 0 ? new int[p_size]{} : nullptr),
          m_size(p_size)
    {
    }

    // 1. Copy constructor: create a separate allocation.
    DynamicBuffer(const DynamicBuffer& other)
        : m_data(other.m_size > 0 ? new int[other.m_size] : nullptr),
          m_size(other.m_size)
    {
        if (m_size > 0)
        {
            std::copy_n(other.m_data, m_size, m_data);
        }
    }

    // 2. Copy assignment: build a copy first, then exchange resources.
    DynamicBuffer& operator=(const DynamicBuffer& other)
    {
        if (this != &other)
        {
            DynamicBuffer temporary(other);
            swap(temporary);
        }
        return *this;
    }

    // 3. Move constructor: take the allocation and empty the source.
    DynamicBuffer(DynamicBuffer&& other) noexcept
        : m_data(std::exchange(other.m_data, nullptr)),
          m_size(std::exchange(other.m_size, 0))
    {
    }

    // 4. Move assignment: release old memory, then take source memory.
    DynamicBuffer& operator=(DynamicBuffer&& other) noexcept
    {
        if (this != &other)
        {
            delete[] m_data;

            m_data = std::exchange(other.m_data, nullptr);
            m_size = std::exchange(other.m_size, 0);
        }
        return *this;
    }

    // 5. Destructor: release the allocation currently owned by this object.
    ~DynamicBuffer() noexcept
    {
        delete[] m_data;
    }

    void swap(DynamicBuffer& other) noexcept
    {
        using std::swap;
        swap(m_data, other.m_data);
        swap(m_size, other.m_size);
    }

    friend void swap(DynamicBuffer& left, DynamicBuffer& right) noexcept
    {
        left.swap(right);
    }

    std::size_t size() const noexcept
    {
        return m_size;
    }

    bool empty() const noexcept
    {
        return m_size == 0;
    }

    int& at(std::size_t p_index)
    {
        if (p_index >= m_size)
        {
            throw std::out_of_range("DynamicBuffer index out of range");
        }
        return m_data[p_index];
    }

    const int& at(std::size_t p_index) const
    {
        if (p_index >= m_size)
        {
            throw std::out_of_range("DynamicBuffer index out of range");
        }
        return m_data[p_index];
    }
};

int main()
{
    DynamicBuffer first(3);
    first.at(0) = 10;
    first.at(1) = 20;
    first.at(2) = 30;

    DynamicBuffer copied(first); // copy constructor
    copied.at(0) = 999;          // does not change first

    DynamicBuffer assigned(2);
    assigned = first;            // copy assignment

    DynamicBuffer moved(std::move(first)); // move constructor
    std::cout << "first empty after move: " << first.empty() << '\n';

    DynamicBuffer moveAssigned(1);
    moveAssigned = std::move(moved);       // move assignment
    std::cout << "moved empty after move: " << moved.empty() << '\n';

    std::cout << "copied[0]: " << copied.at(0) << '\n';
    std::cout << "assigned[0]: " << assigned.at(0) << '\n';
    std::cout << "moveAssigned[0]: " << moveAssigned.at(0) << '\n';
}
```

### Explanation of the implementation

**Members**

- `m_data` stores the address of the owned array.
- `m_size` stores the number of integer elements.
- The in-class initializers create a valid empty state automatically.

**Default constructor**

- `= default` is enough because the member initializers already set the pointer and size correctly.
- It is `noexcept` because it performs no allocation.

**Parameterized constructor**

- `new int[p_size]{}` allocates an array and initializes every integer to zero.
- When `p_size` is zero, the pointer is `nullptr`.
- If allocation fails, `new` throws `std::bad_alloc`; the object is not created.

**Copy constructor**

- It allocates an array of the same size as the source.
- It copies the values into the new allocation.
- It does not change the source pointer or values.

**Copy assignment**

- `temporary(other)` performs the deep copy.
- If that allocation fails, `*this` is untouched.
- `swap(temporary)` gives the new allocation to the destination.
- The temporary then owns the destination's previous allocation and releases it when destroyed.

**Move constructor**

- It transfers the pointer and size.
- `std::exchange` resets the source at the same time.
- No array allocation or element-by-element copy happens.

**Move assignment**

- The self-move check avoids destroying the resource when source and destination are the same object.
- The destination's previous array is deleted.
- The source pointer and size are taken and the source is reset.

**Swap**

- Only a pointer and a size are exchanged.
- Those swaps do not throw, so the operation is marked `noexcept`.
- The non-member friend `swap` enables the common `using std::swap; swap(a, b);` pattern.

**Destructor**

- It releases the current allocation.
- `delete[] nullptr` is safe, so it also works for empty and moved-from objects.

### Test checklist

- Copy an object and change the copy. Does the original remain unchanged?
- Copy-assign into an object that already owns a different-sized array. Is its old memory released?
- Move-construct an object. Does the source become empty?
- Move-assign into a non-empty destination. Does the destination take the source data?
- Destroy both normal and moved-from objects. Is every allocation released exactly once?
- Try self-copy and self-move assignment.

---

## 10. Practice 2 — Implement all five for `SimpleString`

A string class owns a dynamic character array ending with the null character ` '\0' `.

### Important string invariant

For a valid `SimpleString`:

- `m_data` points to a null-terminated character array.
- `m_length` is the number of visible characters, excluding the null character.
- An empty string still owns a one-character array containing ` '\0' ` in this implementation.
- A moved-from string is reset to `m_data == nullptr` and `m_length == 0`. Its destructor is safe. The `c_str()` function handles this empty moved-from state by returning `""`.

### Complete reference implementation

```cpp
#include <cstddef>
#include <cstring>
#include <iostream>
#include <utility>

class SimpleString
{
private:
    char* m_data{nullptr};
    std::size_t m_length{0};

public:
    explicit SimpleString(const char* p_text = "")
    {
        if (p_text == nullptr)
        {
            p_text = "";
        }

        m_length = std::strlen(p_text);
        m_data = new char[m_length + 1];
        std::memcpy(m_data, p_text, m_length + 1);
    }

    // 1. Deep-copy constructor.
    SimpleString(const SimpleString& other)
        : m_data(new char[other.m_length + 1]),
          m_length(other.m_length)
    {
        const char* source = other.m_data != nullptr ? other.m_data : "";
        std::memcpy(m_data, source, m_length + 1);
    }

    // 2. Copy assignment using copy-and-swap.
    SimpleString& operator=(const SimpleString& other)
    {
        if (this != &other)
        {
            SimpleString temporary(other);
            swap(temporary);
        }
        return *this;
    }

    // 3. Move constructor.
    SimpleString(SimpleString&& other) noexcept
        : m_data(std::exchange(other.m_data, nullptr)),
          m_length(std::exchange(other.m_length, 0))
    {
    }

    // 4. Move assignment.
    SimpleString& operator=(SimpleString&& other) noexcept
    {
        if (this != &other)
        {
            delete[] m_data;

            m_data = std::exchange(other.m_data, nullptr);
            m_length = std::exchange(other.m_length, 0);
        }
        return *this;
    }

    // 5. Destructor.
    ~SimpleString() noexcept
    {
        delete[] m_data;
    }

    void swap(SimpleString& other) noexcept
    {
        using std::swap;
        swap(m_data, other.m_data);
        swap(m_length, other.m_length);
    }

    friend void swap(SimpleString& left, SimpleString& right) noexcept
    {
        left.swap(right);
    }

    const char* c_str() const noexcept
    {
        return m_data != nullptr ? m_data : "";
    }

    std::size_t size() const noexcept
    {
        return m_length;
    }

    bool empty() const noexcept
    {
        return m_length == 0;
    }
};

int main()
{
    SimpleString first("C++ Rule of Five");
    SimpleString copied(first);

    SimpleString assigned("old text");
    assigned = first;

    SimpleString moved(std::move(first));
    std::cout << "first after move: '" << first.c_str() << "'\n";

    SimpleString moveAssigned("replace me");
    moveAssigned = std::move(moved);

    std::cout << "copied: " << copied.c_str() << '\n';
    std::cout << "assigned: " << assigned.c_str() << '\n';
    std::cout << "moveAssigned: " << moveAssigned.c_str() << '\n';
}
```

### Explanation

- The constructor measures the input using `std::strlen` and allocates `length + 1` characters. The extra character stores ` '\0' `.
- The copy constructor allocates a different character array and copies the text plus the terminator. It also handles a moved-from source whose pointer is null by copying an empty string.
- Copy assignment uses a temporary so the old destination text is not discarded until the new copy is ready.
- Move construction transfers the character pointer and length, then empties the source.
- Move assignment releases the destination's old character array before taking the source's array.
- `c_str()` returns `""` for a moved-from object, making it convenient to inspect the valid empty state.

**A useful test:** After `SimpleString copy(original);`, change or replace `copy` and confirm `original` still contains its original text.

---

## 11. Practice 3 — Implement all five for `Image`

For this exercise, keep the image model simple: it is a **grayscale image**, with one byte per pixel.

- `m_width` stores the number of columns.
- `m_height` stores the number of rows.
- `m_pixelCount` stores `width * height`.
- `m_pixels` owns an array of pixel bytes.

This keeps attention on resource ownership rather than image file formats or graphics libraries.

### Complete reference implementation

```cpp
#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

class Image
{
private:
    std::size_t m_width{0};
    std::size_t m_height{0};
    std::size_t m_pixelCount{0};
    unsigned char* m_pixels{nullptr};

    static std::size_t checkedPixelCount(std::size_t p_width,
                                         std::size_t p_height)
    {
        if (p_width != 0 && p_height >
            std::numeric_limits<std::size_t>::max() / p_width)
        {
            throw std::length_error("Image dimensions are too large");
        }
        return p_width * p_height;
    }

public:
    Image() noexcept = default;

    Image(std::size_t p_width, std::size_t p_height)
        : m_width(p_width),
          m_height(p_height),
          m_pixelCount(checkedPixelCount(p_width, p_height)),
          m_pixels(m_pixelCount > 0
                       ? new unsigned char[m_pixelCount]{}
                       : nullptr)
    {
    }

    // 1. Deep-copy constructor.
    Image(const Image& other)
        : m_width(other.m_width),
          m_height(other.m_height),
          m_pixelCount(other.m_pixelCount),
          m_pixels(m_pixelCount > 0
                       ? new unsigned char[m_pixelCount]
                       : nullptr)
    {
        if (m_pixelCount > 0)
        {
            std::memcpy(m_pixels, other.m_pixels, m_pixelCount);
        }
    }

    // 2. Copy assignment using copy-and-swap.
    Image& operator=(const Image& other)
    {
        if (this != &other)
        {
            Image temporary(other);
            swap(temporary);
        }
        return *this;
    }

    // 3. Move constructor.
    Image(Image&& other) noexcept
        : m_width(std::exchange(other.m_width, 0)),
          m_height(std::exchange(other.m_height, 0)),
          m_pixelCount(std::exchange(other.m_pixelCount, 0)),
          m_pixels(std::exchange(other.m_pixels, nullptr))
    {
    }

    // 4. Move assignment.
    Image& operator=(Image&& other) noexcept
    {
        if (this != &other)
        {
            delete[] m_pixels;

            m_width = std::exchange(other.m_width, 0);
            m_height = std::exchange(other.m_height, 0);
            m_pixelCount = std::exchange(other.m_pixelCount, 0);
            m_pixels = std::exchange(other.m_pixels, nullptr);
        }
        return *this;
    }

    // 5. Destructor.
    ~Image() noexcept
    {
        delete[] m_pixels;
    }

    void swap(Image& other) noexcept
    {
        using std::swap;
        swap(m_width, other.m_width);
        swap(m_height, other.m_height);
        swap(m_pixelCount, other.m_pixelCount);
        swap(m_pixels, other.m_pixels);
    }

    friend void swap(Image& left, Image& right) noexcept
    {
        left.swap(right);
    }

    void setPixel(std::size_t p_x, std::size_t p_y,
                  unsigned char p_value)
    {
        if (p_x >= m_width || p_y >= m_height)
        {
            throw std::out_of_range("Image pixel coordinate out of range");
        }
        m_pixels[p_y * m_width + p_x] = p_value;
    }

    unsigned char getPixel(std::size_t p_x, std::size_t p_y) const
    {
        if (p_x >= m_width || p_y >= m_height)
        {
            throw std::out_of_range("Image pixel coordinate out of range");
        }
        return m_pixels[p_y * m_width + p_x];
    }

    std::size_t width() const noexcept { return m_width; }
    std::size_t height() const noexcept { return m_height; }
    std::size_t pixelCount() const noexcept { return m_pixelCount; }
    bool empty() const noexcept { return m_pixelCount == 0; }
};

int main()
{
    Image original(4, 3);
    original.setPixel(1, 1, 200);

    Image copied(original); // independent pixel allocation
    copied.setPixel(1, 1, 50);

    Image assigned(2, 2);
    assigned = original;

    Image moved(std::move(original));
    std::cout << "original empty after move: " << original.empty() << '\n';

    Image moveAssigned(1, 1);
    moveAssigned = std::move(moved);

    std::cout << "copied pixel: " << static_cast<int>(copied.getPixel(1, 1)) << '\n';
    std::cout << "assigned pixel: " << static_cast<int>(assigned.getPixel(1, 1)) << '\n';
    std::cout << "moveAssigned pixel: "
              << static_cast<int>(moveAssigned.getPixel(1, 1)) << '\n';
}
```

### Explanation

**Overflow protection**

`width * height` can overflow `std::size_t` for very large dimensions. Before multiplying, `checkedPixelCount` checks whether the multiplication would exceed the largest representable value. If it would, it throws `std::length_error`.

**Pixel indexing**

For row `y` and column `x`, the one-dimensional array index is:

```cpp
index = y * width + x;
```

**Copying**

The copy constructor allocates `m_pixelCount` new bytes and copies the pixel values. The two images do not share the same allocation.

**Moving**

All metadata and the pixel pointer are transferred. The source becomes a consistent empty image: width 0, height 0, pixel count 0, pointer `nullptr`.

**Why copy-and-swap still works**

The temporary image is completely constructed first. The swap exchanges dimensions and pixel ownership together, so the dimensions always describe the allocation that the object owns.

---

## 12. Homework — Build `PacketBuffer`

This is the module homework. It combines the ideas from `DynamicBuffer`, `SimpleString`, and `Image`.

### 12.1 Requirements

Create a class called `PacketBuffer` that manages a dynamic byte array.

Required data members:

```cpp
std::byte* m_data;
std::size_t m_size;
std::size_t m_capacity;
```

Required behavior:

- Dynamic byte storage.
- Track the number of bytes currently used (`size`).
- Track the total number of allocated bytes (`capacity`).
- Support deep copy construction and copy assignment.
- Support efficient move construction and move assignment.
- Provide a `reset()` operation.
- Have a valid empty state.
- Implement non-throwing `swap`.
- Release all owned memory in the destructor.

### 12.2 Understand `size` versus `capacity`

Imagine a buffer has room for 16 bytes, but currently contains only 5 bytes:

```text
capacity = 16 bytes
size     =  5 bytes

[ A ][ B ][ C ][ D ][ E ][ unused ][ unused ] ...
  <------ size ------>
  <------------- capacity ------------->
```

- `size` = number of bytes currently stored and meaningful.
- `capacity` = number of bytes the allocation can hold before another allocation is needed.

For this homework, the canonical empty state is:

```text
m_data     == nullptr
m_size     == 0
m_capacity == 0
```

An object may also have `size == 0` but non-zero capacity after `clear()`. It is logically empty but still has reserved storage.

### 12.3 Method design

| Method | Responsibility |
|---|---|
| `PacketBuffer()` | Create an empty buffer |
| `PacketBuffer(size_t capacity)` | Reserve an initial amount of storage; size starts at zero |
| Copy constructor | Allocate a separate buffer and copy the used bytes |
| Copy assignment | Deep-copy safely and replace destination contents |
| Move constructor | Take the source allocation and reset source |
| Move assignment | Release destination storage, take source allocation, reset source |
| Destructor | `delete[]` the owned byte array |
| `reserve(n)` | Increase capacity without changing size or existing bytes |
| `append(data, n)` | Add bytes to the end, growing capacity when needed |
| `clear()` | Set size to zero but keep allocated capacity |
| `reset()` | Release the allocation and return to `{nullptr, 0, 0}` |
| `swap(other)` | Exchange pointer, size, and capacity without throwing |

### 12.4 Full reference solution

This implementation uses `std::byte`, which is available from C++17. The `append` function expects the input bytes to come from a separate memory region; do not pass a pointer into this same `PacketBuffer` to `append` because a capacity increase could invalidate that pointer.

```cpp
#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

class PacketBuffer
{
private:
    std::byte* m_data{nullptr};
    std::size_t m_size{0};
    std::size_t m_capacity{0};

public:
    PacketBuffer() noexcept = default;

    explicit PacketBuffer(std::size_t p_capacity)
        : m_data(p_capacity > 0 ? new std::byte[p_capacity]{} : nullptr),
          m_size(0),
          m_capacity(p_capacity)
    {
    }

    // 1. Copy constructor: copy only the used bytes, preserve capacity.
    PacketBuffer(const PacketBuffer& other)
        : m_data(other.m_capacity > 0
                     ? new std::byte[other.m_capacity]
                     : nullptr),
          m_size(other.m_size),
          m_capacity(other.m_capacity)
    {
        if (m_size > 0)
        {
            std::memcpy(m_data, other.m_data, m_size);
        }
    }

    // 2. Copy assignment: make the copy first, then swap.
    PacketBuffer& operator=(const PacketBuffer& other)
    {
        if (this != &other)
        {
            PacketBuffer temporary(other);
            swap(temporary);
        }
        return *this;
    }

    // 3. Move constructor: take all three ownership-related values.
    PacketBuffer(PacketBuffer&& other) noexcept
        : m_data(std::exchange(other.m_data, nullptr)),
          m_size(std::exchange(other.m_size, 0)),
          m_capacity(std::exchange(other.m_capacity, 0))
    {
    }

    // 4. Move assignment: release destination, then take source.
    PacketBuffer& operator=(PacketBuffer&& other) noexcept
    {
        if (this != &other)
        {
            delete[] m_data;

            m_data = std::exchange(other.m_data, nullptr);
            m_size = std::exchange(other.m_size, 0);
            m_capacity = std::exchange(other.m_capacity, 0);
        }
        return *this;
    }

    // 5. Destructor.
    ~PacketBuffer() noexcept
    {
        delete[] m_data;
    }

    void swap(PacketBuffer& other) noexcept
    {
        using std::swap;
        swap(m_data, other.m_data);
        swap(m_size, other.m_size);
        swap(m_capacity, other.m_capacity);
    }

    friend void swap(PacketBuffer& left, PacketBuffer& right) noexcept
    {
        left.swap(right);
    }

    void reserve(std::size_t p_newCapacity)
    {
        if (p_newCapacity <= m_capacity)
        {
            return;
        }

        // Allocate first. If allocation throws, the current buffer is unchanged.
        std::byte* newData = new std::byte[p_newCapacity];

        if (m_size > 0)
        {
            std::memcpy(newData, m_data, m_size);
        }

        delete[] m_data;
        m_data = newData;
        m_capacity = p_newCapacity;
    }

    void append(const void* p_source, std::size_t p_byteCount)
    {
        if (p_byteCount == 0)
        {
            return;
        }

        if (p_source == nullptr)
        {
            throw std::invalid_argument("append source cannot be null");
        }

        const std::size_t maxSize = std::numeric_limits<std::size_t>::max();
        if (p_byteCount > maxSize - m_size)
        {
            throw std::length_error("PacketBuffer size overflow");
        }

        const std::size_t requiredSize = m_size + p_byteCount;

        if (requiredSize > m_capacity)
        {
            // Grow geometrically to avoid allocating for every append.
            std::size_t newCapacity = (m_capacity == 0) ? 1 : m_capacity;

            while (newCapacity < requiredSize)
            {
                if (newCapacity > maxSize / 2)
                {
                    newCapacity = requiredSize;
                    break;
                }
                newCapacity *= 2;
            }

            reserve(newCapacity);
        }

        auto* destination = m_data + m_size;
        std::memcpy(destination, p_source, p_byteCount);
        m_size = requiredSize;
    }

    // Make the buffer logically empty but keep its allocated storage.
    void clear() noexcept
    {
        m_size = 0;
    }

    // Release storage completely and restore the canonical empty state.
    void reset() noexcept
    {
        delete[] m_data;
        m_data = nullptr;
        m_size = 0;
        m_capacity = 0;
    }

    std::byte* data() noexcept { return m_data; }
    const std::byte* data() const noexcept { return m_data; }

    std::size_t size() const noexcept { return m_size; }
    std::size_t capacity() const noexcept { return m_capacity; }
    bool empty() const noexcept { return m_size == 0; }
};

int main()
{
    PacketBuffer first(4);

    const char packetA[] = {'P', 'I', 'N', 'G'};
    first.append(packetA, sizeof(packetA));

    PacketBuffer copied(first); // deep copy

    const char suffix[] = {'!'};
    copied.append(suffix, sizeof(suffix));

    PacketBuffer moved(std::move(first)); // move construction
    std::cout << "first after move: size=" << first.size()
              << ", capacity=" << first.capacity() << '\n';

    PacketBuffer destination(8);
    const char oldData[] = {'O', 'L', 'D'};
    destination.append(oldData, sizeof(oldData));

    destination = std::move(moved); // move assignment
    std::cout << "moved after move: size=" << moved.size()
              << ", capacity=" << moved.capacity() << '\n';

    std::cout << "destination size=" << destination.size()
              << ", capacity=" << destination.capacity() << '\n';

    destination.clear();
    std::cout << "after clear: size=" << destination.size()
              << ", capacity=" << destination.capacity() << '\n';

    destination.reset();
    std::cout << "after reset: size=" << destination.size()
              << ", capacity=" << destination.capacity() << '\n';
}
```

### 12.5 PacketBuffer explanation, method by method

**Data members**

- `m_data` points to the allocated byte array.
- `m_size` is the number of bytes currently stored.
- `m_capacity` is the number of bytes the allocation can hold.
- The three values must always describe the same allocation. Swapping or moving only the pointer but not the size/capacity would corrupt the class invariant.

**Default constructor**

- Member initializers produce `{nullptr, 0, 0}`.
- No allocation is needed.

**Capacity constructor**

- Allocates `p_capacity` bytes when capacity is positive.
- Starts with `m_size == 0` because no packet bytes have been appended yet.
- A zero capacity produces the canonical empty state.

**Copy constructor**

- Allocates a new array with the same capacity as the source.
- Copies only `m_size` bytes because bytes beyond size are unused storage.
- The new object and source have different allocations.

**Copy assignment**

- Creates a complete deep copy first.
- Swaps the temporary with the destination.
- The temporary releases the destination's previous allocation when it is destroyed.

**Move constructor**

- Takes the pointer, size, and capacity.
- Resets all three source values.
- The byte array itself is not copied.

**Move assignment**

- Checks self-move assignment.
- Releases the destination's current allocation.
- Takes all ownership details from the source.
- Resets the source to `{nullptr, 0, 0}`.

**`reserve(newCapacity)`**

- Does nothing when the requested capacity is already available.
- Allocates a new block before changing the old object.
- Copies the currently used bytes into the new block.
- Only after the allocation and copy succeed does it release the old block and update the pointer/capacity.
- Therefore, if allocation throws, the old buffer remains unchanged.
- `reserve` changes capacity but does not change size.

**`append(source, byteCount)`**

- Zero bytes means there is nothing to append.
- A null source is rejected when the requested byte count is non-zero.
- It checks `m_size + byteCount` for integer overflow before adding.
- If more room is needed, it grows capacity geometrically (roughly doubling it) and calls `reserve`.
- It copies the new bytes after the existing used bytes.
- Finally, it updates size.
- The source must not overlap this buffer's internal allocation. This precondition avoids using an input pointer that could become invalid if `reserve` reallocates.

**`clear()` versus `reset()`**

- `clear()` sets size to zero but keeps capacity. The allocation can be reused.
- `reset()` deletes the allocation and sets pointer, size, and capacity to zero.
- Both leave the object valid and empty. Only `reset()` returns it to the canonical no-allocation state.

**`swap()`**

- Exchanges pointer, size, and capacity as one logical unit.
- It does not allocate or free memory.
- Swapping pointers and `std::size_t` values does not throw, so it is `noexcept`.

**Destructor**

- Releases the current allocation exactly once.
- It is safe for empty and moved-from objects because deleting `nullptr` is safe.

### 12.6 PacketBuffer UML diagram

```mermaid
classDiagram
    class PacketBuffer {
      -byte* m_data
      -size_t m_size
      -size_t m_capacity
      +PacketBuffer()
      +PacketBuffer(size_t capacity)
      +PacketBuffer(const PacketBuffer& other)
      +operator=(const PacketBuffer& other) PacketBuffer&
      +PacketBuffer(PacketBuffer&& other) noexcept
      +operator=(PacketBuffer&& other) PacketBuffer&
      +~PacketBuffer()
      +reserve(size_t newCapacity) void
      +append(void* source, size_t byteCount) void
      +clear() void
      +reset() void
      +swap(PacketBuffer& other) noexcept void
      +size() const size_t
      +capacity() const size_t
      +empty() const bool
    }
```

### 12.7 Homework test plan

Before considering the homework complete, test all of these cases:

1. Default construction: `size == 0`, `capacity == 0`, `empty() == true`.
2. Capacity construction: requested capacity is available and size is zero.
3. Append a few bytes: size increases by the byte count.
4. Append beyond current capacity: capacity grows and old bytes remain unchanged.
5. Deep copy: changing copied bytes does not change the original.
6. Copy assignment into a non-empty destination: old destination storage is replaced safely.
7. Move construction: destination gets the bytes; source becomes `{nullptr, 0, 0}`.
8. Move assignment into a non-empty destination: destination's old allocation is released and source becomes empty.
9. `clear()`: size becomes zero but capacity remains available.
10. `reset()`: pointer becomes null, size becomes zero, capacity becomes zero.
11. Self-copy assignment: `buffer = buffer;` remains correct.
12. Self-move assignment: `buffer = std::move(buffer);` remains valid.
13. Destruction: no memory is leaked or freed twice.

---

## 13. Common mistakes and how to avoid them

| Mistake | Why it is wrong | Correct approach |
|---|---|---|
| Copying only a raw pointer | Two objects may own the same allocation | Allocate a new block and copy the values |
| Forgetting to release destination memory in assignment | The old allocation becomes leaked | Release it safely or use copy-and-swap |
| Deleting source memory during move | Destination would receive a dangling pointer | Transfer pointer, then reset source |
| Not resetting moved-from object | Its destructor may release memory now owned by destination | Set pointer to `nullptr` and sizes to zero |
| Forgetting self-move protection | An object may delete the resource it is about to take from itself | Check `this != &other` |
| Marking every function `noexcept` | A thrown exception escaping it calls `std::terminate` | Mark only operations that truly cannot throw |
| Using `delete` for `new[]` memory | Allocation/deallocation forms do not match | Use `delete[]` |
| Using `= default` for an owning raw pointer copy | It copies the address, not the pointed-to allocation | Implement a deep copy or use an RAII member |
| Swapping only the pointer | Size/capacity metadata no longer matches the allocation | Swap every ownership-related member together |
| Treating moved-from as destroyed | The object still exists and must remain safely destructible/assignable | Give it a valid empty state |

---

## 14. A practical checklist for reviewing a Rule of Five class

When you write a class with a raw owning pointer, ask these questions in order:

### Ownership and invariant

- What resource does this object own?
- Which member stores its address?
- What does an empty object look like?
- Which member variables must always be updated together?

### Destructor

- Does it release exactly the resource this object owns?
- Does it use the matching delete form?
- Is cleanup non-throwing?

### Copy constructor

- Does it allocate a separate resource?
- Does it copy all meaningful content?
- Does it leave the source unchanged?

### Copy assignment

- Does it handle an already-owning destination?
- Is the old resource released exactly once?
- Is self-assignment safe?
- If allocation fails, is the destination left valid and unchanged?

### Move constructor

- Does it transfer the resource instead of duplicating it?
- Does it reset the source?
- Is `noexcept` truthful?

### Move assignment

- Does it protect against self-move?
- Does it release the destination's old resource?
- Does it take all ownership-related members?
- Does it reset the source?

### Swap

- Does it swap every member that describes ownership?
- Can it genuinely be `noexcept`?

---

## 15. Interview questions and answers

### Q1. What is the Rule of Five?

If a class manually manages a resource and needs to define one ownership-related special member, you should consider the destructor, copy constructor, copy assignment, move constructor, and move assignment together.

### Q2. What are the five special member functions?

Destructor, copy constructor, copy assignment operator, move constructor, and move assignment operator.

### Q3. Why does a class that owns a raw pointer often need a custom copy constructor?

The compiler-generated copy performs a memberwise copy. For a raw pointer, that copies only the address, causing two objects to refer to the same allocation. A custom copy constructor performs a deep copy.

### Q4. What is the difference between a copy constructor and copy assignment?

The copy constructor creates a new object. Copy assignment replaces the state of an object that already exists.

### Q5. What is the difference between a move constructor and move assignment?

The move constructor creates a new object by taking ownership. Move assignment transfers ownership into an already-existing destination, so it must first deal with the destination's old resource.

### Q6. What is a deep copy?

A deep copy creates a separate resource and duplicates the meaningful contents. The source and destination do not share ownership of the same raw allocation.

### Q7. What is a shallow copy?

A shallow copy copies member values directly. For an owning raw pointer, it copies the address rather than duplicating the allocation.

### Q8. What should a moved-from object look like?

It should remain valid. In our buffer examples, we reset the pointer to `nullptr` and sizes/capacity to zero. It can be safely destroyed or assigned to again.

### Q9. Does `std::move` perform the move?

No. `std::move` is a cast that allows a move operation to be selected. The move constructor or move assignment operator performs the actual transfer.

### Q10. Why should move operations often be `noexcept`?

If a move truly cannot throw, standard containers can use it more confidently during operations such as vector reallocation. If moving might throw and copying is available, a container may prefer copying to preserve exception safety.

### Q11. Why does move assignment need to release the destination's old resource?

The destination may already own an allocation. If its pointer is overwritten without releasing that allocation, the old memory is leaked.

### Q12. Why do we check `this != &other` in move assignment?

It protects self-move assignment. Without the check, the object could release its own resource before trying to take the resource from itself.

### Q13. What is copy-and-swap?

It creates a temporary copy of the source, swaps that temporary with the destination, and lets the temporary destroy the destination's old resource. It provides a simple strong exception guarantee for copy assignment.

### Q14. What does `noexcept` mean?

It promises that no exception will escape the function. If one does escape a `noexcept` function, the program calls `std::terminate()`.

### Q15. What is the Rule of Three?

If a class needs a custom destructor, copy constructor, or copy assignment operator, it likely needs to consider all three because they are connected by manual resource ownership.

### Q16. What is the Rule of Zero?

Prefer using members that already manage resources, such as `std::string`, `std::vector`, and smart pointers, so your class does not need custom special member functions.

### Q17. What is a move-only class?

A class that supports moving but forbids copying. `std::unique_ptr` is a common example.

### Q18. What is an immovable class?

A class that forbids both copying and moving. A `std::mutex` is a familiar example.

### Q19. What is the difference between `clear()` and `reset()` in our PacketBuffer design?

`clear()` sets size to zero but keeps the allocation. `reset()` releases the allocation and sets pointer, size, and capacity to zero.

### Q20. Why must `swap` exchange size and capacity as well as the pointer?

Those values describe the allocation. If the pointer is swapped without its matching size/capacity metadata, the object invariants become inconsistent.

---

## 16. Final summary — remember these five responsibilities

```text
DESTRUCTOR
    Release the resource I currently own.

COPY CONSTRUCTOR
    Create a separate resource and duplicate the contents.

COPY ASSIGNMENT
    Safely replace my current contents with a deep copy.

MOVE CONSTRUCTOR
    Take the resource from another object and empty the source.

MOVE ASSIGNMENT
    Release my old resource, take the other object's resource,
    and empty the source.
```

### Module completion checklist

- [x] I can explain shallow copy versus deep copy.
- [x] I can explain why copy construction differs from copy assignment.
- [x] I can explain why move construction differs from move assignment.
- [x] I can implement all five special members for a raw owning pointer.
- [x] I can explain a valid moved-from state.
- [x] I can implement copy assignment with copy-and-swap.
- [x] I can implement a truthful `noexcept` move and `swap`.
- [x] I understand copyable/movable, move-only, and immovable classes.
- [x] I understand when `= default` and `= delete` are appropriate.
- [x] I can complete the `PacketBuffer` homework and test all ownership cases.

**Recommended order of study:** Sections 1–8 first, then implement `DynamicBuffer` yourself, then `SimpleString`, then `Image`, and finally attempt `PacketBuffer` without looking at its reference solution. Use the reference code only after you have made a genuine attempt.

---

*End of Module R6 — Rule of Five.*
