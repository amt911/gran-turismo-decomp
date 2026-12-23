// Structured rewrites of functions from 08BBE8D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BBE8D0 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the 0x10-byte records of [source, end) at dest (0x08B9432C, then the words at +0xC, +4, +8); a null
// destination is skipped. Returns the end of the copies.
static u32 copy_records_143(Runtime &rt, AllegrexContext &ctx, u32 source, u32 end, u32 dest) {
    for (; source != end; source += 0x10u, dest += 0x10u) {
        if (dest == 0u) continue;
        call(rt, ctx, 0x08B9432Cu, {dest, source});
        const u32 field_C = word(rt, source + 0xCu);
        const u32 field_4 = word(rt, source + 4u);
        const u32 field_8 = word(rt, source + 8u);
        put(rt, dest + 0xCu, field_C);
        put(rt, dest + 4u, field_4);
        put(rt, dest + 8u, field_8);
    }
    return dest;
}

// Releases the counted string whose characters start at `data`, unless it is the static empty one.
static void release_text_143(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 text = data - 0xCu;
    if (text == 0x08D75298u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B93554u, {text, scratch});
}

// Removes every node from `node` on (next at +4) from `list` with 0x08BBD1B8 and runs its virtual +4. `entry` and `copy` are
// stack slots for the iterator passed in and the one returned. Leaves the last node (or 0) in v0.
static void destroy_nodes_143(Runtime &rt, AllegrexContext &ctx, u32 list, u32 node, u32 entry, u32 copy) {
    u32 previous = 0u;
    while (node != 0u) {
        const u32 next = word(rt, node + 4u);
        put(rt, entry, node);
        put(rt, entry + 4u, previous);
        give(ctx, previous);
        const u64 result = call_wide(rt, ctx, 0x08BBD1B8u, {list, entry});
        const u32 low = static_cast<u32>(result), high = static_cast<u32>(result >> 32);
        put(rt, entry + 8u, low);
        put(rt, entry + 0xCu, high);
        put(rt, copy, low);
        put(rt, copy + 4u, high);
        call_virtual(rt, ctx, node, 4u, {node});
        previous = node;
        node = next;
    }
    give(ctx, previous);
}

// The function a member pointer names: `function` itself, or with bit 0 of `adjust` set the vtable entry at that offset.
static u32 member_target_143(Runtime &rt, u32 self, u32 adjust, u32 object) {
    if ((adjust & 1u) == 0u) return word(rt, object + 0x30u);
    const u32 table = word(rt, self);
    const u32 slot = word(rt, object + 0x30u);
    return word(rt, table + slot);
}

} // namespace

// Copy-constructs the records of [a0, a1) into the storage at a2 and returns the end of the copies.
void func_08BBE8D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 dest = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, copy_records_143(rt, ctx, first, end, dest));
}

// Fills the 0x14-byte records of [a0, a1) with copies of the one record at a2.
void func_08BBEED0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 dest = first; dest != end; dest += 0x14u) {
        call(rt, ctx, 0x08B957D8u, {dest, source});
        call(rt, ctx, 0x08BBECF0u, {dest + 4u, source + 4u});
        put(rt, dest + 0x10u, word(rt, source + 0x10u));
    }
}

// Copy-constructs the 0x10-byte records of [a0, a1) at a2 (0x08B9432C, then the words at +4, +8, +0xC); returns the end.
void func_08BBEF50(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 dest = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    for (; source != end; source += 0x10u, dest += 0x10u) {
        if (dest == 0u) continue;
        call(rt, ctx, 0x08B9432Cu, {dest, source});
        const u32 field_4 = word(rt, source + 4u);
        const u32 field_8 = word(rt, source + 8u);
        const u32 field_C = word(rt, source + 0xCu);
        put(rt, dest + 4u, field_4);
        put(rt, dest + 8u, field_8);
        put(rt, dest + 0xCu, field_C);
    }
    give(ctx, dest);
}

// Copy-constructs the records of [a0, a1) into the storage at a2 and returns the end of the copies.
void func_08BBF048(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 dest = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, copy_records_143(rt, ctx, first, end, dest));
}

// Destroys the 0x14-byte records of [a0, a1): 0x08BBEBE4 on the range at +4 / +8, frees the buffer at +4 and releases the
// string at +0.
void func_08BBF3A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    for (u32 record = first; record != end; record += 0x14u) {
        call(rt, ctx, 0x08BBEBE4u, {word(rt, record + 4u), word(rt, record + 8u), frame.at(1u)});
        const u32 buffer = word(rt, record + 4u);
        if (buffer != 0u) call(rt, ctx, guest::free, {buffer});
        const u32 data = word(rt, record);
        give(ctx, data);
        release_text_143(rt, ctx, data, frame.at(0u));
    }
}

