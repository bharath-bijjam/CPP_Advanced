# Modern C++ Mastery

> **A structured learning roadmap for Object-Oriented Programming, Copy/Move Semantics, RAII, Smart Pointers, Projects, and Interview Preparation.**

![C++](https://img.shields.io/badge/Language-C%2B%2B-blue?logo=cplusplus)
![Focus](https://img.shields.io/badge/Focus-Modern%20C%2B%2B-00599C)
![Status](https://img.shields.io/badge/Status-In%20Progress-orange)

## About this repository

This repository is my structured journey through modern C++. It starts with OOP theory, moves into practical class design, then develops a strong understanding of object lifetime, resource ownership, copy/move behavior, and smart pointers. It also includes hands-on projects and interview preparation.

## Learning roadmap

| Part | Focus |
|---|---|
| 1 | OOP fundamentals — theory first |
| A | Practical object-oriented programming |
| B | Copy semantics, move semantics, and RAII |
| C | Smart pointers and ownership |
| D | Projects — beginner to advanced |
| E | Interview-level mastery |

## How I will use this repository

- Keep theory notes and examples organized by module.
- Implement the practice exercises in C++.
- Complete the homework before moving to the next module.
- Build the projects incrementally and commit progress with Git.
- Revisit interview topics and explain concepts with code examples.

---

- Part 1: OOP Fundamentals, Theory First
- Part A: Practical Object-Oriented Programming
- Part B: Copy Semantics, Move Semantics and RAII
- Part C: Smart Pointers and Ownership
- Part D: Projects, Beginner to Advanced
- Part E: Interview-Level Mastery

---

## PART 1: OOP FUNDAMENTALS SYLLABUS, THEORY ONLY

This part helps you understand C++ object design, memory, lifetime, and ownership before implementing advanced classes.

---

### MODULE 1: Classes and Objects

1.	What is object-oriented programming?
2.	What is a class?
3.	What is an object?
4.	Object state and behavior
5.	Data members
6.	Member functions
7.	Access specifiers
o	public
o	private
o	protected
8.	Encapsulation
9.	Information hiding
10.	Class invariants
11.	Difference between class and struct
12.	Stack objects and heap objects
13.	Object address and object size
14.	Header and source separation

---

### MODULE 2: Object Initialization and Destruction

1.	Default constructor
2.	Parameterized constructor
3.	Constructor overloading
4.	Member initializer lists
5.	Initialization versus assignment
6.	Default member initializers
7.	Delegating constructors
8.	explicit constructors
9.	Defaulted constructors
10.	Deleted constructors
11.	Destructor
12.	Constructor execution order
13.	Destructor execution order
14.	Object lifetime
15.	Scope-based destruction
16.	Temporary objects
17.	Static objects
18.	Global objects

---

### MODULE 3: Const-Correctness and Class-Level State

1.	this pointer
2.	Returning *this
3.	Method chaining
4.	Const objects
5.	Const member functions
6.	Const and non-const overloads
7.	Const data members
8.	Mutable data members
9.	Logical constness
10.	Static data members
11.	Static member functions
12.	Inline static members
13.	Object-level state versus class-level state
14.	Const-correct function interfaces

---

### MODULE 4: Class Relationships

1.	Association
2.	Aggregation
3.	Composition
4.	Dependency
5.	“Has-a” relationship
6.	“Uses-a” relationship
7.	Ownership relationship no
8.	Lifetime relationship
9.	Value members
10.	Pointer members
11.	Reference members
12.	Nullable relationships
13.	Forward declarations
14.	Coupling and cohesion
15.	Composition versus inheritance

---

### MODULE 5: Inheritance Fundamentals

1.	EBase class
2.	Derived class
3.	Public inheritance
4.	Protected inheritance
5.	Private inheritance
6.	“Is-a” relationship
7.	Access control in inheritance
8.	Base-class initialization
9.	Constructor order
10.	Destructor order
11.	Function hiding
12.	Name lookup
13.	using Base::function
14.	Single inheritance
15.	Multilevel inheritance
16.	Hierarchical inheritance
17.	Interface inheritance
18.	Implementation inheritance
19.	When inheritance should not be used

---

### MODULE 6: Runtime Polymorphism

1.	What is polymorphism?
2.	Compile-time polymorphism
3.	Runtime polymorphism
4.	Function overriding
5.	Virtual functions
6.	Dynamic dispatch
7.	Base pointer and base reference
8.	Pure virtual functions
9.	Abstract classes
10.	Interfaces in C++
11.	override
12.	final
13.	Virtual destructors
14.	Polymorphic destruction
15.	Object slicing
16.	Virtual-function table concept
17.	Calling virtual functions in constructors
18.	Calling virtual functions in destructors
19.	Runtime polymorphism costs

---

### MODULE 7: Multiple Inheritance and Casting

20.	Multiple inheritance
21.	Multiple interface inheritance
22.	Ambiguous base members
23.	Diamond problem
24.	Virtual inheritance
25.	Virtual base classes
26.	Constructor order with virtual bases
27.	Upcasting
28.	Downcasting
29.	static_cast
30.	dynamic_cast
31.	const_cast
32.	reinterpret_cast
33.	Runtime Type Information
34.	typeid
35.	When casting indicates poor design
36.

---

### MODULE 8: Copying and Moving Objects, Theory Introduction

1.	Copy constructor
2.	Copy assignment operator
3.	Shallow copy
4.	Deep copy
5.	Move constructor
6.	Move assignment operator
7.	Lvalues and rvalues
8.	Rvalue references
9.	std::move
10.	Moved-from objects
11.	Rule of Three
12.	Rule of Five
13.	Rule of Zero
14.	Copyable objects
15.	Move-only objects
16.	Immovable objects

---

### MODULE 9: RAII and Resource Ownership, Theory Introduction

1.	What is a resource?
2.	Resource acquisition
3.	Resource ownership
4.	Resource release
5.	Resource Acquisition Is Initialization
6.	Scope-based cleanup
7.	Deterministic destruction
8.	Stack unwinding
9.	RAII for memory
10.	RAII for files
11.	RAII for mutexes
12.	RAII for threads
13.	RAII for sockets
14.	RAII for transactions
15.	Exception-safe cleanup
16.	Ownership versus observation

---

### MODULE 10: Smart-Pointer Theory

1.	Problems with raw owning pointers
2.	Owning versus non-owning pointers
3.	Exclusive ownership
4.	Shared ownership
5.	Weak observation
6.	std::unique_ptr
7.	std::shared_ptr
8.	std::weak_ptr
9.	Ownership transfer
10.	Reference counting
11.	Control-block concept
12.	Circular ownership
13.	Smart pointers with polymorphism
14.	Smart pointers and thread safety
15.	Choosing the correct pointer type

---

## PART A: PRACTICAL OBJECT-ORIENTED PROGRAMMING

---

### MODULE O1: Classes, Objects and Encapsulation

**What You Learn**

•	Class declaration and definition
•	Creating objects
•	Data members and member functions
•	Access specifiers
•	Encapsulation
•	Class invariants
•	Header and source separation
**Practice**

•	Create an Employee class
•	Add ID, name, department and salary
•	Validate salary
•	Separate declaration and implementation
**Homework**

•	Create a BankAccount class
•	Add deposit and withdrawal
•	Prevent invalid operations
•	Use separate .hpp, .cpp and main.cpp files

---

### MODULE O2: Constructors and Initialization

**What You Learn**

•	Default constructor
•	Parameterized constructor
•	Constructor overloading
•	Member initializer lists
•	Delegating constructors
•	explicit
•	Defaulted and deleted constructors
•	Member initialization order
**Practice**

•	Create a Rectangle class
•	Add default and parameterized constructors
•	Use constructor delegation
•	Validate dimensions
**Homework**

•	Create a DatabaseConfig class
•	Add host, port, timeout and retry count
•	Provide default and custom configurations
•	Prevent invalid configuration objects

---

### MODULE O3: Destructors and Object Lifetime

**What You Learn**

•	Destructor syntax
•	Scope-based destruction
•	Local, static and dynamic object lifetime
•	Member destruction order
•	Temporary objects
•	Dangling pointers and references
•	Memory leaks
•	Double deletion
•	Use-after-free
**Practice**

•	Create a Trace class
•	Print constructor and destructor calls
•	Test nested scopes and arrays of objects
**Homework**

•	Create a DynamicBuffer class
•	Allocate an integer array
•	Release memory in the destructor
•	Add indexed read and write operations
•	Demonstrate the problem caused by default copying

---

### MODULE O4: this, Const-Correctness and Static Members

**What You Learn**

•	this pointer
•	Returning *this
•	Method chaining
•	Const member functions
•	Const overloads
•	Mutable members
•	Static data members
•	Static member functions
•	Inline static members
**Practice**

•	Create a chainable Counter class
•	Track live objects using a static member
•	Add const query functions
**Homework**

•	Create a ConnectionConfig class
•	Give every object a unique ID
•	Track live and total-created objects
•	Add const and non-const access functions

---

### MODULE O5: Composition and Object Relationships

**What You Learn**

•	Association
•	Aggregation
•	Composition
•	Dependency
•	Ownership
•	Value, pointer and reference members
•	Composition versus inheritance
•	Forward declarations
**Practice**

•	Create Engine and Car
•	Make Car own its Engine
•	Create Employee containing an Address
**Homework**

**Build an order model using:**

•	Customer
•	Address
•	Product
•	OrderItem
•	Order
Document the owner of every object.

---

### MODULE O6: Inheritance

**What You Learn**

•	Base and derived classes
•	Public inheritance
•	Protected members
•	Base-class initialization
•	Construction and destruction order
•	Function hiding
•	using declarations
•	Inheritance versus composition
**Practice**

**Create:**

Employee
  ├── Developer
  ├── Tester
  └── Manager
**Homework**

**Create:**

Account
  ├── SavingsAccount
  ├── CurrentAccount
  └── FixedDepositAccount
•	Keep common state in Account
•	Add specialized behavior
•	Demonstrate construction and destruction order

---

### MODULE O7: Runtime Polymorphism

**What You Learn**

•	Virtual functions
•	Function overriding
•	Dynamic dispatch
•	Abstract classes
•	Pure virtual functions
•	override
•	final
•	Virtual destructors
•	Object slicing
•	Base pointers and references
**Practice**

**Create:**

Notification
  ├── EmailNotification
  ├── SMSNotification
  └── ConsoleNotification
**Homework**

**Create:**

FileProcessor
  ├── TextProcessor
  ├── CsvProcessor
  └── BinaryProcessor
•	Use an abstract base class
•	Process through base references
•	Prevent object slicing
•	Provide a virtual destructor

---

### MODULE O8: Multiple Inheritance and Interfaces

**What You Learn**

•	Multiple inheritance
•	Pure interface inheritance
•	Ambiguous members
•	Diamond inheritance
•	Virtual inheritance
•	Interface segregation
•	Composition alternative
**Practice**

**Create:**

Printable
Serializable
Implement both interfaces in a Report class.
**Homework**

•	Create a diamond hierarchy
•	Resolve it using virtual inheritance
•	Redesign the same hierarchy using composition
•	Compare both designs

---

### MODULE O9: Operator Overloading

**What You Learn**

•	Member and non-member operators
•	Arithmetic operators
•	Comparison operators
•	Compound assignment
•	Stream operators
•	Subscript operator
•	Function-call operator
•	Prefix and postfix operators
•	Conversion operators
**Practice**

Create a Money class supporting:
•	Addition
•	Subtraction
•	Equality
•	Ordering
•	Stream output
**Homework**

Create a Matrix2x2 class supporting:
•	Addition
•	Multiplication
•	Equality
•	Indexed access
•	Stream output

---

### MODULE O10: Practical OOP Design Principles

**What You Learn**

•	Single Responsibility Principle
•	Open/Closed Principle
•	Liskov Substitution Principle
•	Interface Segregation Principle
•	Dependency Inversion Principle
•	Composition over inheritance
•	Dependency injection
•	High cohesion
•	Low coupling
•	Avoiding God classes
•	Avoiding deep inheritance
**Practice**

Split a single file-processing class into:
•	File reader
•	Parser
•	Validator
•	Processor
•	Output writer
•	Logger
**Homework**

Design a payment-processing system using:
•	PaymentMethod
•	CardPayment
•	BankTransfer
•	PaymentValidator
•	PaymentProcessor
•	AuditLogger
Apply practical SOLID principles.

---

## PART B: COPY SEMANTICS, MOVE SEMANTICS AND RAII

---

### MODULE R1: Copy Constructor and Copy Assignment

**What You Learn**

•	Copy initialization
•	Copy constructor
•	Copy assignment
•	Construction versus assignment
•	Compiler-generated copying
•	Member-wise copying
•	Shallow copy
•	Deep copy
•	Self-assignment
•	Deleted copying
**Practice**

•	Add deep copying to DynamicBuffer
•	Log copy constructor and copy assignment calls
•	Test copying empty and non-empty buffers
**Homework**

Create a SimpleString class with:
•	Dynamic character storage
•	Deep-copy constructor
•	Deep-copy assignment
•	Indexed access
•	Independent copied objects

---

### MODULE R2: Rule of Three

**What You Learn**

•	Destructor
•	Copy constructor
•	Copy assignment
•	Resource-owning classes
•	Double-deletion prevention
•	Leak prevention
•	Copy-and-swap introduction
•	When copying should be disabled
**Practice**

Apply the Rule of Three to:
•	Dynamic integer buffer
•	C-style string wrapper
•	Dynamic matrix
**Homework**

Create an Image class containing:
•	Width and height
•	Dynamic pixel storage
•	Deep-copy constructor
•	Deep-copy assignment
•	Destructor

---

### MODULE R3: Lvalues, Rvalues and References

**What You Learn**

•	Lvalues
•	Rvalues
•	Lvalue references
•	Const lvalue references
•	Rvalue references
•	Temporary objects
•	Reference binding
•	Lifetime extension
•	Named rvalue references
•	std::move
**Practice**

Create overloads accepting:
•	T&
•	const T&
•	T&&
Call them using named objects, const objects and temporary objects.
**Homework**

•	Predict overload selection for different expressions
•	Verify the results
•	Demonstrate temporary lifetime extension
•	Demonstrate one dangling-reference problem

---

### MODULE R4: Move Constructor and Move Assignment

**What You Learn**

•	Motivation for moving
•	Move constructor
•	Move assignment
•	Resource transfer
•	std::move
•	Moved-from state
•	Move-only types
•	Moving from empty objects
•	Moving into non-empty objects
•	Self-move considerations
**Practice**

Add move operations to DynamicBuffer.
•	Transfer the buffer pointer
•	Reset the source
•	Log all copy and move operations
**Homework**

Create a move-only FileHandle:
•	Open file in constructor
•	Close file in destructor
•	Delete copying
•	Support move construction
•	Support move assignment
•	Provide an empty moved-from state

---

### MODULE R5: noexcept and Efficient Moving

**What You Learn**

•	Meaning of noexcept
•	Non-throwing move operations
•	Move versus copy fallback
•	Conditional noexcept
•	Non-throwing swap
•	Destructor exception rules
•	Why move operations should often be noexcept
**Practice**

•	Mark valid move operations noexcept
•	Implement swap
•	Compare throwing and non-throwing move types
**Homework**

Upgrade the Image class:
•	Add move construction
•	Add move assignment
•	Add non-throwing swap
•	Preserve deep-copy behavior
•	Maintain a valid empty moved-from state

---

### MODULE R6: Rule of Five

**What You Learn**

•	Destructor
•	Copy constructor
•	Copy assignment
•	Move constructor
•	Move assignment
•	Coordinating special member functions
•	Copyable and movable classes
•	Move-only classes
•	Immovable classes
•	Defaulted and deleted operations
**Practice**

Implement all five special members for:
•	DynamicBuffer
•	SimpleString
•	Image
**Homework**

Create a PacketBuffer:
•	Dynamic byte storage
•	Size and capacity
•	Deep copying
•	Efficient moving
•	Reset operation
•	Empty state
•	Non-throwing swap

---

### MODULE R7: Rule of Zero

**What You Learn**

•	Resource-managing member types
•	Compiler-generated special members
•	Avoiding manual resource management
•	Defaulted operations
•	Deleted operations
•	Value semantics
•	Rule of Zero versus Rule of Five
•	Separating business logic from resource management
**Practice**

•	Refactor a manually managed class
•	Replace raw ownership with resource-managing members
•	Remove unnecessary special member functions
**Homework**

Classify these types as copyable, move-only, immovable or Rule of Zero:
•	Customer
•	Configuration
•	File handle
•	Mutex wrapper
•	Network connection
•	Message
•	Logger
•	Database transaction

---

### MODULE R8: RAII Fundamentals

**What You Learn**

•	Resource acquisition
•	Resource ownership
•	Scope-based cleanup
•	Deterministic destruction
•	Stack unwinding
•	RAII for memory
•	RAII for files
•	RAII for mutexes
•	RAII for threads
•	RAII for transactions
•	Non-throwing destructors
**Practice**

**Create:**

•	ScopeTimer
•	FileGuard
•	MutexGuard
•	FlagResetGuard
**Homework**

Create a TransactionGuard:
•	Begin transaction in constructor
•	Roll back in destructor
•	Allow explicit commit
•	Prevent copying
•	Support safe moving
•	Test early return and exceptions

---

### MODULE R9: Exception Safety with RAII

**What You Learn**

•	Stack unwinding
•	Constructor exceptions
•	Partially constructed objects
•	Basic exception guarantee
•	Strong exception guarantee
•	No-throw guarantee
•	Commit-or-rollback
•	Copy-and-swap
•	Multiple-resource acquisition
**Practice**

•	Acquire two resources and throw an exception
•	Compare manual cleanup with RAII cleanup
•	Test destruction during exception propagation
**Homework**

Create a ConfigurationUpdateGuard:
•	Preserve original configuration
•	Apply temporary modifications
•	Commit successful updates
•	Restore original values on failure
•	Provide strong exception safety

---

### MODULE R10: Copy/Move with Polymorphism

**What You Learn**

•	Copying base and derived objects
•	Moving base and derived objects
•	Object slicing
•	Polymorphic copying
•	Virtual clone pattern
•	Deep-copying polymorphic objects
•	Move-only polymorphic objects
**Practice**

**Create:**

Shape
  ├── Circle
  └── Rectangle
Add a virtual clone() operation.
**Homework**

**Create:**

Document
  ├── TextDocument
  ├── SpreadsheetDocument
  └── CompositeDocument
•	Support deep polymorphic copying
•	Prevent slicing
•	Add efficient move behavior

---

## PART C: SMART POINTERS AND OWNERSHIP

---

### MODULE S1: Ownership Models

**What You Learn**

•	Value ownership
•	Owning pointers
•	Non-owning pointers
•	Borrowed references
•	Nullable access
•	Exclusive ownership
•	Shared ownership
•	Weak observation
•	Ownership transfer
•	Ownership graphs
•	Lifetime contracts
•	When no pointer is required
**Practice**

Identify ownership for:
•	Application
•	Logger
•	Configuration
•	Task manager
•	Worker
•	Task
•	Callback
**Homework**

Draw the ownership graph for your multithreaded task-processing system.
Document:
•	Creator
•	Owner
•	Observer
•	Destroyer
•	Transfer rules
•	Shared lifetime

---

### MODULE S2: std::unique_ptr

**What You Learn**

•	Exclusive ownership
•	std::unique_ptr
•	std::make_unique
•	Empty state
•	Automatic destruction
•	get()
•	reset()
•	release()
•	swap()
•	Moving ownership
•	Passing ownership
•	Returning ownership
•	Borrowing the managed object
**Practice**

•	Create objects using make_unique
•	Transfer ownership between functions
•	Return ownership from a factory
•	Reset and swap owners
**Homework**

**Build a directory tree:**

Directory
  ├── File
  ├── File
  └── Directory
•	Parent exclusively owns children
•	Transfer subdirectories
•	Remove children safely
•	Verify recursive cleanup

---

### MODULE S3: unique_ptr with Polymorphism

**What You Learn**

•	unique_ptr<Derived>
•	unique_ptr<Base>
•	Derived-to-base conversion
•	Virtual destruction
•	Heterogeneous collections
•	Factory functions
•	Polymorphic clone
•	Move-only polymorphic objects
**Practice**

Store multiple shapes in:
std::vector<std::unique_ptr<Shape>>
**Homework**

Create a command framework:
Command
  ├── OpenCommand
  ├── SaveCommand
  ├── PrintCommand
  └── CompositeCommand
•	Use exclusive ownership
•	Support polymorphic execution
•	Support deep clone
•	Avoid raw owning pointers

---

### MODULE S4: Custom Deleters and C Resources

**What You Learn**

•	Default deleter
•	Custom deleter
•	Lambda deleter
•	Function-object deleter
•	Function-pointer deleter
•	unique_ptr<T[]>
•	Handling FILE*
•	Handling sockets
•	Handling library handles
•	Matching allocation and deallocation APIs
**Practice**

**Wrap:**

•	FILE*
•	Mock socket handle
•	Mock database handle
**Homework**

Create move-only RAII wrappers for:
•	C file handle
•	Database connection
•	Library resource
No manual cleanup should be required in client code.

---

### MODULE S5: Smart Pointers in Function Interfaces

**What You Learn**

•	Required borrow using references
•	Optional borrow using raw pointers
•	Ownership transfer using unique_ptr
•	Returning ownership
•	Shared ownership parameters
•	Weak observation
•	Reseating a smart pointer
•	Avoiding unnecessary smart-pointer parameters
•	Documenting lifetime requirements
**Practice**

Design functions for:
•	Required read-only access
•	Required mutable access
•	Optional access
•	Ownership transfer
•	Ownership return
•	Shared ownership
**Homework**

Design ownership-aware APIs for:
•	TaskManager
•	TaskQueue
•	Worker
•	Task
•	Logger
•	Configuration

---

### MODULE S6: std::shared_ptr

**What You Learn**

•	Shared ownership
•	std::make_shared
•	Reference counting
•	Control block
•	Copying and moving shared owners
•	Object destruction
•	Control-block destruction
•	reset()
•	use_count()
•	Shared ownership cost
•	Shared lifetime versus thread safety
•	When not to use shared_ptr
**Practice**

•	Share a configuration between services
•	Copy and reset owners
•	Observe final destruction
•	Convert unique_ptr to shared_ptr
**Homework**

**Build a shared-document system:**

•	Multiple sessions own one document
•	Sessions end independently
•	Document survives while an owner exists
•	Document is destroyed after the last owner
•	Synchronize mutable document data separately

---

### MODULE S7: std::weak_ptr

**What You Learn**

•	Non-owning shared-lifetime observation
•	weak_ptr
•	lock()
•	expired()
•	Ownership cycles
•	Breaking cycles
•	Parent-child relationships
•	Observer relationships
•	Publisher-subscriber relationships
•	Safe callback lifetimes
**Practice**

•	Create a shared_ptr ownership cycle
•	Observe missing destruction
•	Replace one ownership direction with weak_ptr
•	Verify cleanup
**Homework**

**Build a publisher-subscriber system:**

•	Subscribers are independently owned
•	Publisher stores weak subscribers
•	Expired subscribers are removed
•	Publisher does not extend subscriber lifetime

---

### MODULE S8: enable_shared_from_this

**What You Learn**

•	Problem with shared_ptr(this)
•	Multiple control blocks
•	std::enable_shared_from_this
•	shared_from_this()
•	weak_from_this()
•	Factory construction
•	Callback registration
•	Avoiding callback cycles
**Practice**

•	Create a shared-owned Session
•	Obtain shared ownership from inside the object
•	Register a weak callback
**Homework**

Create a connection manager:
•	Connections use shared ownership
•	Callbacks safely access connections
•	Manager does not create ownership cycles
•	Connections are destroyed correctly

---

### MODULE S9: PImpl with unique_ptr

**What You Learn**

•	Pointer to Implementation
•	Forward declarations
•	Incomplete types
•	unique_ptr<Impl>
•	Out-of-line destructor
•	Hidden implementation
•	Reduced header dependencies
•	PImpl copy and move policy
•	Public-library interface preparation
**Practice**

Create a NetworkClient using PImpl.
**Homework**

Create a DatabaseClient:
•	Small public header
•	Hidden implementation
•	Move support
•	Explicit copy policy
•	Out-of-line destructor

---

### MODULE S10: Smart Pointers and Multithreading

**What You Learn**

•	Moving unique_ptr into threads
•	Task ownership transfer
•	Sharing objects across threads
•	shared_ptr<const T>
•	Lifetime safety versus thread safety
•	Capturing smart pointers in lambdas
•	Weak callbacks
•	Raw this capture risks
•	Callback ownership cycles
•	Shutdown lifetime management
**Practice**

•	Move unique_ptr<Task> into a worker
•	Share immutable configuration
•	Access a service through weak_ptr
•	Create and remove a callback cycle
**Homework**

Upgrade your thread pool:
•	Queue owns unique_ptr<Task>
•	Ownership moves from submitter to queue to worker
•	Configuration is shared and immutable
•	Callbacks use weak ownership
•	Shutdown causes no use-after-free
•	No ownership cycles

---

### MODULE S11: Smart-Pointer Mistakes and Debugging

**What You Learn**

•	Using shared_ptr by default
•	Creating multiple owners from one raw pointer
•	Deleting get()
•	Misusing release()
•	Dereferencing moved-from pointers
•	Ownership cycles
•	shared_ptr(this)
•	Missing virtual destructor
•	Callback cycles
•	Assuming pointee thread safety
•	AddressSanitizer
•	LeakSanitizer
•	UndefinedBehaviorSanitizer
•	ThreadSanitizer
**Practice**

Create and fix:
•	Double deletion
•	Use-after-free
•	Ownership cycle
•	Moved-from dereference
•	Missing virtual destructor
•	Raw this callback failure
**Homework**

Create ten broken ownership programs.
For every program:
•	Identify the bug
•	Run the relevant sanitizer
•	Correct the ownership design
•	Verify clean execution

---

## PART D: PROJECTS

---

### Beginner Projects

1.	Bank-account class system
2.	Employee-management model
3.	Shape hierarchy
4.	Deep-copyable dynamic buffer
5.	Move-only file wrapper
6.	Scope timer
7.	Transaction guard

---

### Intermediate Projects

1.	Polymorphic notification framework
2.	Command-processing framework
3.	Directory tree using unique_ptr
4.	Publisher-subscriber system using weak_ptr
5.	Shared-document system
6.	RAII resource-wrapper library

---

### Advanced Projects

1.	Ownership-safe thread pool
2.	Polymorphic document object model
3.	PImpl-based database client library
4.	Mini service framework
5.	Connection manager with weak callbacks

---

### Major Project: Production-Style Task Processing Framework

**Requirements**

•	Abstract Task interface
•	Multiple concrete task types
•	unique_ptr<Task> ownership
•	Thread-safe task queue
•	Worker pool
•	Shared immutable configuration
•	Weak completion callbacks
•	RAII-based worker shutdown
•	No raw owning pointers
•	No ownership cycles
•	Copy/move policy documented for every class
•	AddressSanitizer-clean execution
•	ThreadSanitizer-clean shared-state access

---

## PART E: INTERVIEW AND EXPERT MASTERCLASS

---

### MODULE E1: OOP Interview Topics

**What You Learn**

•	Encapsulation versus abstraction
•	Composition versus inheritance
•	Overloading versus overriding versus hiding
•	Object slicing
•	Virtual destructors
•	Abstract classes and interfaces
•	Dynamic dispatch
•	Virtual-table concept
•	Construction and destruction order
•	Diamond inheritance
•	SOLID principles
•	Value semantics versus identity semantics
**Homework**

•	Explain every topic using one code example
•	Refactor an inheritance-heavy design using composition

---

### MODULE E2: Copy and Move Interview Topics

**What You Learn**

•	Copy constructor versus copy assignment
•	Shallow versus deep copy
•	Rule of Three
•	Rule of Five
•	Rule of Zero
•	Lvalue versus rvalue
•	std::move
•	Moved-from states
•	noexcept
•	Copy elision
•	Copy-and-swap
•	Move-only class design
•	Deleted special members
**Homework**

**Create:**

•	One Rule-of-Zero class
•	One deep-copyable class
•	One move-only class
•	One immovable class
•	One polymorphically cloneable class

---

### MODULE E3: RAII Interview Topics

**What You Learn**

•	RAII
•	Deterministic destruction
•	Stack unwinding
•	Constructor failure
•	Non-throwing destructors
•	Exception guarantees
•	RAII for locks
•	RAII for files
•	RAII for threads
•	RAII for transactions
•	Multi-resource cleanup
**Homework**

Acquire these resources in one operation:
•	File
•	Buffer
•	Mutex
•	Database transaction
Cause failure after each acquisition stage and verify automatic cleanup.

---

### MODULE E4: Smart-Pointer Interview Topics

**What You Learn**

•	unique_ptr versus shared_ptr
•	shared_ptr control block
•	weak_ptr
•	Ownership cycles
•	make_unique
•	make_shared
•	Smart-pointer function parameters
•	enable_shared_from_this
•	Custom deleters
•	Polymorphic ownership
•	PImpl
•	Smart-pointer thread safety
•	Lifetime safety versus data-race safety
**Homework**

Take your final task-processing project and document:
•	Owner of every object
•	Observer of every object
•	Destruction order
•	Copy/move policy
•	Thread-access policy
•	Cycle-prevention strategy
•	Justification for every shared_ptr

---

