# Cylinders and Cones

Okey, so the main approaches I think of are: either making two circles, one top and one bottom, or using the cube idea so I can control the height and subdivide it in such a way that I get a cylinder.

> **Correction — first idea:** Making two circles gives the two caps, but it does not create the cylinder's side wall by itself. The corresponding vertices around the two circles also need to be connected.

We need the slice count plus 2, because we have 2 cylinder caps, and we need one extra middle vertex to fill each end cap.

> **Correction — vertex count:** For the two caps alone, each cap has `sliceCount` rim vertices and one center vertex, so that is `2 * sliceCount + 2` vertices. The current implementation also creates separate side-wall vertices because the cap and side wall need different normals. That makes the actual total `4 * sliceCount + 2` vertices. I was mixing the cap-only count with the full cylinder vertex count.

When making a cylinder we first approach it by making a circle. A circle is made by adding the contour vertices, the resolution, and a single center vertex that fills the circle.

Then we use another for loop to make 2 circles, switch (`FaceIndex`):

```cpp
switch (FaceIndex)
{
    case 0:
        Pos = {x, y, 0.0f};
        Normals = {0.0f, 0.0f, -1.0f};
        break;
    case 1:
        Pos = {x, y, height};
        Normals = {0.0f, 0.0f, +1.0f};
        break;
}
```

```cpp
CylinderVertex.push_back({Pos, {NormalU, NormalV}, Normals});
```

This is the main idea. We use face index to count the 2 faces. In case 0 we have the top face, and in case 1 we have the bottom one.

> **Correction — FaceIndex:** I had the top and bottom reversed here. In the code, case 0 uses `z = 0` and a negative Z normal, so it is the **bottom** cap. Case 1 uses `z = height` and a positive Z normal, so it is the **top** cap.

Then we need to first push the indices for each cap of the cylinder, the circles, then we have to use a for loop to connect them.

With 32 slices, my cap-only index layout was:

- Bottom rim: indices 0–31; bottom center: 32.
- Top rim starts at 32 + 1 = 33 and occupies 33–64.
- Top center: 33 + 32 = 65.

So the +1 skips the bottom center to reach the start of the top rim; the next +32 skips the top rim to reach its center.

> **Correction — current code's actual layout:** Those ranges do not match the current implementation, because it adds two vertices per slice: a cap vertex and a side-wall vertex. For 32 slices, the bottom cap vertices are at even indices 0, 2, ..., 62, the bottom side-wall vertices are at odd indices 1, 3, ..., 63, and the bottom center is 64. The top loop starts at 65; its cap vertices are 65, 67, ..., 127, its side-wall vertices are 66, 68, ..., 128, and its center is 129. My earlier ranges counted the cap vertices as if they were stored consecutively.

The normals are axial for the caps, -1 and +1 along the Z axis, and for side walls we have radial normals: `(cos(r), sin(r), 0)`.

> **What I understand now:** The cap normals point along the cylinder's height axis. The side-wall normals point outward from the cylinder, so the same position needs separate vertices when it is used by both surfaces.
