# C++ Module O3 --- Destructors and Object Lifetime

> **Part A: Practical Object-Oriented Programming**\
> Revision notes • C++17 • Practical + interview preparation

## Learning outcomes

By the end of this module, you should be able to: - Explain when an
object's lifetime begins and ends. - Predict constructor and destructor
order. - Understand local, static, dynamic, member, and temporary object
lifetimes. - Recognize dangling pointers/references, memory leaks,
double deletion, and use-after-free. - Write a class that releases a
dynamically allocated array in its destructor. - Explain why
compiler-generated copying is dangerous for a raw owning pointer.

------------------------------------------------------------------------

## 1. Destructor syntax

A **destructor** is a special member function that runs when an object
is destroyed. It is commonly used to release resources owned by the
object.

``` cpp
class FileLikeResource {
public:
    FileLikeResource() {
        std::cout << "Acquired\\n";
    }

    ~FileLikeResource() {
        std::cout << "Released\\n";
    }
};
```

Key rules: - Its name is the class name prefixed with `~`. - It has no
return type and takes no parameters. - A class has only one destructor;
it cannot be overloaded. - A destructor is called automatically when an
object's lifetime ends. - Destructors should normally not allow
exceptions to escape.

**Important distinction:** A destructor does not automatically free
every resource mentioned in a class. It releases resources only when its
implementation or member objects' destructors do so.

## 2. Scope-based destruction

A local automatic object is destroyed when execution leaves its scope.

``` cpp
#include <iostream>

class Trace {
public:
    Trace(const char* name) : name(name) {
        std::cout << "Construct " << name << '\\n';
    }

    ~Trace() {
        std::cout << "Destroy " << name << '\\n';
    }

private:
    const char* name;
};

int main() {
    Trace outer("outer");

    {
        Trace inner("inner");
    } // inner is destroyed here

    std::cout << "Back in main\\n";
}
```

Expected output:

``` text
Construct outer
Construct inner
Destroy inner
Back in main
Destroy outer
```

**Rule:** Among local automatic objects in the same scope, destruction
happens in reverse order of completed construction (last constructed,
first destroyed).

This is often called **LIFO**: Last In, First Out.

## 3. Local, static, and dynamic object lifetime

  ---------------------------------------------------------------------------
  Kind                    Example                     Lifetime ends
  ----------------------- --------------------------- -----------------------
  Local automatic         `Widget w;` inside a        When its scope exits
                          function                    

  Static local            `static Widget w;` inside a During program
                          function                    termination

  Global/static storage   Global object or static     During program
                          data member                 termination, subject to
                                                      initialization rules

  Dynamic                 `Widget* p = new Widget;`   When `delete p` is
                                                      executed
  ---------------------------------------------------------------------------

### Local object

``` cpp
void work() {
    Widget item;
} // item is destroyed
```

### Static local object

``` cpp
void getService() {
    static Widget service;
} // not destroyed when this function returns
```

A function-local static is initialized the first time control reaches
its declaration. It remains alive until program termination.

### Dynamic object

``` cpp
Widget* p = new Widget;
delete p;       // destroys the object and releases its storage
p = nullptr;    // clears this pointer variable
```

A dynamically allocated object does not automatically get deleted merely
because a raw pointer variable goes out of scope. If the owning address
is lost without deletion, the allocation leaks.

## 4. Member destruction order

When an object contains other objects as data members: 1. Base classes
are constructed first. 2. Data members are constructed in the order they
are **declared in the class**. 3. The constructor body executes. 4. On
destruction, the destructor body executes first. 5. Members are
destroyed in reverse declaration order. 6. Base classes are destroyed in
reverse construction order.

``` cpp
#include <iostream>

struct Part {
    const char* name;

    Part(const char* n) : name(n) {
        std::cout << "Construct " << name << '\\n';
    }

    ~Part() {
        std::cout << "Destroy " << name << '\\n';
    }
};

struct Machine {
    Part first;
    Part second;

    Machine() : first("first"), second("second") {
        std::cout << "Machine body\\n";
    }

    ~Machine() {
        std::cout << "Machine destructor body\\n";
    }
};

int main() {
    Machine m;
}
```

Expected output:

``` text
Construct first
Construct second
Machine body
Machine destructor body
Destroy second
Destroy first
```

