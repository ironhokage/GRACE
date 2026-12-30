# Calculating the Size of a Contiguous Array

When I allocate a buffer or copy a contiguous collection of elements, I need to calculate how many bytes the elements occupy.

The basic formula is:

```text
size of one element × number of elements
```

In C++:

```cpp
const std::size_t TotalBytes =
    sizeof(ElementType) * ElementCount;
```

For a `std::vector<T>`, I can use `.size()` to get the number of elements:

```cpp
const std::size_t TotalBytes =
    sizeof(T) * Elements.size();
```

## What each part means

- `sizeof(T)` gives the size, in bytes, of one `T` object. This includes any padding in the object's representation.
- `Elements.size()` gives the number of elements currently in the vector.
- `Elements.data()` gives a pointer to the first element in the vector's contiguous element storage.

Multiplying `sizeof(T)` by `size()` gives the number of bytes occupied by the vector's elements that are currently in use.

One important detail: this is not necessarily the vector's total allocated capacity. A vector can reserve more memory than it currently uses. `size()` counts the elements, while `capacity()` tells me how many elements can fit before another allocation is needed.

## Mesh example

When uploading vertex and index data to GPU buffers, I use the same calculation:

```cpp
VertBuffDesc.Size =
    sizeof(Vertex) * MeshData.Vertices.size();

IndBuffDesc.Size =
    sizeof(Diligent::Uint32) * MeshData.Indices.size();

VBData.pData = MeshData.Vertices.data();
VBData.DataSize = VertBuffDesc.Size;

IBData.pData = MeshData.Indices.data();
IBData.DataSize = IndBuffDesc.Size;
```

The vertex buffer size depends on the actual `Vertex` type. The index buffer size depends on the index type. If the indices are 32-bit unsigned integers, each one occupies 4 bytes.

## Example calculation

Assuming the actual `Vertex` type occupies 32 bytes and the mesh has 24 vertices:

```text
32 bytes per vertex × 24 vertices = 768 bytes
```

For 36 indices stored as 32-bit unsigned integers:

```text
4 bytes per index × 36 indices = 144 bytes
```

I should not guess the size of a struct just by counting its fields. Alignment and padding can affect the result, so I should use `sizeof(Vertex)` for the actual type.

## Things to watch

- The vector must remain alive and must not be reallocated while the upload operation is using the pointer returned by `data()`.
- An empty vector has no elements to upload; I should handle that case according to the graphics API's requirements.
- CPU struct layout and GPU vertex-input layout must agree. A correct byte count alone does not guarantee that the GPU interprets the vertex attributes correctly.
- For very large counts, I should also be mindful of integer overflow and the size type expected by the graphics API.

So the rule is simple, but the important distinction is what I am counting: **the bytes occupied by the elements, not necessarily every byte reserved by the container.**
