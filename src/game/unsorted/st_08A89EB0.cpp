// Structured rewrites of functions from 08A89EB0 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Builds a 0x18-byte object from `source` and hands a pointer to the block (not the constructor's result) to 0x08A76AB4.
void func_08A89EB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A89D64u, {block, source});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}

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

// Sets up the object: queries its name (virtual +0x108), takes a new weak reference at +0x38, registers its handlers and then
// runs 0x08C2A9E8 on each 12-byte entry of a constant table until the entry whose name is the terminator.
void func_08A8BD64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x120u);
    const u32 name_slot = frame.at(4u);
    const u32 table = word(rt, self);
    const u32 query = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {name_slot, 0x08CB1C58u, frame.at(1u)});
    call(rt, ctx, query, {self, name_slot});

    const u32 chars = word(rt, name_slot);
    give(ctx, 0x08D74FD0u);
    release_string_100(rt, ctx, chars, frame.at(0u));

    const u32 created = call(rt, ctx, 0x08A76A94u);
    if (created != 0u) call(rt, ctx, guest::object_retain_weak, {created});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, created);

    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A8BD1Cu});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x08A8AF5Cu});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CB1C60u, 0x08A8A9C8u, 0x08A8A9C8u});

    for (u32 offset = 0u; offset < 0xF0u; offset += 4u) {
        put(rt, frame.at(8u + offset), word(rt, 0x08C8F648u + offset));
    }
    u32 entry = frame.at(8u);
    u32 entry_name = word(rt, entry);
    while (word(rt, entry_name) != word(rt, 0x08CF6FDCu)) {
        call(rt, ctx, 0x08C2A9E8u, {self, entry_name, entry + 4u});
        entry += 0xCu;
        entry_name = word(rt, entry);
    }
    give(ctx, word(rt, 0x08CF6FDCu));
}

// Takes the next stamp of the object's list (+0x50). If the second node in the chain at +0x30 is older than it, that node's
// +0x14 gets the current stamp. Marks the list at +0x20 and returns the stamp taken.
void func_08A8C424(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 list = word(rt, self + 0x50u);
    const u32 stamp = word(rt, list + 0x1Cu);
    put(rt, list + 0x1Cu, stamp + 1u);

    u32 node = word(rt, self + 0x30u);
    const s32 newest = s32_at(rt, word(rt, self + 0x50u) + 0x1Cu);
    if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1CC0u});
    node = word(rt, node + 0x30u);
    if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1CC8u});
    if (s32_at(rt, node + 0x14u) < newest) {
        u32 child = word(rt, self + 0x30u);
        if (child == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1CC0u});
        const u32 owner = word(rt, self + 0x50u);
        child = word(rt, child + 0x30u);
        const u32 current = word(rt, owner + 0x1Cu);
        if (child == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1CC8u});
        put(rt, child + 0x14u, current);
    }
    put8(rt, word(rt, self + 0x50u) + 0x20u, 1u);
    give(ctx, stamp);
}

// When the source slot holds an object: copies its text (+0x10) into self+0x74 and, if the text changed, builds a string from
// it and applies it (0x08A8C628). Then copies the object's +0x14 into self+0x78.
void func_08A8DCB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source_slot = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 present = word(rt, source_slot);
    if (present == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 text = self + 0x74u;
    const u32 old_copy = frame.at(0xCu);
    call(rt, ctx, 0x08B88F44u, {old_copy, text});
    u32 object = word(rt, source_slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1C98u, object + 0x10u});
    call(rt, ctx, 0x08B855E0u, {text, object + 0x10u});

    const u32 new_chars = word(rt, text);
    const u32 old_chars = word(rt, old_copy);
    const u32 new_length = word(rt, new_chars - 0xCu);
    put(rt, frame.at(0x10u), new_length);
    const u32 old_length = word(rt, old_chars - 0xCu);
    const u32 shorter = old_length < new_length ? frame.at(0x14u) : frame.at(0x10u);
    put(rt, frame.at(0x14u), old_length);
    const u32 order = call(rt, ctx, guest::memcmp, {new_chars, old_chars, word(rt, shorter), shorter});

    if (order != 0u || new_length != old_length) {
        const u32 made_slot = frame.at(4u);
        const u32 string_slot = frame.at(8u);
        call(rt, ctx, 0x08A9DD14u, {made_slot});
        const u32 made = word(rt, made_slot);
        if (made == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D6Cu});
        call(rt, ctx, 0x08A9CD70u, {string_slot, made, text});
        const u32 converted = call(rt, ctx, 0x08A67270u, {string_slot});
        call(rt, ctx, 0x08A8C628u, {self, converted});
        release_string_100(rt, ctx, word(rt, string_slot), frame.at(1u));
        call(rt, ctx, guest::holder_destroy, {made_slot});
    }

    object = word(rt, source_slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1C98u});
    const u32 chars = word(rt, old_copy);
    const u32 field_14 = word(rt, object + 0x14u);
    put(rt, self + 0x78u, field_14);
    give(ctx, field_14);
    release_string_100(rt, ctx, chars, frame.at(0u));
}

