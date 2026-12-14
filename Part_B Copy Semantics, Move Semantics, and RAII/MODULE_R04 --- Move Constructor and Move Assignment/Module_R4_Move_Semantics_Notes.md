# Module R4 --- Move Constructor and Move Assignment

## 1. Why do we need moving?

When a class owns a resource such as dynamically allocated memory,
copying can be expensive.

A **copy** creates a separate resource for the destination. A **move**
transfers ownership of the existing resource to the destination.

``` text
COPY
Source  ── owns Memory A
Destination ── gets a new Memory B (contents copied)

MOVE
Source  ── owns Memory A
Destination ── takes ownership of Memory A
Source  ── becomes empty
```

Moving is useful when an object is temporary or when we no longer need
the source object's resource.

## 2. Move constructor

A move constructor creates a **new object** by taking resources from an
existing object.

``` cpp
DynamicBuffer(DynamicBuffer&& other)
    : m_data(other.m_data), m_size(other.m_size)
{
    other.m_data = nullptr;
    other.m_size = 0;
}
```

-   `DynamicBuffer&&` is an rvalue-reference parameter.
-   The destination receives the source pointer and size.
-   The source is reset so that both objects do not try to release the
    same memory.

### Move-constructor flow

``` text
A new destination object is created
              |
              v
Take source pointer and size
              |
              v
Reset source pointer to nullptr
and source size to 0
              |
              v
Destination owns the resource
```

## 3. Move assignment operator

Move assignment transfers resources into an **already-existing object**.

``` cpp
DynamicBuffer& operator=(DynamicBuffer&& other)
{
    if (this != &other)
    {
        delete[] m_data;       // release destination's old memory

        m_data = other.m_data;
        m_size = other.m_size;

        other.m_data = nullptr;
        other.m_size = 0;
    }

    return *this;
}
```

The destination may already own memory. Release that memory first;
otherwise, overwriting its pointer would cause a memory leak.

### Move assignment flow

``` text
Move assignment starts
          |
          v
Are source and destination different?
       /       \
     No         Yes
     |           |
  Do nothing     v
             Release destination's
             existing resource
                  |
                  v
             Transfer source pointer
             and size
                  |
                  v
             Reset source
                  |
                  v
                Finish
```

### Move constructor vs move assignment

  -------------------------------------------------------------------------
  Move constructor                    Move assignment
  ----------------------------------- -------------------------------------
  Creates a new object                Updates an existing object

  No old destination resource to      Must release destination's old
  release                             resource

  `ClassName(ClassName&&)`            `ClassName& operator=(ClassName&&)`
  -------------------------------------------------------------------------

## 4. Resource transfer

A **resource** is something an object acquires and must eventually
release.

Examples: - Dynamic memory - File handles - Network connections -
Operating-system handles

For `DynamicBuffer`, `m_data` points to the allocated memory. Moving
transfers responsibility for that allocation; it does not copy every
element.

``` text
Before move:                  After move:

buffer1                       buffer1
  |                             |
  v                             v
Memory A                       nullptr

buffer2                       buffer2
  |                             |
  v                             v
Memory B                       Memory A
                              (owns it now)
```

Only one object should own and release a given resource.

## 5. `std::move`

`std::move` is provided by the `<utility>` header.

``` cpp
#include <utility>

DynamicBuffer buffer2 = std::move(buffer1);
```

Important: **`std::move` does not move the resource by itself.** It
casts its argument to an xvalue, allowing a suitable move constructor or
move assignment operator to be selected.

``` text
buffer1                 -> lvalue expression
std::move(buffer1)      -> xvalue expression
```

The selected move operation performs the actual resource transfer.

A named rvalue-reference variable is itself an lvalue expression. Use
`std::move` again if you want to move from it.

## 6. Moved-from state

After a move, the source object is called a **moved-from object**.

-   It still exists and must remain valid.
-   Its exact state may be unspecified unless the class defines it.
-   In our `DynamicBuffer`, we deliberately define the empty state as
    `m_data == nullptr` and `m_size == 0`.
-   A moved-from object can be assigned a new value and destroyed
    normally.

Do not assume every moved-from standard-library object is empty. For
example, a moved-from `std::string` is valid, but its value is generally
unspecified.

## 7. Move-only types

A move-only type supports moving but prevents copying. This is useful
when one resource must have a single owner.

Disable copying:

``` cpp
Resource(const Resource&) = delete;
Resource& operator=(const Resource&) = delete;
```

Then provide the move operations. `std::unique_ptr` is a familiar
move-only type: ownership can be transferred, but not copied.

Note: not every non-copyable type is movable; for example, `std::mutex`
is neither copyable nor movable.

## 8. Moving from empty objects

For our `DynamicBuffer`, an empty object has:

``` cpp
m_data == nullptr
m_size == 0
```

Moving from an empty object transfers no resource. The destination
becomes empty, and the source remains empty.

`delete[] nullptr` is safe, so the move-assignment operator can release
the destination's old memory without a special null check.

## 9. Moving into non-empty objects

Suppose the destination already owns Memory B and the source owns Memory
A.

``` text
Before:
Destination -> Memory B
Source      -> Memory A

Move assignment:
1. Release Memory B.
2. Transfer Memory A to destination.
3. Reset source.

After:
Destination -> Memory A
Source      -> nullptr
```

If step 1 is skipped, the destination loses its only pointer to Memory B
and that allocation leaks.

## 10. Self-move considerations

Self-move means moving an object into itself:

``` cpp
buffer = std::move(buffer);
```

Without protection, a move-assignment operator might delete the object's
memory and then attempt to take the same, already-released pointer.

Use an address check:

``` cpp
if (this != &other)
{
    // release destination resource
    // transfer source resource
    // reset source
}
```

-   `this` is the address of the destination object.
-   `&other` is the address of the source object.
-   If they are equal, both refer to the same object, so skip the
    transfer.

## Class diagram --- DynamicBuffer

``` text
+----------------------------------+
|           DynamicBuffer          |
+----------------------------------+
| - m_data : int*                  |
| - m_size : int                  |
+----------------------------------+
| + DynamicBuffer(size : int)      |
| + DynamicBuffer(DynamicBuffer&&) |
| + operator=(DynamicBuffer&&)     |
| + ~DynamicBuffer()               |
| + getSize() : int                |
+----------------------------------+
```

`-` means private and `+` means public. This diagram shows the main
members relevant to the move lessons; a complete owning class may also
need copy operations.

## Key takeaways

1.  A move transfers ownership; a copy creates an independent resource.
2.  A move constructor initializes a new object.
3.  Move assignment replaces the resource of an existing object.
4.  Release the destination's old resource before overwriting it.
5.  Reset the source so it no longer owns the transferred resource.
6.  `std::move` enables move overload selection; the move operation does
    the work.
7.  A raw-pointer-owning class must manage copying carefully too.
    Compiler-generated copying would copy only the pointer and can cause
    double deletion. This is why the Rule of Five matters when
    implementing `DynamicBuffer`.

## Quick interview questions

1.  What is the difference between a copy constructor and a move
    constructor?
2.  Why does move assignment release the destination's old resource?
3.  Does `std::move` itself transfer memory?
4.  What is a moved-from object?
5.  Why are some classes designed to be move-only?
6.  What problem does `if (this != &other)` prevent?
7.  Why can the compiler-generated copy operations be unsafe for a class
    that owns a raw pointer?