**Interview trap:** The order in the member-initializer list does not
change the actual initialization order. Declaration order controls it.
Write initializer lists in declaration order to avoid confusion and
warnings.

## 5. Temporary objects

A temporary is an unnamed object created as part of an expression, often
to hold an intermediate result or a value returned by a function.

``` cpp
#include <iostream>

struct Note {
    Note()  { std::cout << "Construct\\n"; }
    ~Note() { std::cout << "Destroy\\n"; }
};

int main() {
    std::cout << "Before expression\\n";
    Note{};
    std::cout << "After expression\\n";
}
```

Typical output:

``` text
Before expression
Construct
Destroy
After expression
```

A temporary normally survives until the end of the **full-expression**
in which it was created. For a standalone expression statement, that is
the semicolon.

### Lifetime extension

Binding a temporary directly to a local `const` lvalue reference extends
its lifetime to the lifetime of that reference:

``` cpp
const Note& ref = Note{}; // temporary lives as long as ref
```

Do not assume every reference extends a temporary's lifetime. Returning
a reference to a local object or storing a reference beyond the referred
object's lifetime creates a dangling reference.

## 6. Dangling pointers and references

A pointer/reference is **dangling** when it refers to an object whose
lifetime has ended.

``` cpp
int* ptr = nullptr;

{
    int value = 42;
    ptr = &value;
} // value's lifetime ends

// *ptr is invalid here
```

The pointer variable still exists, but the object does not.

A reference can dangle too:

``` cpp
int& badReference() {
    int local = 10;
    return local; // returns reference to an object about to die
}
```

Never use the returned reference.

**Remember:** A pointer's address value is not proof that a live object
still exists there.

## 7. Memory leaks

A memory leak occurs when dynamically allocated storage is no longer
reachable through the program's ownership logic and therefore cannot be
released correctly.

``` cpp
void leak() {
    int* data = new int[100];
    // Missing delete[] data
} // pointer variable disappears; allocation remains
```

Correct raw-pointer cleanup:

``` cpp
void noLeak() {
    int* data = new int[100];

    // use data

    delete[] data;
    data = nullptr;
}
```

Use `delete` for a single object allocated with `new`, and `delete[]`
for an array allocated with `new[]`.

In modern C++, prefer standard containers such as `std::vector<int>` or
smart pointers where appropriate. They make ownership and cleanup safer.

## 8. Double deletion

Double deletion means releasing the same allocation more than once.

``` cpp
int* p = new int(7);

delete p;
// delete p; // WRONG: second release of the same allocation
```

After the first delete, `p` is dangling. Deleting through it again is
undefined behavior.

Setting the pointer to null helps for that pointer:

``` cpp
delete p;
p = nullptr;

delete p; // safe: deleting nullptr does nothing
```

But this does not repair aliases:

``` cpp
int* p = new int(7);
int* alias = p;

delete p;
p = nullptr;

// alias is still dangling
```

The deeper solution is to make ownership explicit and avoid multiple raw
owning pointers.

## 9. Use-after-free

Use-after-free is accessing an object after its dynamically allocated
storage has been released.

``` cpp
int* p = new int(42);
delete p;

// std::cout << *p; // WRONG: use-after-free
// *p = 99;          // WRONG: write-after-free
```

The program may appear to work, print stale data, crash, or corrupt
unrelated data. There is no reliable output: the behavior is undefined.

**Difference:** - Double deletion: release the same allocation twice. -
Use-after-free: access the released object.

A pointer to a local object after its scope ends is also
dangling/use-after-lifetime, although it is not a heap deallocation in
the strict sense.

### Prevention checklist

-   Give each resource a clear owner.
-   Do not use pointers/references after the owner's lifetime ends.
-   Set a pointer to `nullptr` after deleting it when that helps local
    logic.
-   Remember that nulling one pointer does not null aliases.
-   Prefer `std::vector`, `std::string`, `std::unique_ptr`, and other
    RAII types when suitable.

------------------------------------------------------------------------

# Practical exercise --- `Trace` class

## Goal

Create a class that prints constructor and destructor messages so you
can observe object lifetime.

### Requirements

1.  Create a `Trace` class.
2.  Give each object an identifying label or ID.
3.  Print a message from the constructor.
4.  Print a message from the destructor.
5.  Create objects in `main`.
6.  Add a nested scope and observe when its object is destroyed.
7.  Create an array of `Trace` objects and observe
    construction/destruction order.

