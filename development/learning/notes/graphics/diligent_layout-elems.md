# Diligent Engine: `LayoutElement`

I was looking through `Diligent::LayoutElement` to understand how the graphics pipeline knows what is inside a vertex buffer.

A `LayoutElement` describes one vertex-input attribute. For example, a vertex can contain a position, a normal, and texture coordinates. Each of those attributes can be described by a separate layout element.

The definition is in:

`thirdparty/DiligentCore/Graphics/GraphicsEngine/interface/InputLayout.h`

## The members

I initially thought the struct had seven public attributes and that five of them were `Uint32`. That was incomplete. In the current DiligentCore version, it has ten data members:

| Member | What it describes |
|---|---|
| `HLSLSemantic` | The shader input semantic name. The default is `"ATTRIB"`. |
| `InputIndex` | The input/semantic index used to match the vertex shader input. |
| `BufferSlot` | Which vertex buffer slot supplies this attribute. |
| `NumComponents` | How many components the attribute has: 1, 2, 3, or 4. |
| `ValueType` | The data type of each component, such as `VT_FLOAT32`. |
| `IsNormalized` | Whether integer input values should be normalized to a floating-point range. It is ignored for floating-point input types. |
| `RelativeOffset` | The byte offset of this attribute from the beginning of a vertex element. |
| `Stride` | The byte distance between consecutive elements in the buffer slot. |
| `Frequency` | Whether the data is per-vertex or per-instance. |
| `InstanceDataStepRate` | How many instances use the same per-instance element before the input advances. |

There are six `Uint32` members: `InputIndex`, `BufferSlot`, `NumComponents`, `RelativeOffset`, `Stride`, and `InstanceDataStepRate`. The other members use different types.

## The frequency enum

The frequency is not a nested enum called `FREQUENCY`. Diligent declares a separate enum named `INPUT_ELEMENT_FREQUENCY`:

- `INPUT_ELEMENT_FREQUENCY_UNDEFINED`
- `INPUT_ELEMENT_FREQUENCY_PER_VERTEX`
- `INPUT_ELEMENT_FREQUENCY_PER_INSTANCE`

Per-vertex data advances for each vertex. Per-instance data advances according to the instance step rate.

## Example

A vertex might be defined like this:

```cpp
struct Vertex
{
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoord;
};
```

If all three attributes are stored in one interleaved vertex buffer, they use the same buffer slot and a stride equal to the size of one `Vertex`. Their relative offsets identify where each attribute begins inside that vertex.

Conceptually:

```text
One vertex:
[ Position ][ Normal ][ TexCoord ]

Next vertex:
[ Position ][ Normal ][ TexCoord ]
```

The layout tells Diligent how to interpret those bytes. It does not create the vertex buffer or fill it with data. The buffer contains the bytes; the input layout describes how the vertex shader should read them.

## Automatic offset and stride

Diligent provides special automatic values for `RelativeOffset` and `Stride`. When automatic offset is used, Diligent places an attribute after the previous attribute in the same input layout. When automatic stride is used, Diligent calculates the stride based on the layout elements in that buffer slot.

I should use explicit values when I need a specific memory layout, and make sure all attributes in the same buffer slot agree on the stride.

## What I understand now

- A layout element describes one attribute, not one whole vertex.
- `BufferSlot` chooses the vertex buffer; `InputIndex` identifies the shader input.
- `NumComponents` and `ValueType` describe the attribute's data.
- `RelativeOffset` and `Stride` describe where the attribute is in memory.
- `Frequency` distinguishes per-vertex from per-instance data.

This note describes the DiligentCore definition currently vendored in GRACE. If that dependency is updated, I should check the header again.