// Copy-constructs the 0x14-byte records of [a0, a1) at a2: the name (0x08B9432C), a new buffer holding the 16-byte elements of
// the range at +4 / +8, and the word at +0x10. Returns the end of the copies.
void func_08BBF640(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 dest = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    for (; source != end; source += 0x14u, dest += 0x14u) {
        if (dest == 0u) continue;
        call(rt, ctx, 0x08B9432Cu, {dest, source});
        const u32 begin = word(rt, source + 4u);
        const u32 limit = word(rt, source + 8u);
        put(rt, dest + 4u, 0u);
        const s32 count = signed_of(limit - begin) >> 4;
        put(rt, dest + 8u, 0u);
        put(rt, dest + 0xCu, 0u);
        u32 bytes = 0u;
        u32 buffer = 0u;
        if (count != 0) {
            bytes = static_cast<u32>(count) * 16u;
            buffer = call(rt, ctx, guest::malloc, {bytes});
        }
        put(rt, dest + 8u, buffer);
        put(rt, dest + 4u, buffer);
        const u32 range_end = word(rt, source + 8u);
        const u32 range_begin = word(rt, source + 4u);
        put(rt, dest + 0xCu, buffer + bytes);
        give(ctx, buffer + bytes);
        put(rt, dest + 8u, call(rt, ctx, 0x08BBEC68u, {range_begin, range_end, buffer, frame.at(0u)}));
        put(rt, dest + 0x10u, word(rt, source + 0x10u));
    }
    give(ctx, dest);
}

// Destroys the object at a1: its list of nodes at +0x18, the weak reference at +0x10, the string at +8 and the object itself.
// Returns the word it held at +0.
void func_08BBFE68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 field_0 = word(rt, object);
    call(rt, ctx, 0x08B5C094u, {object, object});
    const u32 first_node = word(rt, object + 0x18u);
    destroy_nodes_143(rt, ctx, object + 0x18u, first_node, frame.at(4u), frame.at(0x20u));
    const u32 block = word(rt, object + 0x10u);
    if (block != 0u && count_down(rt, ctx, block + 8u)) call_virtual(rt, ctx, block, 0xCu, {block});
    const u32 data = word(rt, object + 8u);
    give(ctx, 0x08D75298u);
    release_text_143(rt, ctx, data, frame.at(0u));
    call(rt, ctx, guest::free, {object});
    give(ctx, field_0);
}

// Calls the member pointer (+0x30 / +0x34) on the object at +0x28 with a1 published at +0x18, keeping the shared block at +0x2C
// alive meanwhile. Returns the word the call left at +0x1C.
void func_08BC0090(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = word(rt, object + 0x2Cu);
    retain_block(rt, ctx, block);
    const u32 adjust = word(rt, object + 0x34u);
    put(rt, object + 0x18u, value);
    put8(rt, object + 0xEu, 0u);
    put(rt, object + 0x1Cu, 0u);
    const u32 base = word(rt, object + 0x28u);
    const u32 self = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 target = member_target_143(rt, self, adjust, object);
    call(rt, ctx, target, {self, base, adjust});
    put(rt, object + 0x18u, 0u);
    const u32 result = word(rt, object + 0x1Cu);
    release_block(rt, ctx, block);
    give(ctx, result);
}

// Calls 0x08961928 with a1, a2, a fixed address, a0, a3, t0, a stack copy of the shared pointer at t1 and a0 again, then
// releases the copy.
void func_08BC0808(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    const u32 fifth = argument(ctx, 4);
    const u32 pointer = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = word(rt, pointer + 4u);
    const u32 value = word(rt, pointer);
    put(rt, frame.at(4u), block);
    put(rt, frame.at(0u), value);
    give(ctx, value);
    retain_block(rt, ctx, block);
    call(rt, ctx, 0x08961928u, {second, third, 0x088FC2FCu, first, fourth, fifth, frame.at(0u), first});
    release_block(rt, ctx, word(rt, frame.at(4u)));
}

// Calls the member pointer (+0x30 / +0x34) on the object at +0x28, keeping the shared block at +0x2C alive meanwhile.
// Returns the word the call left at +0x1C.
void func_08BC0F50(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = word(rt, object + 0x2Cu);
    retain_block(rt, ctx, block);
    const u32 adjust = word(rt, object + 0x34u);
    put8(rt, object + 0xEu, 0u);
    put(rt, object + 0x1Cu, 0u);
    const u32 base = word(rt, object + 0x28u);
    const u32 self = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 target = member_target_143(rt, self, adjust, object);
    call(rt, ctx, target, {self, adjust, base});
    const u32 result = word(rt, object + 0x1Cu);
    release_block(rt, ctx, block);
    give(ctx, result);
}

