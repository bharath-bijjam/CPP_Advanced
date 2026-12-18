# Module R5 — `noexcept` and Efficient Moving
## Revision notes · Modern C++17

These notes are intended for revision after completing the module. They focus on the meaning of each feature, how the features connect, UML-style diagrams, and one complete `Image` class implementation.

---

## 1. The big picture

A C++ object may own a resource: dynamically allocated memory, a file handle, a socket, or another resource that must be released exactly once.

When an object is copied, the usual expectation is that the new object gets its **own independent resource**. When an object is moved, ownership of the existing resource is **transferred** to another object.

`noexcept` communicates that an operation will not allow a C++ exception to escape. This matters because standard-library types, especially containers such as `std::vector`, can use that guarantee when choosing how to move or copy objects.

### The three ideas to keep separate

| Idea | Meaning |
|---|---|
| Copy | Create an independent resource with the same value. |
| Move | Transfer an existing resource; leave the source valid. |
| `noexcept` | Promise that no exception escapes the operation. |

---

## 2. Meaning of `noexcept`

### What it promises

```cpp
void update() noexcept {
    // No exception may escape this function.
}
```

If an exception escapes a function declared `noexcept`, C++ calls `std::terminate()`. The caller does not get an opportunity to catch that escaping exception.

```cpp
#include <stdexcept>

void mayThrow() {
    throw std::runtime_error("operation failed");
}

void promisedNotToThrow() noexcept {
    mayThrow(); // If it escapes, std::terminate() is called.
}
```

A `noexcept` function may call a function that can throw, as long as the exception is caught before it escapes:

```cpp
void promisedNotToThrow() noexcept {
    try {
        mayThrow();
    } catch (...) {
        // Handle the exception here.
    }
}
```

### Exception path diagram

```mermaid
flowchart TD
    A["A noexcept function calls another function"] --> B["An exception is thrown"]
    B --> C{"Caught inside the noexcept function?"}
    C -->|Yes| D["The exception is handled; function continues"]
    C -->|No| E["std::terminate()"]
```

### What `noexcept` does not mean

- It does not mean that the function cannot call another function that might throw.
- It does not mean that every operation must succeed.
- It does not make a potentially throwing operation safe automatically.
- It does not mean the function will definitely return normally.

**Revision sentence:** `noexcept` means that no C++ exception is allowed to escape that function.

---

## 3. Move operations and resource ownership

Consider an `Image` that owns a dynamically allocated array of pixel values.

### 3.1 Before a move

The source object owns the array. The destination is empty.

```text
source Image                         destination Image
+----------------------+             +----------------------+
| pixels_ -------------|----+        | pixels_ = nullptr    |
| width_ = 3           |    |        | width_ = 0           |
| height_ = 2          |    |        | height_ = 0          |
+----------------------+    |        +----------------------+
                            |
                            v
                       +-------------+
                       | pixel array |
                       | 7  7  7 ... |
                       +-------------+
```

### 3.2 After a move

The destination takes the pointer. The source is reset to an empty state.

```text
source Image                         destination Image
+----------------------+             +----------------------+
| pixels_ = nullptr    |             | pixels_ -------------|----+
| width_ = 0           |             | width_ = 3           |    |
| height_ = 0          |             | height_ = 2          |    |
+----------------------+             +----------------------+    |
                                                                   v
                                                              +-------------+
                                                              | pixel array |
                                                              | 7  7  7 ... |
                                                              +-------------+
```

The pixel array is **not copied**. Only the pointer and dimensions are transferred.

### 3.3 Move constructor

```cpp
Image(Image&& other) noexcept
    : pixels_(other.pixels_),
      width_(other.width_),
      height_(other.height_),
      pixelCount_(other.pixelCount_) {
    other.pixels_ = nullptr;
    other.width_ = 0;
    other.height_ = 0;
    other.pixelCount_ = 0;
}
```

Read it in order:

1. `Image&& other` accepts an rvalue reference to the source object.
2. The destination receives the source pointer and dimensions.
3. The source pointer is set to `nullptr`.
4. The source dimensions and pixel count are reset to zero.
5. The destination is now the only object that owns the original array.

This move constructor is `noexcept` because it only copies a pointer and integer values, then resets those values. Those operations do not allocate memory or throw.

