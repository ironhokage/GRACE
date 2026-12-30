# Diligent::LayoutElement

So `Diligent::LayoutElement` is a struct.

It has a public enum type named `FREQUENCY`.

It has 7 public attributes.

5 are Diligent `Uint32` (it means unsigned int 32-bit).

The attributes are:

- `InputIndex` that is of type `Uint32` and from what I can understand it's an index of the element we use, like let's say we have 4 elements then we can get the first or second and so on element from the array.
- `BufferSlot` is also `Uint32` and it's the buffer slot index we are reading the element from, like we have 4 buffers, this helps us select the needed buffer.

> **Correction — what I got wrong:** I was looking at the struct incorrectly. In the current DiligentCore `InputLayout.h`, `LayoutElement` has 10 data members, not 7. Six of them are `Uint32`: `InputIndex`, `BufferSlot`, `NumComponents`, `RelativeOffset`, `Stride`, and `InstanceDataStepRate`. The other members are `HLSLSemantic` (`const Char*`), `ValueType` (`VALUE_TYPE`), `IsNormalized` (`Bool`), and `Frequency` (`INPUT_ELEMENT_FREQUENCY`).

> **Correction — enum:** The enum is not a public enum type named `FREQUENCY` inside the struct. It is the separate `Diligent::INPUT_ELEMENT_FREQUENCY` enum, and `Frequency` is a member of `LayoutElement` that uses that enum.

> **Note:** This note is still incomplete. I have only written down the first two members I was trying to understand; I have not finished the rest yet.
