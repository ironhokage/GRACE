# Including the `<array>` Header

I ran into this while building GRACE on Windows with MSVC. The compiler reported that `std::array` was undefined, even though the code worked in another build environment.

The fix was to include the standard header that declares `std::array`:

```cpp
#include <array>
#include <vector>
```

For example, the source file that declares the face normals should include `<array>` directly:

```cpp
static constexpr std::array<glm::vec3, NumFaces> FaceNormals{
    glm::vec3{+1, 0, 0},
    glm::vec3{-1, 0, 0},
    glm::vec3{0, +1, 0},
    glm::vec3{0, -1, 0},
    glm::vec3{0, 0, +1},
    glm::vec3{0, 0, -1},
};
```

Without the header, MSVC reported errors similar to:

```text
error C2027: use of undefined type 'std::array<glm::vec3,6>'
error C2676: binary '[': 'const std::array<glm::vec3,6>' does not define this operator
```

The second error is a consequence of the first one: the compiler does not have the complete definition of `std::array`, so it cannot use its subscript operator.

## Why this happened

The problem is not specific to Windows 11 or to MSVC. `std::array` is part of the C++ standard library, and its declaration is provided by `<array>`. A source file must include the header for every standard-library feature it uses directly.

Another compiler or a different set of included headers might accidentally make `std::array` visible through an indirect include. That is not something the code should rely on. If a file uses `std::array`, it should include `<array>` itself.

## Header style

I use angle brackets for standard-library headers:

```cpp
#include <array>
#include <vector>
```

Project headers are normally included with quotes:

```cpp
#include "BasicMeshPrimitives.h"
#include "MeshData.h"
```

The important part is not the Windows version; it is making each source file include what it actually uses.
