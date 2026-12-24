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

// Merges the sorted ranges of 8-byte {object, order} elements [a0, a1) and [a2, a3) into `out` (t0), by the signed key at
// object+0x134 and then the order word, the first range winning ties. Returns the end of the output.
void func_08BF9F3C(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    const u32 first_end = argument(ctx, 1);
    u32 second = argument(ctx, 2);
    const u32 second_end = argument(ctx, 3);
    u32 out = argument(ctx, 4);
    while (second != second_end && first != first_end) {
        const u32 second_object = word(rt, second);
        const u32 first_object = word(rt, first);
        const s32 second_key = s32_at(rt, second_object + 0x134u);
        const s32 first_key = s32_at(rt, first_object + 0x134u);
        bool take_second = second_key < first_key;
        if (!take_second && !(first_key < second_key)) {
            const s32 first_order = s32_at(rt, first + 4u);
            const s32 second_order = s32_at(rt, second + 4u);
            take_second = second_order < first_order;
        }
        if (take_second) {
            put(rt, out, second_object);
            put(rt, out + 4u, word(rt, second + 4u));
            second += 8u;
        } else {
            put(rt, out, first_object);
            put(rt, out + 4u, word(rt, first + 4u));
            first += 8u;
        }
        out += 8u;
    }
    for (s32 count = static_cast<s32>(first_end - first) >> 3; count > 0; --count) {
        const u32 low = word(rt, first), high = word(rt, first + 4u);
        put(rt, out, low);
        put(rt, out + 4u, high);
        first += 8u;
        out += 8u;
    }
    for (s32 count = static_cast<s32>(second_end - second) >> 3; count > 0; --count) {
        const u32 low = word(rt, second), high = word(rt, second + 4u);
        put(rt, out, low);
        put(rt, out + 4u, high);
        second += 8u;
        out += 8u;
    }
    give(ctx, out);
}

// Walks the ring (object, count, source, visitor, bounds {limit, span}): positions at or past `limit` are moved up
// by `span` for both the index and the value passed to visitor(object, position, target).
void func_08C4FD6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 visitor = argument(ctx, 3);
    const u32 bounds = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 span = word(rt, bounds + 4u);
    const u32 limit = word(rt, bounds);
    const u32 linear_count = count < limit ? count : count - span;
    const u32 rounds = linear_count - 1u;
    put(rt, frame.at(0u), object);
    if (rounds == 0u) {
        give(ctx, count - span);  // v0 is the difference whichever count was chosen
        return;
    }
    u32 index = rounds;
    u32 wrapped_index = rounds + span;
    for (u32 round = 0u; round != rounds; ++round) {
        const u32 position = index < limit ? index : wrapped_index;
        const float scale = call_float(rt, ctx, 0x08B1EF70u, {source});
        const u32 chosen = scaled_to_unsigned_zr469(scale, index + 1u);
        wrapped_index -= 1u;
        index -= 1u;
        // a chosen value at or past `limit` moves up by `span` too
        const u32 target = chosen < limit ? chosen : chosen + span;
        call(rt, ctx, visitor, {object, position, target});
    }
    give(ctx, index < limit ? 1u : 0u);  // the `sltu` in the delay slot of the last loop branch
}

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

// Formats one field (a1 = {sink, byte}, a2 = locale holder, t0 = value, t1 / t2 = format letter and modifier) into a scratch
// buffer and writes it to the sink. Returns the sink in v0 and, in v1, the word holding the failed flag.
void func_08C5F1C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    const u32 value = argument(ctx, 4);
    const u32 letter = static_cast<u32>(static_cast<s8>(argument(ctx, 5)));
    const u32 modifier = static_cast<u32>(static_cast<s8>(argument(ctx, 6)));
    GuestFrame frame(ctx, 0x160u);
    const u32 format = frame.at(0u);  // start of the locals; `frame.at` follows sp, which the scratch buffer lowers
    const u32 sink = word(rt, output);
    const u32 failed_before = u8_at(rt, output + 4u);
    put(rt, format + 0x114u, value);
    put(rt, format + 0x118u, letter);
    put(rt, format + 0x11Cu, modifier);
    put(rt, format + 0x110u, failed_before);
    const u32 facet = call(rt, ctx, 0x08B64C80u, {holder + 0x6Cu});
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    const u32 container = word(rt, holder + 0x6Cu);
    const u32 count = word(rt, container + 8u);
    const u32 items = word(rt, container + 4u);
    const u32 element = index < count ? word(rt, items + index * 4u) : 0u;
    if (element == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {index});  // throws: no such element
        return;
    }
    GuestFrame scratch(ctx, 0x90u);
    const u32 buffer = scratch.at(0u);
    if (s8_at(rt, facet + 0x1Cu) != 0) {
        put8(rt, format, u8_at(rt, facet + 0x42u));
    } else {
        build_code_table_zr469(rt, ctx, facet, format + 0xCu, format + 0x10Cu);
        put8(rt, format, call_virtual(rt, ctx, facet, 0x18u, {facet, 0x25u}));
    }
    if (modifier != 0u) {
        put8(rt, format + 3u, 0u);
        put8(rt, format + 1u, modifier);
        put8(rt, format + 2u, letter);
    } else {
        put8(rt, format + 2u, 0u);
        put8(rt, format + 1u, letter);
    }
    call(rt, ctx, 0x08B61010u, {element, buffer, 0x80u, format, word(rt, format + 0x114u)});
    const u32 length = call(rt, ctx, guest::strlen, {buffer});
    u32 failed = word(rt, format + 0x110u);
    if (failed == 0u) {
        const u32 written = call_virtual(rt, ctx, sink, 0x30u, {sink, buffer, length});
        if (length != written) failed = 1u;
    }
    put8(rt, format + 8u, failed);
    give_pair(ctx, sink, word(rt, format + 8u));
}

} // namespace st_08BF9F3C
} // namespace gt::game

GT_DECOMP(0x08BF9F3Cu, gt::game::st_08BF9F3C::func_08BF9F3C, gt::ReturnKind::Word);
GT_DECOMP(0x08C4FD6Cu, gt::game::st_08BF9F3C::func_08C4FD6C, gt::ReturnKind::Word);
GT_DECOMP(0x08C50034u, gt::game::st_08BF9F3C::func_08C50034, gt::ReturnKind::Word);
GT_DECOMP(0x08C5F1C8u, gt::game::st_08BF9F3C::func_08C5F1C8, gt::ReturnKind::DoubleWord);
