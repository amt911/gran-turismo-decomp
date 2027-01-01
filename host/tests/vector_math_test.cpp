// The vectors and matrices in plain C++ (include/gt/vector_math.hpp) against the operations of the PSP's vector unit that they take the place of
// (include/gt/vfpu.hpp), bit by bit: random numbers of every size, and the odd ones (0, -0, infinite, "not a number").
#include "psprecomp/allegrex_context.hpp"
#include "psprecomp/runtime.hpp"

#include "gt/vector_math.hpp"
#include "gt/vfpu.hpp"

#include <cstdio>
#include <random>

namespace {
namespace v = gt::vfpu;
using namespace gt::math;
int failures = 0;
std::mt19937 random_bits(1);

bool same(float a, float b) { return std::bit_cast<std::uint32_t>(a) == std::bit_cast<std::uint32_t>(b) || (std::isnan(a) && std::isnan(b)); }
void check(bool ok, const char *what) {
    if (!ok && ++failures < 20) std::printf("FAIL: %s\n", what);
}
float number(int kind) {
    static constexpr float odd[] = {0.0f, -0.0f, 1.0f, -1.0f, 0x1p31f, -0x1p31f, 1e-42f, INFINITY, -INFINITY, NAN};
    const std::uint32_t bits = random_bits();
    if (kind == 0) return std::uniform_real_distribution<float>(-10.0f, 10.0f)(random_bits);
    if (kind == 1) return std::bit_cast<float>(bits);
    return bits % 3u != 0u ? odd[bits / 3u % 10u] : std::uniform_real_distribution<float>(-1e9f, 1e9f)(random_bits);
}
Vector vector(int kind) { return {number(kind), number(kind), number(kind), number(kind)}; }
Matrix matrix(int kind) { return {{{vector(kind), vector(kind), vector(kind), vector(kind)}}}; }
void put(psprecomp::AllegrexContext &ctx, std::uint32_t reg, const Vector &x) {
    const float value[4]{x.x, x.y, x.z, x.w};
    ctx.write_vfpu_vector(value, reg, 4u);
}
void put(psprecomp::AllegrexContext &ctx, std::uint32_t reg, const Matrix &m) { for (unsigned i = 0u; i != 4u; ++i) put(ctx, reg + i, m.column[i]); }
bool same(psprecomp::AllegrexContext &ctx, std::uint32_t reg, const Vector &x, unsigned length = 4u) {
    float value[4]{};
    ctx.read_vfpu_vector(value, reg, length);
    return same(value[0], x.x) && (length < 2u || same(value[1], x.y)) && (length < 3u || same(value[2], x.z)) && (length < 4u || same(value[3], x.w));
}
bool same(psprecomp::AllegrexContext &ctx, std::uint32_t reg, const Matrix &m) {
    for (unsigned i = 0u; i != 4u; ++i) if (!same(ctx, reg + i, m.column[i])) return false;
    return true;
}
// The series as the original's rotations write it: in C100's two first lanes, the cosine of the angle less a quarter of a turn and that of the angle.
void rotation_start(psprecomp::AllegrexContext &ctx, float angle) {
    v::constant(ctx, 0x00u, 1u, 8u), v::load_half(ctx, 0x44u, 0x3800u), v::constant(ctx, 0x20u, 1u, 9u);
    v::move_to(ctx, std::bit_cast<std::uint32_t>(angle), 0x24u);
    v::constant(ctx, 0x40u, 1u, 6u), v::constant(ctx, 0x60u, 1u, 15u);
    v::binary(ctx, v::Binary::Sub, 0x04u, 0x24u, 0x00u, 1u), v::binary(ctx, v::Binary::Mul, 0x40u, 0x40u, 0x44u, 1u);
    v::unary(ctx, 1u, 0x04u, 0x04u, 2u), v::scale(ctx, 0x44u, 0x04u, 0x40u, 2u);
    v::float_to_int(ctx, 17u, 0x44u, 0x44u, 0u, 2u), v::int_to_float(ctx, 0x44u, 0x44u, 0u, 2u), v::scale(ctx, 0x44u, 0x44u, 0x60u, 2u);
    v::prefix(ctx, 1u, 0xE5u), v::binary(ctx, v::Binary::Sub, 0x04u, 0x04u, 0x00u, 2u), v::binary(ctx, v::Binary::Sub, 0x04u, 0x04u, 0x44u, 2u);
    v::unary(ctx, 1u, 0x04u, 0x04u, 2u), v::prefix(ctx, 1u, 0xE0u), v::binary(ctx, v::Binary::Sub, 0x04u, 0x04u, 0x00u, 2u);
    v::binary(ctx, v::Binary::Mul, 0x00u, 0x04u, 0x04u, 2u), v::scale(ctx, 0x44u, 0x00u, 0x61u, 2u), v::binary(ctx, v::Binary::Mul, 0x40u, 0x00u, 0x04u, 2u);
    v::prefix(ctx, 1u, 0xE0u), v::binary(ctx, v::Binary::Add, 0x44u, 0x44u, 0x41u, 2u), v::binary(ctx, v::Binary::Mul, 0x44u, 0x44u, 0x00u, 2u);
    v::prefix(ctx, 1u, 0xE5u), v::binary(ctx, v::Binary::Add, 0x44u, 0x44u, 0x01u, 2u), v::binary(ctx, v::Binary::Mul, 0x44u, 0x44u, 0x00u, 2u);
    v::prefix(ctx, 1u, 0xE0u), v::binary(ctx, v::Binary::Add, 0x44u, 0x44u, 0x01u, 2u), v::binary(ctx, v::Binary::Mul, 0x44u, 0x44u, 0x40u, 2u);
    v::binary(ctx, v::Binary::Add, 0x04u, 0x44u, 0x04u, 2u);
}
} // namespace

