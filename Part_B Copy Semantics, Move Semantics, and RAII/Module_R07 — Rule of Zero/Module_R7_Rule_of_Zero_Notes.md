# 🔵 MODULE R7 — Rule of Zero

> **Main idea:** If your class can use member types that already manage their own resources, let those types do the resource-management work. Your class should normally not need to write a destructor, copy constructor, copy assignment operator, move constructor, or move assignment operator.

**Language baseline:** C++17. The examples also apply to newer C++ standards unless stated otherwise.

![Rule of Zero animated diagram — each frame is displayed for 10 seconds](module_r7_assets/rule_of_zero_animation_10s_per_frame.gif)

> The animation has **5 frames**, and **each frame is displayed for 10 seconds**. One complete loop takes 50 seconds.

---

## 1. What problem does the Rule of Zero solve?

Think about a class that owns memory allocated with `new[]`:

```cpp
class ManualBuffer
{
private:
    int* m_data;
    std::size_t m_size;
};
```

The pointer `m_data` is only an address. It does not automatically tell C++ how to release the allocation, how to make an independent copy, or how to transfer ownership.

When a class directly owns a raw resource, it may need to implement the **Rule of Five**:

1. Destructor — release the resource.
2. Copy constructor — make a separate resource for the new object.
3. Copy assignment — replace the destination's resource safely with a copy.
4. Move constructor — transfer the resource to a new object.
5. Move assignment — release the destination's old resource, then take the source's resource.

That is a lot of responsibility. Every operation must agree about who owns the resource. A missed operation can cause memory leaks, double deletion, dangling pointers, or accidental shallow copies.

### The Rule of Zero solution

Instead of storing a raw owning pointer, store a resource-managing member:

```cpp
#include <cstddef>
#include <vector>

class Buffer
{
private:
    std::vector<int> m_data; // vector owns and manages its memory
};
```

`std::vector<int>` already knows how to allocate, release, copy, and move its elements. `Buffer` can use those operations automatically.

**Remember:** A raw pointer is not automatically wrong. A raw pointer is often useful as a non-owning observer. The problem is using a raw pointer as an owner while also taking responsibility for its lifetime manually.

---

## 2. Resource-managing member types

A **resource-managing type** is a type whose own constructor, assignment operations, and destructor manage a resource. It commonly follows RAII: Resource Acquisition Is Initialization.

RAII means the resource's lifetime is tied to an object's lifetime. When the owner object is destroyed, its member's destructor releases the resource automatically.

### Useful standard-library resource managers

| Member type | Resource / responsibility | Typical copy and move behavior |
|---|---|---|
| `std::string` | Character storage | Copyable and movable |
| `std::vector<T>` | Dynamic array storage | Copyable and movable |
| `std::unique_ptr<T>` | Exclusive ownership of a dynamically allocated object | Not copyable; movable |
| `std::shared_ptr<T>` | Shared ownership | Copyable and movable |
| `std::fstream` / `std::ofstream` | File stream resource | Normally not copyable; movable |
| `std::mutex` | Mutex synchronization object | Neither copyable nor movable |
| `std::lock_guard` | Holds a lock for a scope | Neither copyable nor movable |

The exact behavior of your class depends on the behavior of its members. We will use that idea repeatedly in this module.

### Example: use `std::vector` instead of `new[]`

**Manual ownership:**

```cpp
class ManualBuffer
{
private:
    int* m_data = nullptr;
    std::size_t m_size = 0;

public:
    explicit ManualBuffer(std::size_t size)
        : m_data(size ? new int[size]{} : nullptr), m_size(size)
    {
    }

    ~ManualBuffer()
    {
        delete[] m_data;
    }

    // A correct owning class would also need safe copy and move operations.
};
```

This class is incomplete as a general value type: the compiler-generated copy would copy only the pointer value. Two objects could then try to delete the same allocation.

**RAII-member version:**

```cpp
#include <cstddef>
#include <vector>

class Buffer
{
private:
    std::vector<int> m_data;

public:
    explicit Buffer(std::size_t size)
        : m_data(size, 0)
    {
    }

    std::size_t size() const noexcept
    {
        return m_data.size();
    }
};
```

There is no `new`, no `delete`, and no hand-written special member function. `std::vector` owns the allocation.

