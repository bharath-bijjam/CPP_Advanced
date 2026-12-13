
# Module R2 Homework — Image Class

## 1. Objective

Create a simple `Image` class that stores image width, height, and pixel values using dynamically allocated memory.

The objective is to apply the **Rule of Three**:

1. Destructor
2. Copy Constructor
3. Copy Assignment Operator

This exercise uses simple integer values to represent pixels. We are not implementing real image formats or colour processing.

---

## 2. Class Overview

The `Image` class owns a dynamically allocated array of pixel values.

For example, an image with width 3 and height 2 contains six pixels.

```text
Width  = 3
Height = 2

+----+----+----+
| 10 | 20 | 30 |
+----+----+----+
| 40 | 50 | 60 |
+----+----+----+

Total Pixels = Width × Height
             = 3 × 2
             = 6
```

All pixel values are stored in one continuous dynamic array.

---

## 3. UML Class Diagram

```text
+------------------------------------------------+
|                     Image                      |
+------------------------------------------------+
| - m_width  : int                               |
| - m_height : int                               |
| - m_pixels : int*                              |
+------------------------------------------------+
| + Image(int width, int height)                 |
| + Image(const Image& other)                    |
| + operator=(const Image& other) : Image&       |
| + ~Image()                                     |
| + setPixel(int index, int value) : void        |
| + getPixel(int index) const : int              |
| + display() const : void                       |
+------------------------------------------------+
```

### UML Visibility

| Symbol | Meaning |
|---|---|
| `+` | Public |
| `-` | Private |

---

## 4. Private Data Members Explanation

| Member | Type | Explanation |
|---|---|---|
| `m_width` | `int` | Stores the image width (number of columns). |
| `m_height` | `int` | Stores the image height (number of rows). |
| `m_pixels` | `int*` | Points to the dynamically allocated pixel array. |

The total number of pixels is calculated using:

```cpp
m_width * m_height
```

For example:

```cpp
Image img(3, 2);
```

This image contains six pixel values.

---

## 5. Public Member Functions

### 5.1 Parameterized Constructor

```cpp
Image(int width, int height);
```

**Purpose:** Creates a new image.

Responsibilities:

1. Initialize width and height.
2. Calculate the total number of pixels.
3. Allocate memory dynamically.
4. Initialize all pixel values to zero.

Example:

```cpp
Image img(3, 2);
```

Expected initial pixel values:

```text
0 0 0 0 0 0
```

### 5.2 Copy Constructor

```cpp
Image(const Image& other);
```

**Purpose:** Creates a new image by copying an existing image.

Responsibilities:

1. Copy width and height.
2. Allocate a separate pixel array.
3. Copy all pixel values from the source object.

It must perform a **deep copy**.

#### Deep Copy Visualization

Before copying:

```text
img1
  |
  v
+----------------------+
| 10 | 20 | 30 | 40 |
+----------------------+
```

After copying:

```cpp
Image img2 = img1;
```

```text
img1                         img2
  |                            |
  v                            v
+------------------+      +------------------+
| 10 | 20 | 30 | 40 |      | 10 | 20 | 30 | 40 |
+------------------+      +------------------+

     Separate memory allocations
```

Both objects own independent memory.

Changing a pixel in `img2` must not affect `img1`.

### 5.3 Copy Assignment Operator

```cpp
Image& operator=(const Image& other);
```

**Purpose:** Copies the contents of one existing image into another existing image.

Responsibilities:

1. Check for self-assignment.
2. Allocate new memory.
3. Copy pixel values.
4. Release the destination's old memory.
5. Update the pointer, width, and height.
6. Return `*this`.

Example:

```cpp
Image img1(3, 2);
Image img2(2, 2);

img2 = img1;
```

After assignment, `img2` must have the same dimensions and pixel values as `img1`, but its own independent memory.

### 5.4 Destructor

```cpp
~Image();
```

**Purpose:** Releases the dynamically allocated pixel memory when an object is destroyed.

Use:

```cpp
delete[] m_pixels;
```

Remember:

- Memory allocated using `new[]` must be released using `delete[]`.
- Each object must release only the memory it owns.

### 5.5 setPixel()

```cpp
void setPixel(int index, int value);
```

**Purpose:** Changes a pixel value at the specified index.

Example:

```cpp
img1.setPixel(0, 100);
```

The method must validate the index before accessing the array.

### 5.6 getPixel()

```cpp
int getPixel(int index) const;
```

**Purpose:** Returns the value of a pixel at the specified index.

Example:

```cpp
int value = img1.getPixel(0);
```

The method must validate the index before reading the array.

### 5.7 display()

```cpp
void display() const;
```

**Purpose:** Displays the image dimensions and pixel values.

Example output:

```text
Image: 3 x 2
10 20 30 40 50 60
```

---

## 6. Rule of Three — How Everything Works Together

| Function | Responsibility |
|---|---|
| Constructor | Allocates the pixel array. |
| Copy Constructor | Creates a separate array for a new object. |
| Copy Assignment | Replaces an existing object's data with an independent copy. |
| Destructor | Releases the memory owned by the object. |

The Rule of Three applies because the `Image` class directly manages dynamic memory using a raw pointer.

---

## 7. Required Test Scenarios

### Test 1 — Image Creation

```cpp
Image img1(3, 2);
```

Verify that six pixel values are initialized to zero.

### Test 2 — Set and Get Pixels

```cpp
img1.setPixel(0, 100);

int value = img1.getPixel(0);
```

Verify that the retrieved value is `100`.

### Test 3 — Copy Construction

```cpp
Image img2 = img1;
```

Modify `img2` and verify that `img1` remains unchanged.

### Test 4 — Copy Assignment

```cpp
Image img3(2, 2);

img3 = img1;
```

Verify that `img3` receives the dimensions and pixel values of `img1`.

### Test 5 — Self Assignment

```cpp
img3 = img3;
```

Verify that the object remains valid and its pixel values are unchanged.

### Test 6 — Destruction

Create multiple image objects and allow them to leave scope.

Verify that each object's destructor releases its own allocated memory.

---

## 8. Important Requirements

- Use `new[]` for dynamic memory allocation.
- Use `delete[]` for memory release.
- Implement a deep-copy constructor.
- Implement deep-copy assignment.
- Protect against self-assignment.
- Validate pixel indexes.
- Handle zero-sized images safely.
- Allocate and copy replacement data before deleting the destination's old memory.
- Prevent memory leaks and double deletion.

---

## 9. Expected Learning Outcome

After completing this homework, you should understand:

1. How to create a resource-owning class.
2. Why shallow copying is dangerous with raw pointers.
3. How deep copying creates independent objects.
4. The difference between copy construction and copy assignment.
5. Why self-assignment protection is important.
6. How destructors prevent memory leaks.

**Final Goal:** Implement a simple `Image` class that correctly follows the Rule of Three.
