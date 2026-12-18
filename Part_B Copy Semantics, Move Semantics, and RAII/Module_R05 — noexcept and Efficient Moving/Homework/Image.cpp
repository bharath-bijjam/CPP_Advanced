
#include <iostream>
#include <cstring>
#include <utility>

class Image
{
private:
    int* m_pixels;
    int m_size;

public:

    // ==========================================
    // 1. Parameterized Constructor
    // ==========================================

    Image(int p_size)
        : m_pixels(nullptr), m_size(p_size)
    {
        if (m_size > 0)
        {
            m_pixels = new int[m_size]();
        }
        else
        {
            m_size = 0;
        }

        std::cout << "Image Constructor Called\n";
    }


    // ==========================================
    // 2. Copy Constructor - Deep Copy
    // ==========================================

    Image(const Image& other)
        : m_pixels(nullptr), m_size(other.m_size)
    {
        if (m_size > 0)
        {
            m_pixels = new int[m_size];

            for (int i = 0; i < m_size; ++i)
            {
                m_pixels[i] = other.m_pixels[i];
            }
        }

        std::cout << "Image Copy Constructor Called\n";
    }


    // ==========================================
    // 3. Copy Assignment - Deep Copy
    // ==========================================

    Image& operator=(const Image& other)
    {
        if (this != &other)
        {
            int* newPixels = nullptr;

            if (other.m_size > 0)
            {
                newPixels = new int[other.m_size];

                for (int i = 0; i < other.m_size; ++i)
                {
                    newPixels[i] = other.m_pixels[i];
                }
            }

            delete[] m_pixels;

            m_pixels = newPixels;
            m_size = other.m_size;
        }

        std::cout << "Image Copy Assignment Called\n";

        return *this;
    }


    // ==========================================
    // 4. Move Constructor
    // ==========================================

    Image(Image&& other) noexcept
        : m_pixels(other.m_pixels),
          m_size(other.m_size)
    {
        other.m_pixels = nullptr;
        other.m_size = 0;

        std::cout << "Image Move Constructor Called\n";
    }


    // ==========================================
    // 5. Move Assignment
    // ==========================================

    Image& operator=(Image&& other) noexcept
    {
        if (this != &other)
        {
            delete[] m_pixels;

            m_pixels = other.m_pixels;
            m_size = other.m_size;

            other.m_pixels = nullptr;
            other.m_size = 0;
        }

        std::cout << "Image Move Assignment Called\n";

        return *this;
    }


    // ==========================================
    // 6. Non-Throwing Swap
    // ==========================================

    void swap(Image& other) noexcept
    {
        std::swap(m_pixels, other.m_pixels);
        std::swap(m_size, other.m_size);

        std::cout << "Image Swap Called\n";
    }


    // ==========================================
    // 7. Set Pixel Values
    // ==========================================

    void setPixel(int p_index, int p_value)
    {
        if (p_index >= 0 && p_index < m_size)
        {
            m_pixels[p_index] = p_value;
        }
    }


    // ==========================================
    // 8. Display Image
    // ==========================================

    void display() const
    {
        std::cout << "Image Size: " << m_size << std::endl;

        if (m_pixels == nullptr)
        {
            std::cout << "Empty Image\n";
            return;
        }

        std::cout << "Pixels: ";

        for (int i = 0; i < m_size; ++i)
        {
            std::cout << m_pixels[i] << " ";
        }

        std::cout << std::endl;
    }


    // ==========================================
    // 9. Destructor
    // ==========================================

    ~Image() noexcept
    {
        delete[] m_pixels;

        std::cout << "Image Destructor Called\n";
    }
};


// ==============================================
// MAIN
// ==============================================

int main()
{
    // ------------------------------------------
    // Test 1: Original Image
    // ------------------------------------------

    std::cout << "\n===== ORIGINAL IMAGE =====\n";

    Image img1(3);

    img1.setPixel(0, 10);
    img1.setPixel(1, 20);
    img1.setPixel(2, 30);

    img1.display();


    // ------------------------------------------
    // Test 2: Deep Copy
    // ------------------------------------------

    std::cout << "\n===== COPY CONSTRUCTOR =====\n";

    Image img2(img1);

    img2.display();


    // ------------------------------------------
    // Test 3: Move Constructor
    // ------------------------------------------

    std::cout << "\n===== MOVE CONSTRUCTOR =====\n";

    Image img3(std::move(img1));

    std::cout << "Moved To:\n";
    img3.display();

    std::cout << "Moved From:\n";
    img1.display();


    // ------------------------------------------
    // Test 4: Move Assignment
    // ------------------------------------------

    std::cout << "\n===== MOVE ASSIGNMENT =====\n";

    Image img4(2);

    img4.setPixel(0, 100);
    img4.setPixel(1, 200);

    img4 = std::move(img3);

    std::cout << "Destination:\n";
    img4.display();

    std::cout << "Source:\n";
    img3.display();


    // ------------------------------------------
    // Test 5: Swap
    // ------------------------------------------

    std::cout << "\n===== SWAP =====\n";

    Image img5(2);

    img5.setPixel(0, 500);
    img5.setPixel(1, 600);

    img4.swap(img5);

    std::cout << "Image 4:\n";
    img4.display();

    std::cout << "Image 5:\n";
    img5.display();


    // ------------------------------------------
    // Test 6: Self Move Assignment
    // ------------------------------------------

    std::cout << "\n===== SELF MOVE ASSIGNMENT =====\n";

    img5 = std::move(img5);

    img5.display();


    std::cout << "\n===== END OF PROGRAM =====\n";

    return 0;
}