**What the compiler-generated copy does:** it asks `std::vector` to copy its contents. The copied `Buffer` gets its own vector storage. Changing one buffer does not change the other.

**What the compiler-generated move does:** it asks `std::vector` to move its contents. The vector manages the transfer and keeps both objects valid according to the vector's moved-from guarantees.

---

## 3. Compiler-generated special member functions

A special member function is a constructor or assignment operator with a special role in the language. The five most relevant to the Rule of Five are the destructor and the four copy/move operations. A default constructor is another special member function, although it is not one of the five in the Rule of Five.

When you do not declare these operations yourself, the compiler may implicitly declare them. Their behavior is generally **member-wise**: each base class and data member is constructed, assigned, moved, copied, or destroyed using its own corresponding operation.

### Member-wise means “do the same operation to each member”

```cpp
#include <string>
#include <vector>

class Message
{
private:
    std::string m_sender;
    std::vector<int> m_values;
};
```

Conceptually, the generated copy constructor behaves like this:

```cpp
// Conceptual illustration only; you do not need to write this.
Message(const Message& other)
    : m_sender(other.m_sender),
      m_values(other.m_values)
{
}
```

The generated move constructor behaves conceptually like this:

```cpp
// Conceptual illustration only; the compiler generates the real function.
Message(Message&& other)
    : m_sender(std::move(other.m_sender)),
      m_values(std::move(other.m_values))
{
}
```

The compiler does not need to understand what a “message” means. It simply delegates each member operation to the member's type.

### A critical rule: generated does not mean every operation is available

Consider this class:

```cpp
#include <memory>

class ExclusiveOwner
{
private:
    std::unique_ptr<int> m_value;
};
```

`std::unique_ptr` cannot be copied because copying would create two exclusive owners of the same resource. Therefore, the compiler-generated copy operations for `ExclusiveOwner` are deleted automatically. Its move operations can work because `std::unique_ptr` is movable.

Now consider:

```cpp
#include <mutex>

class ProtectedCounter
{
private:
    int m_value = 0;
    std::mutex m_mutex;
};
```

A `std::mutex` cannot be copied or moved. Therefore, `ProtectedCounter` is also not copyable and not movable through its implicitly generated operations.

This is still compatible with the Rule of Zero: the class does not need to write special members just to repeat what its members already enforce.

### Important generation rules to remember

- If you declare no constructor at all, the compiler may provide a default constructor, subject to the class's members and bases.
- Copy construction and copy assignment are normally generated when needed, unless language rules make them deleted.
- A user-declared move constructor or move assignment operator causes the implicitly declared copy constructor and copy assignment operator to be defined as deleted.
- The compiler implicitly declares move construction and move assignment only when you have not user-declared the relevant copy/move operations or a destructor. In particular, a user-declared destructor suppresses implicit move generation.
- A defaulted operation (`= default`) can itself be defined as deleted when a base or member cannot perform the required operation.

The exact special-member rules have several details and exceptions. The practical Rule of Zero habit is simpler: **do not declare a special member function unless you have a real reason to control it.**

---

## 4. Avoiding manual resource management

The goal is not simply to reduce the number of lines. The goal is to move resource ownership into types that already know how to do it correctly.

### Example A — dynamic array

| Manual approach | Rule of Zero approach |
|---|---|
| `int* m_data` plus `new[]` / `delete[]` | `std::vector<int> m_data` |
| Must design deep copy | Vector already copies its elements |
| Must design ownership transfer | Vector already supports moving |
| Must release memory in destructor | Vector releases memory automatically |

### Example B — exclusive ownership

Use `std::unique_ptr` when exactly one object should own a dynamically allocated object:

```cpp
#include <memory>

class ImageCacheEntry
{
private:
    std::unique_ptr<int> m_decodedData;
};
```

This class is automatically **move-only**: it cannot be copied, but it can be moved. No custom destructor is needed to `delete` the integer. `std::unique_ptr` does that.

### Example C — shared ownership

Use `std::shared_ptr` only when multiple objects genuinely share lifetime ownership:

```cpp
#include <memory>

class SharedImageView
{
private:
    std::shared_ptr<int> m_sharedImageData;
};
```