int main() {
    static psprecomp::AllegrexContext ctx;
    ctx.vfpu_ctrl[0] = ctx.vfpu_ctrl[1] = 0xE4u, ctx.vfpu_ctrl[2] = 0u;  // as between two instructions: nothing asked of the next one
    for (int i = 0; i < 300'000; ++i) {
        const int kind = i % 3;
        const Matrix a = matrix(kind), b = matrix(kind);
        const Vector p = vector(kind), q = vector(kind);
        put(ctx, 8u, a), put(ctx, 0u, b);
        v::matrix_multiply(ctx, 4u, 0x28u, 0u, 4u);
        check(same(ctx, 4u, a * b), "matrix x matrix");
        put(ctx, 0u, p);
        v::transform(ctx, 1u, 0x28u, 0u, 4u, 4u);
        check(same(ctx, 1u, transform(a, p)), "matrix x vector");
        v::transform(ctx, 1u, 0x28u, 0u, 4u, 3u);
        check(same(ctx, 1u, transform(a, {p.x, p.y, p.z, 1.0f})), "matrix x point");
        v::transform(ctx, 1u, 0x08u, 0u, 4u, 4u);
        check(same(ctx, 1u, transform(transposed(a), p)), "transposed matrix x vector");
        put(ctx, 0u, p), put(ctx, 1u, q);
        v::binary(ctx, v::Binary::Add, 2u, 0u, 1u, 4u), check(same(ctx, 2u, p + q), "sum");
        v::binary(ctx, v::Binary::Sub, 2u, 0u, 1u, 4u), check(same(ctx, 2u, p - q), "difference");
        v::scale(ctx, 2u, 0u, 1u, 4u), check(same(ctx, 2u, p * q.x), "times a number");
        v::dot(ctx, 2u, 0u, 1u, 3u), check(same(ctx, 2u, {dot3(p, q)}, 1u), "dot3");
        v::binary(ctx, v::Binary::Mul, 2u, 0u, 1u, 4u), check(same(ctx, 2u, p * q), "product of each part");
        v::min_max(ctx, 2u, 0u, 1u, 4u, true), check(same(ctx, 2u, larger(p, q)), "the larger");
        v::prefix(ctx, 0u, 0xFE4u), v::min_max(ctx, 2u, 0u, 1u, 4u, true), check(same(ctx, 2u, larger(magnitude(p), q)), "the larger of a magnitude");
        v::float_to_int(ctx, 17u, 2u, 0u, 31u, 4u), v::pack_ints(ctx, 3u, 2u, 2u, 4u);
        const auto two = [](float a, float b) { return std::uint32_t{static_cast<std::uint16_t>(sample_of(a))} | std::uint32_t{static_cast<std::uint16_t>(sample_of(b))} << 16u; };
        check(ctx.vfpu_scalar_bits(0x02u) == two(p.x, p.y) && ctx.vfpu_scalar_bits(0x22u) == two(p.z, p.w), "samples");
        static constexpr Vector kSeries{-0x1.555546p-3f, 0x1.11073cp-7f, -0x1.9943f2p-13f, 0x1.5d1bf8p-19f};  // about those of a sine; any will do
        const Vector series = kind == 0 ? kSeries : q;
        put(ctx, 1u, series);
        rotation_start(ctx, p.x);
        check(same(ctx, 0x04u, {sine(p.x, series), cosine(p.x, series)}, 2u), "sine and cosine");
        v::move_to(ctx, std::bit_cast<std::uint32_t>(p.y), 0x40u), v::rotation(ctx, 0x00u, 0x40u, 2u, 1u);
        const SineCosine quarters = sine_cosine_of_quarters(p.y);
        check(same(ctx, 0x00u, {quarters.sine, quarters.cosine}, 2u), "sine and cosine of quarters");
        for (const std::uint32_t how : {16u, 17u}) {
            const Vector colour = kind == 0 ? p * 0.15f : p;
            put(ctx, 0u, colour), v::unary(ctx, 4u, 0u, 0u, 4u), v::move_to(ctx, 0x437F0000u, 1u), v::scale(ctx, 0u, 0u, 1u, 4u);
            v::float_to_int(ctx, how, 0u, 0u, 23u, 4u), v::pack_ints(ctx, 0u, 0u, 0u, 4u);
            check(ctx.vfpu_scalar_bits(0u) == (how == 16u ? colour_word<ToByte::Nearest>(colour) : colour_word<ToByte::Lower>(colour)), "colour word");
            put(ctx, 0u, p), v::float_to_int(ctx, how, 0u, 0u, 23u, 4u), v::pack_ints(ctx, 0u, 0u, 0u, 4u);
            check(ctx.vfpu_scalar_bits(0u) == (how == 16u ? bytes_word<ToByte::Nearest>(p) : bytes_word<ToByte::Lower>(p)), "four bytes");
        }
        const Vector place = kind == 0 ? p * 400.0f : p;
        put(ctx, 0u, place), v::float_to_int(ctx, 16u, 0u, 0u, 16u, 4u), v::pack_ints(ctx, 3u, 0u, 0u, 4u);
        check(ctx.vfpu_scalar_bits(0x00u) == shorts_word(place.x, place.y) && ctx.vfpu_scalar_bits(0x20u) == shorts_word(place.z, place.w), "two halves");
    }
    if (failures == 0) std::puts("vector_math: all checks passed");
    return failures == 0 ? 0 : 1;
}
