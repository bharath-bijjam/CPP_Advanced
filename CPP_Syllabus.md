# 🚀 Modern C++ Mastery

> **A complete, trackable roadmap from OOP fundamentals to modern C++ ownership, RAII, smart pointers, projects, and interview-level mastery.**

<p align="center">
  <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus&logoColor=white" alt="C++" />
  <img src="https://img.shields.io/badge/Roadmap-Complete-blue" alt="Complete roadmap" />
  <img src="https://img.shields.io/badge/Tracking-GitHub%20Checklists-success" alt="GitHub checklists" />
  <img src="https://img.shields.io/badge/Status-In%20Progress-orange" alt="In progress" />
</p>

This repository is my structured journey through modern C++. It begins with object-oriented programming, builds practical class-design skills, then moves into copy/move semantics, RAII, smart-pointer ownership, projects, and interview preparation.

---

## 🧭 Learning path

```mermaid
flowchart LR
    A["Part 1<br/>OOP Theory"] --> B["Part A<br/>Practical OOP"]
    B --> C["Part B<br/>Copy / Move / RAII"]
    C --> D["Part C<br/>Smart Pointers"]
    D --> E["Part D<br/>Projects"]
    E --> F["Part E<br/>Interview Mastery"]
```

## 📊 Roadmap at a glance

| Part | Learning focus | Modules / tracks | Completion |
|---|---|---:|---|
| **1** | OOP fundamentals — theory first | 10 modules | `10 / 10` |
| **A** | Practical object-oriented programming | 10 modules | `10 / 10` |
| **B** | Copy semantics, move semantics, and RAII | 10 modules | `09 / 10` |
| **C** | Smart pointers and ownership | 11 modules | `0 / 11` |
| **D** | Beginner, intermediate, and advanced projects | 3 levels + 1 major project | `0 / 4` |
| **E** | Interview-level mastery | 4 modules | `0 / 4` |

> **Tracking rule:** Open a module, complete its topics, then mark each checkbox as `[x]` in GitHub. Complete the practice and homework before moving to the next module. The summary counts above are manually updated.

## 🗂️ Contents