// In the object *a0, finds the entry of the list at +0x98 whose string equals *a1, destroys all of that entry's nodes (+0x18),
// then calls 0x08BBCFA0(a0).
void func_08BC1CB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 key_holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 object = word(rt, holder);
    if (object == 0u) return;
    call(rt, ctx, 0x08B34888u, {object + 0x6Cu});
    const u32 owner = word(rt, holder);
    const u32 first = word(rt, owner + 0x98u);
    const u32 head = owner + 0x98u;
    u32 entry = first;
    if (entry != head) {
        const u32 key = word(rt, key_holder);
        do {
            const u32 length = word(rt, word(rt, entry + 8u) - 0xCu);
            put(rt, frame.at(0u), length);
            const u32 key_length = word(rt, key - 0xCu);
            put(rt, frame.at(4u), key_length);
            const u32 shorter = key_length < length ? key_length : length;
            const u32 difference = call(rt, ctx, guest::memcmp, {word(rt, entry + 8u), key, shorter});
            if (difference == 0u && length == key_length) break;
            entry = word(rt, entry);
        } while (entry != head);
    }
    if (entry == head) {
        give(ctx, head);
        call(rt, ctx, 0x08BBCFA0u, {holder});
        return;
    }
    const u32 first_node = word(rt, entry + 0x18u);
    put8(rt, entry + 0x14u, 0u);
    destroy_nodes_143(rt, ctx, entry + 0x18u, first_node, frame.at(8u), frame.at(0x20u));
    call(rt, ctx, 0x08BBCFA0u, {holder, frame.at(8u)});
}

// Destructor of the object at a0: when the member at +4 is set, removes from it (0x08BC1CB4) the name built from +8
// (0x08B93CD8); then the base destructor 0x08B64654.
void func_08BC1E90(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 member = word(rt, object + 4u);
    put(rt, object, 0x08CC5270u);
    if (member != 0u) {
        give(ctx, 0x08CC5270u);
        call(rt, ctx, 0x08B93CD8u, {frame.at(4u), word(rt, object + 8u), frame.at(1u)});
        call(rt, ctx, 0x08BC1CB4u, {member, frame.at(4u)});
        const u32 data = word(rt, frame.at(4u));
        give(ctx, 0x08D75298u);
        release_text_143(rt, ctx, data, frame.at(0u));
    }
    put(rt, object, 0x08CC5288u);
    give(ctx, 0x08CC5288u);
    call(rt, ctx, 0x08B64654u, {object});
}

} // namespace st_08BBE8D0
} // namespace gt::game

GT_DECOMP(0x08BBE8D0u, gt::game::st_08BBE8D0::func_08BBE8D0, gt::ReturnKind::Word);
GT_DECOMP(0x08BBEED0u, gt::game::st_08BBE8D0::func_08BBEED0, gt::ReturnKind::Word);
GT_DECOMP(0x08BBEF50u, gt::game::st_08BBE8D0::func_08BBEF50, gt::ReturnKind::Word);
GT_DECOMP(0x08BBF048u, gt::game::st_08BBE8D0::func_08BBF048, gt::ReturnKind::Word);
GT_DECOMP(0x08BBF3A8u, gt::game::st_08BBE8D0::func_08BBF3A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BBF640u, gt::game::st_08BBE8D0::func_08BBF640, gt::ReturnKind::Word);
GT_DECOMP(0x08BBFE68u, gt::game::st_08BBE8D0::func_08BBFE68, gt::ReturnKind::Word);
GT_DECOMP(0x08BC0090u, gt::game::st_08BBE8D0::func_08BC0090, gt::ReturnKind::Word);
GT_DECOMP(0x08BC0808u, gt::game::st_08BBE8D0::func_08BC0808, gt::ReturnKind::Word);
GT_DECOMP(0x08BC0F50u, gt::game::st_08BBE8D0::func_08BC0F50, gt::ReturnKind::Word);
GT_DECOMP(0x08BC1CB4u, gt::game::st_08BBE8D0::func_08BC1CB4, gt::ReturnKind::Word);
GT_DECOMP(0x08BC1E90u, gt::game::st_08BBE8D0::func_08BC1E90, gt::ReturnKind::Word);
