# MODULE 10: Practical OOP Design Principles

> **Goal:** Design C++ classes that are understandable, maintainable, testable, and easier to extend.

These principles are design guidelines, not rigid laws. Use them when they improve the design; avoid adding unnecessary classes or abstractions.

---

## 1. Single Responsibility Principle (SRP)

**Definition:** A class should have one clear responsibility — one main reason to change.

A responsibility is a related area of work, not necessarily one method. Several methods can belong together when they all support the same purpose.

**Problem:** A `FileProcessor` class reads files, parses data, validates it, processes it, writes output, and logs messages. These are separate reasons the class may need to change.

**Better design:** Divide the work into focused classes:

- `FileReader` — reads file content.
- `Parser` — converts raw content into structured data.
- `Validator` — checks whether the data is valid.
- `Processor` — processes valid data.
- `OutputWriter` — writes the result.
- `Logger` — records messages.

```mermaid
classDiagram
    class FileReader {
      +readFile()
    }
    class Parser {
      +parse()
    }
    class Validator {
      +validate()
    }
    class Processor {
      +process()
    }
    class OutputWriter {
      +writeOutput()
    }
    class Logger {
      +log()
    }
```

### C++ example: separate reading from logging

```cpp
#include <iostream>
#include <string>

class FileReader {
public:
    std::string readFile() {
        return "File content";
    }
};

class Logger {
public:
    void log(const std::string& message) {
        std::cout << "Log: " << message << '\n';
    }
};

int main() {
    FileReader reader;
    Logger logger;

    const std::string content = reader.readFile();
    logger.log("File was read successfully");
    std::cout << content << '\n';
}
```

`FileReader` reads data; `Logger` records messages. A change to logging does not require changing the file-reading class.

**Remember:** One responsibility does not mean one method. Keep closely related methods together.

---

## 2. Open/Closed Principle (OCP)

**Definition:** Software entities should be open for extension but closed for modification.

In practical terms, it should be possible to add a new variation without repeatedly changing stable existing code.

**Problem:** A payment processor contains a growing `if/else` or `switch` statement for every payment type. Every new payment option requires editing the processor.

**Better design:** Define an abstraction and let each payment method implement it.

```mermaid
classDiagram
    class PaymentMethod {
      <<interface>>
      +pay(amount)*
    }
    class CardPayment {
      +pay(amount)
    }
    class UpiPayment {
      +pay(amount)
    }
    class BankTransfer {
      +pay(amount)
    }
    PaymentMethod <|.. CardPayment
    PaymentMethod <|.. UpiPayment
    PaymentMethod <|.. BankTransfer
```

`PaymentProcessor` can work with a `PaymentMethod&`. A new payment implementation can then be added without changing the processor.

### C++ example: add payment types through an abstraction

```cpp
#include <iostream>

class PaymentMethod {
public:
    virtual void pay(double amount) = 0;
    virtual ~PaymentMethod() = default;
};

class CardPayment : public PaymentMethod {
public:
    void pay(double amount) override {
        std::cout << "Card payment: " << amount << '\n';
    }
};

class BankTransfer : public PaymentMethod {
public:
    void pay(double amount) override {
        std::cout << "Bank transfer: " << amount << '\n';
    }
};

void processPayment(PaymentMethod& method, double amount) {
    method.pay(amount);
}

int main() {
    CardPayment card;
    BankTransfer bank;

    processPayment(card, 500.0);
    processPayment(bank, 750.0);
}
```

To add `UpiPayment`, create another class that implements `PaymentMethod`. The `processPayment()` function does not need a new `if` branch.

**Remember:** OCP does not mean never modify code. It means design likely extension points so new variations do not force widespread changes. Inheritance is one option, not the only option.

---

## 3. Liskov Substitution Principle (LSP)

**Definition:** An object of a derived class should be usable wherever an object of its base class is expected, without breaking the program's expected behavior.

**Simple meaning:** A child class must be a safe replacement for its parent.

For example, if a base class promises that every object can fly, a penguin should not derive from that flying-bird class. Separate general bird behavior from flying ability.

