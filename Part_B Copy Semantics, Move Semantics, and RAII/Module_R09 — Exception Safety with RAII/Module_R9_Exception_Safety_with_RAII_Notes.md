# Module R9 --- Exception Safety with RAII

## Module overview

**Exception safety** means keeping a program's objects and resources in
a valid state when an operation fails.

**RAII (Resource Acquisition Is Initialization)** connects a resource's
lifetime to an object's lifetime: - The constructor acquires or takes
ownership of a resource. - The destructor releases it. - When an object
leaves scope, cleanup happens automatically --- even when an exception
is thrown.

This module explains how RAII helps prevent leaks and preserve valid
data when errors occur.

------------------------------------------------------------------------

## 1. Stack Unwinding

When an exception is thrown, C++ searches for a matching `catch` block.
While moving toward that handler, it destroys fully constructed local
objects in the scopes it leaves. This process is called **stack
unwinding**.

Local objects are destroyed in the reverse order of their construction.

### Diagram

``` text
Create object A
      |
Create object B
      |
Throw exception
      |
Destroy B
      |
Destroy A
      |
Matching catch block runs
```

### Example

``` cpp
#include <iostream>
#include <stdexcept>

class Guard {
public:
    Guard(const char* name) : m_name(name) {
        std::cout << m_name << " acquired\n";
    }

    ~Guard() {
        std::cout << m_name << " released\n";
    }

private:
    const char* m_name;
};

int main() {
    try {
        Guard first("Resource A");
        Guard second("Resource B");

        throw std::runtime_error("Something failed");
    }
    catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << '\n';
    }
}
```

**What happens?** 1. `first` is constructed. 2. `second` is constructed.
3. An exception is thrown. 4. `second` is destroyed, then `first`. 5.
The `catch` block handles the exception.

The cleanup does not need to be written inside the `catch` block.

------------------------------------------------------------------------

## 2. Constructor Exceptions

A constructor can fail if an operation inside it throws --- for example,
allocating memory or opening a resource.

If a constructor throws, the complete object was never created, so its
destructor is **not** called. However, fully constructed base classes
and data members are destroyed automatically.

### Diagram

``` text
Start constructing object
          |
Construct members in order
          |
Member 1 succeeds
          |
Member 2 throws
          |
Destroy completed members
          |
Object construction fails
```

### Example

``` cpp
#include <iostream>
#include <stdexcept>

class Member {
public:
    Member()  { std::cout << "Member constructed\n"; }
    ~Member() { std::cout << "Member destroyed\n"; }
};

class Device {
    Member m_member;

public:
    Device() {
        std::cout << "Device constructor\n";
        throw std::runtime_error("Device setup failed");
    }

    ~Device() {
        std::cout << "Device destructor\n";
    }
};

int main() {
    try {
        Device device;
    }
    catch (const std::exception& e) {
        std::cout << e.what() << '\n';
    }
}
```

**Important:** `Member` is destroyed because it was fully constructed.
`Device`'s destructor is not called because the `Device` object never
finished construction.

**Good practice:** Put owned resources inside RAII members such as
`std::string`, `std::vector`, `std::unique_ptr`, or a dedicated resource
wrapper. Those members clean themselves up if construction fails later.

------------------------------------------------------------------------

## 3. Partially Constructed Objects

An object is partially constructed when some of its members or base
classes have been constructed, but a later construction step fails.

C++ automatically destroys the completed subobjects. It does not destroy
members whose construction never completed, and it does not call the
destructor of the incomplete outer object.

### Diagram

``` text
Object construction
       |
+------------------+
| Member A created |
+------------------+
       |
+------------------+
| Member B created |
+------------------+
       |
| Member C throws  |
       |
Destroy B
       |
Destroy A
       |
Outer object not completed
```

### Example

