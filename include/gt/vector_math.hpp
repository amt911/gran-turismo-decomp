// Vectors and matrices of numbers, for what the game computed with the PSP's vector unit. Plain values in local variables: nothing stays in a register.
// Each result is the one of that unit's instructions, in the same order of sums (host/tests/vector_math_test.cpp compares them bit by bit), except which of
// two "not a number" a sum keeps.
#pragma once

#include "gt/game_memory.hpp"
#include "gt/vector.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>

namespace gt::math {

using std::uint32_t;

constexpr Vector operator+(const Vector &a, const Vector &b) { return {a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w}; }
constexpr Vector operator-(const Vector &a, const Vector &b) { return {a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w}; }
constexpr Vector operator*(const Vector &a, float b) { return {a.x * b, a.y * b, a.z * b, a.w * b}; }

constexpr Vector operator*(const Vector &a, const Vector &b) { return {a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w}; }  // each part by its own

inline constexpr Matrix kIdentity{{{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}}};

// The sums start at 0, which makes a sum of -0 and -0 a 0.
constexpr float dot3(const Vector &a, const Vector &b) { return a.x * b.x + a.y * b.y + a.z * b.z + 0.0f * 0.0f; }

constexpr Vector transform(const Matrix &m, const Vector &v) {  // m x v
    const auto &c = m.column;
    return {0.0f + c[0].x * v.x + c[1].x * v.y + c[2].x * v.z + c[3].x * v.w, 0.0f + c[0].y * v.x + c[1].y * v.y + c[2].y * v.z + c[3].y * v.w,
            0.0f + c[0].z * v.x + c[1].z * v.y + c[2].z * v.z + c[3].z * v.w, 0.0f + c[0].w * v.x + c[1].w * v.y + c[2].w * v.z + c[3].w * v.w};
}

constexpr Matrix operator*(const Matrix &a, const Matrix &b) {
    return {{{transform(a, b.column[0]), transform(a, b.column[1]), transform(a, b.column[2]), transform(a, b.column[3])}}};
}

constexpr Matrix transposed(const Matrix &m) {
    const auto &c = m.column;
    return {{{{c[0].x, c[1].x, c[2].x, c[3].x}, {c[0].y, c[1].y, c[2].y, c[3].y}, {c[0].z, c[1].z, c[2].z, c[3].z}, {c[0].w, c[1].w, c[2].w, c[3].w}}}};
}

// The larger of the two; the second when they are equal. A "not a number" or an infinite one is compared by its bits, as the unit does: a positive "not a
// number" is above every number.
inline float larger(float a, float b) {
    if (std::isfinite(a) && std::isfinite(b)) return b < a ? a : b;
    const auto x = std::bit_cast<std::int32_t>(a), y = std::bit_cast<std::int32_t>(b);
    return std::bit_cast<float>((x < 0 && y < 0) == (x < y) ? x : y);
}
inline Vector larger(const Vector &a, const Vector &b) { return {larger(a.x, b.x), larger(a.y, b.y), larger(a.z, b.z), larger(a.w, b.w)}; }
inline Vector magnitude(const Vector &a) { return {std::fabs(a.x), std::fabs(a.y), std::fabs(a.z), std::fabs(a.w)}; }

// Without its decimals, as far as a whole number of 32 bits goes.
inline float whole_part(float value) {
    if (!(value < 2147483648.0f)) return 2147483648.0f;  // also "not a number"
    if (value <= -2147483648.0f) return -2147483648.0f;
    return static_cast<float>(static_cast<std::int32_t>(value));
}

inline constexpr float kPi = 0x1.921fb6p+1f, kHalfPi = 0x1.921fb6p+0f, kTwoPi = 0x1.921fb6p+2f, kOneOverPi = 0x1.45f306p-2f;

// The cosine of an angle in radians, as the game computes it: the angle taken to where a polynomial of degree 9 is good. `series`: its four numbers.
inline float cosine(float angle, const Vector &series) {
    float x = std::fabs(angle);
    const float turns = whole_part(x * (kOneOverPi * 0.5f));
    x = std::fabs(x - kPi - turns * kTwoPi) - kHalfPi;
    const float square = x * x;
    return (((square * series.w + series.z) * square + series.y) * square + series.x) * (square * x) + x;
}
inline float sine(float angle, const Vector &series) { return cosine(angle - kHalfPi, series); }

struct SineCosine {
    float sine = 0.0f, cosine = 0.0f;
};

// Of an angle in quarters of a turn.
inline SineCosine sine_cosine_of_quarters(float quarters) { return {std::sin(quarters * kHalfPi), std::cos(quarters * kHalfPi)}; }

// Of an angle in degrees, whole turns taken away first.
inline SineCosine sine_cosine_of_degrees(float degrees) {
    const float quarters = degrees * std::bit_cast<float>(0x3C360B61u);  // 1 / 90
    return sine_cosine_of_quarters(quarters - whole_part(quarters * 0.25f) * 4.0f);
}

// A rotation by an angle, whose sine and cosine are given, about each of the three axes.
constexpr Matrix rotation_about_x(const SineCosine &of) {
    return {{{kIdentity.column[0], {0.0f, of.cosine, of.sine, 0.0f}, {0.0f, -of.sine, of.cosine, 0.0f}, kIdentity.column[3]}}};
}
constexpr Matrix rotation_about_y(const SineCosine &of) {
    return {{{{of.cosine, 0.0f, -of.sine, 0.0f}, kIdentity.column[1], {of.sine, 0.0f, of.cosine, 0.0f}, kIdentity.column[3]}}};
}
constexpr Matrix rotation_about_z(const SineCosine &of) {
    return {{{{of.cosine, of.sine, 0.0f, 0.0f}, {-of.sine, of.cosine, 0.0f, 0.0f}, kIdentity.column[2], kIdentity.column[3]}}};
}

// About any axis; `axis` may have any length.
inline Matrix rotation_about(const Vector &axis, const SineCosine &of) {
    const float shorter = 1.0f / std::sqrt(dot3(axis, axis));
    const Vector n{axis.x * shorter, axis.y * shorter, axis.z * shorter, 0.0f};
    const float rest = 1.0f - of.cosine, sine = of.sine, minus = -of.sine;
    const Vector a = n * (n.x * rest), b = n * (n.y * rest), c = n * (n.z * rest);
    return {{{{a.x + of.cosine, b.x + sine * n.z, c.x + minus * n.y, 0.0f},
              {a.y + minus * n.z, b.y + of.cosine, c.y + sine * n.x, 0.0f},
              {a.z + sine * n.y, b.z + minus * n.x, c.z + of.cosine, 0.0f},
              {a.w, b.w, c.w, 1.0f}}}};
}

constexpr float between_0_and_1(float value) { return value <= 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value); }
constexpr Vector between_0_and_1(const Vector &v) { return {between_0_and_1(v.x), between_0_and_1(v.y), between_0_and_1(v.z), between_0_and_1(v.w)}; }