```mermaid
classDiagram
    class Bird {
      +eat()
    }
    class FlyingBird {
      <<abstract>>
      +fly()*
    }
    class Sparrow {
      +fly()
    }
    class Eagle {
      +fly()
    }
    Bird <|-- FlyingBird
    FlyingBird <|-- Sparrow
    FlyingBird <|-- Eagle
```

Here, `Bird` contains behavior common to birds. Only birds that can fly belong to `FlyingBird`.

### C++ example: only flying birds expose `fly()`

```cpp
#include <iostream>

class Bird {
public:
    virtual void eat() {
        std::cout << "Bird is eating\n";
    }
    virtual ~Bird() = default;
};

class FlyingBird : public Bird {
public:
    virtual void fly() = 0;
};

class Sparrow : public FlyingBird {
public:
    void fly() override {
        std::cout << "Sparrow is flying\n";
    }
};

class Penguin : public Bird {
    // A penguin is a Bird, but it is not a FlyingBird.
};

void feedBird(Bird& bird) {
    bird.eat();
}

int main() {
    Sparrow sparrow;
    Penguin penguin;

    feedBird(sparrow);
    feedBird(penguin);
    sparrow.fly();
}
```

Both `Sparrow` and `Penguin` can safely be used wherever a `Bird&` is expected. Only `Sparrow` is given the flying capability.

**Remember:** Successful compilation does not prove LSP. A derived class must also honor the behavior promised by its base class.

---

## 4. Interface Segregation Principle (ISP)

**Definition:** A class should not be forced to implement or depend on methods it does not need.

**Problem:** A large `Machine` interface contains `print()`, `scan()`, and `fax()`. A basic printer is forced to provide scan and fax operations it does not support.

**Better design:** Split the large interface into smaller, focused interfaces.

```mermaid
classDiagram
    class IPrinter {
      <<interface>>
      +print()*
    }
    class IScanner {
      <<interface>>
      +scan()*
    }
    class IFax {
      <<interface>>
      +fax()*
    }
    class SimplePrinter
    class AllInOnePrinter
    IPrinter <|.. SimplePrinter
    IPrinter <|.. AllInOnePrinter
    IScanner <|.. AllInOnePrinter
    IFax <|.. AllInOnePrinter
```

A simple printer implements only `IPrinter`. An all-in-one printer implements the capabilities it actually supports.

### C++ example: implement only supported capabilities

```cpp
#include <iostream>

class IPrinter {
public:
    virtual void print() = 0;
    virtual ~IPrinter() = default;
};

class IScanner {
public:
    virtual void scan() = 0;
    virtual ~IScanner() = default;
};

class SimplePrinter : public IPrinter {
public:
    void print() override {
        std::cout << "Printing\n";
    }
};

class AllInOne : public IPrinter, public IScanner {
public:
    void print() override { std::cout << "Printing\n"; }
    void scan() override  { std::cout << "Scanning\n"; }
};
```

`SimplePrinter` is not forced to implement `scan()`. `AllInOne` implements both capabilities because it supports both.

**Remember:** An interface describes what an object can do; a concrete class provides how it does it. An interface may contain several closely related methods.

---

## 5. Dependency Inversion Principle (DIP)

**Definition:**

- High-level modules should not depend directly on low-level modules. Both should depend on abstractions.
- Abstractions should not depend on implementation details. Details should depend on abstractions.

A **high-level module** contains important application logic. A **low-level module** provides a technical detail, such as sending an email or saving data to a database.

**Problem:** `NotificationService` directly creates and depends on a concrete `EmailSender`.

**Better design:** Make the service depend on an abstraction such as `IMessageSender`. Email and SMS classes implement that abstraction.

```mermaid
classDiagram
    class IMessageSender {
      <<interface>>
      +send()*
    }
    class EmailSender {
      +send()
    }
    class SMSSender {
      +send()
    }
    class NotificationService {
      -IMessageSender sender
      +notify()
    }
    IMessageSender <|.. EmailSender
    IMessageSender <|.. SMSSender
    NotificationService --> IMessageSender
```

### C++ example: high-level service depends on an interface