// Puts `entry` at `index` of the pointer table held by self+0x30, first disposing of the entry that was there (the new one's
// virtual +8 gets the old one's kind, then the old one's virtual +0xC).
void func_08A90644(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 entry = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 owner = word(rt, self + 0x30u);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1E08u});
    const u32 old = word(rt, word(rt, owner + 0x1Cu) + index * 4u);
    if (old != 0u) {
        call_virtual(rt, ctx, entry, 8u, {entry, word(rt, old + 4u) >> 8});
        call_virtual(rt, ctx, old, 0xCu, {old});
    }
    owner = word(rt, self + 0x30u);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1E08u});
    const u32 slot = index * 4u + word(rt, owner + 0x1Cu);
    put(rt, slot, entry);
    give(ctx, slot);
}

// Writes a description of `object` through a text stream (with its member at +0x14, or a fixed text when there is none) into
// the string `result`, and returns `result`.
void func_08A91F88(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 stream = frame.at(8u);
    const u32 part = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {stream});
    call(rt, ctx, 0x08AABA8Cu, {stream, 0x08CB1EF4u});
    const u32 name = call(rt, ctx, 0x08A5D454u, {object});
    const u32 chain = call(rt, ctx, 0x08AABA8Cu, {stream, name});
    call(rt, ctx, 0x08AABA8Cu, {chain, 0x08CB1F04u});

    const u32 member = word(rt, object + 0x14u);
    if (member == 0u) {
        call(rt, ctx, 0x08AABA8Cu, {stream, 0x08CB1F08u});
    } else {
        call_virtual(rt, ctx, member, 0xCu, {part, member});
        call(rt, ctx, 0x08AAB710u, {stream, part});
        release_string_100(rt, ctx, word(rt, part), frame.at(1u));
    }
    call(rt, ctx, 0x08AABA8Cu, {stream, 0x08CB1F10u});
    const u32 built = call(rt, ctx, 0x08AAB540u, {stream});
    call(rt, ctx, 0x08B88F44u, {result, built});
    release_string_100(rt, ctx, word(rt, stream), frame.at(0u));
    give(ctx, result);
}

// Builds a 0x28-byte object from `source` and hands a pointer to the block (not the constructor's result) to 0x08A71E10.
void func_08A940BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x28u, 4u});
    // The allocator leaves 0 in the third argument register.
    call(rt, ctx, 0x08A93D24u, {block, source, 0u, extra});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A71E10u, {self, frame.at(0u)});
}

