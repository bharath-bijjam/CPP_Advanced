# Module R5 --- `noexcept` and Efficient Moving

## Learning goals

By the end of this module, you should be able to:

-   Explain what `noexcept` promises.
-   Write move constructors and move-assignment operators that do not
    throw.
-   Understand why `std::vector` may copy instead of move during
    reallocation.
-   Use conditional `noexcept` when a class contains members of other
    types.
-   Implement a non-throwing `swap`.
-   Understand why destructors should normally not throw.
-   Upgrade an owning `Image` class while preserving deep-copy behavior.

> **Core idea:** Moving should usually transfer ownership of a resource
> cheaply. If that transfer genuinely cannot throw, say so with
> `noexcept`. This helps standard-library types make efficient and safe
> decisions.

------------------------------------------------------------------------

# 1. Meaning of `noexcept`

`noexcept` is an exception specification. It tells C++ that an exception
must not escape from the function.

``` cpp
void display() noexcept {
    // No exception is allowed to escape this function.
}
```

If an exception does escape a `noexcept` function, C++ calls
`std::terminate()`. The program does not continue by searching for a
handler in the calling function.

``` cpp
#include <stdexcept>

void work() {
    throw std::runtime_error("Something went wrong");
}

void safeWork() noexcept {
    work(); // If the exception escapes safeWork, std::terminate() is called.
}
```

A `noexcept` function may call a function that can throw, provided it
catches any exception before it escapes:

``` cpp
void safeWork() noexcept {
    try {
        work();
    } catch (...) {
        // The exception is handled here.
    }
}
```

### `noexcept` does not mean

-   The function cannot call any potentially-throwing function.
-   The function can never fail in any way.
-   The compiler will automatically prevent all errors.

It means: **no C++ exception may escape this function.**

### Diagram: what happens when an exception is thrown?

``` text
Potentially-throwing function
          |
          v
       throws
          |
          v
Is the exception caught inside the noexcept function?
          |
       +--+--+
       |     |
      YES    NO
       |     |
       v     v
  Function   std::terminate()
  continues  is called
```

------------------------------------------------------------------------

# 2. Non-throwing move operations

A move operation transfers a resource from one object to another instead
of making a separate copy.

Imagine an `Image` object owns a dynamically allocated pixel array:

``` text
Before moving:

source Image                  destination Image
+----------------+            +----------------+
| pixels --------|----+       | pixels = null  |
+----------------+    |       +----------------+
                      v
                [pixel array]
```

A move can transfer the pointer. It does not need to copy every pixel.

``` text
After moving:

source Image                  destination Image
+----------------+            +----------------+
| pixels = null  |            | pixels --------|----+
+----------------+            +----------------+    |
                                                    v
                                              [pixel array]
```

The source is left in a valid empty state. The destination now owns the
original resource.

## Example: a simple owning `Buffer`

``` cpp
#include <cstddef>
#include <utility>

class Buffer {
private:
    int* data = nullptr;
    std::size_t size = 0;

public:
    explicit Buffer(std::size_t n)
        : data(n ? new int[n]{} : nullptr), size(n) {
    }

    // Move constructor
    Buffer(Buffer&& other) noexcept
        : data(other.data), size(other.size) {
        other.data = nullptr;
        other.size = 0;
    }

    ~Buffer() {
        delete[] data;
    }
};
```

### Understand the move constructor

``` cpp
Buffer(Buffer&& other) noexcept
    : data(other.data), size(other.size) {
    other.data = nullptr;
    other.size = 0;
}
```

-   `Buffer&& other` means `other` is an rvalue reference.
-   `data(other.data)` takes over the pointer.
-   `size(other.size)` takes over the size.
-   Setting the source pointer to `nullptr` prevents both objects from
    believing they own the same array.
-   Setting the source size to zero makes the moved-from object clearly
    empty.
-   `noexcept` is appropriate here because these operations only copy a
    pointer and a size and reset the source. They do not allocate
    memory.

