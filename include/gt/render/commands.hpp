// The commands of the PSP's graphics chip that the game's graphics library writes in its lists. A command is one word: its number in the top byte and
// 24 bits of value.
// The names follow the public ones of the PSP's homebrew kit (pspsdk). Next to each, what our renderer does with the value (lcs-recomp, lcs/host/ge_renderer.cpp
// and lcs_ge_exec.cpp; the copies, host/ge_trace.cpp), which draws the game as the PSP does: that is the evidence that the number is what the name says.
// (*) our renderer does not read it: the name is only the public one.
#pragma once

#include <bit>
#include <cstdint>

namespace gt::render {

enum class Command : std::uint8_t {
    // The list itself.
    Vertices = 0x01,       // where the next vertices are, the low 24 bits
    Indices = 0x02,        // where the next indices are
    Draw = 0x04,           // bits 16-18 the shape, bits 0-15 how many vertices
    Jump = 0x08,           // go on at an address
    JumpIfHidden = 0x09,   // the same when the last box was not on the screen (*)
    Call = 0x0A,           // read another list and come back
    Return = 0x0B,
    End = 0x0C,            // the list ends
    Signal = 0x0E,  // (*)
    Finish = 0x0F,         // tells the game that the list was read
    Base = 0x10,           // bits 16-19: bits 24-27 of the addresses that come after
    VertexFormat = 0x12,   // which data each vertex has, and in which form
    Offset = 0x13,         // is added to the addresses, bits 8-31
    RegionStart = 0x15,    // the corner of the drawing area, x in bits 0-9, y in bits 10-19
    RegionEnd = 0x16,
    // What can be on or off: bit 0. The library writes them by number (Lighting + n).
    Lighting = 0x17,
    Light0 = 0x18,         // to 0x1B, the four lights
    DepthClip = 0x1C,
    HideFace = 0x1D,       // one side of the triangles is not drawn: FrontFace
    Texture = 0x1E,
    Fog = 0x1F,
    Dither = 0x20,         // (*)
    BlendOn = 0x21,
    AlphaTestOn = 0x22,
    DepthTestOn = 0x23,
    StencilTestOn = 0x24,
    // Matrices: which row comes next, and the rows, one number at a time.
    BoneMatrixRow = 0x2A,
    BoneMatrix = 0x2B,
    Morph0 = 0x2C,         // to 0x33, how much of each shape of a vertex
    Morph1 = 0x2D,
    WorldMatrixRow = 0x3A,
    WorldMatrix = 0x3B,
    ViewMatrixRow = 0x3C,
    ViewMatrix = 0x3D,
    LensMatrixRow = 0x3E,
    LensMatrix = 0x3F,
    TextureMatrixRow = 0x40,
    TextureMatrix = 0x41,
    // From the picture's space to the screen. Numbers in floating point without their low 8 bits.
    ScreenScaleX = 0x42,
    ScreenScaleY = 0x43,
    ScreenScaleZ = 0x44,
    ScreenCentreX = 0x45,
    ScreenCentreY = 0x46,
    ScreenCentreZ = 0x47,
    TextureScaleU = 0x48,
    TextureScaleV = 0x49,
    TextureOffsetU = 0x4A,
    TextureOffsetV = 0x4B,
    ScreenOffsetX = 0x4C,  // sixteenths of a point
    ScreenOffsetY = 0x4D,
    // Light and material. A colour is 24 bits, red the lowest.
    SmoothShading = 0x50,      // bit 0: the colour changes between vertices
    ReverseNormals = 0x51,     // bit 0
    MaterialFromVertex = 0x53, // which of the three colours of the material is the vertex's
    MaterialEmitted = 0x54,
    MaterialAmbient = 0x55,
    MaterialDiffuse = 0x56,
    MaterialSpecular = 0x57,
    MaterialAlpha = 0x58,
    MaterialShine = 0x5B,      // the exponent of the shine
    AmbientColour = 0x5C,      // of the whole scene
    AmbientAlpha = 0x5D,
    SeparateSpecular = 0x5E,   // bit 0: the shine is added after the texture (*)
    LightType0 = 0x5F,         // to 0x62; bits 8-9 the kind, bits 0-1 which colours it gives
    LightPosition0X = 0x63,    // three for each light, to 0x6E
    LightPosition0Y = 0x64,
    LightPosition0Z = 0x65,
    LightDirection0X = 0x6F,   // three for each light, to 0x7A
    LightDirection0Y = 0x70,
    LightDirection0Z = 0x71,
    LightWeakens0 = 0x7B,      // three for each light, to 0x86: less light with the distance
    LightExponent0 = 0x87,     // to 0x8A, of a spot
    LightCutoff0 = 0x8B,       // to 0x8E
    LightColour0 = 0x8F,       // three for each light, to 0x9A: ambient, diffuse, specular
    FrontFace = 0x9B,          // which side of a triangle is not drawn
    // Where it draws.
    Picture = 0x9C,        // the address in the video memory, the low 24 bits
    PictureWidth = 0x9D,   // bits 0-10 the points of a row, bits 16-23 the top of the address
    Depth = 0x9E,
    DepthWidth = 0x9F,
    // Textures. There are eight sizes of each, 0 the biggest.
    Texture0 = 0xA0,       // to 0xA7, the address, the low 24 bits
    TextureWidth0 = 0xA8,  // to 0xAF: bits 0-10 the points of a row, bits 16-19 the top of the address
    Palette = 0xB0,
    PaletteTop = 0xB1,     // bits 16-19: the top of its address
    CopyFrom = 0xB2,       // a copy of a rectangle, as with the textures: address, then width and top of the address
    CopyFromWidth = 0xB3,
    CopyTo = 0xB4,
    CopyToWidth = 0xB5,
    TextureSize0 = 0xB8,   // to 0xBF: bits 0-3 and 8-11, the width and the height as powers of two
    TextureMapping = 0xC0, // the first of the twelve that the library keeps in a table
    TextureShade = 0xC1,   // which two lights lay the texture: bits 0-1 and 8-9
    TextureMode = 0xC2,    // bit 0: in blocks; bits 16-18: the smallest size
    TextureFormat = 0xC3,
    PaletteLoad = 0xC4,  // how many blocks of 8 colours are read from it
    PaletteFormat = 0xC5,  // bits 0-1 the format, 2-6 a shift, 8-15 a mask, 16-20 the first colour / 16
    TextureFilter = 0xC6,  // bits 0-2 when it is small, bit 8 when it is big
    TextureWrap = 0xC7,    // bits 0 and 8: the edge goes on instead of starting again
    TextureLevel = 0xC8,   // bits 0-1 how the size is chosen, 16-23 sixteenths of a size more
    TextureUse = 0xC9,     // bits 0-2 how it mixes with the colour, 8 with its alpha, 16 twice as bright
    TextureColour = 0xCA,
    TextureSync = 0xCC,    // wait until the copy has ended (*)
    FogEnd = 0xCD,
    FogScale = 0xCE,
    FogColour = 0xCF,
    TextureSlope = 0xD0,
    PictureFormat = 0xD2,  // bits 0-1
    Clear = 0xD3,          // bit 0: what is drawn clears; bits 8-10: colour, alpha and depth
    ScissorStart = 0xD4,   // x in bits 0-9, y in bits 10-19
    ScissorEnd = 0xD5,
    DepthLowest = 0xD6,    // (*)
    DepthHighest = 0xD7,   // (*)
    // What is drawn and what is not.
    AlphaTest = 0xDB,      // bits 0-2 the comparison, 8-15 the value, 16-23 the mask
    StencilTest = 0xDC,    // the same three
    StencilAction = 0xDD,  // what happens when it fails, when the depth fails and when it passes
    DepthTest = 0xDE,      // bits 0-2 the comparison
    Blend = 0xDF,          // bits 0-3 the factor of what is drawn, 4-7 the one of what was there, 8-10 the operation
    BlendColourA = 0xE0,   // the fixed colours that are factors
    BlendColourB = 0xE1,
    Dither0 = 0xE2,        // to 0xE5, the four rows of the pattern (*)
    DepthKept = 0xE7,      // bit 0: the depth is not written
    ColourKept = 0xE8,     // the bits of the colour that are not written
    AlphaKept = 0xE9,      // the same of the alpha
    CopyStart = 0xEA,      // bit 0: four bytes a point, else two
    CopyFromPlace = 0xEB,  // x in bits 0-9, y in bits 10-19
    CopyToPlace = 0xEC,
    CopySize = 0xEE,       // less one, the same bits
};

constexpr Command operator+(Command first, std::uint32_t further) { return static_cast<Command>(static_cast<std::uint32_t>(first) + further); }

constexpr Command which_of(std::uint32_t word) { return static_cast<Command>(word >> 24u); }

constexpr std::uint32_t command(Command which, std::uint32_t value = 0u) { return static_cast<std::uint32_t>(which) << 24u | (value & 0x00FFFFFFu); }

// A number in floating point, without its low 8 bits.
constexpr std::uint32_t command(Command which, float value) { return command(which, std::bit_cast<std::uint32_t>(value) >> 8u); }

// The top of an address: it goes before the command that has the other 24 bits.
constexpr std::uint32_t base_of(std::uint32_t address) { return command(Command::Base, (address >> 24u) << 16u); }

// Vertices drawn as `shape`: points, lines, a line, triangles, a strip, a fan or rectangles.
constexpr std::uint32_t draw(std::uint32_t shape, std::uint32_t vertices) { return command(Command::Draw, (shape & 7u) << 16u | (vertices & 0xFFFFu)); }

} // namespace gt::render
