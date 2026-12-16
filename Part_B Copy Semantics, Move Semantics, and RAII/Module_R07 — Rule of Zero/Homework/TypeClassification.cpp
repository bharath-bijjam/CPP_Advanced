#include <cstdio>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// ============================================================
// MODULE R7: Classifying types
//
// IMPORTANT:
// "Rule of Zero" is a design principle, not a separate category
// from copyable / move-only / immovable.
// A Rule of Zero class can be copyable, move-only, or immovable
// depending on the special-member behavior of its member types.
// ============================================================

// ------------------------------------------------------------
// 1. Customer
// Classification: Copyable + movable; follows Rule of Zero.
// std::string and std::vector manage their own resources.
// ------------------------------------------------------------
class Customer
{
private:
    std::string m_name;
    std::vector<std::string> m_addresses;

public:
    Customer(std::string p_name, std::vector<std::string> p_addresses)
        : m_name(std::move(p_name)),
          m_addresses(std::move(p_addresses))
    {
    }

    void display() const
    {
        std::cout << "Customer: " << m_name << '\n';
        for (const std::string& address : m_addresses)
        {
            std::cout << "  Address: " << address << '\n';
        }
    }
};

// ------------------------------------------------------------
// 2. Configuration
// Classification: Copyable + movable; follows Rule of Zero.
// std::map and std::string handle memory automatically.
// ------------------------------------------------------------
class Configuration
{
private:
    std::map<std::string, std::string> m_values;

public:
    void set(std::string p_key, std::string p_value)
    {
        m_values[std::move(p_key)] = std::move(p_value);
    }

    void display() const
    {
        std::cout << "Configuration:\n";
        for (const auto& entry : m_values)
        {
            std::cout << "  " << entry.first << " = " << entry.second << '\n';
        }
    }
};

// ------------------------------------------------------------
// 3. FileHandle
// Classification: Move-only; the class itself follows Rule of Zero.
// std::unique_ptr owns the FILE* and closes it with FileCloser.
// unique_ptr cannot be copied, but can be moved.
// ------------------------------------------------------------
struct FileCloser
{
    void operator()(std::FILE* p_file) const noexcept
    {
        if (p_file != nullptr)
        {
            std::fclose(p_file);
        }
    }
};

class FileHandle
{
private:
    std::unique_ptr<std::FILE, FileCloser> m_file;

public:
    explicit FileHandle(const char* p_fileName)
        : m_file(std::fopen(p_fileName, "w"))
    {
        if (m_file)
        {
            std::cout << "Opened file: " << p_fileName << '\n';
        }
        else
        {
            std::cout << "Could not open file: " << p_fileName << '\n';
        }
    }

    bool isOpen() const noexcept
    {
        return static_cast<bool>(m_file);
    }

    void write(const std::string& p_text)
    {
        if (m_file)
        {
            std::fputs(p_text.c_str(), m_file.get());
            std::fputc('\n', m_file.get());
        }
    }

    // No destructor, copy operations, or move operations are written.
    // unique_ptr supplies the required ownership behavior.
};

// ------------------------------------------------------------
// 4. MutexWrapper
// Classification: Immovable; follows Rule of Zero.
// std::mutex is neither copyable nor movable. Therefore the
// compiler-generated copy/move operations for this wrapper are
// unavailable as well.
// ------------------------------------------------------------
class MutexWrapper
{
private:
    std::mutex m_mutex;

public:
    void doWork()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        std::cout << "MutexWrapper: protected work is running.\n";
    }
};

// ------------------------------------------------------------
// 5. NetworkConnection
// Classification: Move-only; follows Rule of Zero.
// This is an educational connection simulation, not a real socket.
// unique_ptr represents exclusive ownership of the connection state.
// ------------------------------------------------------------
struct ConnectionState
{
    explicit ConnectionState(std::string p_host)
        : host(std::move(p_host))
    {
        std::cout << "Connected to " << host << '\n';
    }

    ~ConnectionState()
    {
        std::cout << "Disconnected from " << host << '\n';
    }

    std::string host;
};

class NetworkConnection
{
private:
    std::unique_ptr<ConnectionState> m_connection;

public:
    explicit NetworkConnection(std::string p_host)
        : m_connection(std::make_unique<ConnectionState>(std::move(p_host)))
    {
    }

    bool isConnected() const noexcept
    {
        return static_cast<bool>(m_connection);
    }

