#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

class Image
{
private:
    std::size_t m_width{0};
    std::size_t m_height{0};
    std::size_t m_pixelCount{0};
    unsigned char* m_pixels{nullptr};

    static std::size_t checkedPixelCount(std::size_t p_width,
                                         std::size_t p_height)
    {
        if (p_width != 0 && p_height >
            std::numeric_limits<std::size_t>::max() / p_width)
        {
            throw std::length_error("Image dimensions are too large");
        }
        return p_width * p_height;
    }

public:
    Image() noexcept = default;

    Image(std::size_t p_width, std::size_t p_height)
        : m_width(p_width),
          m_height(p_height),
          m_pixelCount(checkedPixelCount(p_width, p_height)),
          m_pixels(m_pixelCount > 0
                       ? new unsigned char[m_pixelCount]{}
                       : nullptr)
    {
    }

    // 1. Deep-copy constructor.
    Image(const Image& other)
        : m_width(other.m_width),
          m_height(other.m_height),
          m_pixelCount(other.m_pixelCount),
          m_pixels(m_pixelCount > 0
                       ? new unsigned char[m_pixelCount]
                       : nullptr)
    {
        if (m_pixelCount > 0)
        {
            std::memcpy(m_pixels, other.m_pixels, m_pixelCount);
        }
    }

    // 2. Copy assignment using copy-and-swap.
    Image& operator=(const Image& other)
    {
        if (this != &other)
        {
            Image temporary(other);
            swap(temporary);
        }
        return *this;
    }

    // 3. Move constructor.
    Image(Image&& other) noexcept
        : m_width(std::exchange(other.m_width, 0)),
          m_height(std::exchange(other.m_height, 0)),
          m_pixelCount(std::exchange(other.m_pixelCount, 0)),
          m_pixels(std::exchange(other.m_pixels, nullptr))
    {
    }

    // 4. Move assignment.
    Image& operator=(Image&& other) noexcept
    {
        if (this != &other)
        {
            delete[] m_pixels;

            m_width = std::exchange(other.m_width, 0);
            m_height = std::exchange(other.m_height, 0);
            m_pixelCount = std::exchange(other.m_pixelCount, 0);
            m_pixels = std::exchange(other.m_pixels, nullptr);
        }
        return *this;
    }

    // 5. Destructor.
    ~Image() noexcept
    {
        delete[] m_pixels;
    }

    void swap(Image& other) noexcept
    {
        using std::swap;
        swap(m_width, other.m_width);
        swap(m_height, other.m_height);
        swap(m_pixelCount, other.m_pixelCount);
        swap(m_pixels, other.m_pixels);
    }

    friend void swap(Image& left, Image& right) noexcept
    {
        left.swap(right);
    }

    void setPixel(std::size_t p_x, std::size_t p_y,
                  unsigned char p_value)
    {
        if (p_x >= m_width || p_y >= m_height)
        {
            throw std::out_of_range("Image pixel coordinate out of range");
        }
        m_pixels[p_y * m_width + p_x] = p_value;
    }

    unsigned char getPixel(std::size_t p_x, std::size_t p_y) const
    {
        if (p_x >= m_width || p_y >= m_height)
        {
            throw std::out_of_range("Image pixel coordinate out of range");
        }
        return m_pixels[p_y * m_width + p_x];
    }

    std::size_t width() const noexcept { return m_width; }
    std::size_t height() const noexcept { return m_height; }
    std::size_t pixelCount() const noexcept { return m_pixelCount; }
    bool empty() const noexcept { return m_pixelCount == 0; }
};

int main()
{
    Image original(4, 3);
    original.setPixel(1, 1, 200);

    Image copied(original); // independent pixel allocation
    copied.setPixel(1, 1, 50);

    Image assigned(2, 2);
    assigned = original;

    Image moved(std::move(original));
    std::cout << "original empty after move: " << original.empty() << '\n';

    Image moveAssigned(1, 1);
    moveAssigned = std::move(moved);

    std::cout << "copied pixel: " << static_cast<int>(copied.getPixel(1, 1)) << '\n';
    std::cout << "assigned pixel: " << static_cast<int>(assigned.getPixel(1, 1)) << '\n';
    std::cout << "moveAssigned pixel: "
              << static_cast<int>(moveAssigned.getPixel(1, 1)) << '\n';
}