### 3.4 Why must the source be reset?

If both objects retained the same pointer, both destructors would attempt to release the same array. That would cause a double deletion.

**Rule:** after transferring ownership of a raw pointer, make the source stop claiming ownership.

---

## 4. Move versus copy during `std::vector` reallocation

A vector stores its elements in a dynamically allocated block. If it runs out of capacity, it may allocate a larger block and transfer its existing elements.

For example, suppose capacity is two and the vector already contains two objects:

```text
Before adding another element

vector
+-------+-------+
|   A   |   B   |
+-------+-------+
 size = 2, capacity = 2
```

When a third element is added, a larger block may be needed:

```text
Old block                   New block
+-------+-------+           +-------+-------+-------+
|   A   |   B   |   ---->   |   A   |   B   |   C   |
+-------+-------+           +-------+-------+-------+
```

The vector must construct the old elements in the new block. It generally has two choices:

- **Move:** efficient, because resources can be transferred.
- **Copy:** can preserve the old elements if a copy operation fails.

### Decision diagram

```mermaid
flowchart TD
    A["vector needs to relocate existing elements"] --> B{"Is construction from an rvalue non-throwing?"}
    B -->|Yes| C["Moving is generally preferred"]
    B -->|No| D{"Can the element be copied?"}
    D -->|Yes| E["Copying is generally preferred for the strong exception guarantee"]
    D -->|No| F["The vector may need to use the potentially-throwing move"]
```

This is the reason a genuinely non-throwing move constructor is valuable. It lets a vector move elements without risking an exception halfway through relocating them.

The standard utility `std::move_if_noexcept` expresses the common selection rule:

```cpp
// Conceptually:
// - use T&& when moving is non-throwing OR copying is unavailable;
// - otherwise use const T& so that a copy can be made.
```

Important distinction: `std::move` itself does not move an object. It casts an expression so that a move constructor or move-assignment operator can be selected.

---

## 5. Conditional `noexcept`

Sometimes an object contains another object as a member. Moving the outer object requires moving that member too.

For example:

```text
+-------------------+
|       Car         |
|                   |
|   +-----------+   |
|   |  Engine   |   |
|   +-----------+   |
+-------------------+
```

If moving the `Engine` can throw, moving the `Car` may also throw. The `Car` should not promise that its move operation cannot throw unless all the operations it performs satisfy that promise.

### 5.1 The type trait

```cpp
std::is_nothrow_move_constructible_v<T>
```

This compile-time trait asks whether an object of type `T` can be constructed from an rvalue without throwing.

Example:

```cpp
#include <type_traits>

struct Engine {
    Engine(Engine&&) noexcept {
    }
};

static_assert(std::is_nothrow_move_constructible_v<Engine>);
```

The result is `true`: construction of `Engine` from an rvalue is non-throwing.

In this example, removing `noexcept` from the move constructor makes the trait false:

```cpp
struct Engine {
    Engine(Engine&&) {
    }
};

static_assert(!std::is_nothrow_move_constructible_v<Engine>);
```

Technical detail: the trait checks whether construction from an rvalue is non-throwing. It does not simply search for a constructor whose spelling contains `T&&`; another constructor that accepts an rvalue and is non-throwing can also satisfy the trait.

### 5.2 Conditional exception specification

```cpp
noexcept(condition)
```

- If `condition` is `true`, the function is declared `noexcept(true)`.
- If `condition` is `false`, the function is declared `noexcept(false)`, meaning it is allowed to let an exception escape.

Example:

```cpp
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

The move constructor of `Box<T>` reflects the move behaviour of its `T` member.

### Conditional `noexcept` diagram

```mermaid
flowchart TD
    A["Move a Box<T>"] --> B["The value member of type T must be moved"]
    B --> C["Check is_nothrow_move_constructible_v<T>"]
    C -->|true| D["Box move constructor is noexcept(true)"]
    C -->|false| E["Box move constructor is noexcept(false)"]