```cpp
#include <iostream>

class IMessageSender {
public:
    virtual void send(const char* message) = 0;
    virtual ~IMessageSender() = default;
};

class EmailSender : public IMessageSender {
public:
    void send(const char* message) override {
        std::cout << "Email: " << message << '\n';
    }
};

class NotificationService {
public:
    void notify(IMessageSender& sender) {
        sender.send("Your order is ready");
    }
};

int main() {
    EmailSender email;
    NotificationService service;
    service.notify(email);
}
```

`NotificationService` knows the `IMessageSender` abstraction, not the concrete email implementation. An SMS sender could also implement the same interface.

**Remember:** Depend on an abstraction rather than a specific implementation. DIP is a design principle; dependency injection is one technique that can help apply it.

---

## 6. Composition Over Inheritance

**Definition:** Prefer building a class by containing objects of other classes when the relationship is **HAS-A**, rather than using inheritance just to reuse code.

- **Inheritance** represents an IS-A relationship.
- **Composition** represents a HAS-A relationship.

**Incorrect:** `Car` inherits from `Engine`. A car is not an engine.

**Better:** A car contains an engine and uses it.

```mermaid
classDiagram
    class Car {
      -Engine m_engine
      +start()
    }
    class Engine {
      +start()
    }
    Car *-- Engine : has an
```

### C++ example: a car contains an engine

```cpp
#include <iostream>

class Engine {
public:
    void start() {
        std::cout << "Engine started\n";
    }
};

class Car {
private:
    Engine m_engine;

public:
    void start() {
        m_engine.start();
    }
};
```

Composition can also use an interface reference or pointer when the component should be replaceable.

**Remember:** Use inheritance for a genuine IS-A relationship and composition for HAS-A. Inheritance is not bad; unnecessary or incorrect inheritance is the problem.

---

## 7. Dependency Injection (DI)

**Definition:** Dependency injection means supplying an object with the dependencies it needs from outside, instead of making it create those dependencies internally.

A **dependency** is another object a class needs to perform its work.

**Without DI:** `Car` creates its own concrete engine inside the class.

**With DI:** The caller creates an engine and supplies it to `Car`.

```mermaid
classDiagram
    class IEngine {
      <<interface>>
      +start()*
    }
    class PetrolEngine
    class ElectricEngine
    class Car {
      -IEngine& m_engine
      +Car(IEngine&)
      +drive()
    }
    IEngine <|.. PetrolEngine
    IEngine <|.. ElectricEngine
    Car --> IEngine : receives
```

### C++ example: constructor injection

```cpp
#include <iostream>

class IEngine {
public:
    virtual void start() = 0;
    virtual ~IEngine() = default;
};

class PetrolEngine : public IEngine {
public:
    void start() override {
        std::cout << "Petrol engine started\n";
    }
};

class ElectricEngine : public IEngine {
public:
    void start() override {
        std::cout << "Electric engine started\n";
    }
};

class Car {
private:
    IEngine& m_engine;

public:
    explicit Car(IEngine& engine) : m_engine(engine) {}

    void drive() {
        m_engine.start();
        std::cout << "Car is moving\n";
    }
};

int main() {
    ElectricEngine engine;
    Car car(engine); // Dependency is supplied from outside.
    car.drive();
}
```

The caller chooses and creates the engine. `Car` receives it through its constructor instead of creating a particular engine itself. The engine object must outlive the `Car` because the car stores a reference.

### Common forms of dependency injection

- **Constructor injection:** Pass a dependency through the constructor. Usually best for mandatory dependencies.
- **Setter injection:** Supply or replace a dependency through a setter. Useful for optional dependencies.
- **Method injection:** Pass a dependency to the particular method that needs it.

**Important:** DI is optional, not compulsory in every class. Use it when it improves flexibility, testing, or separation. With reference injection, the supplied object must outlive the object that stores the reference.

### DIP vs DI

| DIP | DI |
|---|---|
| A design principle | A technique |
| Says to depend on abstractions | Supplies dependencies from outside |
| Guides how dependencies are structured | Describes how dependencies are provided |

