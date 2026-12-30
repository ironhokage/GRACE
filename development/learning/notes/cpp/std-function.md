# `std::function`

## What it is

`std::function` is a general-purpose wrapper for a callable object. In other words, it lets me store something that I can call later, as long as it matches a particular function signature.

For example, `std::function<void()>` can store a callable that takes no arguments and returns nothing:

```cpp
#include <functional>
#include <iostream>

void SayHello()
{
    std::cout << "Hello\n";
}

int main()
{
    std::function<void()> Callback = SayHello;
    Callback();
}
```

The wrapper is not the function itself. It stores a callable target and lets me invoke that target through one consistent interface.

## What can it store?

It can hold different kinds of callables, as long as they are compatible with its signature:

```cpp
#include <functional>

void FreeFunction() {}

struct Example
{
    void MemberFunction() {}
};

int main()
{
    std::function<void()> Callback1 = FreeFunction;

    Callback1 = []() {
        // Lambda
    };

    Example Object;
    Callback1 = [&Object]() {
        Object.MemberFunction();
    };
}
```

A free function, lambda, function object, or a bound callable can be stored. The exact callable type does not have to be written at the place where the `std::function` is declared.

## Callable signature

The type inside the angle brackets describes the arguments and return type:

- `std::function<void()>`: no arguments, returns `void`.
- `std::function<int(float)>`: takes a `float`, returns an `int`.
- `std::function<bool(int, int)>`: takes two `int` values, returns a `bool`.

Example:

```cpp
std::function<float(float, float)> Add =
    [](float A, float B) {
        return A + B;
    };

const float Result = Add(2.0f, 3.0f);
```

## How it works: type erasure

Different callable types have different C++ types. A lambda, for example, has its own compiler-generated type. `std::function` hides those concrete types behind one common wrapper interface. This is called **type erasure**.

That is why I can replace one compatible callable with another without changing the declared `std::function` type.

## Lifetime and empty functions

The callable stored by `std::function` must remain safe to invoke. If a lambda captures a reference, the referenced object must still be alive when the lambda is called.

A `std::function` can also be empty:

```cpp
std::function<void()> Callback;

if (Callback)
{
    Callback();
}
```

Calling an empty `std::function` throws `std::bad_function_call`, so checking it before invocation is useful when an empty callback is possible.

## When it is useful in an engine

It can be useful for callbacks, event handlers, or configurable behavior where I want to store different callable types behind one interface.

It is not automatically the best choice for every callback. It may involve indirection and can require allocation for some stored callables. If the callable type is known at compile time, a template can avoid that type-erasure wrapper. A plain function pointer is simpler when I only need a function with no captured state.

## Alternatives

- **Function pointer:** simple and lightweight, but does not directly store a capturing lambda or arbitrary state.
- **Template parameter:** keeps the concrete callable type and can be efficient, but the type must be known at compile time.
- **`std::function`:** flexible runtime storage for different callable types with the same signature, with some overhead compared with a direct call.

## What I understand now

- `std::function` stores a callable, not just a regular function.
- Its signature specifies the argument types and return type.
- Type erasure lets different callable types use the same wrapper type.
- I need to think about the lifetime of anything a stored lambda captures.
- I should choose it when runtime flexibility is useful, not just because it can store a callback.

## Open questions

- Where would a runtime-stored callback be useful in GRACE's event or editor systems?
- What are the actual performance costs for the callables I plan to store?