**Important:** Do not mark a move operation `noexcept` if it performs
work that can throw and does not handle that exception internally. If an
exception escapes, the program terminates.

------------------------------------------------------------------------

# 3. Move versus copy fallback

A standard container such as `std::vector` sometimes needs to allocate a
larger memory block when it grows.

For example, suppose a vector has capacity for two objects and already
contains two:

``` text
vector: [ A ][ B ]
size = 2
capacity = 2
```

Adding a third object may require new storage:

``` text
Old storage:       New storage:
[ A ][ B ]   ->    [ A ][ B ][ C ]
```

The vector must transfer the existing objects `A` and `B` to the new
storage.

It has two possible approaches:

-   **Move:** transfer each object's resource.
-   **Copy:** create independent copies, leaving the old objects
    unchanged until the operation succeeds.

If moving is non-throwing, moving is usually the efficient choice.

If moving might throw and copying is available, `std::vector` will
generally prefer copying during reallocation. This helps it preserve its
strong exception guarantee: if copying fails, the original elements can
remain unchanged.

### Decision diagram

``` text
Vector needs to relocate elements
              |
              v
 Is moving guaranteed not to throw?
        /             \
      YES              NO
       |                |
       v                v
  Move elements    Is copying available?
                    /          \
                  YES           NO
                   |             |
                   v             v
             Usually copy    May have to move;
                             exception guarantee
                             may be weaker
```

This is the reason `noexcept` on a genuinely non-throwing move
constructor can matter.

### A small comparison

``` cpp
struct FastMove {
    FastMove(FastMove&&) noexcept {
        // Transfer resource without throwing.
    }
};

struct MaybeThrowMove {
    MaybeThrowMove(MaybeThrowMove&&) {
        // This move is not declared noexcept.
    }

    MaybeThrowMove(const MaybeThrowMove&) {
        // Copy is available.
    }
};
```

When a vector of `FastMove` objects reallocates, it can generally move
them. For `MaybeThrowMove`, it will generally copy them if it needs to
preserve the strong exception guarantee.

The exact behavior depends on the type's operations and the
standard-library guarantees. The key learning rule is: **non-throwing
move makes moving a safer choice for containers.**

------------------------------------------------------------------------

# 4. Conditional `noexcept`

Sometimes a class contains another object as a member. Moving the outer
object also requires moving its member.

For example, a `Car` contains an `Engine`:

``` text
Car
 |
 +---- Engine
```

If moving `Engine` can throw, then moving `Car` may also throw. The
`Car` move constructor should not promise more than its member
operations can guarantee.

C++ provides a conditional exception specification:

``` cpp
noexcept(condition)
```

-   If `condition` is `true`, the function is `noexcept(true)`.
-   If `condition` is `false`, the function is `noexcept(false)`.

## The type trait

``` cpp
std::is_nothrow_move_constructible_v<T>
```

This compile-time check asks whether an object of type `T` can be
constructed from an rvalue without throwing.

In a straightforward class with a move constructor, the result reflects
whether that construction is non-throwing. Technically, it checks the
construction expression, so a suitable non-throwing constructor that
accepts an rvalue can also make the trait true.

Example:

``` cpp
#include <type_traits>

struct Engine {
    Engine(Engine&&) noexcept {
    }
};

static_assert(std::is_nothrow_move_constructible_v<Engine>);
```

Because construction of `Engine` from an rvalue is non-throwing, the
trait is `true`.

If the move constructor is not declared `noexcept`:

``` cpp
struct Engine {
    Engine(Engine&&) {
    }
};

static_assert(!std::is_nothrow_move_constructible_v<Engine>);
```

For this example, the trait is `false`.

## Conditional `noexcept` in a class

``` cpp
#include <type_traits>
#include <utility>

template <typename T>
class Box {
public:
    T value;

    Box(Box&& other)
        noexcept(std::is_nothrow_move_constructible_v<T>)
        : value(std::move(other.value)) {
    }
};
```