``` cpp
#include <iostream>
#include <stdexcept>

class Part {
public:
    Part(const char* name) : m_name(name) {
        std::cout << m_name << " constructed\n";
    }

    ~Part() {
        std::cout << m_name << " destroyed\n";
    }

private:
    const char* m_name;
};

class System {
    Part m_first;
    Part m_second;

public:
    System() : m_first("First"), m_second("Second") {
        std::cout << "System setup\n";
        throw std::runtime_error("Setup failed");
    }

    ~System() {
        std::cout << "System destroyed\n";
    }
};

int main() {
    try {
        System system;
    }
    catch (...) {
        std::cout << "Exception handled\n";
    }
}
```

Both `Part` members are fully constructed before the constructor body
runs. When the body throws, `m_second` and then `m_first` are destroyed.
`System`'s destructor is not called.

------------------------------------------------------------------------

## 4. Basic Exception Guarantee

The **basic exception guarantee** says that if an operation fails: -
Objects remain in a valid, usable state. - No resources are leaked. -
The object's data may have changed, but its invariants remain true.

An invariant is a condition that must always be true for a valid object.
For example, a buffer's size must not be negative, and an owned pointer
must be managed correctly.

### Diagram

``` text
Operation starts
      |
Some changes happen
      |
Exception occurs
      |
Cleanup / recovery
      |
Object remains valid
(data may have changed)
```

### Example

``` cpp
#include <iostream>
#include <vector>
#include <stdexcept>

void addValues(std::vector<int>& values) {
    values.push_back(10);
    values.push_back(20);

    throw std::runtime_error("Operation failed");
}

int main() {
    std::vector<int> values;

    try {
        addValues(values);
    }
    catch (...) {
        std::cout << "Size: " << values.size() << '\n';
    }
}
```

After the exception, the vector is still valid and can be used. It may
contain the values added before the failure. This illustrates the basic
guarantee: valid state and no resource leak, but not necessarily
unchanged data.

------------------------------------------------------------------------

## 5. Strong Exception Guarantee

The **strong exception guarantee** says an operation either: - Completes
successfully, or - Fails without changing the original observable state.

This is often described as **"commit or no change."**

A common approach is to do risky work on a temporary object first. Only
after that work succeeds do we update the original object.

### Diagram

``` text
Keep original data safe
          |
Build / modify temporary
          |
     Did it succeed?
       /       \
     No         Yes
     |           |
Discard temp   Commit changes
     |           |
Original       New state
unchanged      becomes active
```

### Example

``` cpp
#include <iostream>
#include <vector>
#include <stdexcept>

void replaceValues(std::vector<int>& original) {
    std::vector<int> temporary;

    temporary.push_back(100);
    temporary.push_back(200);

    // Imagine a later operation could throw here.

    original.swap(temporary); // Commit after preparation succeeds
}

int main() {
    std::vector<int> values{1, 2, 3};

    try {
        replaceValues(values);
    }
    catch (...) {
        std::cout << "Update failed; old values are preserved\n";
    }
}
```

The temporary vector is prepared separately. If preparation throws
before `swap`, `original` is untouched. Once `swap` succeeds, the new
values are committed.

------------------------------------------------------------------------

## 6. No-Throw Guarantee

The **no-throw guarantee** means an operation promises that no exception
will escape from it.

Destructors and move operations are commonly designed to be
non-throwing. For example, a destructor should release a resource
without allowing an exception to escape.

### Diagram

``` text
Call no-throw operation
          |
   Does it throw?
      /      \
     No       Yes
     |         |
 Continue   std::terminate
 normally   (if noexcept is violated)
```

### Example

``` cpp
#include <iostream>

class Resource {
public:
    ~Resource() noexcept {
        std::cout << "Resource released\n";
    }
};
```

`noexcept` declares the promise. If an exception escapes this
destructor, C++ calls `std::terminate()`.

**Why it matters:** Cleanup must be dependable, especially during stack
unwinding. If a destructor throws while another exception is already
being handled, the program may terminate.

Do not mark a function `noexcept` unless it can genuinely meet that
promise.

------------------------------------------------------------------------

## 7. Commit-or-Rollback

Commit-or-rollback is a technique for applying a group of changes
safely.

