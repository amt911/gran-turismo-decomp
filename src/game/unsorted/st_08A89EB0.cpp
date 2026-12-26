// Structured rewrites of functions from 08A89EB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A89EB0 {

using namespace gt::game::structured;

namespace {

// Drops one reference of a game string: `chars` is its text, the control block sits 12 bytes before. The shared empty string
// is left alone; `scratch` is the stack byte the deallocation is given.
static void release_string_100(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 scratch) {
    const u32 rep = chars - 0xCu;
    if (rep == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

} // namespace

// Stores into `destination` the holder 0x08A76AA0 gives. With mode 1 it first builds an object (0x08A8AE70) and passes it the
// 64-bit value of the source object's virtual +0x58 (0x08A8A9BC).
void func_08A8AF5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 source_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 built = frame.at(4u);
    give(ctx, 1u);
    if (mode == 1u) {
        call(rt, ctx, 0x08A8AE70u, {built});
        const u32 object = word(rt, built);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1C50u});
        const u32 source = word(rt, source_slot);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1BE8u});
        const u32 table = word(rt, source);
        const u32 method = word(rt, table + 0x58u);
        give(ctx, table);
        const u64 value = call_wide(rt, ctx, method, {source, method});
        call(rt, ctx, 0x08A8A9BCu, {object, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32)});
        call(rt, ctx, guest::holder_destroy, {built});
    }
    call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    if (destination != frame.at(0u)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Reads two values from the source object (virtual +0x58, converted by 0x08B71EC8; the first one is self's words at +0x18),
// combines them as floats and assigns the resulting string to `destination`.
void func_08A8B4E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);

    u32 source = word(rt, source_slot);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1BE8u});
    u32 table = word(rt, source);
    u32 method = word(rt, table + 0x58u);
    give(ctx, table);
    call(rt, ctx, method, {source, method});
    const float first = call_float(rt, ctx, 0x08B71EC8u, {word(rt, self + 0x18u), word(rt, self + 0x1Cu)});

    source = word(rt, source_slot);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1BE8u});
    table = word(rt, source);
    method = word(rt, table + 0x58u);
    give(ctx, table);
    const u64 raw = call_wide(rt, ctx, method, {source, method});
    const float second = call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(raw), static_cast<u32>(raw >> 32)});

    const float combined = call_float(rt, ctx, 0x08B6728Cu, {}, {first, second});
    const GuestResult value = call_full(rt, ctx, 0x08B70F28u, {}, {combined});
    call(rt, ctx, 0x08A8B098u, {frame.at(0u), 0u, value.v0, value.v1});
    if (destination != frame.at(0u)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08A89EB0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A89EB0;

// Builds a 0x18-byte object from `source` and hands a pointer to the block (not the constructor's result) to 0x08A76AB4.
GT_FUNCTION(0x08A89EB0u, func_08A89EB0, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0x18u, 4u);
    func_08A89D64(game, block, source);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

// Sets up the object: queries its name (virtual +0x108), takes a new weak reference at +0x38, registers its handlers and then
// runs 0x08C2A9E8 on each 12-byte entry of a constant table until the entry whose name is the terminator.
GT_FUNCTION(0x08A8BD64u, func_08A8BD64, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x120u);
    const u32 name_slot = frame.at(4u);
    const u32 table = word(game, self);
    const u32 query = word(game, table + 0x108u);
    func_08B85EB8(game, name_slot, 0x08CB1C58u, frame.at(1u));
    call_address(game, query, {self, name_slot});

    const u32 chars = word(game, name_slot);
    release_string_100(game.rt, game.ctx, chars, frame.at(0u));

    const u32 created = func_08A76A94(game);
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, created);

    func_08B8850C(game, self, 0x08CF6F14u, 0x08A8BD1Cu);
    func_08B8A004(game, self, 0x08CF6F24u, 0x08A8AF5Cu);
    func_08B878E8(game, self, 0x08CB1C60u, 0x08A8A9C8u, 0x08A8A9C8u);

    for (u32 offset = 0u; offset < 0xF0u; offset += 4u) {
        put(game, frame.at(8u + offset), word(game, 0x08C8F648u + offset));
    }
    u32 entry = frame.at(8u);
    u32 entry_name = word(game, entry);
    while (word(game, entry_name) != word(game, 0x08CF6FDCu)) {
        func_08C2A9E8(game, self, entry_name, entry + 4u);
        entry += 0xCu;
        entry_name = word(game, entry);
    }
    return word(game, 0x08CF6FDCu);
}