Read it in small steps:

1.  We are moving a `Box<T>`.
2.  The `value` member of type `T` must also be moved.
3.  We ask whether moving `T` is non-throwing.
4.  If yes, the `Box` move constructor is `noexcept(true)`.
5.  If no, it is `noexcept(false)`.

### Diagram: the outer class depends on its member

``` text
Move Box<T>
    |
    v
Move its member value (type T)
    |
    v
Check: can T be constructed from an rvalue without throwing?
    |
  +-+--+
  |    |
 YES   NO
  |    |
  v    v
Box    Box
noexcept(true)   noexcept(false)
```

**Why use this?** It lets a reusable template communicate the real
exception behavior of its member type. It does not make a throwing
member operation safe; it accurately reflects that operation.

------------------------------------------------------------------------

# 5. Non-throwing `swap`

`swap` exchanges the contents of two objects.

For an owning class, swapping pointers is often simpler and safer than
swapping the entire resource.

``` cpp
#include <utility>

class Buffer {
private:
    int* data = nullptr;

public:
    void swap(Buffer& other) noexcept {
        std::swap(data, other.data);
    }
};
```

### What happens?

Before:

``` text
first.data  ---> [Resource A]
second.data ---> [Resource B]
```

After:

``` text
first.data  ---> [Resource B]
second.data ---> [Resource A]
```

Only the pointers are exchanged. The resource arrays do not need to be
copied.

For raw pointers, `std::swap` is non-throwing. That makes this
particular member swap suitable for `noexcept`.

For a class with several members, mark `swap` `noexcept` only if every
operation it performs is genuinely non-throwing.

A common pattern is to provide a member `swap` and a non-member
overload:

``` cpp
#include <utility>

class Buffer {
public:
    void swap(Buffer& other) noexcept {
        // Swap all owned members here.
    }

    friend void swap(Buffer& a, Buffer& b) noexcept {
        a.swap(b);
    }
};
```

The empty comment is a placeholder: in a real class, swap every relevant
member.

------------------------------------------------------------------------

# 6. Destructor exception rules

A destructor releases resources when an object is destroyed.

``` cpp
class Buffer {
private:
    int* data = nullptr;

public:
    ~Buffer() noexcept {
        delete[] data;
    }
};
```

Destructors should normally not throw.

Why?

C++ often calls destructors automatically while cleaning up after an
exception. This process is called **stack unwinding**.

If a destructor throws another exception while an earlier exception is
already being handled, the program calls `std::terminate()`.

``` text
An operation throws
       |
       v
C++ starts stack unwinding
       |
       v
Local object's destructor runs
       |
       v
Destructor throws too
       |
       v
std::terminate()
```

Therefore:

-   Release resources in destructors.
-   Avoid throwing operations in destructors.
-   If cleanup can fail, handle the failure inside the destructor rather
    than allowing an exception to escape.

------------------------------------------------------------------------

# 7. Why move operations should often be `noexcept`

There are three main reasons:

1.  **Efficient containers:** `std::vector` can generally use a
    non-throwing move during reallocation instead of copying.
2.  **Clear guarantee:** the exception specification tells callers and
    library code that the move will not let an exception escape.
3.  **Resource transfer:** well-designed moves often transfer pointers,
    handles, or ownership flags without allocating new resources.

Do not add `noexcept` blindly. First inspect every operation in the move
constructor or move assignment. If an exception can escape, declaring
the operation `noexcept` changes that failure into program termination.

------------------------------------------------------------------------

# 8. Practice

Try each question before looking at the answer.

## Practice 1 --- Identify `noexcept`

``` cpp
void f() noexcept {
}
```

What does this promise?

A. The function always returns successfully.

B. No exception can escape from the function.

C. The function cannot call another function.

**Answer: B.** It promises that no exception escapes. It does not
promise that every possible operation succeeds.

## Practice 2 --- Is this move non-throwing?

``` cpp
struct Item {
    Item(Item&&) noexcept {
    }
};
```

