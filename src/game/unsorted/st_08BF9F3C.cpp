// Structured rewrites of functions from 08BF9F3C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08BF9F3C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BF9F3C;

// visit(object, count, source, visitor): fills a temporary table of count - 1 halfwords from the source, calls
// visitor(object, index, table[index - 1]) for index 1 .. count - 1, releases the table and returns what the last
// call left in v0.
GT_FUNCTION(0x08C50034u, unshuffle_elements, Void, (Game &game, u32 object, u32 count, Ptr<Object_08B1EDE8> source, u32 visitor)) {
    GT_FRAME(0x40u);
    const u32 size = count - 1u;
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    u32 bytes = 0u;
    Ptr<u16> table = 0u;
    if (size != 0u) {
        bytes = size * 2u;
        table = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    put(game, frame.at(0xCu), table + bytes);
    put(game, frame.at(4u), table);
    put(game, frame.at(8u), table);
    put16(game, frame.at(2u), 0u);
    call_fill_halves(game, table, size, frame.at(2u));
    const u32 start = word(game, frame.at(4u));
    put(game, frame.at(8u), bytes + start);
    if (size != 0u) {
        u32 factor = count;
        u32 remaining = size * 2u - 2u;
        for (u32 index = 0u; index != size; ++index) {
            const Ptr<u16> slot = remaining + word(game, frame.at(4u));
            const float scale = get_random_unit_float(game, source);
            remaining -= 2u;
            const float product = psp_mul(scale, unsigned_to_float_zr469(factor));
            --factor;
            *slot = static_cast<u32>(gt::trunc_word(product));
        }
    }
    if (!(count < 2u)) {
        for (u32 index = 1u; index != count; ++index) {
            const Ptr<u16> entry = word(game, frame.at(4u)) + (index - 1u) * 2u;
            const u32 value = *entry;
            low_word_before(game, entry);
            call_address(game, visitor, {object, index, value});
        }
    }
    if (count < 2u) {}  // the `count < 2` test is still in v0 for the release
    const u32 table_start = word(game, frame.at(4u));
    func_08C4FC40(game, table_start, word(game, frame.at(8u)));
    const u32 allocated = word(game, frame.at(4u));
    if (allocated != 0u) gt_libc_free(game, allocated);
}

} // namespace gt::game