### Suggested experiment flow

``` text
Start main
  |
  v
Construct outer object
  |
  v
Enter nested scope
  |
  v
Construct inner object(s)
  |
  v
Exit nested scope
  |
  v
Destroy inner object(s), reverse order
  |
  v
Continue main
  |
  v
End main
  |
  v
Destroy outer object
```

### Starter code

``` cpp
#include <iostream>
#include <string>

class Trace {
private:
    std::string name;

public:
    Trace(const std::string& objectName)
        : name(objectName) {
        std::cout << "[CTOR] " << name << '\\n';
    }

    ~Trace() {
        std::cout << "[DTOR] " << name << '\\n';
    }
};

int main() {
    std::cout << "--- main begins ---\\n";

    Trace first("first");

    {
        std::cout << "--- nested scope begins ---\\n";
        Trace second("second");
        Trace third("third");
        std::cout << "--- nested scope ends ---\\n";
    }

    std::cout << "--- array experiment ---\\n";
    Trace items[] = {
        Trace("array-0"),
        Trace("array-1"),
        Trace("array-2")
    };

    std::cout << "--- main ends ---\\n";
}
```

### Predict before running

1.  Which object is destroyed first: `second` or `third`?
2.  Are array elements destroyed from index 0 upward or in reverse
    order?
3.  Does `first` get destroyed when the nested scope ends?
4.  Does the array get destroyed before or after `first`?

**Expected reasoning:** `third` is destroyed before `second`. Array
elements are destroyed in reverse order of construction. `first`
survives the nested scope. At the end of `main`, the array is destroyed
before `first`, because the array was created later.

Compile:

``` powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o main
.\main
```

------------------------------------------------------------------------

# Homework --- `DynamicBuffer`

## Goal

Build a class that owns a dynamically allocated integer array, releases
it in its destructor, and provides indexed read/write operations.

### Required interface (design target)

``` cpp
class DynamicBuffer {
private:
    int* data;
    std::size_t size;

public:
    explicit DynamicBuffer(std::size_t count);
    ~DynamicBuffer();

    void set(std::size_t index, int value);
    int get(std::size_t index) const;
    std::size_t getSize() const;
};
```

You may add validation and helper functions. Include `<cstddef>` for
`std::size_t`.

### Implementation requirements

1.  Constructor: allocate an integer array using `new[]`.
2.  Initialize every element to a known value, such as zero.
3.  Destructor: release the array using `delete[]`.
4.  `set(index, value)`: write only when the index is valid.
5.  `get(index)`: return the value only when the index is valid. Decide
    and document how invalid indices are handled (for example, throw
    `std::out_of_range`).
6.  `getSize()`: return the number of elements.
7.  Test empty and non-empty buffers if your design supports size zero.

### The important copying experiment

First, intentionally observe the danger of the compiler-generated copy
operation:

``` cpp
DynamicBuffer a(3);
// Set a's values.

DynamicBuffer b = a; // compiler-generated member-wise copy
```

If the class contains a raw pointer, the default copy copies the
**address**, not the array. Both objects then believe they own the same
allocation.

When both destructors run, they may both execute `delete[]` on the same
address. This can cause double deletion. Modifying one buffer may also
unexpectedly affect the other.

Do not rely on crashing behavior as proof; undefined behavior is not
predictable. Explain the ownership error in your README or code
comments.

### Homework stages

-   [ ] Stage 1: Implement constructor and destructor.
-   [ ] Stage 2: Implement indexed `set` and `get`.
-   [ ] Stage 3: Test normal access and boundary cases.
-   [ ] Stage 4: Draw or write the pointer/array ownership diagram.
-   [ ] Stage 5: Explain why default copying is shallow and unsafe.
-   [ ] Stage 6: Commit your work to Git.

**Do not fix the copying issue yet unless you have already studied copy
constructors and deep copying.** That is the natural next step in the
copy-semantics module. For this homework, demonstrate and explain the
problem safely; avoid executing a program that intentionally
double-deletes memory.

### Suggested project layout

``` text
Module_O3/
├── README.md
├── TracePractice/
│   └── main.cpp
└── DynamicBufferHomework/
    ├── DynamicBuffer.hpp
    ├── DynamicBuffer.cpp
    └── main.cpp
```