    void send(const std::string& p_message) const
    {
        if (m_connection)
        {
            std::cout << "Sending to " << m_connection->host
                      << ": " << p_message << '\n';
        }
        else
        {
            std::cout << "No active connection.\n";
        }
    }
};

// ------------------------------------------------------------
// 6. Message
// Classification: Copyable + movable; follows Rule of Zero.
// std::string and std::vector manage their own resources.
// ------------------------------------------------------------
class Message
{
private:
    std::string m_sender;
    std::string m_text;
    std::vector<int> m_attachmentIds;

public:
    Message(std::string p_sender,
            std::string p_text,
            std::vector<int> p_attachmentIds = {})
        : m_sender(std::move(p_sender)),
          m_text(std::move(p_text)),
          m_attachmentIds(std::move(p_attachmentIds))
    {
    }

    void display() const
    {
        std::cout << "Message from " << m_sender << ": " << m_text << '\n';
        std::cout << "Attachment IDs: ";
        if (m_attachmentIds.empty())
        {
            std::cout << "none";
        }
        else
        {
            for (int id : m_attachmentIds)
            {
                std::cout << id << ' ';
            }
        }
        std::cout << '\n';
    }
};

// ------------------------------------------------------------
// 7. Logger
// Classification: Move-only + Rule of Zero.
// std::ofstream is movable but not copyable. It manages the file
// resource itself, so Logger does not need custom special members.
// ------------------------------------------------------------
class Logger
{
private:
    std::ofstream m_output;

public:
    explicit Logger(const std::string& p_fileName)
        : m_output(p_fileName)
    {
        if (!m_output)
        {
            std::cerr << "Could not open log file: " << p_fileName << '\n';
        }
    }

    void log(const std::string& p_message)
    {
        if (m_output)
        {
            m_output << p_message << '\n';
        }
    }

    // No manually written destructor/copy/move operations.
};

// ------------------------------------------------------------
// 8. DatabaseTransaction
// Classification: Move-only (custom RAII type; not Rule of Zero).
// A transaction must not be copied because that could create two
// objects that both believe they own the same transaction.
// This is a small simulation: destruction rolls back if not committed.
// ------------------------------------------------------------
class DatabaseTransaction
{
private:
    int m_transactionId;
    bool m_active;

    void rollback() noexcept
    {
        if (m_active)
        {
            std::cout << "Rolling back transaction " << m_transactionId << '\n';
            m_active = false;
        }
    }

public:
    explicit DatabaseTransaction(int p_id)
        : m_transactionId(p_id),
          m_active(true)
    {
        std::cout << "Transaction " << m_transactionId << " started.\n";
    }

    // A transaction must have only one owner.
    DatabaseTransaction(const DatabaseTransaction&) = delete;
    DatabaseTransaction& operator=(const DatabaseTransaction&) = delete;

    // Transfer ownership to the destination transaction object.
    DatabaseTransaction(DatabaseTransaction&& other) noexcept
        : m_transactionId(other.m_transactionId),
          m_active(other.m_active)
    {
        other.m_active = false;
        std::cout << "Transaction ownership moved.\n";
    }

    DatabaseTransaction& operator=(DatabaseTransaction&& other) noexcept
    {
        if (this != &other)
        {
            rollback(); // Release/rollback anything already owned by *this.

            m_transactionId = other.m_transactionId;
            m_active = other.m_active;
            other.m_active = false;

            std::cout << "Transaction ownership move-assigned.\n";
        }
        return *this;
    }

    void commit() noexcept
    {
        if (m_active)
        {
            std::cout << "Committing transaction " << m_transactionId << '\n';
            m_active = false;
        }
    }

    ~DatabaseTransaction()
    {
        rollback();
    }
};

// ============================================================
// Compile-time classification checks
// These static_assert statements make the compiler verify our
// intended copy/move behavior.
// ============================================================
static_assert(std::is_copy_constructible<Customer>::value,
              "Customer should be copyable");
static_assert(std::is_move_constructible<Customer>::value,
              "Customer should be movable");

static_assert(std::is_copy_constructible<Configuration>::value,
              "Configuration should be copyable");
static_assert(std::is_move_constructible<Configuration>::value,
              "Configuration should be movable");

static_assert(!std::is_copy_constructible<FileHandle>::value,
              "FileHandle should not be copyable");
