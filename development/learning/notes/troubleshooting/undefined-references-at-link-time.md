# Undefined References to GraphicsDevice Symbols

> Historical build error. The original note does not record a confirmed resolution.

## Symptom

The linker reported undefined references to:

- `GRACE::GraphicsDevice::GraphicsDevice()`
- `GRACE::GraphicsDevice::~GraphicsDevice()`
- `GRACE::GraphicsDevice::OnResize(GLFWwindow*, int, int)`

The errors originated from object code built from `engine/window/Window.cpp`.

## What this means

The compiler was able to compile code that referred to these functions, because it had declarations for them. But during linking, the linker could not find matching function definitions in the object files or libraries being linked into the final program.

This is different from a compiler error. A declaration tells the compiler that a function exists and describes its signature. The linker still needs the compiled definition.

## Investigation checklist

1. **Is the implementation file part of the target?** Check that `GraphicsDevice.cpp` is included in the executable or library in CMake.
2. **Do the declarations and definitions match?** Check the namespace, class name, return type, parameter types, and const/reference qualifiers.
3. **Is the definition actually implemented?** A declaration in a header is not enough.
4. **Is it excluded by a build condition?** Check platform-specific source lists and preprocessor conditions.
5. **Is the correct library linked?** If the implementation is in another library, make sure the target links that library.
6. **Was the object file rebuilt?** Stale build output can sometimes make the result confusing, so a clean rebuild can help confirm the diagnosis.

## Resolution

- **Confirmed fix:** not recorded in the original troubleshooting note.
- **Follow-up:** record the actual cause and the change that fixed it after reproducing or verifying the issue.

I should not write down a guessed fix as fact. The important thing is to distinguish what the linker error tells me from what I still need to investigate.
