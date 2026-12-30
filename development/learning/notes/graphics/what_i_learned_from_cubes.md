# What I Learned from Cubes

These are the things I picked up while implementing the cube generator. Some are basic C++ concepts, but I wanted to write down how they connect to the actual geometry code.

## 1. Getting the Size of a Type or Variable

`sizeof` gives the size, in bytes, of a type or object.

```cpp
const Diligent::Uint32 VertexSize =
    sizeof(GRACE::Vertex);
```

For a struct, the result can include padding added for alignment. That is why I should use `sizeof(GRACE::Vertex)` instead of trying to calculate the size by counting its fields.

## 2. Converting Types with `static_cast`

`static_cast` performs an explicit conversion between compatible types:

```cpp
const float NormalV =
    static_cast<float>(y) / NumSubdivisions;
```

Here, `y` is converted to `float` before division. Without that conversion, if both operands were integers, C++ would perform integer division first and discard the fractional part.

For example:

```cpp
const int IntegerResult = 1 / 2; // 0
const float FloatResult = 1.0f / 2.0f; // 0.5
```

A conversion from a floating-point value to an integer can also discard the fractional part:

```cpp
const int Value = static_cast<int>(3.14f); // 3
```

## 3. Adding Elements to a Vector

`std::vector::push_back()` adds an element to the end of a vector:

```cpp
Vertices.push_back(VertexData);
```

The vector manages its own storage. If there is not enough capacity for the new element, it allocates more storage and moves or copies the existing elements as required.

It does not necessarily allocate memory on every call. The vector usually grows its capacity in larger steps, but a reallocation can invalidate pointers, references, and iterators to its elements.

## 4. Using a Normals Array

Face normals can be stored in a `std::array`:

```cpp
#include <array>

static constexpr std::array<glm::vec3, NumFaces> FaceNormals{
    glm::vec3{+1, 0, 0},
    glm::vec3{-1, 0, 0},
    glm::vec3{0, +1, 0},
    glm::vec3{0, -1, 0},
    glm::vec3{0, 0, +1},
    glm::vec3{0, 0, -1},
};
```

Each element stores the normal direction for one cube face. The array does not calculate or assign normals automatically. The face index selects the normal that belongs to the face being generated:

```cpp
const glm::vec3 Normal = FaceNormals[FaceIndex];
```

The `<array>` header is required because it declares `std::array`.

## 5. Cube Vertices and Indices

A commonly generated cube uses:

- 24 vertices;
- 36 indices.

A cube has 6 faces, and each face is made from 2 triangles:

```text
6 faces × 2 triangles × 3 indices = 36 indices
```

There are 24 vertex entries because each face has 4 vertices of its own. The 8 geometric corners are duplicated where adjacent faces need different normals or texture coordinates.

```text
Geometric corners:          8
Face-specific vertices:     6 × 4 = 24
Triangle indices:           6 × 2 × 3 = 36
```

This is the layout used by the basic cube generator when there is one subdivision per face. It is not the only possible cube representation. If attributes can be shared, some vertices can be reused.

With more subdivisions, each face has a grid of `(NumSubdivisions + 1)²` vertices, so the total becomes:

```text
6 × (NumSubdivisions + 1)² vertices
```

## 6. Accessing and Iterating Through an Array

An element can be accessed with the `[]` operator and an index:

```cpp
const glm::vec3 Normal = FaceNormals[FaceIndex];
```

Here:

- `FaceIndex` selects an element;
- `FaceNormals[FaceIndex]` accesses that element;
- `Normal` stores the value.

For an array of six elements, valid indices are 0 through 5. The `[]` operator does not check whether the index is in range. `std::array::at()` does check and throws an exception if the index is invalid.

### Iterating with an index

```cpp
for (std::size_t FaceIndex = 0;
     FaceIndex < FaceNormals.size();
     ++FaceIndex)
{
    const glm::vec3 Normal = FaceNormals[FaceIndex];

    // Process the normal.
}
```

### Iterating through every element

If I do not need the index, a range-based loop is simpler:

```cpp
for (const glm::vec3& Normal : FaceNormals)
{
    // Process the normal.
}
```

## 7. Nested Loop Organization

In a nested loop, the inner loop completes all of its iterations for each iteration of the outer loop:

```cpp
for (int y = 0; y < Height; ++y)
{
    for (int x = 0; x < Width; ++x)
    {
        // Process (x, y).
    }
}
```

The process is:

1. Start the first row.
2. Run the `x` loop across that row.
3. Move to the next `y` row.
4. Repeat until all rows have been processed.

This is useful for row-major data. If each row contains `NumSubdivisions + 1` vertices, I can calculate a vertex index like this:

```cpp
const std::size_t Index =
    FaceBaseVertex +
    y * (NumSubdivisions + 1) +
    x;
```

The `y` part moves to the beginning of the row, and `x` moves to the required column.

When the data is stored in row-major order, making `x` the inner loop usually accesses neighboring elements consecutively. That is generally cache-friendly, although the actual performance still depends on the data layout and access pattern.

## 8. Planning Before Implementation

Before implementing cube generation, it helped me to research the geometry and plan the vertex layout on paper.

This matters because I need to know how many vertices each face has, how the faces are arranged, and how the indices connect them before I start writing loops.

## 9. Using Regions in Visual Studio

Visual Studio regions can be created with `#pragma region` and `#pragma endregion`:

```cpp
#pragma region CreateCubeImplementation

// Cube implementation code

#pragma endregion CreateCubeImplementation
```

Regions help organize and fold code in the editor. They do not change how the compiler executes the code or how the program behaves.

## What I understand now

The cube generator helped me connect some C++ basics to actual mesh generation: calculating memory sizes, converting integer values to floats, filling vectors, using arrays for face data, and generating indices with nested loops.

The important part is understanding why each operation is needed, not just remembering the syntax.