The reference count determines when the managed object is destroyed. Copying the `shared_ptr` shares ownership; it does not create an independent copy of the pointed-to object.

Do not use `shared_ptr` simply to avoid thinking about ownership. Prefer `unique_ptr` when ownership is exclusive, and prefer a direct value member such as `std::string` or `std::vector` when the object naturally owns its value.

### Example D — file resource

A file stream type already manages its file resource:

```cpp
#include <fstream>
#include <string>

class ReportWriter
{
private:
    std::ofstream m_output;

public:
    explicit ReportWriter(const std::string& fileName)
        : m_output(fileName)
    {
    }

    void writeLine(const std::string& text)
    {
        m_output << text << '\n';
    }
};
```

No manual `fopen` / `fclose` pair is required. Because `std::ofstream` is not copyable, a `ReportWriter` containing it is not copyable either. It can use the stream's move behavior when the class's special-member generation rules permit it.

Always check `m_output.is_open()` or stream state when opening/writing can fail; RAII manages cleanup, not successful I/O.

---

## 5. Defaulted operations — `= default`

`= default` asks the compiler to generate the normal implementation of a special member function.

```cpp
class Widget
{
public:
    Widget() = default;
    Widget(const Widget&) = default;
    Widget& operator=(const Widget&) = default;
    Widget(Widget&&) = default;
    Widget& operator=(Widget&&) = default;
    ~Widget() = default;
};
```

This is useful when you deliberately want to state that an operation should have its normal generated behavior. But writing all of these in a class that does not need them is usually unnecessary and makes the code noisier.

### Does `= default` guarantee that the operation works?

No. It requests the compiler-generated member-wise operation. If a member cannot perform that operation, the defaulted operation may be defined as deleted.

For example:

```cpp
#include <memory>

class Owner
{
private:
    std::unique_ptr<int> m_data;

public:
    Owner() = default;
    Owner(const Owner&) = default; // Defined as deleted: unique_ptr cannot be copied.
    Owner(Owner&&) = default;      // Can move the unique_ptr.
};
```

### A subtle warning about defaulted destructors

Even this declaration is **user-declared**:

```cpp
~Widget() = default;
```

A user-declared destructor suppresses implicit move-constructor and move-assignment generation. If you explicitly default a destructor, and you also need move operations, you may need to explicitly default those move operations too. In a genuine Rule of Zero class, the best choice is usually to omit the destructor declaration entirely.

---

## 6. Deleted operations — `= delete`

`= delete` makes an operation unavailable. It is useful when an operation would be unsafe or would not make sense.

### Example A — make a type non-copyable

```cpp
#include <memory>

class UniqueDocument
{
private:
    std::unique_ptr<int> m_content;

public:
    UniqueDocument() = default;

    UniqueDocument(const UniqueDocument&) = delete;
    UniqueDocument& operator=(const UniqueDocument&) = delete;

    UniqueDocument(UniqueDocument&&) = default;
    UniqueDocument& operator=(UniqueDocument&&) = default;
};
```

The explicit `delete` lines make the public design intention clear. In this example, `unique_ptr` already prevents copying, so these declarations are not strictly needed for the compiler's behavior; they document the interface.

### Example B — prevent moving and copying

A type can be intentionally immovable, for example a wrapper whose identity must stay at one address or a class containing a non-movable member such as `std::mutex` directly.

```cpp
class StableObject
{
public:
    StableObject() = default;

    StableObject(const StableObject&) = delete;
    StableObject& operator=(const StableObject&) = delete;
    StableObject(StableObject&&) = delete;
    StableObject& operator=(StableObject&&) = delete;
};
```

Use deleted functions to express a real design restriction, not as decoration.

---

## 7. Value semantics

A class has **value semantics** when an object behaves like a value: copying it creates an independent value, and assigning one value to another replaces the destination's value.

For example, an integer behaves this way:

```cpp
int a = 10;
int b = a;   // b receives its own value
b = 50;      // a is still 10
```

A class built from value-like members can often get the same behavior automatically:

```cpp
#include <string>
#include <vector>

class Customer
{
private:
    std::string m_name;
    std::vector<int> m_orderIds;
};
```

