# Cylinders and Cones

When I started thinking about generating a cylinder, I had two possible approaches in mind:

1. Generate a circle at the bottom and another circle at the top, then connect them.
2. Start from another primitive, such as a subdivided box, and try to shape it into a cylinder.

The first approach is much more direct for a cylinder. I can generate the circular rings from angles, place one at the bottom and one at the top, and then connect the corresponding vertices to make the side wall.

## Building a circle

For a circle in the XY plane, I can calculate each point using an angle:

```cpp
const float Angle =
    glm::two_pi<float>() * static_cast<float>(i) / SliceCount;

const float X = glm::cos(Angle) * Radius;
const float Y = glm::sin(Angle) * Radius;
```

The circle is made from points around its rim. To make a filled cap, I also need a center vertex and triangles connecting the center to neighboring rim vertices.

For a cylinder with `SliceCount` slices, a simple cap can use:

- `SliceCount` rim vertices;
- one center vertex;
- `SliceCount` triangles.

The last triangle wraps around from the final rim vertex to the first one. That is why the next index is commonly calculated with modulo:

```cpp
const std::uint32_t Next =
    (i + 1) % SliceCount;
```

## Bottom and top caps

The cylinder in the current implementation uses the Z axis as its height axis:

- bottom cap: `z = 0`, normal `(0, 0, -1)`;
- top cap: `z = height`, normal `(0, 0, +1)`.

So in the face loop:

- `FaceIndex == 0` is the bottom cap;
- `FaceIndex == 1` is the top cap.

I initially had these reversed in my explanation. The position and normal in the code make the correct assignment clear.

The cap normals are axial because they point along the cylinder's height axis. The side-wall normals are radial:

```cpp
const glm::vec3 SideNormal{
    glm::cos(Angle),
    glm::sin(Angle),
    0.0f
};
```

These normals are different because the cap and the side wall are different surfaces.

## Why the vertex count is not just `SliceCount + 2`

For one simple cap, `SliceCount + 1` vertices are enough: the rim plus the center.

But the current GRACE implementation stores separate vertices for the cap rim and the side wall. This is intentional because the same position needs different normals:

- cap rim vertex: points along the Z axis;
- side vertex: points outward from the cylinder.

A single vertex cannot hold both normals at once, so the positions are duplicated.

For each face loop, the current code adds two vertices per slice (one cap-rim vertex and one side-wall vertex), then one center vertex:

```text
2 × SliceCount + 1 vertices per face loop
```

There are two face loops, so the total is:

```text
2 × (2 × SliceCount + 1)
```

For 32 slices:

```text
2 × (2 × 32 + 1) = 130 vertices
```

This count describes the current code's layout, not the only possible way to build a cylinder. Another implementation could store the side wall and caps in separate vertex ranges or use a different indexing arrangement.

## Understanding the current vertex indices

With 32 slices, the first face loop (the bottom) starts at index 0:

- bottom rim vertices: 0, 2, 4, ..., 62;
- bottom side-wall vertices: 1, 3, 5, ..., 63;
- bottom center: 64.

The second face loop (the top) starts at index 65:

- top rim vertices: 65, 67, 69, ..., 127;
- top side-wall vertices: 66, 68, 70, ..., 128;
- top center: 129.

The important detail is that the indices are interleaved: every slice adds a cap vertex and then a side-wall vertex. That is why the rim and side-wall indices do not form one uninterrupted range.

The offset for each face loop in the current code is:

```cpp
const std::uint32_t Offset =
    FaceIndex * ((2 * SliceCount) + 1);
```

And the cap-rim vertex for the next slice is:

```cpp
const std::uint32_t Next =
    Offset + 2 * ((i + 1) % SliceCount);
```

The center is at:

```cpp
const std::uint32_t Center =
    Offset + 2 * SliceCount;
```

## Connecting the side wall

The side wall is made by connecting each bottom side vertex to the corresponding top side vertex. Each slice forms a quad, and each quad is split into two triangles.

The side-wall vertices use the odd index in the bottom loop and the even index in the top loop because of the interleaved layout described above. The next slice wraps back to slice zero.

This is separate from the cap triangles. The cap triangles use the cap-rim vertices and the center; the side-wall triangles use the side-wall vertices.

## What about a cone?

A cone uses the same idea for its circular base, but instead of having a second ring at the top, all side triangles meet at one tip.

The base normal points along the axis. The side normals are slanted; they are not simply the radial direction because the cone's surface is angled.

For a cone with base radius (r), height (h), and angle (	heta), a side normal direction can be built from:

```text
(h cos(theta), h sin(theta), -r)
```

Then it should be normalized before being stored. The exact sign depends on the chosen vertex winding and which direction the normal is intended to face.

## What I understand now

- A circle's rim can be generated from sine and cosine.
- A filled cap needs a center and triangles connecting it to the rim.
- A cylinder has two caps and a side wall.
- The cap and side wall need different normals, so their rim positions may need duplicate vertices.
- The current GRACE implementation interleaves cap and side vertices; that is why its index arithmetic looks unusual.
- A cone has one base and one tip, with slanted side normals.

Source: `engine/geometry/BasicMeshPrimitives.cpp`, functions `CreateCylinder` and `CreateCone`.
