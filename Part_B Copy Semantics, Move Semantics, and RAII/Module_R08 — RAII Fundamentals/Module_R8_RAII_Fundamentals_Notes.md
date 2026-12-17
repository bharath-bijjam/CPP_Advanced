# MODULE R8: RAII Fundamentals

## 1. What is RAII?

RAII stands for **Resource Acquisition Is Initialization**.

It is a C++ technique where an object acquires a resource during
construction and releases it automatically during destruction.

Resources include: - Dynamic memory - Files - Mutexes - Threads -
Database transactions

**Simple example:**

``` cpp
#include <iostream>

class Resource
{
public:
    Resource()
    {
        std::cout << "Resource Acquired\n";
    }

    ~Resource()
    {
        std::cout << "Resource Released\n";
    }
};

int main()
{
    Resource obj;
}
```

Output:

``` text
Resource Acquired
Resource Released
```

**Remember:** Constructor acquires; destructor releases.

------------------------------------------------------------------------

## 2. Resource Acquisition

Resource acquisition means obtaining a resource so that our program can
use it.

Examples: - `new` allocates memory. - `fopen()` opens a file. -
`mutex.lock()` locks a mutex.

``` cpp
int* ptr = new int(100);
```

Here, memory is acquired from the heap. We must eventually release it.

------------------------------------------------------------------------

## 3. Resource Ownership

Ownership means responsibility for releasing a resource.

An owner manages the resource's lifetime. A borrower can use the
resource but does not release it.

``` cpp
class Buffer
{
private:
    int* m_data;

public:
    Buffer()
    {
        m_data = new int(100);
    }

    ~Buffer()
    {
        delete m_data;
    }
};
```

Here, `Buffer` owns the allocated memory and its destructor releases it.

**Remember:** One resource should have a clearly defined owner.

------------------------------------------------------------------------

## 4. Scope-Based Cleanup

A scope is a region of code enclosed by braces `{ }`.

Local objects are automatically destroyed when their scope ends.

``` cpp
class Test
{
public:
    ~Test()
    {
        std::cout << "Destructor Called\n";
    }
};

int main()
{
    {
        Test obj;
    }

    std::cout << "Outside Scope\n";
}
```

Output:

``` text
Destructor Called
Outside Scope
```

The destructor executes when the inner scope ends.

**Important:** Objects are destroyed in reverse order of construction.

------------------------------------------------------------------------

## 5. Deterministic Destruction

Deterministic destruction means an object's destructor executes at a
predictable point: when its lifetime ends.

``` cpp
void test()
{
    Test obj;

    std::cout << "Function Running\n";

    return;
}
```

When the function returns, `obj` is destroyed automatically. This also
works with early returns.

**Remember:** Local RAII objects provide predictable cleanup.

------------------------------------------------------------------------

## 6. Stack Unwinding

Stack unwinding happens when an exception propagates through function
calls. C++ destroys local objects in the scopes being exited.

``` cpp
#include <iostream>
#include <stdexcept>

class Test
{
public:
    ~Test()
    {
        std::cout << "Destructor Called\n";
    }
};

void process()
{
    Test obj;

    throw std::runtime_error("Error");
}

int main()
{
    try
    {
        process();
    }
    catch (...)
    {
        std::cout << "Exception Caught\n";
    }
}
```

Output:

``` text
Destructor Called
Exception Caught
```

The destructor executes before the exception reaches the catch block.

**Remember:** RAII cleanup works during normal execution and exception
propagation.

------------------------------------------------------------------------

## 7. RAII for Memory

Raw `new` and `delete` require manual memory management. C++ provides
smart pointers to manage memory automatically.

### Using `unique_ptr`

``` cpp
#include <memory>

int main()
{
    std::unique_ptr<int> ptr =
        std::make_unique<int>(100);
}
```

When `ptr` goes out of scope, its destructor releases the memory.

### Ownership transfer

``` cpp
std::unique_ptr<int> ptr1 =
    std::make_unique<int>(100);

std::unique_ptr<int> ptr2 = std::move(ptr1);
```

Ownership transfers to `ptr2`. `ptr1` becomes empty.

### Using `vector`

``` cpp
#include <vector>

int main()
{
    std::vector<int> numbers = {10, 20, 30};
}
```

`vector` automatically manages its dynamic memory.

**Remember:** Prefer smart pointers and containers instead of
unnecessary manual `new` and `delete`.

------------------------------------------------------------------------

## 8. RAII for Files

C++ provides file-handling classes that automatically close files when
their objects are destroyed.

Examples: - `std::ifstream` -- reading files. - `std::ofstream` --
writing files. - `std::fstream` -- reading and writing files.