Copying a `Customer` copies its string and vector. The two customers have their own string/vector values. A change to one customer's vector does not change the other's vector.

### Value semantics versus shared identity

These are different designs:

- **Value semantics:** copy the value; each copy is independent. Example: a message body, coordinates, configuration data.
- **Shared identity:** multiple handles refer to the same underlying object. Example: a shared cache entry or shared immutable resource, often represented by `std::shared_ptr`.
- **Unique ownership:** one owner controls the resource. Example: a file handle or socket handle, often represented by `std::unique_ptr` or a dedicated RAII handle type.

Choose based on the meaning of the object, not just on which pointer type is convenient.

### Moved-from objects

After moving a standard-library member, the source object remains valid, but its exact state is often unspecified. For example, after moving a `std::vector`, do not assume its size must be zero.

A moved-from object should be destroyed or assigned a new value safely. Only call other member functions when their documented preconditions are satisfied.

---

## 8. Rule of Zero versus Rule of Five

| Rule of Five | Rule of Zero |
|---|---|
| Usually needed when a class directly owns a raw resource and must define ownership behavior | Preferred when resource ownership can be delegated to member types |
| The class writes the destructor and copy/move operations as needed | The class writes none of those special members |
| You must make all five operations agree | Member types provide their own copy/move/cleanup behavior |
| More control, but more code and more ways to make mistakes | Less code, clearer ownership, fewer lifetime bugs |

### Does Rule of Zero replace Rule of Five?

No. The Rule of Five is still important when you truly implement a low-level resource-owning type. The Rule of Zero says that most application-level classes should avoid becoming low-level resource managers in the first place.

A good architecture often has:

- a small number of low-level RAII types that directly manage special resources, and
- many higher-level business/domain types that compose those RAII types and follow the Rule of Zero.

### Important distinction

**Rule of Zero is a design rule, not a copyability category.** A Rule of Zero class may be copyable, move-only, or immovable depending on its members.

Examples:

- A class containing `std::string` and `std::vector` is normally copyable and movable.
- A class containing `std::unique_ptr` is normally move-only.
- A class containing `std::mutex` directly is normally neither copyable nor movable.

---

## 9. Separating business logic from resource management

A class should ideally focus on one clear responsibility. Resource-management code answers questions such as:

- Who owns this allocation/file/socket?
- When is it released?
- What happens when ownership is transferred?

Business logic answers questions such as:

- Is this packet valid?
- What is its checksum?
- How should the message be formatted?

These concerns can be separated through composition.

### Example: a packet class

```cpp
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

class Packet
{
private:
    std::string m_source;             // Owns its characters.
    std::vector<std::byte> m_payload; // Owns its dynamic byte storage.

public:
    Packet(std::string source, std::size_t payloadSize)
        : m_source(std::move(source)), m_payload(payloadSize)
    {
    }

    bool hasPayload() const noexcept
    {
        return !m_payload.empty();
    }

    std::size_t payloadSize() const noexcept
    {
        return m_payload.size();
    }

    // Business logic can be added here: validate(), checksum(), etc.
    // Resource lifetime is handled by string and vector.
};
```

This `Packet` class describes what a packet contains and what it can do. It does not manually allocate or release the string or payload memory.

### UML class diagram

```mermaid
classDiagram
    class Packet {
      -string m_source
      -vector~byte~ m_payload
      +Packet(source, payloadSize)
      +hasPayload() bool
      +payloadSize() size_t
      +validate() bool
      +checksum() unsigned
    }
    class String {
      +owns character storage
      +copy / move / cleanup
    }
    class Vector {
      +owns byte storage
      +copy / move / cleanup
    }
    Packet *-- String : contains
    Packet *-- Vector : contains
```

`*--` represents composition: the `Packet` contains these member objects. Their lifetimes are part of the `Packet` lifetime.

### Flow diagram — creating and destroying a Packet

```mermaid
flowchart TD
    A[Construct Packet] --> B[Construct m_source string]
    B --> C[Construct m_payload vector]
    C --> D[Packet is ready for business operations]
    D --> E[Packet lifetime ends]
    E --> F[Destroy m_payload]
    F --> G[Destroy m_source]
    G --> H[Vector and string release their own resources]
```