-   **Commit:** confirm the changes and keep them.
-   **Rollback:** if the operation fails or is abandoned, restore the
    original state.

A guard object can remember the original value and automatically restore
it unless `commit()` is called.

### Diagram

``` text
Save original value
        |
Apply temporary changes
        |
   commit() called?
     /       \
   Yes        No
   |           |
Keep changes  Restore original
```

### Example

``` cpp
#include <iostream>

class ValueGuard {
public:
    explicit ValueGuard(int& value)
        : m_value(value), m_original(value) {}

    void commit() noexcept {
        m_committed = true;
    }

    ~ValueGuard() noexcept {
        if (!m_committed) {
            m_value = m_original;
        }
    }

private:
    int& m_value;
    int m_original;
    bool m_committed = false;
};

int main() {
    int setting = 10;

    {
        ValueGuard guard(setting);
        setting = 50;
        // No commit: destructor restores 10.
    }

    std::cout << setting << '\n';
}
```

To keep the update, call `guard.commit()` before the guard leaves scope.
In real code, rollback actions should themselves be safe and
non-throwing.

------------------------------------------------------------------------

## 8. Copy-and-Swap

Copy-and-swap is a way to implement copy assignment with the strong
exception guarantee.

Steps: 1. Create a temporary copy of the source. 2. If copying fails,
the destination has not changed. 3. Swap the temporary with the
destination. 4. The temporary is destroyed and releases the
destination's old resources.

### Diagram

``` text
destination = source
        |
Create temporary copy of source
        |
   Copy successful?
     /       \
   No         Yes
   |           |
Destination   Swap temp and
unchanged     destination
                 |
          Temporary cleans
          up old destination
```

### Example

``` cpp
#include <algorithm>
#include <iostream>
#include <vector>

class NumberList {
public:
    NumberList(const std::vector<int>& values)
        : m_values(values) {}

    NumberList(const NumberList&) = default;

    NumberList& operator=(const NumberList& other) {
        NumberList temporary(other); // May throw
        swap(temporary);             // Commit
        return *this;
    }

    void swap(NumberList& other) noexcept {
        m_values.swap(other.m_values);
    }

    void print() const {
        for (int value : m_values) {
            std::cout << value << ' ';
        }
        std::cout << '\n';
    }

private:
    std::vector<int> m_values;
};

int main() {
    NumberList first({1, 2, 3});
    NumberList second({7, 8});

    first = second;
    first.print();
}
```

If creating `temporary` fails, `first` is unchanged. If it succeeds,
swapping commits the new contents. The temporary then destroys the old
contents of `first`.

------------------------------------------------------------------------

## 9. Multiple-Resource Acquisition

Sometimes a function needs several resources. If acquiring a later
resource fails, all earlier resources must still be released.

RAII handles this naturally when each resource is owned by an automatic
object. During stack unwinding, fully constructed objects are destroyed
in reverse construction order.

### Diagram

``` text
Acquire Resource A
        |
Acquire Resource B
        |
Acquire Resource C
        |
Resource C acquisition throws
        |
Release B
        |
Release A
        |
Exception reaches handler
```

If construction of an object's member fails, already-constructed members
are also cleaned up automatically.

### Example

``` cpp
#include <iostream>
#include <stdexcept>

class ResourceGuard {
public:
    explicit ResourceGuard(const char* name) : m_name(name) {
        std::cout << "Acquire " << m_name << '\n';
    }

    ~ResourceGuard() noexcept {
        std::cout << "Release " << m_name << '\n';
    }

private:
    const char* m_name;
};

void performWork() {
    ResourceGuard first("Resource A");
    ResourceGuard second("Resource B");

    throw std::runtime_error("Third resource acquisition failed");
}

int main() {
    try {
        performWork();
    }
    catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << '\n';
    }
}
```

The output shows Resource B released before Resource A. The example
simulates the third acquisition failing after the first two resources
have been acquired.

**Key point:** Avoid acquiring raw resources and then relying on a later
line of code to release them. Wrap each resource in an RAII owner as
soon as possible.