``` cpp
#include <fstream>

int main()
{
    std::ofstream file("data.txt");

    if (file.is_open())
    {
        file << "Hello C++";
    }
}
```

When `file` goes out of scope, its destructor closes the file.

**Remember:** File object opens; destructor closes.

------------------------------------------------------------------------

## 9. RAII for Mutexes

A mutex protects shared data from simultaneous access by multiple
threads.

Manual locking:

``` cpp
mtx.lock();

// Critical section

mtx.unlock();
```

Forgetting `unlock()` can leave the mutex locked.

Use `std::lock_guard` instead:

``` cpp
#include <mutex>

std::mutex mtx;

void update()
{
    std::lock_guard<std::mutex> lock(mtx);

    // Protected code
}
```

-   Constructor locks the mutex.
-   Destructor unlocks the mutex.

`std::unique_lock` provides additional flexibility, such as manual
unlocking and relocking.

**Remember:** Prefer `lock_guard` for simple scope-based locking.

------------------------------------------------------------------------

## 10. RAII for Threads

C++ provides `std::thread` to execute functions concurrently.

``` cpp
#include <thread>

void work()
{
    // Work
}

int main()
{
    std::thread t(work);

    t.join();
}
```

A `std::thread` must be joined or detached before its destructor
executes. Otherwise, the program calls `std::terminate()`.

### C++20: `std::jthread`

``` cpp
#include <thread>

void work()
{
    // Work
}

int main()
{
    std::jthread t(work);
}
```

`std::jthread` automatically requests stop and joins the thread when
destroyed, if it is still joinable.

**Remember:** `std::jthread` provides automatic thread cleanup.

------------------------------------------------------------------------

## 11. RAII for Transactions

A transaction is a group of operations that should succeed together.

Two important operations:

-   **Commit:** Confirm the transaction.
-   **Rollback:** Cancel unfinished changes.

A transaction guard can manage this automatically.

``` cpp
#include <iostream>

class TransactionGuard
{
private:
    bool m_committed = false;

public:
    TransactionGuard()
    {
        std::cout << "Transaction Started\n";
    }

    void commit()
    {
        std::cout << "Transaction Committed\n";
        m_committed = true;
    }

    ~TransactionGuard() noexcept
    {
        if (!m_committed)
        {
            std::cout << "Transaction Rolled Back\n";
        }
    }
};
```

Usage:

``` cpp
int main()
{
    TransactionGuard transaction;

    // Perform operations

    transaction.commit();
}
```

If `commit()` is not called, the destructor performs rollback.

**Remember:** Constructor begins; `commit()` confirms; destructor rolls
back if unfinished.

This is a simplified demonstration. Real database transactions must
handle failures from actual commit and rollback operations.

------------------------------------------------------------------------

## 12. Non-Throwing Destructors

Destructors should not allow exceptions to escape.

C++ destructors are generally implicitly `noexcept` when their members
and base classes have non-throwing destructors.

``` cpp
class Resource
{
public:
    ~Resource() noexcept
    {
        // Safe cleanup
    }
};
```

If an exception escapes a `noexcept` destructor, C++ calls
`std::terminate()`.

Throwing during stack unwinding is especially dangerous.

**Best practices:** - Avoid throwing exceptions from destructors. -
Perform safe cleanup. - Report cleanup failures through separate
functions. - Use `noexcept` where appropriate.

------------------------------------------------------------------------

## Important RAII Summary

  Resource        RAII class          Automatic cleanup
  --------------- ------------------- ----------------------------
  Memory          `std::unique_ptr`   Releases memory
  Dynamic array   `std::vector`       Releases allocated storage
  File            `std::ofstream`     Closes file
  Mutex           `std::lock_guard`   Unlocks mutex
  Thread          `std::jthread`      Requests stop and joins
  Transaction     Custom guard        Rolls back if unfinished

------------------------------------------------------------------------

## Final Diagram: Complete RAII Flow

``` mermaid
flowchart TD
    A["Create RAII Object"] --> B["Constructor Executes"]
    B --> C["Acquire Resource"]
    C --> D["Use Resource"]
    D --> E{"How does scope end?"}

    E -->|"Normal return"| F["Object Destruction"]
    E -->|"Early return"| F
    E -->|"Exception"| G["Stack Unwinding"]
    G --> F

    F --> H["Destructor Executes"]
    H --> I["Release Resource"]
    I --> J["Safe Cleanup Completed"]
```

## Final Takeaway

**RAII = Acquire resources in constructors and release them in
destructors.**

It helps prevent: - Memory leaks - Unclosed files - Locked mutexes -
Unmanaged threads - Unfinished transactions

RAII makes C++ resource management safer, cleaner, and more predictable.