// Four numbers in one word, a byte each, the first in the low one; what does not fit becomes the nearest that does.
enum class ToByte { Nearest, Lower };  // what is done with what a byte cannot hold
template <ToByte How>
uint32_t byte_of(float value) {
    const float scaled = value * 0x1p23f;
    if (!(scaled < 0x1p31f)) return 255u;  // also "not a number"
    if (scaled <= 0.0f) return 0u;
    return static_cast<uint32_t>(How == ToByte::Nearest ? std::nearbyint(scaled) : scaled) >> 23u;
}
template <ToByte How>
uint32_t bytes_word(const Vector &v) {
    return byte_of<How>(v.x) | byte_of<How>(v.y) << 8u | byte_of<How>(v.z) << 16u | byte_of<How>(v.w) << 24u;
}
// A colour in one word, red in the low byte, from its four parts between 0 and 1.
template <ToByte How>
uint32_t colour_word(const Vector &colour) { return bytes_word<How>(between_0_and_1(colour) * 255.0f); }

// Two numbers in one word, 16 bits with sign each, the first in the low half; what does not fit becomes the nearest that does.
inline uint32_t shorts_word(float low, float high) {
    const auto half = [](float value) -> uint32_t {
        const float scaled = value * 0x1p16f;
        if (!(scaled < 0x1p31f)) return 0x7FFFu;  // also "not a number"
        if (scaled <= -0x1p31f) return 0x8000u;
        return static_cast<uint32_t>(static_cast<std::int32_t>(std::nearbyint(scaled))) >> 16u;
    };
    return half(low) | half(high) << 16u;
}

// A sound's sample of 16 bits, from a number between -1 and 1; what does not fit becomes the nearest that does.
inline std::int16_t sample_of(float value) {
    const float scaled = value * 0x1p31f;
    if (!(scaled < 0x1p31f)) return 0x7FFF;  // also "not a number"
    if (scaled <= -0x1p31f) return -0x8000;
    return static_cast<std::int16_t>(static_cast<std::int32_t>(scaled) >> 16);
}

// ---- In the game's memory: four floats, the first at `address`. `game`: gt::Game, or whatever has its `rt`.
template <typename Game> float load_float(Game &game, uint32_t address) { return std::bit_cast<float>(gt::detail::by_address(game.rt).load32(address)); }
template <typename Game> void store_float(Game &game, uint32_t address, float value) { gt::detail::by_address(game.rt).store32(address, std::bit_cast<uint32_t>(value)); }

template <typename Game> Vector load_vector(Game &game, uint32_t address) {
    return {load_float(game, address), load_float(game, address + 4u), load_float(game, address + 8u), load_float(game, address + 12u)};
}
template <typename Game> Vector load_vector3(Game &game, uint32_t address, float w) {
    return {load_float(game, address), load_float(game, address + 4u), load_float(game, address + 8u), w};
}
template <typename Game> void store(Game &game, uint32_t address, const Vector &v) {
    store_float(game, address, v.x), store_float(game, address + 4u, v.y), store_float(game, address + 8u, v.z), store_float(game, address + 12u, v.w);
}
template <typename Game> void store3(Game &game, uint32_t address, const Vector &v) {
    store_float(game, address, v.x), store_float(game, address + 4u, v.y), store_float(game, address + 8u, v.z);
}
// Four samples of a sound in a row, two of each ear, from -1 to 1.
template <typename Game> Vector load_samples(Game &game, uint32_t address) {
    const auto sample = [&](uint32_t n) { return static_cast<float>(static_cast<std::int16_t>(gt::detail::by_address(game.rt).load16(address + 2u * n))) * 0x1p-15f; };
    return {sample(0u), sample(1u), sample(2u), sample(3u)};
}
template <typename Game> void store_samples(Game &game, uint32_t address, const Vector &v) {
    const auto put = [&](uint32_t n, float value) { gt::detail::by_address(game.rt).store16(address + 2u * n, static_cast<std::uint16_t>(sample_of(value))); };
    put(0u, v.x), put(1u, v.y), put(2u, v.z), put(3u, v.w);
}

template <typename Game> Matrix load_matrix(Game &game, uint32_t address) {
    return {{{load_vector(game, address), load_vector(game, address + 0x10u), load_vector(game, address + 0x20u), load_vector(game, address + 0x30u)}}};
}
template <typename Game> void store(Game &game, uint32_t address, const Matrix &m) {
    for (uint32_t i = 0u; i != 4u; ++i) store(game, address + 0x10u * i, m.column[i]);
}

} // namespace gt::math