The compiler automatically destroys members in reverse declaration order. In this example, `m_payload` is destroyed before `m_source`.

---

## 10. How to decide which member type to use

| Need | Prefer | Reason |
|---|---|---|
| Own a sequence of values | `std::vector<T>` | Manages dynamic storage and element lifetimes |
| Own text | `std::string` | Manages character storage |
| Own exactly one dynamic object | `std::unique_ptr<T>` | Expresses exclusive ownership |
| Share one object's lifetime | `std::shared_ptr<T>` | Expresses shared ownership |
| Refer to an object without owning it | `T*` or `T&` (with a clear lifetime contract) | Observer does not control lifetime |
| Manage a file stream | `std::ifstream`, `std::ofstream`, or a dedicated RAII handle | Automatically closes the resource |
| Protect shared data | `std::mutex` plus `std::lock_guard` / `std::scoped_lock` | RAII lock lifetime |

Don't replace every pointer with `shared_ptr`. Don't store a raw pointer as an owner just because it looks simple. First decide who owns the resource and how many owners should exist.

---

# 🧪 PRACTICE SECTION

Work through these in order. The goal is to recognize unnecessary manual ownership and remove it.

## Practice 1 — Refactor a manually managed buffer

### Starting code (intentionally incomplete as a copyable type)

```cpp
#include <cstddef>

class ManualBuffer
{
private:
    int* m_data = nullptr;
    std::size_t m_size = 0;

public:
    explicit ManualBuffer(std::size_t size)
        : m_data(size == 0 ? nullptr : new int[size]{}), m_size(size)
    {
    }

    ~ManualBuffer()
    {
        delete[] m_data;
    }
};
```

### Your task

1. Replace the raw owning pointer and size with `std::vector<int>`.
2. Remove the destructor.
3. Keep a constructor that accepts the number of elements.
4. Add `size()`.
5. Add `set(index, value)` and `get(index)` with bounds checking.
6. In `main`, create one object, copy it, change the copy, and prove the original is unchanged.

### Hints

- Include `<vector>`.
- Use `m_data(size, 0)` to create `size` zero-initialized integers.
- Use `m_data.at(index)` for bounds-checked access.
- Do not write any copy/move function. Let `std::vector` do that work.

## Practice 2 — Replace raw ownership with a smart pointer

### Starting point

```cpp
class EmployeeRecord
{
private:
    EmployeeData* m_data; // Assume this pointer currently owns the object.
};
```

### Your task

1. Change the member to `std::unique_ptr<EmployeeData>`.
2. Initialize it with `std::make_unique<EmployeeData>(...)`.
3. Try to copy an `EmployeeRecord`; observe that copying is rejected.
4. Move one `EmployeeRecord` into another.
5. Explain why this is move-only and why no manual destructor is required.

## Practice 3 — Remove unnecessary special members

Consider:

```cpp
#include <string>
#include <vector>

class Message
{
private:
    std::string m_sender;
    std::vector<int> m_values;

public:
    ~Message() = default;
    Message(const Message&) = default;
    Message& operator=(const Message&) = default;
    Message(Message&&) = default;
    Message& operator=(Message&&) = default;
};
```

### Your task

1. Remove the unnecessary special-member declarations.
2. Explain why `std::string` and `std::vector` already manage their own storage.
3. Explain the subtle issue with a user-declared destructor and implicit move generation.
4. Compile and test copy construction, copy assignment, move construction, and move assignment.

## Practice 4 — Predict the capabilities

For each class, mark whether it can be copied and moved by its generated operations:

```cpp
class A { std::string name; std::vector<int> values; };
class B { std::unique_ptr<int> value; };
class C { std::mutex mutex; };
```

Expected reasoning:

- `A`: copyable and movable because both members support those operations.
- `B`: not copyable, movable because `unique_ptr` is move-only.
- `C`: not copyable and not movable because `std::mutex` is neither.

---

# 🏁 HOMEWORK — Classify the eight types

## How to answer correctly

The name of a class alone does not mathematically determine its copy/move behavior. The answer depends on its ownership and member types. Use the assumptions below to give each type a sensible design.

For each type, write:

1. **Design:** Rule of Zero, move-only, or immovable (or a combination, where applicable).
2. **Copy?** Yes or no.
3. **Move?** Yes or no.
4. **Reason:** Which members determine this behavior?