```

**Why use it?** It makes a template's exception guarantee depend on the type of the member it contains. The outer class does not make an unjustified promise.

---

## 6. Non-throwing `swap`

`swap` exchanges the contents of two objects. For a class that owns a dynamic array, swapping the pointers is enough to exchange ownership.

Before:

```text
first.pixels_  -----> [ first pixel array ]
second.pixels_ -----> [ second pixel array ]
```

After:

```text
first.pixels_  -----> [ second pixel array ]
second.pixels_ -----> [ first pixel array ]
```

Example:

```cpp
void swap(Image& other) noexcept {
    using std::swap;
    swap(pixels_, other.pixels_);
    swap(width_, other.width_);
    swap(height_, other.height_);
    swap(pixelCount_, other.pixelCount_);
}
```

For the `Image` class in this module, the swapped members are a raw pointer and `std::size_t` values. Swapping these values is non-throwing, so this member function can correctly be marked `noexcept`.

A non-member overload lets callers use `swap(a, b)` and allows argument-dependent lookup (ADL):

```cpp
friend void swap(Image& left, Image& right) noexcept {
    left.swap(right);
}
```

**Rule:** only declare a custom `swap` as `noexcept` when every operation inside it is genuinely non-throwing.

---

## 7. Destructor exception rules

A destructor releases the resources an object owns.

```cpp
~Image() noexcept {
    delete[] pixels_;
}
```

Destructors should normally not allow exceptions to escape. C++ often calls destructors automatically while cleaning up after another exception. This cleanup is called **stack unwinding**.

If a destructor throws while another exception is already active, C++ calls `std::terminate()`.

```mermaid
sequenceDiagram
    participant Function
    participant Object
    participant Runtime as C++ runtime
    Function->>Runtime: An exception is thrown
    Runtime->>Object: Calls destructor during stack unwinding
    Object->>Runtime: Destructor throws another exception
    Runtime-->>Function: std::terminate()
```

For resource-owning classes:

- release resources in the destructor;
- avoid throwing operations during cleanup;
- do not let an exception escape a destructor.

---

## 8. Why move operations should often be `noexcept`

A move operation is often a good candidate for `noexcept` because it should transfer ownership rather than allocate a new resource.

For the `Image` class:

- Move construction copies a pointer and dimensions, then clears the source.
- Move assignment releases the destination's old array, takes the source pointer and dimensions, then clears the source.
- Neither operation allocates a new array.
- Therefore, those move operations can be declared `noexcept`.

Do not add `noexcept` just to make a type look efficient. If an exception can escape a function declared `noexcept`, the result is program termination.

---

# 9. UML design for the `Image` class

The design below shows the data owned by `Image` and its public operations. The pixel array is a composition: the `Image` owns it and is responsible for releasing it.

### UML class diagram

```mermaid
classDiagram
    class Image {
        - int* pixels_
        - size_t width_
        - size_t height_
        - size_t pixelCount_
        + Image()
        + Image(width, height, initialValue)
        + Image(const Image& other)
        + Image(Image&& other) noexcept
        + operator=(const Image& other) Image&
        + operator=(Image&& other) noexcept Image&
        + swap(Image& other) noexcept void
        + at(x, y) int&
        + at(x, y) const int&
        + width() size_t
        + height() size_t
        + empty() bool
        + ~Image() noexcept
    }
    Image "1" *-- "0..*" PixelValue : owns
    class PixelValue {
        + int value
    }
```

`PixelValue` in this diagram represents one integer pixel value in the dynamically allocated array.

### UML ownership states

```mermaid
stateDiagram-v2
    [*] --> Empty: default construction
    [*] --> Owning: construct with dimensions
    Empty --> Owning: allocate pixels
    Owning --> Empty: move source / release resource
    Owning --> Owning: copy assignment / move assignment destination
    Owning --> [*]: destructor releases array
    Empty --> [*]: destructor (nothing to release)
```

---

# 10. Complete `Image` implementation — C++17

The following is a complete, self-contained program. It demonstrates:

- construction of an image;
- deep-copy construction;
- deep-copy assignment;
- move construction;
- move assignment;
- non-throwing member and non-member `swap`;
- safe access to pixels;
- a valid empty moved-from state;
- compile-time checks for non-throwing move construction and assignment.

Save it as `image.cpp` and compile with a C++17-compatible compiler.

```cpp
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>