static_assert(std::is_move_constructible<FileHandle>::value,
              "FileHandle should be movable");

static_assert(!std::is_copy_constructible<MutexWrapper>::value,
              "MutexWrapper should not be copyable");
static_assert(!std::is_move_constructible<MutexWrapper>::value,
              "MutexWrapper should not be movable");

static_assert(!std::is_copy_constructible<NetworkConnection>::value,
              "NetworkConnection should not be copyable");
static_assert(std::is_move_constructible<NetworkConnection>::value,
              "NetworkConnection should be movable");

static_assert(std::is_copy_constructible<Message>::value,
              "Message should be copyable");
static_assert(std::is_move_constructible<Message>::value,
              "Message should be movable");

static_assert(!std::is_copy_constructible<Logger>::value,
              "Logger should not be copyable");
static_assert(std::is_move_constructible<Logger>::value,
              "Logger should be movable");

static_assert(!std::is_copy_constructible<DatabaseTransaction>::value,
              "DatabaseTransaction should not be copyable");
static_assert(std::is_move_constructible<DatabaseTransaction>::value,
              "DatabaseTransaction should be movable");

int main()
{
    std::cout << "========== MODULE R7: TYPE CLASSIFICATION ==========\n\n";

    std::cout << "CLASSIFICATION SUMMARY\n";
    std::cout << "1. Customer            : Copyable + movable; Rule of Zero\n";
    std::cout << "2. Configuration       : Copyable + movable; Rule of Zero\n";
    std::cout << "3. FileHandle           : Move-only; Rule of Zero via unique_ptr\n";
    std::cout << "4. MutexWrapper         : Immovable; Rule of Zero via std::mutex\n";
    std::cout << "5. NetworkConnection    : Move-only; Rule of Zero via unique_ptr\n";
    std::cout << "6. Message              : Copyable + movable; Rule of Zero\n";
    std::cout << "7. Logger               : Move-only; Rule of Zero via std::ofstream\n";
    std::cout << "8. DatabaseTransaction  : Move-only; custom RAII operations\n\n";

    std::cout << "--- 1. Customer: copying is allowed ---\n";
    Customer customer1("Ananya", {"Chennai", "Coimbatore"});
    Customer customer2 = customer1; // Compiler-generated deep value copy.
    customer2.display();

    std::cout << "\n--- 2. Configuration: copying is allowed ---\n";
    Configuration config1;
    config1.set("theme", "dark");
    config1.set("language", "English");
    Configuration config2 = config1;
    config2.display();

    std::cout << "\n--- 3. FileHandle: move-only ---\n";
    FileHandle file1("module_r7_file_handle_demo.txt");
    file1.write("This file is owned by file1 initially.");
    FileHandle file2 = std::move(file1);
    std::cout << "file1 open after move: " << std::boolalpha << file1.isOpen() << '\n';
    std::cout << "file2 open after move: " << file2.isOpen() << '\n';

    std::cout << "\n--- 4. MutexWrapper: immovable ---\n";
    MutexWrapper mutex;
    mutex.doWork();
    // These would fail to compile, as expected:
    // MutexWrapper anotherMutex = mutex;            // Copy is deleted.
    // MutexWrapper movedMutex = std::move(mutex);   // Move is deleted.

    std::cout << "\n--- 5. NetworkConnection: move-only ---\n";
    NetworkConnection connection1("example.com");
    NetworkConnection connection2 = std::move(connection1);
    connection2.send("Hello from Module R7");
    std::cout << "connection1 connected after move: "
              << connection1.isConnected() << '\n';

    std::cout << "\n--- 6. Message: copying is allowed ---\n";
    Message message1("Bharath", "Learning Rule of Zero", {101, 102});
    Message message2 = message1;
    message2.display();

    std::cout << "\n--- 7. Logger: move-only ---\n";
    Logger logger1("module_r7_logger_demo.txt");
    logger1.log("Logger created.");
    Logger logger2 = std::move(logger1);
    logger2.log("Logger ownership moved to logger2.");

    std::cout << "\n--- 8. DatabaseTransaction: move-only ---\n";
    DatabaseTransaction transaction1(5001);
    DatabaseTransaction transaction2 = std::move(transaction1);
    transaction2.commit(); // Prevents rollback when transaction2 is destroyed.

    std::cout << "\nAll compile-time classification checks passed.\n";
    std::cout << "=====================================================\n";

    return 0;
}