What is the result?

``` cpp
std::is_nothrow_move_constructible_v<Item>
```

**Answer: `true`.** Construction from an rvalue is declared
non-throwing.

Now remove `noexcept` from the constructor. In this simple example, the
trait becomes `false`.

## Practice 3 --- Choose the likely vector behavior

A type has a move constructor that may throw and a copy constructor.
During vector reallocation, which operation will the vector generally
prefer to preserve the strong exception guarantee?

A. Move

B. Copy

**Answer: B.** Copying leaves the old objects unchanged if a copy fails.

## Practice 4 --- Is this swap suitable for `noexcept`?

``` cpp
void swap(Buffer& other) noexcept {
    std::swap(data, other.data);
}
```

Assume `data` is a raw pointer.

**Answer: Yes.** Swapping raw pointers does not allocate memory or
throw.

## Practice 5 --- Conditional `noexcept`

Assume:

``` cpp
struct Engine {
    Engine(Engine&&) noexcept {
    }
};
```

What does this evaluate to?

``` cpp
noexcept(std::is_nothrow_move_constructible_v<Engine>)
```

**Answer: `true`.** The trait is true, so the expression is
`noexcept(true)`.

------------------------------------------------------------------------

# 9. Homework --- Upgrade the `Image` class

## Requirements

Build an `Image` class that owns a dynamically allocated pixel array.

It must support:

-   Deep-copy construction.
-   Deep-copy assignment.
-   Move construction.
-   Move assignment.
-   Non-throwing `swap`.
-   A valid empty moved-from state.

The example below uses `int` as a simple stand-in for pixel values. A
real image might use a byte or pixel structure.

## Complete reference implementation

``` cpp
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

class Image {
private:
    int* pixels = nullptr;
    std::size_t width = 0;
    std::size_t height = 0;

    std::size_t pixelCount() const noexcept {
        return width * height;
    }

public:
    // Default: empty image
    Image() noexcept = default;

    // Create an image and initialize all pixels to value.
    Image(std::size_t w, std::size_t h, int value = 0)
        : pixels(w * h ? new int[w * h] : nullptr),
          width(w),
          height(h) {
        std::fill(pixels, pixels + pixelCount(), value);
    }

    // Deep-copy constructor
    Image(const Image& other)
        : pixels(other.pixelCount()
                     ? new int[other.pixelCount()]
                     : nullptr),
          width(other.width),
          height(other.height) {
        std::copy(other.pixels,
                  other.pixels + pixelCount(),
                  pixels);
    }

    // Deep-copy assignment
    Image& operator=(const Image& other) {
        if (this != &other) {
            Image temp(other); // Make a deep copy first.
            swap(temp);         // Then exchange ownership.
        }
        return *this;
    }

    // Move constructor
    Image(Image&& other) noexcept
        : pixels(other.pixels),
          width(other.width),
          height(other.height) {
        other.pixels = nullptr;
        other.width = 0;
        other.height = 0;
    }

    // Move assignment
    Image& operator=(Image&& other) noexcept {
        if (this != &other) {
            delete[] pixels; // Release our current resource.

            pixels = other.pixels;
            width = other.width;
            height = other.height;

            other.pixels = nullptr;
            other.width = 0;
            other.height = 0;
        }
        return *this;
    }

    // Non-throwing member swap
    void swap(Image& other) noexcept {
        using std::swap;
        swap(pixels, other.pixels);
        swap(width, other.width);
        swap(height, other.height);
    }

    // Destructor
    ~Image() noexcept {
        delete[] pixels;
    }

    // Small helper functions for testing
    std::size_t getWidth() const noexcept {
        return width;
    }

    std::size_t getHeight() const noexcept {
        return height;
    }

    int getPixel(std::size_t index) const {
        if (index >= pixelCount()) {
            throw std::out_of_range("Pixel index out of range");
        }
        return pixels[index];
    }

    void setPixel(std::size_t index, int value) {
        if (index >= pixelCount()) {
            throw std::out_of_range("Pixel index out of range");
        }
        pixels[index] = value;
    }

    bool empty() const noexcept {
        return pixels == nullptr;
    }

    friend void swap(Image& a, Image& b) noexcept {
        a.swap(b);
    }
};

int main() {
    Image original(3, 2, 7);

    // Deep copy: copy owns a separate pixel array.
    Image copied = original;
    copied.setPixel(0, 99);

    std::cout << "Original first pixel: "
              << original.getPixel(0) << '\n'; // 7

    std::cout << "Copied first pixel: "
              << copied.getPixel(0) << '\n';   // 99

    // Move: moved now owns original's pixel array.
    Image moved = std::move(original);

    std::cout << "Original is empty: "
              << std::boolalpha << original.empty() << '\n'; // true

    std::cout << "Moved first pixel: "
              << moved.getPixel(0) << '\n'; // 7

    // Move assignment
    Image another;
    another = std::move(moved);

    std::cout << "Moved-from image is empty: "
              << moved.empty() << '\n'; // true

    std::cout << "Another first pixel: "
              << another.getPixel(0) << '\n'; // 7

    // Swap two images
    swap(copied, another);

    std::cout << "After swap, copied first pixel: "
              << copied.getPixel(0) << '\n'; // 7
}
```