class Image {
private:
    std::size_t width_ = 0;
    std::size_t height_ = 0;
    std::size_t pixelCount_ = 0;
    int* pixels_ = nullptr;

    // Calculate the number of pixels and guard against integer overflow.
    static std::size_t checkedPixelCount(
        std::size_t width,
        std::size_t height) {

        if (height != 0 &&
            width > std::numeric_limits<std::size_t>::max() / height) {
            throw std::length_error("Image dimensions are too large");
        }

        const std::size_t count = width * height;

        if (count >
            std::numeric_limits<std::size_t>::max() / sizeof(int)) {
            throw std::length_error("Image allocation is too large");
        }

        return count;
    }

public:
    // 1. Default construction: an empty image.
    Image() noexcept = default;

    // 2. Regular construction: allocate and initialize the pixel array.
    Image(
        std::size_t width,
        std::size_t height,
        int initialValue = 0)
        : width_(width),
          height_(height),
          pixelCount_(checkedPixelCount(width, height)),
          pixels_(pixelCount_ == 0 ? nullptr : new int[pixelCount_]) {

        if (pixelCount_ != 0) {
            std::fill_n(pixels_, pixelCount_, initialValue);
        }
    }

    // 3. Copy constructor: make an independent, deep copy.
    Image(const Image& other)
        : width_(other.width_),
          height_(other.height_),
          pixelCount_(other.pixelCount_),
          pixels_(pixelCount_ == 0 ? nullptr : new int[pixelCount_]) {

        if (pixelCount_ != 0) {
            std::copy_n(other.pixels_, pixelCount_, pixels_);
        }
    }

    // 4. Copy assignment: copy first, then swap.
    Image& operator=(const Image& other) {
        if (this != &other) {
            Image temporary(other); // May throw; *this is unchanged if it does.
            swap(temporary);        // Non-throwing ownership exchange.
        }

        return *this;
    }

    // 5. Move constructor: take ownership from the source.
    Image(Image&& other) noexcept
        : width_(other.width_),
          height_(other.height_),
          pixelCount_(other.pixelCount_),
          pixels_(other.pixels_) {

        other.pixels_ = nullptr;
        other.width_ = 0;
        other.height_ = 0;
        other.pixelCount_ = 0;
    }

    // 6. Move assignment: release our old array, then take the source's.
    Image& operator=(Image&& other) noexcept {
        if (this != &other) {
            delete[] pixels_;

            pixels_ = other.pixels_;
            width_ = other.width_;
            height_ = other.height_;
            pixelCount_ = other.pixelCount_;

            other.pixels_ = nullptr;
            other.width_ = 0;
            other.height_ = 0;
            other.pixelCount_ = 0;
        }

        return *this;
    }

    // 7. Non-throwing member swap.
    void swap(Image& other) noexcept {
        using std::swap;

        swap(pixels_, other.pixels_);
        swap(width_, other.width_);
        swap(height_, other.height_);
        swap(pixelCount_, other.pixelCount_);
    }

    // 8. Destructor: release the array owned by this object.
    ~Image() noexcept {
        delete[] pixels_;
    }

    // 9. Pixel access with bounds checking.
    int& at(std::size_t x, std::size_t y) {
        if (x >= width_ || y >= height_) {
            throw std::out_of_range("Image pixel coordinate is out of range");
        }

        return pixels_[y * width_ + x];
    }

    const int& at(std::size_t x, std::size_t y) const {
        if (x >= width_ || y >= height_) {
            throw std::out_of_range("Image pixel coordinate is out of range");
        }

        return pixels_[y * width_ + x];
    }

    // 10. Read-only information about the image.
    std::size_t width() const noexcept {
        return width_;
    }

    std::size_t height() const noexcept {
        return height_;
    }

    std::size_t pixelCount() const noexcept {
        return pixelCount_;
    }

    bool empty() const noexcept {
        return pixelCount_ == 0;
    }

    // 11. Non-member swap, found through argument-dependent lookup.
    friend void swap(Image& left, Image& right) noexcept {
        left.swap(right);
    }
};

// Compile-time checks: these must pass if Image's move operations are noexcept.
static_assert(std::is_nothrow_move_constructible_v<Image>);
static_assert(std::is_nothrow_move_assignable_v<Image>);