- [Part 1 — OOP Fundamentals](#part-1-oop-fundamentals-theory-only)
- [Part A — Practical OOP](#part-a-practical-object-oriented-programming)
- [Part B — Copy, Move, and RAII](#part-b-copy-semantics-move-semantics-and-raii)
- [Part C — Smart Pointers and Ownership](#part-c-smart-pointers-and-ownership)
- [Part D — Projects](#part-d-projects)
- [Part E — Interview and Expert Masterclass](#part-e-interview-and-expert-masterclass)

## ✅ How to use this README

1. Expand one module using its **Open** dropdown.
2. Study the topics in order and mark each one complete.
3. Finish the **Practice** task to apply the concepts.
4. Complete the **Homework** independently before advancing.
5. Commit your code and notes alongside your progress.

**GitHub checklist syntax:** change `- [ ]` to `- [x]` when an item is complete.

---


## Part 1: OOP Fundamentals (Theory Only)

This part builds the foundation: object design, memory, lifetime, relationships, inheritance, polymorphism, copying, RAII, and smart-pointer concepts.

### Module 1 — Classes and Objects

<details>
<summary>Open topic checklist</summary>

- [x] What is object-oriented programming?
- [x] What is a class?
- [x] What is an object?
- [x] Object state and behavior
- [x] Data members
- [x] Member functions
- [x] Access specifiers
  - [x] public
  - [x] private
  - [x] protected
- [x] Encapsulation
- [x] Information hiding
- [x] Class invariants
- [x] Difference between class and struct
- [x] Stack objects and heap objects
- [x] Object address and object size
- [x] Header and source separation

</details>

### Module 2 — Object Initialization and Destruction

<details>
<summary>Open topic checklist</summary>

- [x] Default constructor
- [x] Parameterized constructor
- [x] Constructor overloading
- [x] Member initializer lists
- [x] Initialization versus assignment
- [x] Default member initializers
- [x] Delegating constructors
- [x] explicit constructors
- [x] Defaulted constructors
- [x] Deleted constructors
- [x] Destructor
- [x] Constructor execution order
- [x] Destructor execution order
- [x] Object lifetime
- [x] Scope-based destruction
- [x] Temporary objects
- [x] Static objects
- [x] Global objects

</details>

### Module 3 — Const-Correctness and Class-Level State

<details>
<summary>Open topic checklist</summary>

- [x] this pointer
- [x] Returning *this
- [x] Method chaining
- [x] Const objects
- [x] Const member functions
- [x] Const and non-const overloads
- [x] Const data members
- [x] Mutable data members
- [x] Logical constness
- [x] Static data members
- [x] Static member functions
- [x] Inline static members
- [x] Object-level state versus class-level state
- [x] Const-correct function interfaces

</details>

### Module 4 — Class Relationships

<details>
<summary>Open topic checklist</summary>

- [x] Association
- [x] Aggregation
- [x] Composition
- [x] Dependency
- [x] “Has-a” relationship
- [x] “Uses-a” relationship
- [x] Ownership relationship
- [x] Lifetime relationship
- [x] Value members
- [x] Pointer members
- [x] Reference members
- [x] Nullable relationships
- [x] Forward declarations
- [x] Coupling and cohesion
- [x] Composition versus inheritance

</details>

### Module 5 — Inheritance Fundamentals

<details>
<summary>Open topic checklist</summary>

- [x] Base class
- [x] Derived class
- [x] Public inheritance
- [x] Protected inheritance
- [x] Private inheritance
- [x] “Is-a” relationship
- [x] Access control in inheritance
- [x] Base-class initialization
- [x] Constructor order
- [x] Destructor order
- [x] Function hiding
- [x] Name lookup
- [x] using Base::function
- [x] Single inheritance
- [x] Multilevel inheritance
- [x] Hierarchical inheritance
- [x] Interface inheritance
- [x] Implementation inheritance
- [x] When inheritance should not be used

</details>

### Module 6 — Runtime Polymorphism

<details>
<summary>Open topic checklist</summary>

- [x] What is polymorphism?
- [x] Compile-time polymorphism
- [x] Runtime polymorphism
- [x] Function overriding
- [x] Virtual functions
- [x] Dynamic dispatch
- [x] Base pointer and base reference
- [x] Pure virtual functions
- [x] Abstract classes
- [x] Interfaces in C++
- [x] override
- [x] final
- [x] Virtual destructors
- [x] Polymorphic destruction
- [x] Object slicing
- [x] Virtual-function table concept
- [x] Calling virtual functions in constructors
- [x] Calling virtual functions in destructors
- [x] Runtime polymorphism costs

</details>

### Module 7 — Multiple Inheritance and Casting

<details>
<summary>Open topic checklist</summary>

- [x] Multiple inheritance
- [x] Multiple interface inheritance
- [x] Ambiguous base members
- [x] Diamond problem
- [x] Virtual inheritance
- [x] Virtual base classes
- [x] Constructor order with virtual bases
- [x] Upcasting
- [x] Downcasting
- [x] static_cast
- [x] dynamic_cast
- [x] const_cast
- [x] reinterpret_cast
- [x] Runtime Type Information
- [x] typeid
- [x] When casting indicates poor design

</details>

### Module 8 — Copying and Moving Objects, Theory Introduction

<details>
<summary>Open topic checklist</summary>

- [x] Copy constructor
- [x] Copy assignment operator
- [x] Shallow copy
- [x] Deep copy
- [x] Move constructor
- [x] Move assignment operator
- [x] Lvalues and rvalues
- [x] Rvalue references
- [x] std::move
- [x] Moved-from objects
- [x] Rule of Three
- [x] Rule of Five
- [x] Rule of Zero
- [x] Copyable objects
- [x] Move-only objects
- [x] Immovable objects

</details>

### Module 9 — RAII and Resource Ownership, Theory Introduction

<details>
<summary>Open topic checklist</summary>

- [x] What is a resource?
- [x] Resource acquisition
- [x] Resource ownership
- [x] Resource release
- [x] Resource Acquisition Is Initialization
- [x] Scope-based cleanup
- [x] Deterministic destruction
- [x] Stack unwinding
- [x] RAII for memory
- [x] RAII for files
- [x] RAII for mutexes
- [x] RAII for threads
- [x] RAII for sockets
- [x] RAII for transactions
- [x] Exception-safe cleanup
- [x] Ownership versus observation

</details>

### Module 10 — Smart-Pointer Theory

<details>
<summary>Open topic checklist</summary>

- [x] Problems with raw owning pointers
- [x] Owning versus non-owning pointers
- [x] Exclusive ownership
- [x] Shared ownership
- [x] Weak observation
- [x] std::unique_ptr
- [x] std::shared_ptr
- [x] std::weak_ptr
- [x] Ownership transfer
- [x] Reference counting
- [x] Control-block concept
- [x] Circular ownership
- [x] Smart pointers with polymorphism
- [x] Smart pointers and thread safety
- [x] Choosing the correct pointer type

</details>


## Part A: Practical Object-Oriented Programming

Turn the OOP concepts into working C++ classes and small systems. Complete both practice and homework for each module.

### Module O1 — Classes, Objects and Encapsulation

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Class declaration and definition
- [x] Creating objects
- [x] Data members and member functions
- [x] Access specifiers
- [x] Encapsulation
- [x] Class invariants
- [x] Header and source separation

#### 🧪 Practice

- [x] Create an Employee class
- [x] Add ID, name, department and salary
- [x] Validate salary
- [x] Separate declaration and implementation

#### 🏁 Homework

- [x] Create a BankAccount class
- [x] Add deposit and withdrawal
- [x] Prevent invalid operations
- [x] Use separate .hpp, .cpp and main.cpp files

</details>

### Module O2 — Constructors and Initialization

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Default constructor
- [x] Parameterized constructor
- [x] Constructor overloading
- [x] Member initializer lists
- [x] Delegating constructors
- [x] explicit
- [x] Defaulted and deleted constructors
- [x] Member initialization order

#### 🧪 Practice

- [x] Create a Rectangle class
- [x] Add default and parameterized constructors
- [x] Use constructor delegation
- [x] Validate dimensions

#### 🏁 Homework

- [x] Create a DatabaseConfig class
- [x] Add host, port, timeout and retry count
- [x] Provide default and custom configurations
- [x] Prevent invalid configuration objects

</details>

### Module O3 — Destructors and Object Lifetime

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Destructor syntax
- [x] Scope-based destruction
- [x] Local, static and dynamic object lifetime
- [x] Member destruction order
- [x] Temporary objects
- [x] Dangling pointers and references
- [x] Memory leaks
- [x] Double deletion
- [x] Use-after-free

#### 🧪 Practice

- [x] Create a Trace class
- [x] Print constructor and destructor calls
- [x] Test nested scopes and arrays of objects

#### 🏁 Homework

- [x] Create a DynamicBuffer class
- [x] Allocate an integer array
- [x] Release memory in the destructor
- [x] Add indexed read and write operations
- [x] Demonstrate the problem caused by default copying

</details>

### Module O4 — this, Const-Correctness and Static Members

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] this pointer
- [x] Returning *this
- [x] Method chaining
- [x] Const member functions
- [x] Const overloads
- [x] Mutable members
- [x] Static data members
- [x] Static member functions
- [x] Inline static members

#### 🧪 Practice

- [x] Create a chainable Counter class
- [x] Track live objects using a static member
- [x] Add const query functions

#### 🏁 Homework

- [x] Create a ConnectionConfig class
- [x] Give every object a unique ID
- [x] Track live and total-created objects
- [x] Add const and non-const access functions

</details>

### Module O5 — Composition and Object Relationships

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Association
- [x] Aggregation
- [x] Composition
- [x] Dependency
- [x] Ownership
- [x] Value, pointer and reference members
- [x] Composition versus inheritance
- [x] Forward declarations

#### 🧪 Practice

- [x] Create Engine and Car
- [x] Make Car own its Engine
- [x] Create Employee containing an Address

#### 🏁 Homework

**Build an order model using:**
- [x] Customer
- [x] Address
- [x] Product
- [x] OrderItem
- [x] Order
Document the owner of every object.

</details>

### Module O6 — Inheritance

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Base and derived classes
- [x] Public inheritance
- [x] Protected members
- [x] Base-class initialization
- [x] Construction and destruction order
- [x] Function hiding
- [x] using declarations
- [x] Inheritance versus composition

#### 🧪 Practice

**Create:**
```text
Employee
├── Developer
├── Tester
└── Manager
```

#### 🏁 Homework

**Create:**
```text
Account
├── SavingsAccount
├── CurrentAccount
└── FixedDepositAccount
```
- [x] Keep common state in Account
- [x] Add specialized behavior
- [x] Demonstrate construction and destruction order

</details>

### Module O7 — Runtime Polymorphism

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Virtual functions
- [x] Function overriding
- [x] Dynamic dispatch
- [x] Abstract classes
- [x] Pure virtual functions
- [x] override
- [x] final
- [x] Virtual destructors
- [x] Object slicing
- [x] Base pointers and references

#### 🧪 Practice

**Create:**
```text
Notification
├── EmailNotification
├── SMSNotification
└── ConsoleNotification
```

#### 🏁 Homework

**Create:**
```text
FileProcessor
├── TextProcessor
├── CsvProcessor
└── BinaryProcessor
```
- [x] Use an abstract base class
- [x] Process through base references
- [x] Prevent object slicing
- [x] Provide a virtual destructor

</details>

### Module O8 — Multiple Inheritance and Interfaces

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Multiple inheritance
- [x] Pure interface inheritance
- [x] Ambiguous members
- [x] Diamond inheritance
- [x] Virtual inheritance
- [x] Interface segregation
- [x] Composition alternative

#### 🧪 Practice

**Create:**
Printable
Serializable
Implement both interfaces in a Report class.

#### 🏁 Homework

- [x] Create a diamond hierarchy
- [x] Resolve it using virtual inheritance
- [x] Redesign the same hierarchy using composition
- [x] Compare both designs

</details>

### Module O9 — Operator Overloading

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Member and non-member operators
- [x] Arithmetic operators
- [x] Comparison operators
- [x] Compound assignment
- [x] Stream operators
- [x] Subscript operator
- [x] Function-call operator
- [x] Prefix and postfix operators
- [x] Conversion operators

#### 🧪 Practice

Create a Money class supporting:
- [x] Addition
- [x] Subtraction
- [x] Equality
- [x] Ordering
- [x] Stream output

#### 🏁 Homework

Create a Matrix2x2 class supporting:
- [x] Addition
- [x] Multiplication
- [x] Equality
- [x] Indexed access
- [x] Stream output

</details>

### Module O10 — Practical OOP Design Principles

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Single Responsibility Principle
- [x] Open/Closed Principle
- [x] Liskov Substitution Principle
- [x] Interface Segregation Principle
- [x] Dependency Inversion Principle
- [x] Composition over inheritance
- [x] Dependency injection
- [x] High cohesion
- [x] Low coupling
- [x] Avoiding God classes
- [x] Avoiding deep inheritance

#### 🧪 Practice

Split a single file-processing class into:
- [x] File reader
- [x] Parser
- [x] Validator
- [x] Processor
- [x] Output writer
- [x] Logger

#### 🏁 Homework

Design a payment-processing system using:
- [x] PaymentMethod
- [x] CardPayment
- [x] BankTransfer
- [x] PaymentValidator
- [x] PaymentProcessor
- [x] AuditLogger
Apply practical SOLID principles.

</details>


## Part B: Copy Semantics, Move Semantics, and RAII

Learn how objects copy and move, how resources are owned, and how RAII provides reliable cleanup.

### Module R1 — Copy Constructor and Copy Assignment

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Copy initialization
- [x] Copy constructor
- [x] Copy assignment
- [x] Construction versus assignment
- [x] Compiler-generated copying
- [x] Member-wise copying
- [x] Shallow copy
- [x] Deep copy
- [x] Self-assignment
- [x] Deleted copying

#### 🧪 Practice

- [x] Add deep copying to DynamicBuffer
- [x] Log copy constructor and copy assignment calls
- [x] Test copying empty and non-empty buffers

#### 🏁 Homework

Create a SimpleString class with:
- [x] Dynamic character storage
- [x] Deep-copy constructor
- [x] Deep-copy assignment
- [x] Indexed access
- [x] Independent copied objects

</details>

### Module R2 — Rule of Three

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Destructor
- [x] Copy constructor
- [x] Copy assignment
- [x] Resource-owning classes
- [x] Double-deletion prevention
- [x] Leak prevention
- [x] Copy-and-swap introduction
- [x] When copying should be disabled

#### 🧪 Practice

Apply the Rule of Three to:
- [x] Dynamic integer buffer
- [x] C-style string wrapper
- [x] Dynamic matrix

#### 🏁 Homework

Create an Image class containing:
- [x] Width and height
- [x] Dynamic pixel storage
- [x] Deep-copy constructor
- [x] Deep-copy assignment
- [x] Destructor

</details>

### Module R3 — Lvalues, Rvalues and References

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Lvalues
- [x] Rvalues
- [x] Lvalue references
- [x] Const lvalue references
- [x] Rvalue references
- [x] Temporary objects
- [x] Reference binding
- [x] Lifetime extension
- [x] Named rvalue references
- [x] std::move

#### 🧪 Practice

Create overloads accepting:
- [x] T&
- [x] const T&
- [x] T&&
Call them using named objects, const objects and temporary objects.

#### 🏁 Homework

- [x] Predict overload selection for different expressions
- [x] Verify the results
- [x] Demonstrate temporary lifetime extension
- [x] Demonstrate one dangling-reference problem

</details>

### Module R4 — Move Constructor and Move Assignment

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Motivation for moving
- [x] Move constructor
- [x] Move assignment
- [x] Resource transfer
- [x] std::move
- [x] Moved-from state
- [x] Move-only types
- [x] Moving from empty objects
- [x] Moving into non-empty objects
- [x] Self-move considerations

#### 🧪 Practice

Add move operations to DynamicBuffer.
- [x] Transfer the buffer pointer
- [x] Reset the source
- [x] Log all copy and move operations

#### 🏁 Homework

Create a move-only FileHandle:
- [x] Open file in constructor
- [x] Close file in destructor
- [x] Delete copying
- [x] Support move construction
- [x] Support move assignment
- [x] Provide an empty moved-from state

</details>

### Module R5 — noexcept and Efficient Moving

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Meaning of noexcept
- [x] Non-throwing move operations
- [x] Move versus copy fallback
- [x] Conditional noexcept
- [x] Non-throwing swap
- [x] Destructor exception rules
- [x] Why move operations should often be noexcept

#### 🧪 Practice

- [ ] Mark valid move operations noexcept
- [ ] Implement swap
- [ ] Compare throwing and non-throwing move types

#### 🏁 Homework

Upgrade the Image class:
- [ ] Add move construction
- [ ] Add move assignment
- [ ] Add non-throwing swap
- [ ] Preserve deep-copy behavior
- [ ] Maintain a valid empty moved-from state

</details>

### Module R6 — Rule of Five

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Destructor
- [x] Copy constructor
- [x] Copy assignment
- [x] Move constructor
- [x] Move assignment
- [x] Coordinating special member functions
- [x] Copyable and movable classes
- [x] Move-only classes
- [x] Immovable classes
- [x] Defaulted and deleted operations

#### 🧪 Practice

Implement all five special members for:
- [x] DynamicBuffer
- [x] SimpleString
- [x] Image

#### 🏁 Homework

Create a PacketBuffer:
- [x] Dynamic byte storage
- [x] Size and capacity
- [x] Deep copying
- [x] Efficient moving
- [x] Reset operation
- [x] Empty state
- [x] Non-throwing swap

</details>

### Module R7 — Rule of Zero

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Resource-managing member types
- [x] Compiler-generated special members
- [x] Avoiding manual resource management
- [x] Defaulted operations
- [x] Deleted operations
- [x] Value semantics
- [x] Rule of Zero versus Rule of Five
- [x] Separating business logic from resource management

#### 🧪 Practice

- [x] Refactor a manually managed class
- [x] Replace raw ownership with resource-managing members
- [x] Remove unnecessary special member functions

#### 🏁 Homework

Classify these types as copyable, move-only, immovable or Rule of Zero:
- [x] Customer
- [x] Configuration
- [x] File handle
- [x] Mutex wrapper
- [x] Network connection
- [x] Message
- [x] Logger
- [x] Database transaction

</details>

### Module R8 — RAII Fundamentals

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Resource acquisition
- [x] Resource ownership
- [x] Scope-based cleanup
- [x] Deterministic destruction
- [x] Stack unwinding
- [x] RAII for memory
- [x] RAII for files
- [x] RAII for mutexes
- [x] RAII for threads
- [x] RAII for transactions
- [x] Non-throwing destructors

#### 🧪 Practice

**Create:**
- [x] ScopeTimer
- [x] FileGuard
- [x] MutexGuard
- [x] FlagResetGuard

#### 🏁 Homework

Create a TransactionGuard:
- [x] Begin transaction in constructor
- [x] Roll back in destructor
- [x] Allow explicit commit
- [x] Prevent copying
- [x] Support safe moving
- [x] Test early return and exceptions

</details>

### Module R9 — Exception Safety with RAII

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [x] Stack unwinding
- [x] Constructor exceptions
- [x] Partially constructed objects
- [x] Basic exception guarantee
- [x] Strong exception guarantee
- [x] No-throw guarantee
- [x] Commit-or-rollback
- [x] Copy-and-swap
- [x] Multiple-resource acquisition

#### 🧪 Practice

- [x] Acquire two resources and throw an exception
- [x] Compare manual cleanup with RAII cleanup
- [x] Test destruction during exception propagation

#### 🏁 Homework

Create a ConfigurationUpdateGuard:
- [x] Preserve original configuration
- [x] Apply temporary modifications
- [x] Commit successful updates
- [x] Restore original values on failure
- [x] Provide strong exception safety

</details>

### Module R10 — Copy/Move with Polymorphism

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Copying base and derived objects
- [ ] Moving base and derived objects
- [ ] Object slicing
- [ ] Polymorphic copying
- [ ] Virtual clone pattern
- [ ] Deep-copying polymorphic objects
- [ ] Move-only polymorphic objects

#### 🧪 Practice

**Create:**
```text
Shape
├── Circle
└── Rectangle
```
Add a virtual clone() operation.

#### 🏁 Homework

**Create:**
```text
Document
├── TextDocument
├── SpreadsheetDocument
└── CompositeDocument
```
- [ ] Support deep polymorphic copying
- [ ] Prevent slicing
- [ ] Add efficient move behavior

</details>


## Part C: Smart Pointers and Ownership

Build a clear ownership model using unique ownership, shared ownership, weak observation, and safe lifetime management.

### Module S1 — Ownership Models

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Value ownership
- [ ] Owning pointers
- [ ] Non-owning pointers
- [ ] Borrowed references
- [ ] Nullable access
- [ ] Exclusive ownership
- [ ] Shared ownership
- [ ] Weak observation
- [ ] Ownership transfer
- [ ] Ownership graphs
- [ ] Lifetime contracts
- [ ] When no pointer is required

#### 🧪 Practice

Identify ownership for:
- [ ] Application
- [ ] Logger
- [ ] Configuration
- [ ] Task manager
- [ ] Worker
- [ ] Task
- [ ] Callback

#### 🏁 Homework

Draw the ownership graph for your multithreaded task-processing system.
Document:
- [ ] Creator
- [ ] Owner
- [ ] Observer
- [ ] Destroyer
- [ ] Transfer rules
- [ ] Shared lifetime

</details>

### Module S2 — std::unique_ptr

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Exclusive ownership
- [ ] std::unique_ptr
- [ ] std::make_unique
- [ ] Empty state
- [ ] Automatic destruction
- [ ] get()
- [ ] reset()
- [ ] release()
- [ ] swap()
- [ ] Moving ownership
- [ ] Passing ownership
- [ ] Returning ownership
- [ ] Borrowing the managed object

#### 🧪 Practice

- [ ] Create objects using make_unique
- [ ] Transfer ownership between functions
- [ ] Return ownership from a factory
- [ ] Reset and swap owners

#### 🏁 Homework

**Build a directory tree:**
```text
Directory
├── File
├── File
└── Directory
```
- [ ] Parent exclusively owns children
- [ ] Transfer subdirectories
- [ ] Remove children safely
- [ ] Verify recursive cleanup

</details>

### Module S3 — unique_ptr with Polymorphism

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] unique_ptr<Derived>
- [ ] unique_ptr<Base>
- [ ] Derived-to-base conversion
- [ ] Virtual destruction
- [ ] Heterogeneous collections
- [ ] Factory functions
- [ ] Polymorphic clone
- [ ] Move-only polymorphic objects

#### 🧪 Practice

Store multiple shapes in:
std::vector<std::unique_ptr<Shape>>

#### 🏁 Homework

Create a command framework:
```text
Command
├── OpenCommand
├── SaveCommand
├── PrintCommand
└── CompositeCommand
```
- [ ] Use exclusive ownership
- [ ] Support polymorphic execution
- [ ] Support deep clone
- [ ] Avoid raw owning pointers

</details>

### Module S4 — Custom Deleters and C Resources

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Default deleter
- [ ] Custom deleter
- [ ] Lambda deleter
- [ ] Function-object deleter
- [ ] Function-pointer deleter
- [ ] unique_ptr<T[]>
- [ ] Handling FILE*
- [ ] Handling sockets
- [ ] Handling library handles
- [ ] Matching allocation and deallocation APIs

#### 🧪 Practice

**Wrap:**
- [ ] FILE*
- [ ] Mock socket handle
- [ ] Mock database handle

#### 🏁 Homework

Create move-only RAII wrappers for:
- [ ] C file handle
- [ ] Database connection
- [ ] Library resource
No manual cleanup should be required in client code.

</details>

### Module S5 — Smart Pointers in Function Interfaces

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Required borrow using references
- [ ] Optional borrow using raw pointers
- [ ] Ownership transfer using unique_ptr
- [ ] Returning ownership
- [ ] Shared ownership parameters
- [ ] Weak observation
- [ ] Reseating a smart pointer
- [ ] Avoiding unnecessary smart-pointer parameters
- [ ] Documenting lifetime requirements

#### 🧪 Practice

Design functions for:
- [ ] Required read-only access
- [ ] Required mutable access
- [ ] Optional access
- [ ] Ownership transfer
- [ ] Ownership return
- [ ] Shared ownership

#### 🏁 Homework

Design ownership-aware APIs for:
- [ ] TaskManager
- [ ] TaskQueue
- [ ] Worker
- [ ] Task
- [ ] Logger
- [ ] Configuration

</details>

### Module S6 — std::shared_ptr

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Shared ownership
- [ ] std::make_shared
- [ ] Reference counting
- [ ] Control block
- [ ] Copying and moving shared owners
- [ ] Object destruction
- [ ] Control-block destruction
- [ ] reset()
- [ ] use_count()
- [ ] Shared ownership cost
- [ ] Shared lifetime versus thread safety
- [ ] When not to use shared_ptr

#### 🧪 Practice

- [ ] Share a configuration between services
- [ ] Copy and reset owners
- [ ] Observe final destruction
- [ ] Convert unique_ptr to shared_ptr

#### 🏁 Homework

**Build a shared-document system:**
- [ ] Multiple sessions own one document
- [ ] Sessions end independently
- [ ] Document survives while an owner exists
- [ ] Document is destroyed after the last owner
- [ ] Synchronize mutable document data separately

</details>

### Module S7 — std::weak_ptr

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Non-owning shared-lifetime observation
- [ ] weak_ptr
- [ ] lock()
- [ ] expired()
- [ ] Ownership cycles
- [ ] Breaking cycles
- [ ] Parent-child relationships
- [ ] Observer relationships
- [ ] Publisher-subscriber relationships
- [ ] Safe callback lifetimes

#### 🧪 Practice

- [ ] Create a shared_ptr ownership cycle
- [ ] Observe missing destruction
- [ ] Replace one ownership direction with weak_ptr
- [ ] Verify cleanup

#### 🏁 Homework

**Build a publisher-subscriber system:**
- [ ] Subscribers are independently owned
- [ ] Publisher stores weak subscribers
- [ ] Expired subscribers are removed
- [ ] Publisher does not extend subscriber lifetime

</details>

### Module S8 — enable_shared_from_this

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Problem with shared_ptr(this)
- [ ] Multiple control blocks
- [ ] std::enable_shared_from_this
- [ ] shared_from_this()
- [ ] weak_from_this()
- [ ] Factory construction
- [ ] Callback registration
- [ ] Avoiding callback cycles

#### 🧪 Practice

- [ ] Create a shared-owned Session
- [ ] Obtain shared ownership from inside the object
- [ ] Register a weak callback

#### 🏁 Homework

Create a connection manager:
- [ ] Connections use shared ownership
- [ ] Callbacks safely access connections
- [ ] Manager does not create ownership cycles
- [ ] Connections are destroyed correctly

</details>

### Module S9 — PImpl with unique_ptr

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Pointer to Implementation
- [ ] Forward declarations
- [ ] Incomplete types
- [ ] unique_ptr<Impl>
- [ ] Out-of-line destructor
- [ ] Hidden implementation
- [ ] Reduced header dependencies
- [ ] PImpl copy and move policy
- [ ] Public-library interface preparation

#### 🧪 Practice

Create a NetworkClient using PImpl.

#### 🏁 Homework

Create a DatabaseClient:
- [ ] Small public header
- [ ] Hidden implementation
- [ ] Move support
- [ ] Explicit copy policy
- [ ] Out-of-line destructor

</details>

### Module S10 — Smart Pointers and Multithreading

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Moving unique_ptr into threads
- [ ] Task ownership transfer
- [ ] Sharing objects across threads
- [ ] shared_ptr<const T>
- [ ] Lifetime safety versus thread safety
- [ ] Capturing smart pointers in lambdas
- [ ] Weak callbacks
- [ ] Raw this capture risks
- [ ] Callback ownership cycles
- [ ] Shutdown lifetime management

#### 🧪 Practice

- [ ] Move unique_ptr<Task> into a worker
- [ ] Share immutable configuration
- [ ] Access a service through weak_ptr
- [ ] Create and remove a callback cycle

#### 🏁 Homework

Upgrade your thread pool:
- [ ] Queue owns unique_ptr<Task>
- [ ] Ownership moves from submitter to queue to worker
- [ ] Configuration is shared and immutable
- [ ] Callbacks use weak ownership
- [ ] Shutdown causes no use-after-free
- [ ] No ownership cycles

</details>

### Module S11 — Smart-Pointer Mistakes and Debugging

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Using shared_ptr by default
- [ ] Creating multiple owners from one raw pointer
- [ ] Deleting get()
- [ ] Misusing release()
- [ ] Dereferencing moved-from pointers
- [ ] Ownership cycles
- [ ] shared_ptr(this)
- [ ] Missing virtual destructor
- [ ] Callback cycles
- [ ] Assuming pointee thread safety
- [ ] AddressSanitizer
- [ ] LeakSanitizer
- [ ] UndefinedBehaviorSanitizer
- [ ] ThreadSanitizer

#### 🧪 Practice

Create and fix:
- [ ] Double deletion
- [ ] Use-after-free
- [ ] Ownership cycle
- [ ] Moved-from dereference
- [ ] Missing virtual destructor
- [ ] Raw this callback failure

#### 🏁 Homework

Create ten broken ownership programs.
For every program:
- [ ] Identify the bug
- [ ] Run the relevant sanitizer
- [ ] Correct the ownership design
- [ ] Verify clean execution

</details>


## Part D: Projects

Turn the syllabus into complete, integrated programs. Work from beginner to advanced, and keep the major project as the capstone.


### 🌱 Beginner projects

<details>
<summary>Open beginner project checklist</summary>

- [ ] Bank-account class system
- [ ] Employee-management model
- [ ] Shape hierarchy
- [ ] Deep-copyable dynamic buffer
- [ ] Move-only file wrapper
- [ ] Scope timer
- [ ] Transaction guard

</details>

### 🧩 Intermediate projects

<details>
<summary>Open intermediate project checklist</summary>

- [ ] Polymorphic notification framework
- [ ] Command-processing framework
- [ ] Directory tree using `unique_ptr`
- [ ] Publisher-subscriber system using `weak_ptr`
- [ ] Shared-document system
- [ ] RAII resource-wrapper library

</details>

### 🏗️ Advanced projects

<details>
<summary>Open advanced project checklist</summary>

- [ ] Ownership-safe thread pool
- [ ] Polymorphic document object model
- [ ] PImpl-based database client library
- [ ] Mini service framework
- [ ] Connection manager with weak callbacks

</details>

### 🏆 Major project — Production-style task-processing framework

<details>
<summary>Open major project requirements</summary>

- [ ] Abstract `Task` interface
- [ ] Multiple concrete task types
- [ ] `unique_ptr<Task>` ownership
- [ ] Thread-safe task queue
- [ ] Worker pool
- [ ] Shared immutable configuration
- [ ] Weak completion callbacks
- [ ] RAII-based worker shutdown
- [ ] No raw owning pointers
- [ ] No ownership cycles
- [ ] Copy/move policy documented for every class
- [ ] AddressSanitizer-clean execution
- [ ] ThreadSanitizer-clean shared-state access

</details>


## Part E: Interview and Expert Masterclass

Consolidate the concepts, explain trade-offs, and demonstrate mastery with code and design reasoning.

### Module E1 — OOP Interview Topics

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Encapsulation versus abstraction
- [ ] Composition versus inheritance
- [ ] Overloading versus overriding versus hiding
- [ ] Object slicing
- [ ] Virtual destructors
- [ ] Abstract classes and interfaces
- [ ] Dynamic dispatch
- [ ] Virtual-table concept
- [ ] Construction and destruction order
- [ ] Diamond inheritance
- [ ] SOLID principles
- [ ] Value semantics versus identity semantics

#### 🏁 Homework

- [ ] Explain every topic using one code example
- [ ] Refactor an inheritance-heavy design using composition

</details>

### Module E2 — Copy and Move Interview Topics

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] Copy constructor versus copy assignment
- [ ] Shallow versus deep copy
- [ ] Rule of Three
- [ ] Rule of Five
- [ ] Rule of Zero
- [ ] Lvalue versus rvalue
- [ ] std::move
- [ ] Moved-from states
- [ ] noexcept
- [ ] Copy elision
- [ ] Copy-and-swap
- [ ] Move-only class design
- [ ] Deleted special members

#### 🏁 Homework

**Create:**
- [ ] One Rule-of-Zero class
- [ ] One deep-copyable class
- [ ] One move-only class
- [ ] One immovable class
- [ ] One polymorphically cloneable class

</details>

### Module E3 — RAII Interview Topics

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] RAII
- [ ] Deterministic destruction
- [ ] Stack unwinding
- [ ] Constructor failure
- [ ] Non-throwing destructors
- [ ] Exception guarantees
- [ ] RAII for locks
- [ ] RAII for files
- [ ] RAII for threads
- [ ] RAII for transactions
- [ ] Multi-resource cleanup

#### 🏁 Homework

Acquire these resources in one operation:
- [ ] File
- [ ] Buffer
- [ ] Mutex
- [ ] Database transaction
Cause failure after each acquisition stage and verify automatic cleanup.

</details>

### Module E4 — Smart-Pointer Interview Topics

<details>
<summary>Open learning checklist, practice and homework</summary>

#### 📘 What to learn

- [ ] unique_ptr versus shared_ptr
- [ ] shared_ptr control block
- [ ] weak_ptr
- [ ] Ownership cycles
- [ ] make_unique
- [ ] make_shared
- [ ] Smart-pointer function parameters
- [ ] enable_shared_from_this
- [ ] Custom deleters
- [ ] Polymorphic ownership
- [ ] PImpl
- [ ] Smart-pointer thread safety
- [ ] Lifetime safety versus data-race safety

#### 🏁 Homework

Take your final task-processing project and document:
- [ ] Owner of every object
- [ ] Observer of every object
- [ ] Destruction order
- [ ] Copy/move policy
- [ ] Thread-access policy
- [ ] Cycle-prevention strategy
- [ ] Justification for every shared_ptr

</details>


---

## 🎯 Completion principles

- **Understand before implementing:** be able to explain the concept in your own words.
- **Code every important concept:** do not treat reading as practical completion.
- **Test edge cases:** include invalid input, empty objects, lifetime boundaries, and failure paths where relevant.
- **Track ownership explicitly:** know who creates, owns, observes, and destroys every resource.
- **Prefer simple designs:** use abstractions and smart pointers when they solve a real design problem, not automatically.

> **Final goal:** Build modern C++ programs with clear object responsibilities, predictable lifetimes, safe resource ownership, and maintainable designs.

---

<p align="center">
  <strong>Modern C++ Mastery</strong><br />
  <sub>Learn → Practice → Homework → Build Projects → Review</sub>
</p>