## Homework classification assumptions

| Type | Suggested design | Copyable? | Movable? | Explanation |
|---|---|---:|---:|---|
| `Customer` | Rule of Zero | Yes | Yes | Uses value members such as `std::string` and `std::vector`; copying creates independent customer data. |
| `Configuration` | Rule of Zero | Yes | Yes | Usually a value object made from strings, numbers, vectors, and other value types. |
| `FileHandle` | Move-only | No | Yes | One object should own and close the file handle. Use a move-only RAII member such as `std::unique_ptr` with a file deleter, or a standard file stream. |
| `MutexWrapper` | Immovable Rule-of-Zero type | No | No | Contains `std::mutex` directly; a mutex cannot be copied or moved. |
| `NetworkConnection` | Move-only | No | Yes | One object owns the socket/connection. Ownership can be transferred, but not duplicated. |
| `Message` | Rule of Zero | Yes | Yes | A message made from strings and vectors normally has value semantics. |
| `Logger` | Rule of Zero, often immovable with a direct mutex member | No | No | A typical logger contains a `std::mutex` to protect output. The mutex makes the containing logger immovable. A shared logger-handle design could instead be copyable by sharing a state object. |
| `DatabaseTransaction` | Move-only | No | Yes | A transaction should have one active owner responsible for commit or rollback. Copying could cause duplicate commit/rollback behavior. |

**Important:** `Rule of Zero` describes how you write the class; `copyable`, `move-only`, and `immovable` describe its capabilities. They are not mutually exclusive labels. For example, `MutexWrapper` can follow the Rule of Zero and still be immovable.

## UML overview of the homework types

```mermaid
classDiagram
    class Customer {
      -string name
      -vector~Order~ orders
    }
    class Configuration {
      -string endpoint
      -int timeout
      -vector~string~ flags
    }
    class FileHandle {
      -unique_ptr~FileResource~ resource
      +move
      -copy
    }
    class MutexWrapper {
      -mutex mutex
      -copy
      -move
    }
    class NetworkConnection {
      -unique_ptr~SocketResource~ socket
      +move
      -copy
    }
    class Message {
      -string sender
      -vector~byte~ payload
    }
    class Logger {
      -ofstream output
      -mutex mutex
    }
    class DatabaseTransaction {
      -unique_ptr~TransactionState~ state
      +move
      -copy
    }
```

## Homework implementation prompts

Do not write all the low-level system details at once. First select the ownership model:

1. **Customer:** use `std::string` for name and `std::vector<Order>` for orders. Add `addOrder()` and `orderCount()`.
2. **Configuration:** use value members. Add `isValid()` and `print()`.
3. **FileHandle:** wrap one file resource with an RAII member. Copy must be unavailable; ownership transfer must be supported.
4. **MutexWrapper:** store `std::mutex` directly. Protect a counter with `std::lock_guard` or `std::scoped_lock`.
5. **NetworkConnection:** represent exclusive socket ownership with a move-only RAII handle. Do not duplicate the socket handle.
6. **Message:** use a string and vector of bytes. Demonstrate independent copy behavior.
7. **Logger:** use a stream member and a mutex member. Explain why this design is immovable. Then consider a `shared_ptr<LoggerState>` design if several components need to share one logger.
8. **DatabaseTransaction:** design a single-owner transaction. Moving transfers the active transaction responsibility. Destruction of an uncommitted transaction should roll it back through a resource-managing state object.

### Suggested homework test checklist

- [ ] Does each owning resource have exactly the intended owner(s)?
- [ ] Is any manual `new` / `delete` still necessary? Can a standard RAII member replace it?
- [ ] Can a copy accidentally duplicate exclusive ownership?
- [ ] Does moving transfer ownership rather than duplicate it?
- [ ] Are moved-from objects still safe to destroy or assign to?
- [ ] Have you avoided writing special members that members already provide?
- [ ] Have you checked whether a member such as `std::mutex` intentionally prevents moving?

---

# Complete runnable example

The accompanying file `module_r7_assets/module_r7_rule_of_zero_example.cpp` is a complete C++17 program. It demonstrates a `Message` built from `std::string` and `std::vector<std::byte>` without writing any special member functions.

