
#include <iostream>
#include <stdexcept>

class Image
{
private:
    int m_width;
    int m_height;
    int* m_pixels;

public:

    Image(int p_width, int p_height)
        : m_width(p_width),
          m_height(p_height),
          m_pixels(nullptr)
    {
        if (m_width < 0 || m_height < 0)
        {
            throw std::invalid_argument("Invalid image dimensions");
        }

        int totalPixels = m_width * m_height;

        if (totalPixels > 0)
        {
            m_pixels = new int[totalPixels]();
        }

        std::cout << "Image Constructor Called\n";
    }

    Image(const Image& other)
        : m_width(other.m_width),
          m_height(other.m_height),
          m_pixels(nullptr)
    {
        int totalPixels = m_width * m_height;

        if (totalPixels > 0)
        {
            m_pixels = new int[totalPixels];

            for (int i = 0; i < totalPixels; i++)
            {
                m_pixels[i] = other.m_pixels[i];
            }
        }

        std::cout << "Image Copy Constructor Called\n";
    }

    Image& operator=(const Image& other)
    {
        if (this == &other)
        {
            return *this;
        }

        int totalPixels = other.m_width * other.m_height;

        int* newPixels = nullptr;

        if (totalPixels > 0)
        {
            newPixels = new int[totalPixels];

            for (int i = 0; i < totalPixels; i++)
            {
                newPixels[i] = other.m_pixels[i];
            }
        }

        delete[] m_pixels;

        m_pixels = newPixels;
        m_width = other.m_width;
        m_height = other.m_height;

        std::cout << "Image Copy Assignment Called\n";

        return *this;
    }

    ~Image()
    {
        delete[] m_pixels;

        std::cout << "Image Destructor Called\n";
    }

    void setPixel(int p_index, int p_value)
    {
        int totalPixels = m_width * m_height;

        if (p_index < 0 || p_index >= totalPixels)
        {
            throw std::out_of_range("Invalid pixel index");
        }

        m_pixels[p_index] = p_value;
    }

    int getPixel(int p_index) const
    {
        int totalPixels = m_width * m_height;

        if (p_index < 0 || p_index >= totalPixels)
        {
            throw std::out_of_range("Invalid pixel index");
        }

        return m_pixels[p_index];
    }

    void display() const
    {
        std::cout << "Image: "
                  << m_width << " x " << m_height << "\n";

        int totalPixels = m_width * m_height;

        for (int i = 0; i < totalPixels; i++)
        {
            std::cout << m_pixels[i] << " ";
        }

        std::cout << "\n";
    }
};

int main()
{
    Image img1(3, 2);

    img1.setPixel(0, 10);
    img1.setPixel(1, 20);
    img1.setPixel(2, 30);
    img1.setPixel(3, 40);
    img1.setPixel(4, 50);
    img1.setPixel(5, 60);

    std::cout << "\nOriginal Image:\n";
    img1.display();

    Image img2 = img1;

    img2.setPixel(0, 999);

    std::cout << "\nAfter Copy Construction:\n";

    std::cout << "Original:\n";
    img1.display();

    std::cout << "Copied:\n";
    img2.display();

    Image img3(2, 2);

    img3 = img1;

    std::cout << "\nAfter Copy Assignment:\n";
    img3.display();

    img3 = img3;

    return 0;
}