------------------------------------------------------------------------

# Practice

## Practice 1 --- Acquire Two Resources and Throw

**Goal:** Observe automatic cleanup during stack unwinding.

1.  Create a `ResourceGuard` class that stores a resource name.
2.  Print an acquisition message in its constructor.
3.  Print a release message in its destructor.
4.  In a function, create two `ResourceGuard` objects.
5.  Throw a `std::runtime_error` after both objects are created.
6.  Catch the exception in `main()`.

**Expected order:**

``` text
Acquire Resource A
Acquire Resource B
Release Resource B
Release Resource A
Exception caught
```

## Practice 2 --- Manual Cleanup vs RAII

Write two small versions of the same task: - Version A: acquire a
simulated resource and use `try`/`catch` to perform manual cleanup. -
Version B: use a `ResourceGuard` object so cleanup happens
automatically.

Make the operation throw an exception. Compare how much cleanup code
each version needs and whether every path releases the resource.

## Practice 3 --- Destruction During Exception Propagation

1.  Create a class whose constructor and destructor print messages.
2.  Create two objects inside a `try` block.
3.  Throw an exception after both objects are created.
4.  Observe destruction order.
5.  Explain why the second object is destroyed first.

------------------------------------------------------------------------

# Homework --- ConfigurationUpdateGuard

## Goal

Create a `ConfigurationUpdateGuard` that provides the **strong exception
guarantee** for configuration changes.

Assume a configuration contains: - `serverName` - `port` - `timeout`

## Requirements

1.  **Preserve original configuration**
    -   Save the original configuration when the guard is created.
2.  **Apply temporary modifications**
    -   Allow the caller to change the configuration while the guard is
        active.
3.  **Commit successful updates**
    -   Provide a `commit()` function.
    -   If `commit()` is called, keep the new configuration.
4.  **Restore values on failure**
    -   If the guard is destroyed without `commit()`, restore the
        original configuration.
5.  **RAII and safety**
    -   Use the destructor for automatic rollback.
    -   Make the destructor `noexcept`.
    -   Prevent copying the guard so two guards cannot accidentally
        manage the same rollback responsibility.

## Expected behavior

``` text
Original configuration:
server = "old-server"
port = 8080
timeout = 30

Case 1: Successful update
Apply new values
Call commit()
Result: new values remain

Case 2: Failed update
Apply new values
An exception occurs before commit
Guard is destroyed
Result: original values are restored
```

### Design flow

``` text
Create ConfigurationUpdateGuard
              |
       Save original config
              |
       Apply new values
              |
       Did update succeed?
          /         \
        Yes          No
         |            |
      commit()     Guard destroyed
         |            |
 Keep new config   Restore original
```

**Test both cases:** one normal successful update with `commit()`, and
one update where an exception is thrown before `commit()`.

------------------------------------------------------------------------

# Module R9 --- Quick Summary

  -----------------------------------------------------------------------
  Concept                             Main idea
  ----------------------------------- -----------------------------------
  Stack unwinding                     Local objects are destroyed while
                                      an exception moves to a handler.

  Constructor exceptions              Completed members are cleaned up if
                                      construction fails.

  Partially constructed objects       Only fully constructed subobjects
                                      are destroyed.

  Basic guarantee                     State remains valid; values may
                                      have changed.

  Strong guarantee                    Failure leaves the original state
                                      unchanged.

  No-throw guarantee                  No exception escapes the operation.

  Commit-or-rollback                  Keep changes on commit; otherwise
                                      restore the original state.

  Copy-and-swap                       Copy first, then swap to safely
                                      assign.

  Multiple-resource acquisition       RAII releases earlier resources if
                                      a later acquisition fails.
  -----------------------------------------------------------------------

## Final takeaway

Use RAII to make resource cleanup automatic. Use the basic guarantee to
preserve validity, and the strong guarantee when failed operations must
leave the original state unchanged. A carefully designed guard can make
rollback automatic and predictable.