// Wraps `value` in a temporary holder, passes it with `third` to 0x08AA8168 on `self`, releases it and returns `self`.
void func_08A94FEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(4u);
    put(rt, frame.at(0u), value);
    call(rt, ctx, 0x08A76AACu, {holder, frame.at(0u)});
    call(rt, ctx, 0x08AA8168u, {self, third, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
    give(ctx, self);
}

// Concatenates two objects into `destination`: makes a buffer of both sizes (virtual +0xD8), then appends each one's data
// (virtual +0xDC) with the buffer's virtual +0xE0.
void func_08A95220(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 other_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 own_size = call_virtual(rt, ctx, self, 0xD8u, {self});
    u32 other = word(rt, other_slot);
    if (other == 0u) call(rt, ctx, guest::null_object_check, {0x08CB211Cu});
    const u32 other_size = call_virtual(rt, ctx, other, 0xD8u, {other});
    call(rt, ctx, 0x08A951B8u, {frame.at(0u), own_size + other_size});

    u32 buffer = word(rt, frame.at(0u));
    if (buffer == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2180u});
    u32 append = word(rt, word(rt, buffer) + 0xE0u);
    const u32 own_data = call_virtual(rt, ctx, self, 0xDCu, {self, 0u});
    call(rt, ctx, append, {buffer, 0u, own_data, own_size});

    buffer = word(rt, frame.at(0u));
    if (buffer == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2180u});
    const u32 buffer_table = word(rt, buffer);
    other = word(rt, other_slot);
    append = word(rt, buffer_table + 0xE0u);
    if (other == 0u) call(rt, ctx, guest::null_object_check, {0x08CB211Cu});
    const u32 other_data = call_virtual(rt, ctx, other, 0xDCu, {other, 0u});
    call(rt, ctx, append, {buffer, own_size, other_data, other_size});

    if (destination != frame.at(0u)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Stores in `destination` a new boolean object: whether self and the other object have the same size (virtual +0xD8) and the
// same bytes (virtual +0xDC).
void func_08A95378(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 other_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 own_size = call_virtual(rt, ctx, self, 0xD8u, {self});
    u32 other = word(rt, other_slot);
    if (other == 0u) call(rt, ctx, guest::null_object_check, {0x08CB211Cu});
    const u32 other_size = call_virtual(rt, ctx, other, 0xD8u, {other});

    u32 result;
    if (own_size != other_size) {
        result = frame.at(0u);
        call(rt, ctx, guest::new_bool_object, {result, 0u});
    } else {
        const u32 own_data = call_virtual(rt, ctx, self, 0xDCu, {self, 0u});
        other = word(rt, other_slot);
        if (other == 0u) call(rt, ctx, guest::null_object_check, {0x08CB211Cu});
        const u32 other_data = call_virtual(rt, ctx, other, 0xDCu, {other, 0u});
        const u32 size = call_virtual(rt, ctx, self, 0xD8u, {self});
        const u32 order = call(rt, ctx, guest::memcmp, {own_data, other_data, size});
        result = frame.at(4u);
        call(rt, ctx, guest::new_bool_object, {result, order == 0u ? 1u : 0u});
    }
    if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace st_08A89EB0
} // namespace gt::game

GT_DECOMP(0x08A89EB0u, gt::game::st_08A89EB0::func_08A89EB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A8AF5Cu, gt::game::st_08A89EB0::func_08A8AF5C, gt::ReturnKind::Word);
GT_DECOMP(0x08A8B4E4u, gt::game::st_08A89EB0::func_08A8B4E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A8BD64u, gt::game::st_08A89EB0::func_08A8BD64, gt::ReturnKind::Word);
GT_DECOMP(0x08A8C424u, gt::game::st_08A89EB0::func_08A8C424, gt::ReturnKind::Word);
GT_DECOMP(0x08A8DCB8u, gt::game::st_08A89EB0::func_08A8DCB8, gt::ReturnKind::Word);
GT_DECOMP(0x08A90644u, gt::game::st_08A89EB0::func_08A90644, gt::ReturnKind::Word);
GT_DECOMP(0x08A91F88u, gt::game::st_08A89EB0::func_08A91F88, gt::ReturnKind::Word);
GT_DECOMP(0x08A940BCu, gt::game::st_08A89EB0::func_08A940BC, gt::ReturnKind::Word);
GT_DECOMP(0x08A94FECu, gt::game::st_08A89EB0::func_08A94FEC, gt::ReturnKind::Word);
GT_DECOMP(0x08A95220u, gt::game::st_08A89EB0::func_08A95220, gt::ReturnKind::Word);
GT_DECOMP(0x08A95378u, gt::game::st_08A89EB0::func_08A95378, gt::ReturnKind::Word);
