
#include <iostream>
#include <utility>
#include <stdexcept>

class Database
{
public:

    void beginTransaction()
    {
        std::cout << "Transaction Started" << std::endl;
    }

    void commitTransaction()
    {
        std::cout << "Transaction Committed" << std::endl;
    }

    void rollbackTransaction()
    {
        std::cout << "Transaction Rolled Back" << std::endl;
    }
};


// ======================================
// TransactionGuard Class
// ======================================

class TransactionGuard
{
private:

    Database* m_database;
    bool m_isActive;

public:

    // Constructor
    TransactionGuard(Database& p_database)
        : m_database(&p_database),
          m_isActive(true)
    {
        m_database->beginTransaction();
    }


    // Destructor
    ~TransactionGuard() noexcept
    {
        if (m_isActive && m_database != nullptr)
        {
            m_database->rollbackTransaction();
        }
    }


    // Commit transaction
    void commit()
    {
        if (m_isActive && m_database != nullptr)
        {
            m_database->commitTransaction();
            m_isActive = false;
        }
    }


    // Prevent copying
    TransactionGuard(const TransactionGuard&) = delete;

    TransactionGuard& operator=(const TransactionGuard&) = delete;


    // Move Constructor
    TransactionGuard(TransactionGuard&& other) noexcept
        : m_database(other.m_database),
          m_isActive(other.m_isActive)
    {
        other.m_database = nullptr;
        other.m_isActive = false;

        std::cout << "Transaction Ownership Moved" << std::endl;
    }


    // Move Assignment Operator
    TransactionGuard& operator=(TransactionGuard&& other) noexcept
    {
        if (this != &other)
        {
            // Rollback current transaction if active
            if (m_isActive && m_database != nullptr)
            {
                m_database->rollbackTransaction();
            }

            // Transfer ownership
            m_database = other.m_database;
            m_isActive = other.m_isActive;

            // Make source inactive
            other.m_database = nullptr;
            other.m_isActive = false;

            std::cout << "Transaction Ownership Transferred" << std::endl;
        }

        return *this;
    }
};


// ======================================
// Test 1: Normal Commit
// ======================================

void testCommit(Database& db)
{
    std::cout << "\n--- Test 1: Normal Commit ---" << std::endl;

    TransactionGuard transaction(db);

    transaction.commit();
}


// ======================================
// Test 2: Automatic Rollback
// ======================================

void testRollback(Database& db)
{
    std::cout << "\n--- Test 2: Automatic Rollback ---" << std::endl;

    TransactionGuard transaction(db);

    // No commit.
    // Destructor automatically rolls back.
}


// ======================================
// Test 3: Early Return
// ======================================

void testEarlyReturn(Database& db)
{
    std::cout << "\n--- Test 3: Early Return ---" << std::endl;

    TransactionGuard transaction(db);

    std::cout << "Returning from function..." << std::endl;

    return;
}


// ======================================
// Test 4: Exception Handling
// ======================================

void testException(Database& db)
{
    std::cout << "\n--- Test 4: Exception Handling ---" << std::endl;

    try
    {
        TransactionGuard transaction(db);

        std::cout << "Performing database operation..." << std::endl;

        throw std::runtime_error("Database operation failed");
    }
    catch (const std::exception& e)
    {
        std::cout << "Exception Caught: " << e.what() << std::endl;
    }
}


// ======================================
// Test 5: Move Constructor
// ======================================

void testMoveConstructor(Database& db)
{
    std::cout << "\n--- Test 5: Move Constructor ---" << std::endl;

    TransactionGuard first(db);

    TransactionGuard second(std::move(first));

    // first is inactive.
    // second owns the transaction.
    // second's destructor rolls back.
}


// ======================================
// Test 6: Move Assignment
// ======================================

void testMoveAssignment(Database& db)
{
    std::cout << "\n--- Test 6: Move Assignment ---" << std::endl;

    TransactionGuard first(db);

    TransactionGuard second(db);

    // First, second's existing transaction is rolled back.
    // Then ownership from first is transferred to second.

    second = std::move(first);

    // second owns the first transaction.
    // It will roll back when destroyed.
}


// ======================================
// Main Function
// ======================================

int main()
{
    Database db;

    testCommit(db);

    testRollback(db);

    testEarlyReturn(db);

    testException(db);

    testMoveConstructor(db);

    testMoveAssignment(db);

    std::cout << "\nAll Tests Completed" << std::endl;

    return 0;
}