// Takes the next stamp of the object's list (+0x50). If the second node in the chain at +0x30 is older than it, that node's
// +0x14 gets the current stamp. Marks the list at +0x20 and returns the stamp taken.
GT_FUNCTION(0x08A8C424u, func_08A8C424, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 list = word(game, self + 0x50u);
    const u32 stamp = word(game, list + 0x1Cu);
    put(game, list + 0x1Cu, stamp + 1u);

    u32 node = word(game, self + 0x30u);
    const s32 newest = s32_at(game, word(game, self + 0x50u) + 0x1Cu);
    if (node == 0u) gt_core_null_object_check(game);
    node = word(game, node + 0x30u);
    if (node == 0u) gt_core_null_object_check(game);
    if (s32_at(game, node + 0x14u) < newest) {
        u32 child = word(game, self + 0x30u);
        if (child == 0u) gt_core_null_object_check(game);
        const u32 owner = word(game, self + 0x50u);
        child = word(game, child + 0x30u);
        const u32 current = word(game, owner + 0x1Cu);
        if (child == 0u) gt_core_null_object_check(game);
        put(game, child + 0x14u, current);
    }
    put8(game, word(game, self + 0x50u) + 0x20u, 1u);
    return stamp;
}

// When the source slot holds an object: copies its text (+0x10) into self+0x74 and, if the text changed, builds a string from
// it and applies it (0x08A8C628). Then copies the object's +0x14 into self+0x78.
GT_FUNCTION(0x08A8DCB8u, func_08A8DCB8, Void, (Game &game, u32 self, u32 source_slot)) {
    Frame frame(game, 0x40u);
    const u32 present = word(game, source_slot);
    if (present == 0u) {
        return;
    }
    const u32 text = self + 0x74u;
    const u32 old_copy = frame.at(0xCu);
    func_08B88F44(game, old_copy, text);
    u32 object = word(game, source_slot);
    if (object == 0u) gt_core_null_object_check(game);
    func_08B855E0(game, text, object + 0x10u);

    const u32 new_chars = word(game, text);
    const u32 old_chars = word(game, old_copy);
    const u32 new_length = word(game, new_chars - 0xCu);
    put(game, frame.at(0x10u), new_length);
    const u32 old_length = word(game, old_chars - 0xCu);
    const u32 shorter = old_length < new_length ? frame.at(0x14u) : frame.at(0x10u);
    put(game, frame.at(0x14u), old_length);
    const u32 order = gt_libc_memcmp(game, new_chars, old_chars, word(game, shorter));

    if (order != 0u || new_length != old_length) {
        const u32 made_slot = frame.at(4u);
        const u32 string_slot = frame.at(8u);
        func_08A9DD14(game, made_slot);
        const u32 made = word(game, made_slot);
        if (made == 0u) gt_core_null_object_check(game);
        func_08A9CD70(game, string_slot, made, text);
        const u32 converted = func_08A67270(game, string_slot);
        func_08A8C628(game, self, converted);
        release_string_100(game.rt, game.ctx, word(game, string_slot), frame.at(1u));
        gt_core_holder_destroy(game, made_slot);
    }

    object = word(game, source_slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 chars = word(game, old_copy);
    const u32 field_14 = word(game, object + 0x14u);
    put(game, self + 0x78u, field_14);
    release_string_100(game.rt, game.ctx, chars, frame.at(0u));
}

// Puts `entry` at `index` of the pointer table held by self+0x30, first disposing of the entry that was there (the new one's
// virtual +8 gets the old one's kind, then the old one's virtual +0xC).
GT_FUNCTION(0x08A90644u, func_08A90644, Void, (Game &game, u32 self, u32 index, u32 entry)) {
    Frame frame(game, 0x20u);
    u32 owner = word(game, self + 0x30u);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 old = word(game, word(game, owner + 0x1Cu) + index * 4u);
    if (old != 0u) {
        call_virtual(game, entry, 8u, {entry, word(game, old + 4u) >> 8});
        call_virtual(game, old, 0xCu, {old});
    }
    owner = word(game, self + 0x30u);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 slot = index * 4u + word(game, owner + 0x1Cu);
    put(game, slot, entry);
}

// Writes a description of `object` through a text stream (with its member at +0x14, or a fixed text when there is none) into
// the string `result`, and returns `result`.
GT_FUNCTION(0x08A91F88u, func_08A91F88, Word, (Game &game, u32 result, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 stream = frame.at(8u);
    const u32 part = frame.at(4u);
    func_08AAB5DC(game, stream);
    func_08AABA8C(game, stream, 0x08CB1EF4u);
    const u32 name = func_08A5D454(game, object);
    const u32 chain = func_08AABA8C(game, stream, name);
    func_08AABA8C(game, chain, 0x08CB1F04u);

    const u32 member = word(game, object + 0x14u);
    if (member == 0u) {
        func_08AABA8C(game, stream, 0x08CB1F08u);
    } else {
        call_virtual(game, member, 0xCu, {part, member});
        func_08AAB710(game, stream, part);
        release_string_100(game.rt, game.ctx, word(game, part), frame.at(1u));
    }
    func_08AABA8C(game, stream, 0x08CB1F10u);
    const u32 built = func_08AAB540(game, stream);
    func_08B88F44(game, result, built);
    release_string_100(game.rt, game.ctx, word(game, stream), frame.at(0u));
    return result;
}

// Builds a 0x28-byte object from `source` and hands a pointer to the block (not the constructor's result) to 0x08A71E10.
GT_FUNCTION(0x08A940BCu, func_08A940BC, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0x28u, 4u);
    // The allocator leaves 0 in the third argument register.
    func_08A93D24(game, block, source);
    put(game, frame.at(0u), block);
    return func_08A71E10(game, self, frame.at(0u));
}

// Wraps `value` in a temporary holder, passes it with `third` to 0x08AA8168 on `self`, releases it and returns `self`.
GT_FUNCTION(0x08A94FECu, func_08A94FEC, Word, (Game &game, u32 self, u32 value, u32 third)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(4u);
    put(game, frame.at(0u), value);
    func_08A76AAC(game, holder, frame.at(0u));
    func_08AA8168(game, self, third, holder);
    gt_core_holder_destroy(game, holder);
    return self;
}

// Stores in `destination` a new boolean object: whether self and the other object have the same size (virtual +0xD8) and the
// same bytes (virtual +0xDC).
GT_FUNCTION(0x08A95378u, func_08A95378, Word, (Game &game, u32 self, u32 destination, u32 a2, u32 other_slot)) {
    Frame frame(game, 0x30u);
    const u32 own_size = call_virtual(game, self, 0xD8u, {self, destination, a2}).v0;
    u32 other = word(game, other_slot);
    if (other == 0u) gt_core_null_object_check(game);
    const u32 other_size = call_virtual(game, other, 0xD8u, {other}).v0;

    u32 result;
    if (own_size != other_size) {
        result = frame.at(0u);
        adhoc_new_bool_object(game, result, 0u);
    } else {
        const u32 own_data = call_virtual(game, self, 0xDCu, {self, 0u}).v0;
        other = word(game, other_slot);
        if (other == 0u) gt_core_null_object_check(game);
        const u32 other_data = call_virtual(game, other, 0xDCu, {other, 0u}).v0;
        const u32 size = call_virtual(game, self, 0xD8u, {self}).v0;
        const u32 order = gt_libc_memcmp(game, own_data, other_data, size);
        result = frame.at(4u);
        adhoc_new_bool_object(game, result, order == 0u ? 1u : 0u);
    }
    if (destination != result) gt_core_holder_reset(game, destination, word(game, result));
    return gt_core_holder_destroy(game, result);
}

} // namespace gt::game

GT_DECOMP(0x08A8AF5Cu, gt::game::st_08A89EB0::func_08A8AF5C, gt::ReturnKind::Word);
GT_DECOMP(0x08A8B4E4u, gt::game::st_08A89EB0::func_08A8B4E4, gt::ReturnKind::Word);