Compile it with:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic module_r7_assets/module_r7_rule_of_zero_example.cpp -o rule_of_zero_demo
```

Run it:

```bash
./rule_of_zero_demo
```

The program demonstrates:

1. Constructing a message.
2. Copying the message and changing the copy independently.
3. Moving a message.
4. Letting normal destruction clean up the members.

The moved-from `Message` remains valid, but do not assume its `std::string` or `std::vector` has a particular content or size after the move.

---

# Interview questions and answers

### 1. What is the Rule of Zero?
A design principle that says a class should normally define none of the five special member functions when its data members already manage their own resources.

### 2. Why is the Rule of Zero preferred?
It reduces manual lifetime code, avoids duplicated ownership logic, and lets well-tested RAII types handle cleanup, copying, and moving.

### 3. Does Rule of Zero mean a class is always copyable?
No. Its members determine which operations are available. A class containing `std::unique_ptr` is normally move-only; a class containing `std::mutex` directly is normally immovable.

### 4. What is a resource-managing member type?
A member type that owns a resource and automatically acquires, transfers, and releases it according to its own lifetime rules.

### 5. What does RAII mean?
Resource Acquisition Is Initialization. Resource lifetime is tied to object lifetime, so destruction automatically releases the resource.

### 6. What does the compiler-generated copy constructor do?
It constructs each base and data member from the corresponding member of the source object, using that member's copy operation.

### 7. What does the compiler-generated move constructor do?
It initializes each base and data member from the corresponding source member using the member's move operation when available.

### 8. Why is a class with `std::vector<int>` normally safe to copy?
Because copying a vector copies its elements into separately managed storage. The two vectors own their own element storage.

### 9. Why is a class containing `std::unique_ptr` normally not copyable?
Because `unique_ptr` represents exclusive ownership. Copying it would create a second owner, so its copy operations are deleted.

### 10. Why is a class containing `std::mutex` normally immovable?
Because `std::mutex` itself cannot be copied or moved, and the containing class's corresponding member-wise operations cannot perform those actions.

### 11. What does `= default` mean?
It asks the compiler to generate the normal special-member implementation. That operation may still be defined as deleted if a base or member cannot support it.

### 12. What does `= delete` mean?
It explicitly makes a function unavailable, preventing callers from using that operation.

### 13. Does `~Class() = default` count as user-declared?
Yes. A user-declared destructor suppresses implicit move-constructor and move-assignment generation, even if its body is defaulted.

### 14. Can a Rule-of-Zero class be move-only?
Yes. A class containing a move-only member such as `std::unique_ptr` can inherit that move-only behavior without writing custom move functions.

### 15. What is value semantics?
Copying an object creates an independent value, so changing the copy does not unexpectedly modify the original.

### 16. Is `shared_ptr` always better than `unique_ptr`?
No. Use `unique_ptr` for exclusive ownership. Use `shared_ptr` only when shared lifetime ownership is genuinely part of the design.

### 17. What is the difference between a raw observer pointer and an owning pointer?
An observer pointer refers to an object but does not control its lifetime. An owning pointer is responsible for ensuring the resource is eventually released.

### 18. How does Rule of Zero relate to Rule of Five?
Rule of Five applies when a class itself must manage a resource and define ownership operations. Rule of Zero encourages delegating that work to RAII members so most classes need none of those operations.

### 19. What happens to a moved-from standard-library object?
It remains valid, but its exact state may be unspecified unless the type documents a stronger guarantee. It can normally be destroyed or assigned a new value.

### 20. How can you separate business logic from resource management?
Compose the class from RAII member types that own resources, and keep the class's own methods focused on domain behavior such as validation, formatting, and calculations.

---

## Final takeaway

> **Do not manually manage a resource when a suitable RAII member can manage it for you.**
>
> Use `std::string`, `std::vector`, smart pointers, streams, locks, and other resource-managing types. Let their copy, move, and destructor behavior compose into your class. Write custom special members only when the class truly needs custom ownership semantics.

**Module R7 complete.** Move to practice only after you can explain why a `vector` member makes copying straightforward, why a `unique_ptr` member makes a class move-only, and why a `mutex` member makes a class immovable.