## How the homework works

### A. Deep-copy construction

``` cpp
Image(const Image& other)
```

A deep copy allocates a new pixel array and copies the values.

``` text
Before copy:
original -----> [1, 2, 3]

After deep copy:
original -----> [1, 2, 3]
copied   -----> [1, 2, 3]  (different array)
```

Changing `copied` does not change `original`.

### B. Move construction

``` cpp
Image(Image&& other) noexcept
```

The destination takes the pointer and dimensions. The source is reset to
an empty state.

``` text
Before:
source -----> [pixels]

After:
source = empty
destination -----> [pixels]
```

No pixel array is copied.

### C. Move assignment

``` cpp
Image& operator=(Image&& other) noexcept
```

Move assignment must first release the destination's old array. Then it
takes ownership of the source's array and resets the source.

The self-assignment check (`this != &other`) prevents an object from
deleting its own resource and then trying to take it back.

### D. Swap

The `swap` function exchanges the pointer, width, and height. It does
not copy the pixel array.

### E. Valid moved-from state

After moving, the source has:

``` cpp
pixels = nullptr;
width = 0;
height = 0;
```

It can safely be destroyed, assigned a new image, or queried with
`empty()`.

## Important implementation note

The compact example above assumes `width * height` does not overflow
`std::size_t`. A production image class should validate dimensions and
check multiplication overflow before allocating. Also, avoid pointer
arithmetic on null pointers in zero-sized cases; for production code,
handle zero-sized images explicitly in the fill/copy operations.

------------------------------------------------------------------------

# 10. Homework checklist

Use this checklist to review your own implementation:

-   [ ] Copy constructor allocates a separate pixel array.
-   [ ] Copy assignment handles self-assignment and preserves the
    original if allocation fails.
-   [ ] Move constructor transfers the pointer and resets the source.
-   [ ] Move assignment releases the destination's old resource before
    taking ownership.
-   [ ] Move operations are marked `noexcept` only because their
    operations genuinely cannot throw.
-   [ ] `swap` exchanges all resource-owning and descriptive members.
-   [ ] Destructor releases the array exactly once.
-   [ ] A moved-from object is empty and safe to destroy or assign to.

## Final mental model

``` text
COPY:
Allocate a second resource and copy the contents.
Both objects own separate resources.

MOVE:
Transfer the existing resource.
The source becomes empty.

noexcept:
Promise that no exception escapes the operation.

CONDITIONAL noexcept:
Make the promise depend on whether member construction can throw.

SWAP:
Exchange ownership efficiently, often by swapping pointers.
```

**Take your time with the homework.** The most important part is
understanding who owns the pixel array before and after every copy or
move.
