// Structured rewrites of functions from 08BF9F3C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BF9F3C {

using namespace gt::game::structured;

namespace {

// `factor` as a float for the compiler's unsigned int -> float sequence: the value converted as a signed word, or the
// halved word converted and doubled when it is too large for a signed conversion.
static float unsigned_to_float_zr469(u32 factor) {
    if (static_cast<s32>(factor) >= 0) return static_cast<float>(static_cast<s32>(factor));
    return static_cast<float>(static_cast<s32>(factor >> 1)) * 2.0f;
}

// `scale` times `factor`, truncated as the unsigned-aware float-to-word sequence does it: values at or past 2^31 are
// truncated after subtracting 2^31 and get the top bit back.
static u32 scaled_to_unsigned_zr469(float scale, u32 factor) {
    const float product = psp_mul(scale, unsigned_to_float_zr469(factor));
    if (!(2147483648.0f <= product)) return static_cast<u32>(gt::trunc_word(product));  // also for NaN, as `bc1f` does
    return static_cast<u32>(gt::trunc_word(product - 2147483648.0f)) | 0x80000000u;
}

// Builds the facet's code table (identity table at `identity`, converted table at facet+0x1D) and flags facet+0x1C
// with 1, or 2 when the converted table differs from the identity one.
static void build_code_table_zr469(Runtime &rt, AllegrexContext &ctx, u32 facet, u32 identity, u32 end_out) {
    for (u32 code = 0u; code != 0x100u; ++code) put8(rt, identity + code, code);
    const u32 table = facet + 0x1Du;
    call_virtual(rt, ctx, facet, 0x1Cu, {facet, identity, end_out, table});
    put8(rt, facet + 0x1Cu, 1u);
    if (call(rt, ctx, guest::memcmp, {identity, table, 0x100u}) != 0u) put8(rt, facet + 0x1Cu, 2u);
}

} // namespace

// visit(object, count, source, visitor): fills a temporary table of count - 1 halfwords from the source, calls
// visitor(object, index, table[index - 1]) for index 1 .. count - 1, releases the table and returns what the last
// call left in v0.
void func_08C50034(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 visitor = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 size = count - 1u;
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    u32 bytes = 0u;
    u32 table = 0u;
    if (size != 0u) {
        bytes = size * 2u;
        table = call(rt, ctx, 0x08B35DA0u, {bytes});
    }
    put(rt, frame.at(0xCu), table + bytes);
    put(rt, frame.at(4u), table);
    put(rt, frame.at(8u), table);
    put16(rt, frame.at(2u), 0u);
    give(ctx, table + bytes);
    call(rt, ctx, 0x08C4FD44u, {table, size, frame.at(2u), frame.at(1u)});
    const u32 start = word(rt, frame.at(4u));
    put(rt, frame.at(8u), bytes + start);
    if (size != 0u) {
        u32 factor = count;
        u32 remaining = size * 2u - 2u;
        for (u32 index = 0u; index != size; ++index) {
            const u32 slot = remaining + word(rt, frame.at(4u));
            const float scale = call_float(rt, ctx, 0x08B1EF70u, {source});
            remaining -= 2u;
            const float product = psp_mul(scale, unsigned_to_float_zr469(factor));
            --factor;
            put16(rt, slot, static_cast<u32>(gt::trunc_word(product)));
        }
    }
    if (!(count < 2u)) {
        for (u32 index = 1u; index != count; ++index) {
            const u32 entry = word(rt, frame.at(4u)) + (index - 1u) * 2u;
            const u32 value = u16_at(rt, entry);
            give(ctx, entry);
            call(rt, ctx, visitor, {object, index, value});
        }
    }
    if (count < 2u) give(ctx, 1u);  // the `count < 2` test is still in v0 for the release
    const u32 table_start = word(rt, frame.at(4u));
    call(rt, ctx, 0x08C4FC40u, {table_start, word(rt, frame.at(8u)), frame.at(0u)});
    const u32 allocated = word(rt, frame.at(4u));
    if (allocated != 0u) call(rt, ctx, 0x08B35254u, {allocated});
}

} // namespace st_08BF9F3C
} // namespace gt::game

GT_DECOMP(0x08C50034u, gt::game::st_08BF9F3C::func_08C50034, gt::ReturnKind::Word);