DI can be used without DIP — for example, by injecting a concrete class. Combining DI with an interface is a common way to support DIP.

---

## 8. High Cohesion

**Definition:** High cohesion means the methods and data inside a class are closely related to one clear purpose.

**Low cohesion example:** An `Employee` class calculates salaries, sends emails, generates reports, and connects to a database.

**Higher cohesion design:**

- `Employee` — employee information and behavior.
- `SalaryCalculator` — salary calculations.
- `EmailService` — sends emails.
- `ReportGenerator` — creates reports.
- `DatabaseConnection` — manages database connectivity.

A `FileReader` with `openFile()`, `readFile()`, and `closeFile()` has high cohesion because all three methods support file reading.

### C++ example: keep shopping-cart work together

```cpp
#include <iostream>
#include <vector>

class ShoppingCart {
private:
    std::vector<double> m_prices;

public:
    void addItem(double price) {
        m_prices.push_back(price);
    }

    double calculateTotal() const {
        double total = 0.0;
        for (double price : m_prices) {
            total += price;
        }
        return total;
    }

    void showTotal() const {
        std::cout << "Cart total: " << calculateTotal() << '\n';
    }
};
```

Adding items and calculating the cart total are closely related shopping-cart responsibilities, so they fit naturally in the same class.

**Remember:** High cohesion is about how well the contents of one class belong together.

---

## 9. Low Coupling

**Definition:** Low coupling means classes have as few unnecessary dependencies on one another as practical.

**High coupling example:** `UserService` directly creates and uses a specific `MySQLDatabase`. Replacing MySQL with another database may require changing `UserService`.

**Lower coupling design:** `UserService` depends on an `IDatabase` abstraction. `MySQLDatabase` and `MongoDBDatabase` provide implementations.

```mermaid
classDiagram
    class IDatabase {
      <<interface>>
      +connect()*
      +save()*
    }
    class MySQLDatabase
    class MongoDBDatabase
    class UserService {
      -IDatabase& m_database
      +saveUser()
    }
    IDatabase <|.. MySQLDatabase
    IDatabase <|.. MongoDBDatabase
    UserService --> IDatabase
```

### C++ example: service uses a database abstraction

```cpp
#include <iostream>

class IDatabase {
public:
    virtual void saveUser() = 0;
    virtual ~IDatabase() = default;
};

class MySQLDatabase : public IDatabase {
public:
    void saveUser() override {
        std::cout << "User saved in MySQL\n";
    }
};

class UserService {
private:
    IDatabase& m_database;

public:
    explicit UserService(IDatabase& database)
        : m_database(database) {}

    void registerUser() {
        m_database.saveUser();
    }
};

int main() {
    MySQLDatabase database;
    UserService service(database);
    service.registerUser();
}
```

`UserService` does not need to know which database class is being used. This reduces its dependency on a particular implementation.

**Remember:**

- High cohesion concerns the relationships **inside** a class.
- Low coupling concerns dependencies **between** classes.

---

## 10. Avoiding God Classes

**Definition:** A God Class is a class that takes on too many unrelated responsibilities or controls too much of an application.

For example, an `OnlineShoppingSystem` that manages products, cart items, discounts, payments, refunds, notifications, database operations, and invoices is likely doing too much.

**Better separation:**

```mermaid
classDiagram
    class CartManager {
      +addProduct()
      +removeProduct()
    }
    class PricingService {
      +calculatePrice()
      +applyDiscount()
    }
    class PaymentProcessor {
      +processPayment()
      +refund()
    }
    class NotificationService {
      +sendNotification()
    }
    class OrderRepository {
      +saveOrder()
    }
    class InvoiceGenerator {
      +generateInvoice()
    }
```

A large class is not automatically a God Class. The issue is having too many unrelated responsibilities, not simply having many lines or methods.

### C++ example: split shopping responsibilities

```cpp
#include <iostream>

class CartManager {
public:
    void addProduct() {
        std::cout << "Product added to cart\n";
    }
};

class PricingService {
public:
    double calculateTotal(double price, double discount) const {
        return price - discount;
    }
};

class PaymentProcessor {
public:
    void processPayment(double amount) {
        std::cout << "Processing payment: " << amount << '\n';
    }
};

class NotificationService {
public:
    void sendConfirmation() {
        std::cout << "Order confirmation sent\n";
    }
};
```