int main() {
    std::cout << std::boolalpha;

    // Regular construction.
    Image original(3, 2, 7);
    original.at(1, 1) = 42;

    // Deep-copy construction.
    Image copied(original);
    copied.at(0, 0) = 99;

    std::cout << "Original (0, 0): " << original.at(0, 0) << '\n';
    std::cout << "Copied   (0, 0): " << copied.at(0, 0) << '\n';

    // Deep-copy assignment.
    Image copyAssigned(1, 1, -1);
    copyAssigned = original;

    std::cout << "Copy-assigned (1, 1): "
              << copyAssigned.at(1, 1) << '\n';

    // Move construction.
    Image moved(std::move(original));

    std::cout << "Original is empty after move: "
              << original.empty() << '\n';
    std::cout << "Moved image (1, 1): "
              << moved.at(1, 1) << '\n';

    // Move assignment.
    Image moveAssigned(1, 1, -5);
    moveAssigned = std::move(moved);

    std::cout << "Moved-from object is empty: "
              << moved.empty() << '\n';
    std::cout << "Move-assigned image (1, 1): "
              << moveAssigned.at(1, 1) << '\n';

    // Non-member swap.
    Image another(2, 1, 3);
    swap(moveAssigned, another);

    std::cout << "After swap, moveAssigned width: "
              << moveAssigned.width() << '\n';
    std::cout << "After swap, another width: "
              << another.width() << '\n';

    return 0;
}
```

### Expected output

```text
Original (0, 0): 7
Copied   (0, 0): 99
Copy-assigned (1, 1): 42
Original is empty after move: true
Moved image (1, 1): 42
Moved-from object is empty: true
Move-assigned image (1, 1): 42
After swap, moveAssigned width: 2
After swap, another width: 3
```

---

## 11. How the `Image` operations work together

### Copy construction — separate arrays

```mermaid
sequenceDiagram
    participant Original
    participant NewImage as Copied image
    Original->>NewImage: copy constructor
    NewImage->>NewImage: allocate a new pixel array
    Original-->>NewImage: copy pixel values
    Note over Original,NewImage: Each object owns a different array
```

### Move construction — ownership transfer

```mermaid
sequenceDiagram
    participant Source
    participant Destination
    Source->>Destination: move constructor
    Destination->>Destination: take pointer and dimensions
    Destination->>Source: reset pointer to nullptr and sizes to zero
    Note over Source,Destination: Destination owns the original array. The source is now empty.
```

### Move assignment — release, then take ownership

```mermaid
sequenceDiagram
    participant Destination
    participant Source
    Destination->>Destination: delete its currently owned array
    Source->>Destination: transfer pointer and dimensions
    Destination->>Source: reset source to empty state
    Note over Destination,Source: Each resource has one owner
```

### Copy assignment — copy-and-swap

```mermaid
flowchart TD
    A["copy assignment: destination = source"] --> B["Create temporary deep copy of source"]
    B --> C{"Did allocation and copy succeed?"}
    C -->|No| D["Exception propagates; destination remains unchanged"]
    C -->|Yes| E["Swap temporary with destination"]
    E --> F["Temporary destroys destination's old array"]
    F --> G["Destination now owns the copied array"]
```

---

## 12. Revision summary

| Topic | Remember this |
|---|---|
| `noexcept` | No exception is allowed to escape the function. |
| Move constructor | Transfer ownership and reset the source. |
| Move assignment | Release the destination's old resource, then transfer ownership. |
| Vector fallback | A non-throwing move is generally preferred; copying may be preferred when move can throw and copy exists. |
| Conditional `noexcept` | The outer move guarantee can depend on whether its members can be constructed from rvalues without throwing. |
| `swap` | Exchange ownership efficiently; only promise `noexcept` when all swapped operations are non-throwing. |
| Destructor | Release resources and do not let exceptions escape. |
| Moved-from object | Keep it valid and safe to destroy or assign to; this implementation makes it empty. |

### The most important ownership rule

```text
COPY:
One resource becomes two independent resources.

MOVE:
One resource changes owner; the source becomes empty.

DESTRUCTION:
The current owner releases the resource exactly once.
```

That is the central design idea behind efficient, exception-safe resource-owning C++ classes.
