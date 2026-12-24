// Structured rewrites of functions from 08A7951C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A7951C {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters are at `data` (header 12 bytes before; the empty one is never freed).
static void release_string_r399(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

// True when the string at `key` sorts before the string at +0x10 of the map node (shorter length first, then the lengths).
static bool key_before_node_r399(Runtime &rt, AllegrexContext &ctx, u32 key, u32 node) {
    const u32 mine = word(rt, key);
    const u32 length = word(rt, mine - 0xCu);
    const u32 theirs = word(rt, node + 0x10u);
    const u32 their_length = word(rt, theirs - 0xCu);
    const u32 shorter = their_length < length ? their_length : length;
    const u32 compared = call(rt, ctx, guest::memcmp, {mine, theirs, shorter});
    return signed_of(compared != 0u ? compared : length - their_length) < 0;
}

} // namespace

// Copies the element array of `holder`'s object (virtual +0x7C count, +0x84 get) into a fresh array and passes it to
// `table`'s object virtual +0xCC(owner, count, begin) after a 0x08B856B0 pass; frees the array. Mode 0 (or a count of 0)
// only calls +0xCC(owner, 0, 0); any other mode returns 1.
void func_08A7951C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 array = frame.at(4u);
    const u32 spare = frame.at(8u);
    if (mode == 0u) {
        u32 object = word(rt, table);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
        call_virtual(rt, ctx, object, 0xCCu, {object, owner, 0u, 0u});
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 source = word(rt, holder);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    const u32 count = call_virtual(rt, ctx, source, 0x7Cu, {source});
    if (count == 0u) {
        u32 object = word(rt, table);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
        call_virtual(rt, ctx, object, 0xCCu, {object, owner, 0u, 0u});
        return;
    }
    const u32 bytes = count << 2;
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    const u32 base = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    put(rt, frame.at(0x14u), base + bytes);
    put(rt, frame.at(0xCu), base);
    put(rt, frame.at(0x10u), base);
    call(rt, ctx, 0x08A76AA0u, {array});
    call(rt, ctx, 0x08B85AF4u, {base, count, array, frame.at(1u)});
    call(rt, ctx, 0x08A5B9ECu, {array});
    const u32 begin = word(rt, frame.at(0xCu));
    put(rt, frame.at(0x10u), begin + bytes);
    for (u32 index = 0u; index != count; ++index) {
        const u32 element = begin + index * 4u;
        u32 current = word(rt, holder);
        if (current == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
            current = word(rt, holder);
        }
        call_virtual(rt, ctx, current, 0x84u, {spare, current, index});
        if (element != spare) call(rt, ctx, 0x08A5BAD8u, {element, word(rt, spare)});
        call(rt, ctx, 0x08A5B9ECu, {spare});
    }
    u32 target = word(rt, table);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    call_virtual(rt, ctx, target, 0xCCu, {target, owner, count, begin});
    call(rt, ctx, 0x08B856B0u, {word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u)), frame.at(0u)});
    const u32 start = word(rt, frame.at(0xCu));
    const s32 elements = signed_of(word(rt, frame.at(0x14u)) - start) >> 2;
    if (start == 0u) {
        give(ctx, static_cast<u32>(elements));
        return;
    }
    call(rt, ctx, 0x08A5BC54u, {start, static_cast<u32>(elements) << 2, 4u});
}

} // namespace st_08A7951C
} // namespace gt::game

GT_DECOMP(0x08A7951Cu, gt::game::st_08A7951C::func_08A7951C, gt::ReturnKind::Word);