------------------------------------------------------------------------

# Interview preparation --- questions with practical answers

## Q1. What is a destructor?

A destructor is a special member function called when an object's
lifetime ends. It is commonly used to release resources owned by the
object.

## Q2. Can a destructor be overloaded?

No. A class has one destructor, with no parameters and no return type.

## Q3. When is a local object destroyed?

When execution leaves the scope in which the local automatic object was
created.

## Q4. In what order are local objects destroyed?

In reverse order of completed construction within that scope: last
constructed, first destroyed.

## Q5. In what order are class members destroyed?

In reverse order of their declaration in the class. The destructor body
runs before member destruction.

## Q6. Does a raw pointer automatically delete its dynamically allocated object when it goes out of scope?

No. A raw pointer is just an address-holding variable. Losing the
pointer without releasing the allocation can cause a memory leak.

## Q7. What is a dangling pointer?

A pointer that no longer refers to a live object, for example after the
object is deleted or a local variable's lifetime ends.

## Q8. What is a memory leak?

An allocation that is not released when it is no longer needed, often
because the program has lost the means to reach and free it.

## Q9. What is double deletion?

Releasing the same allocation more than once. It is undefined behavior.

## Q10. What is use-after-free?

Reading or writing an object after its allocated storage has been
released. It is undefined behavior.

## Q11. What is the difference between `delete` and `delete[]`?

Use `delete` for a single object allocated with `new`; use `delete[]`
for an array allocated with `new[]`.

## Q12. Does assigning `nullptr` to one pointer fix all aliases?

No. It changes only that pointer variable. Any other pointer holding the
old address remains dangling.

## Q13. Why is a destructor important in `DynamicBuffer`?

The class owns a dynamically allocated array. Its destructor ensures the
array is released when the `DynamicBuffer` object is destroyed.

## Q14. Why can default copying break `DynamicBuffer`?

The compiler-generated copy performs member-wise copying. For a raw
pointer, that copies the address, not the pointed-to array. Two objects
can then try to delete the same allocation.

## Q15. What is RAII, and how does it relate to destructors?

RAII ties resource ownership to object lifetime. The constructor
acquires or establishes ownership; the destructor releases the resource
automatically when the owner is destroyed.

------------------------------------------------------------------------

# Final practical interview flow

When asked to debug a class that owns a resource, explain it in this
order:

1.  **Identify the resource:** What is allocated or acquired?
2.  **Identify the owner:** Which object is responsible for releasing
    it?
3.  **Identify the lifetime:** When is that owner constructed and
    destroyed?
4.  **Inspect cleanup:** Does the destructor release the resource
    exactly once?
5.  **Inspect copying:** Can two objects accidentally own the same raw
    pointer?
6.  **Inspect access:** Can any pointer/reference be used after the
    object dies?
7.  **Choose the design:** Prefer RAII containers or smart pointers; if
    raw ownership is necessary, define a correct copy/move policy.

## One complete scenario to explain aloud

> "Suppose `DynamicBuffer` allocates an integer array in its
> constructor. The object owns that array. When the buffer object leaves
> scope, its destructor calls `delete[]` to release the array. However,
> if the class relies on the compiler-generated copy constructor,
> copying the object copies only the raw pointer value. Both objects now
> point to the same array and both believe they own it. When they are
> destroyed, the same allocation may be released twice. The correct
> long-term solution is to define deep-copy behavior or use an ownership
> type that expresses the intended policy."

That answer connects object lifetime, destructor responsibility,
ownership, shallow copying, and double deletion.

------------------------------------------------------------------------

## Module O3 completion checklist

-   [ ] I can explain destructor syntax.
-   [ ] I can predict scope-based destruction.
-   [ ] I can distinguish local, static, and dynamic lifetimes.
-   [ ] I can predict member destruction order.
-   [ ] I understand temporary object lifetime.
-   [ ] I can identify dangling pointers and references.
-   [ ] I can identify memory leaks.
-   [ ] I can explain double deletion.
-   [ ] I can explain use-after-free.
-   [ ] I have completed the `Trace` practical.
-   [ ] I have implemented and tested `DynamicBuffer`.
-   [ ] I can explain why default copying is unsafe for a raw owning
    pointer.

**Module O3 is complete when you can both predict destruction order and
explain who owns each resource.**
