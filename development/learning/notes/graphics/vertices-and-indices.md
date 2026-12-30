# Vertices and Indices

## Vertices

A vertex is one entry in a mesh's vertex data. It usually contains a position and can also contain other attributes, such as a normal or texture coordinates.

For example:

```cpp
struct Vertex
{
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoord;
};
```

- `Position` is the vertex's position in the mesh's coordinate space.
- `Normal` describes the direction perpendicular to the surface at that vertex.
- `TexCoord` tells the shader which location on a texture corresponds to this vertex.

A vertex is not necessarily just a unique geometric point. The same geometric corner may need multiple vertex entries if it has different attributes on different faces. For example, a cube usually duplicates its corner positions so that each face can have its own normal and UV coordinates.

## Indices

An index is an integer that refers to an entry in the vertex array.

```text
Vertices = { vertex0, vertex1, vertex2 };
Indices  = { 0, 1, 2 };
```

Index 0 refers to `vertex0`, index 1 refers to `vertex1`, and index 2 refers to `vertex2`.

With triangle-list topology, every group of three indices describes one triangle:

```text
Indices = { 0, 1, 2, 0, 2, 3 }
```

This describes two triangles:

- triangle one: (0, 1, 2);
- triangle two: (0, 2, 3).

The GPU can reuse the same vertex data in multiple triangles by referring to it again through its index. Repeating an index does not create another vertex.

## Cube geometry

A cube has 8 geometric corners. But the number of vertices in its mesh depends on which attributes need to be different at each face.

A cube can use 8 vertices if the attributes can be shared. However, a typical flat-shaded cube uses 24 vertices because each of its 6 faces has 4 face-specific vertices. The positions at the corners are duplicated so that each face can have its own normal and UV coordinates.

Each face is made from 2 triangles:

```text
6 faces × 2 triangles per face = 12 triangles
12 triangles × 3 indices per triangle = 36 indices
```

So a cube with one quad per face commonly has:

- 8 unique geometric corner positions;
- 24 vertex entries (4 for each face);
- 36 indices.

In GRACE, the cube generator creates a separate grid for each face. With one subdivision, that gives 4 vertices per face and 24 vertices total. With more subdivisions, the count changes to:

```text
6 × (NumSubdivisions + 1)² vertices
```

The index count also changes with the number of subdivisions.

## Winding order

The order of the three indices in a triangle determines its winding order. This tells the graphics pipeline which side of the triangle is considered the front face, according to the pipeline's front-face convention.

For example, GRACE's `IndicesGenerator` creates each grid cell using this order:

```cpp
MeshIndices.push_back(v00);
MeshIndices.push_back(v11);
MeshIndices.push_back(v10);

MeshIndices.push_back(v00);
MeshIndices.push_back(v01);
MeshIndices.push_back(v11);
```

Changing the order can reverse the triangle's facing direction. If back-face culling is enabled, a triangle with the opposite winding may be discarded.

I originally wrote that a different order would make the cube distorted. That is not quite right. Reversing the winding does not change the vertex positions or deform the cube; it changes which side is considered the front. It can make faces disappear under back-face culling, and it can cause the face orientation to disagree with the normals.

The correct winding depends on the vertex positions, the coordinate system, and the graphics pipeline's front-face setting. So I should not call an index order universally correct without checking those things.

## Connection to GRACE

The primitive generation code is in `engine/geometry/BasicMeshPrimitives.cpp`. The cube generator creates face-specific vertices and uses `IndicesGenerator` to build the triangles.

The `Mesh` class uploads vertex and index data into GPU buffers. The exact implementation can change, so I should check the current source when I need implementation details.
