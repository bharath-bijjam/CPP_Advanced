#include <iostream>
#include <vector>
#include <cstddef>
#include <utility>

// ============================================================
// VERSION 1: Manual resource management (before refactoring)
// ============================================================
// This class owns a dynamic array through a raw pointer.
// Therefore, it must manage destruction, copying, and moving.

class ManualScoreBook
{
private:
    int* m_scores;
    std::size_t m_size;

public:
    explicit ManualScoreBook(std::size_t p_size)
        : m_scores(p_size > 0 ? new int[p_size]{} : nullptr),
          m_size(p_size)
    {
        std::cout << "ManualScoreBook constructor\n";
    }

    // 1. Destructor: releases the owned array.
    ~ManualScoreBook()
    {
        delete[] m_scores;
        std::cout << "ManualScoreBook destructor\n";
    }

    // 2. Copy constructor: creates an independent deep copy.
    ManualScoreBook(const ManualScoreBook& p_other)
        : m_scores(p_other.m_size > 0 ? new int[p_other.m_size] : nullptr),
          m_size(p_other.m_size)
    {
        for (std::size_t i = 0; i < m_size; ++i)
        {
            m_scores[i] = p_other.m_scores[i];
        }
        std::cout << "ManualScoreBook copy constructor\n";
    }

    // 3. Copy assignment: replaces this object's array with a deep copy.
    ManualScoreBook& operator=(const ManualScoreBook& p_other)
    {
        if (this != &p_other)
        {
            // Allocate and copy first. If allocation fails, *this is unchanged.
            int* newScores =
                p_other.m_size > 0 ? new int[p_other.m_size] : nullptr;

            for (std::size_t i = 0; i < p_other.m_size; ++i)
            {
                newScores[i] = p_other.m_scores[i];
            }

            delete[] m_scores;
            m_scores = newScores;
            m_size = p_other.m_size;
        }

        std::cout << "ManualScoreBook copy assignment\n";
        return *this;
    }

    // 4. Move constructor: takes ownership of the other object's array.
    ManualScoreBook(ManualScoreBook&& p_other) noexcept
        : m_scores(p_other.m_scores),
          m_size(p_other.m_size)
    {
        p_other.m_scores = nullptr;
        p_other.m_size = 0;
        std::cout << "ManualScoreBook move constructor\n";
    }

    // 5. Move assignment: releases our old array, then takes ownership.
    ManualScoreBook& operator=(ManualScoreBook&& p_other) noexcept
    {
        if (this != &p_other)
        {
            delete[] m_scores;

            m_scores = p_other.m_scores;
            m_size = p_other.m_size;

            p_other.m_scores = nullptr;
            p_other.m_size = 0;
        }

        std::cout << "ManualScoreBook move assignment\n";
        return *this;
    }

    void setScore(std::size_t p_index, int p_score)
    {
        if (p_index < m_size)
        {
            m_scores[p_index] = p_score;
        }
    }

    void display() const
    {
        if (m_size == 0)
        {
            std::cout << "[empty]\n";
            return;
        }

        for (std::size_t i = 0; i < m_size; ++i)
        {
            std::cout << m_scores[i] << ' ';
        }
        std::cout << '\n';
    }

    std::size_t getSize() const noexcept
    {
        return m_size;
    }
};

// ============================================================
// VERSION 2: Rule of Zero (after refactoring)
// ============================================================
// std::vector owns and manages the dynamic memory for us.
// We do NOT write a destructor, copy constructor, copy assignment,
// move constructor, or move assignment. The compiler-generated
// operations use std::vector's own correct copy/move behavior.

class ScoreBook
{
private:
    std::vector<int> m_scores;

public:
    explicit ScoreBook(std::size_t p_size)
        : m_scores(p_size, 0)
    {
        std::cout << "ScoreBook constructor\n";
    }

    // Intentionally no manually written special member functions.

    void setScore(std::size_t p_index, int p_score)
    {
        if (p_index < m_scores.size())
        {
            m_scores[p_index] = p_score;
        }
    }

    void display() const
    {
        if (m_scores.empty())
        {
            std::cout << "[empty]\n";
            return;
        }

        for (int score : m_scores)
        {
            std::cout << score << ' ';
        }
        std::cout << '\n';
    }

    std::size_t getSize() const noexcept
    {
        return m_scores.size();
    }
};

// ============================================================
// MAIN: Compare manual resource management with Rule of Zero
// ============================================================

int main()
{
    std::cout << "========== MANUAL VERSION: RULE OF FIVE ==========" << '\n';
    {
        ManualScoreBook manual1(3);
        manual1.setScore(0, 90);
        manual1.setScore(1, 85);
        manual1.setScore(2, 95);

        std::cout << "manual1: ";
        manual1.display();

        // Copy construction: manual deep copy.
        ManualScoreBook manual2 = manual1;
        std::cout << "manual2 (copy): ";
        manual2.display();

        // Copy assignment.
        ManualScoreBook manual3(2);
        manual3 = manual1;
        std::cout << "manual3 (copy assigned): ";
        manual3.display();

        // Move construction: ownership is transferred.
        ManualScoreBook manual4 = std::move(manual1);
        std::cout << "manual4 (moved): ";
        manual4.display();
        std::cout << "manual1 after move: ";
        manual1.display();

        // Move assignment.
        ManualScoreBook manual5(1);
        manual5 = std::move(manual2);
        std::cout << "manual5 (move assigned): ";
        manual5.display();
    }

    std::cout << "\n========== RULE OF ZERO VERSION ==========" << '\n';
    {
        ScoreBook book1(3);
        book1.setScore(0, 90);
        book1.setScore(1, 85);
        book1.setScore(2, 95);

        std::cout << "book1: ";
        book1.display();

        // Compiler-generated copy constructor; vector performs deep value copy.
        ScoreBook book2 = book1;
        std::cout << "book2 (copy): ";
        book2.display();

        // Compiler-generated copy assignment.
        ScoreBook book3(2);
        book3 = book1;
        std::cout << "book3 (copy assigned): ";
        book3.display();

        // Compiler-generated move constructor; vector moves its resources.
        ScoreBook book4 = std::move(book1);
        std::cout << "book4 (moved): ";
        book4.display();
        std::cout << "book1 after move: ";
        book1.display();

        // Compiler-generated move assignment.
        ScoreBook book5(1);
        book5 = std::move(book2);
        std::cout << "book5 (move assigned): ";
        book5.display();
    }

    std::cout << "\nProgram finished. All owned memory is released automatically.\n";
    return 0;
}