Instead of one `OnlineShoppingSystem` doing everything, each class owns one focused part of the shopping workflow.

**Remember:** Give each class a focused purpose and let the classes collaborate.

---

## 11. Avoiding Deep Inheritance

**Definition:** Deep inheritance means creating too many levels in a parent-child class hierarchy.

Example:

```mermaid
classDiagram
    Animal <|-- Mammal
    Mammal <|-- Dog
    Dog <|-- Labrador
    Labrador <|-- GoldenLabrador
```

Deep hierarchies can make behavior harder to trace, increase dependencies, and make changes more difficult to reason about.

**Prefer:** Keep inheritance hierarchies as simple as practical. Use composition when the relationship is HAS-A.

Examples:

- `Car IS-A Vehicle` → inheritance.
- `Car HAS-A Engine` → composition.
- `Developer HAS-A Laptop` → composition.

### C++ example: keep inheritance shallow and compose other parts

```cpp
#include <iostream>

class Engine {
public:
    void start() {
        std::cout << "Engine started\n";
    }
};

class Vehicle {
public:
    virtual void move() {
        std::cout << "Vehicle is moving\n";
    }
    virtual ~Vehicle() = default;
};

class Car : public Vehicle {
private:
    Engine m_engine; // Car HAS-A Engine.

public:
    void start() {
        m_engine.start();
    }

    void move() override {
        std::cout << "Car is moving\n";
    }
};

int main() {
    Car car;
    car.start();
    car.move();
}
```

`Car` directly derives from `Vehicle`; it does not need a long chain of intermediate classes. Its engine is provided through composition, not inheritance.

**Remember:** Do not eliminate inheritance. Use it when the IS-A relationship and behavioral contract are valid; avoid unnecessary levels.

---

# Quick Revision

| Principle | Simple meaning |
|---|---|
| SRP | One clear responsibility per class |
| OCP | Add new behavior without repeatedly changing stable code |
| LSP | A derived object safely replaces its base object |
| ISP | Do not force classes to depend on methods they do not use |
| DIP | Depend on abstractions, not implementation details |
| Composition over Inheritance | Prefer HAS-A composition over incorrect IS-A inheritance |
| DI | Supply dependencies from outside |
| High Cohesion | Keep related work together inside a class |
| Low Coupling | Reduce unnecessary dependencies between classes |
| Avoid God Classes | Do not put too many unrelated responsibilities in one class |
| Avoid Deep Inheritance | Keep inheritance hierarchies understandable and shallow |

## How the principles work together

These ideas reinforce one another:

- SRP and high cohesion help keep each class focused.
- Low coupling helps classes remain independent.
- DIP and DI help separate business logic from implementation details.
- OCP helps new behavior be added with fewer changes to stable code.
- LSP and ISP help keep inheritance and interfaces safe and practical.
- Composition helps assemble behavior without unnecessary inheritance.
- Avoiding God Classes and deep inheritance keeps the overall design understandable.

```mermaid
flowchart TD
    A[Clear class responsibilities] --> B[High Cohesion]
    B --> C[Reduced unnecessary dependencies]
    C --> D[Low Coupling]
    D --> E[Depend on abstractions: DIP]
    E --> F[Inject dependencies: DI]
    F --> G[Flexible and maintainable design]
    H[Use valid inheritance and focused interfaces] --> G
    I[Prefer composition where appropriate] --> G
```

---

## Final Takeaway

Good object-oriented design is not about creating the maximum number of classes or applying every principle everywhere.

It is about:

1. Giving each class a clear purpose.
2. Keeping related behavior together.
3. Reducing unnecessary dependencies.
4. Depending on abstractions when flexibility is needed.
5. Choosing inheritance and composition based on the actual relationship.
6. Making future changes easier without making today's design unnecessarily complicated.

**Module 10 complete — Practical OOP Design Principles.**
