// Structured rewrites of functions from 08B8D750 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8D750 {

using namespace gt::game::structured;

// Searches the string held at `holder` from `position` for the set [set, set + count) through 0x08B8D5D8; returns the offset found,
// or -1 when the range starts past the end or nothing matched a non-empty set.
void func_08B8D750(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 set = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 data = word(rt, holder);
    const u32 length = word(rt, data - 0xCu);
    const u32 end = data + length;
    if (length < position + count) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    give(ctx, 0u);
    const u32 found = call(rt, ctx, 0x08B8D5D8u, {data + position, end, set, count + set, 0x08B8D5C4u});
    u32 offset = found - data;
    if (found == end && count != 0u) offset = 0xFFFFFFFFu;
    give(ctx, offset);
}

// Stores in *out what 0x08B8D8B4 builds from at most `count` bytes of the string at `position`; a position past the end calls the
// error handler 0x08B5AEDC first.
void func_08B8D96C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 string = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, string);
    const u32 length = word(rt, data - 0xCu);
    if (length < position) call(rt, ctx, 0x08B5AEDCu, {0x08C9C3CCu});
    const u32 rest = length - position;
    if (!(count < rest)) count = rest;
    const u32 result = call(rt, ctx, 0x08B8D8B4u, {data + position, position + (data + count), frame.at(0u), count});
    put(rt, out, result);
}

// Releases a {value, object} slot: the object's first virtual takes the value and both words are cleared, then 0x08B64654 gets the
// slot. A null slot does nothing.
void func_08B8DA64(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (slot == 0u) return;
        const u32 object = word(rt, slot + 4u);
        if (object != 0u) {
            call_virtual(rt, ctx, object, 0u, {object, word(rt, slot)});
            put(rt, slot + 4u, 0u);
            put(rt, slot, 0u);
        }
    }
    tail_call(ctx, 0x08B64654u, {slot});
}

// Forwards to the virtual function at +0x30 of the object.
void func_08B8E500(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 vtable = word(rt, object);
    give(ctx, vtable);
    tail_call(ctx, word(rt, vtable + 0x30u), {object});
}

// Calls the virtual function at +0x18 of the object in the second argument, if any, with the object first.
void func_08B8E65C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    give(ctx, vtable);
    tail_call(ctx, word(rt, vtable + 0x18u), {object, object});
}

// Releases the two shared-pointer control blocks of the object, the one at +0xC and then the one at +4.
void func_08B8ED98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 block;
    {
        GuestFrame frame(ctx, 0x10u);
        release_block(rt, ctx, word(rt, self + 0xCu));
        block = word(rt, self + 4u);
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
    }
    const u32 vtable = word(rt, block);
    give(ctx, vtable);
    tail_call(ctx, word(rt, vtable + 0xCu), {block});
}

// Fills *out with a shared pointer {object, control block} to a new 0x48-byte object built from a2, a3 and t0; {0, 0} when
// 0x08B8F080 rejects a2. Returns out.
void func_08B8F2B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x08B8F080u, {source}) == 0u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        give(ctx, out);
        return;
    }
    const u32 object = call(rt, ctx, 0x08B62344u, {0x48u});
    call(rt, ctx, 0x0889F1DCu, {object, source, second, third, 0u, 0u});
    put(rt, frame.at(8u), object);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, block + 4u, 1u);
    put(rt, block, 0x08CBF458u);
    put(rt, block + 8u, 1u);
    put(rt, block + 0xCu, object);
    put(rt, frame.at(0xCu), block);
    call(rt, ctx, 0x08B8E380u, {frame.at(0xCu), object, object});

    // A copy of the pointer, with its own reference, for 0x0889E258.
    const u32 held = word(rt, frame.at(8u));
    const u32 held_block = word(rt, frame.at(0xCu));
    put(rt, frame.at(0u), held);
    put(rt, frame.at(4u), held_block);
    give(ctx, held_block);
    retain_block(rt, ctx, held_block);
    call(rt, ctx, 0x0889E258u, {held, frame.at(0u)});
    release_block(rt, ctx, word(rt, frame.at(4u)));

    const u32 result_block = word(rt, frame.at(0xCu));
    const u32 result_object = word(rt, frame.at(8u));
    put(rt, out + 4u, result_block);
    put(rt, out, result_object);
    if (result_block != 0u) {
        count_up(rt, ctx, result_block + 4u);
        release_block(rt, ctx, word(rt, frame.at(0xCu)));
    }
    give(ctx, out);
}

// Runs 0x08B8FE44 on the two words of the object with a stack buffer, then frees what the first word points to, if anything.
void func_08B8FF64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B8FE44u, {word(rt, self), word(rt, self + 4u), frame.at(0u)});
    const u32 block = word(rt, self);
    give(ctx, block);
    if (block != 0u) call(rt, ctx, guest::free, {block});
}

// Builds the two static type descriptors on first use and passes the object, its type id (virtual +8) and the descriptor to
// 0x08B93430. Returns 0 for a null object.
void func_08B93734(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 type;
    {
        GuestFrame frame(ctx, 0x20u);
        if (self == 0u) {
            give(ctx, 0u);
            return;
        }
        type = call_virtual(rt, ctx, self, 8u, {self});
        if (s8_at(rt, 0x08D75068u) == 0 && call(rt, ctx, 0x08B6441Cu, {0x08D75068u}) != 0u) {
            if (s8_at(rt, 0x08D750F0u) == 0 && call(rt, ctx, 0x08B6441Cu, {0x08D750F0u}) != 0u) {
                put(rt, 0x08D752B0u, 0x08CBF670u);
                put(rt, 0x08D752ACu, 0x08D752B4u);
                put(rt, 0x08D752A8u, 0u);
                give(ctx, 0x08D752A8u);
                call(rt, ctx, 0x08B64494u, {0x08D750F0u});
            }
            put(rt, 0x08D752C4u, 0x08D752A8u);
            give(ctx, 0x08D70000u);
            call(rt, ctx, 0x08B64494u, {0x08D75068u});
        }
        give(ctx, 0x08D70000u);
        if (s8_at(rt, 0x08D75060u) == 0 && call(rt, ctx, 0x08B6441Cu, {0x08D75060u}) != 0u) {
            put(rt, 0x08D752C0u, 0x08CBF670u);
            put(rt, 0x08D752BCu, 0x08D752C4u);
            put(rt, 0x08D752B8u, 0u);
            give(ctx, 0x08D752B8u);
            call(rt, ctx, 0x08B64494u, {0x08D75060u});
        }
    }
    tail_call(ctx, 0x08B93430u, {self, type, 0x08D752B8u, 0u});
}

// Finds the byte `value` in the string held at `holder` from `position` on (0x08B79998); returns its offset, or -1.
void func_08B93BCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 data = word(rt, holder);
    const u32 length = word(rt, data - 0xCu);
    u32 offset = 0xFFFFFFFFu;
    if (position < length) {
        const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
        const u32 found = call(rt, ctx, 0x08B79998u, {data + position, byte, length - position});
        if (found != 0u) offset = found - data;
    }
    give(ctx, offset);
}

// Inserts a new 0x18-byte tree node with the key {word, byte} under `parent`, rebalances (0x08B5F2B8) and counts it; returns the
// node. It goes to the left when forced, when the parent is the header, or when its key is smaller (signed).
void func_08B93F38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 force_left = argument(ctx, 1);
    const u32 parent = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 header = self + 4u;
    const bool left = force_left != 0u || parent == header || s32_at(rt, key) < s32_at(rt, parent + 0x10u);
    const u32 node = call(rt, ctx, guest::malloc, {0x18u});
    const u32 entry = node + 0x10u;
    if (entry != 0u) {
        const u32 tag = u8_at(rt, key + 4u);
        const u32 value = word(rt, key);
        put(rt, node + 0x10u, value);
        put8(rt, entry + 4u, tag);
    }
    call(rt, ctx, 0x08B5F2B8u, {left ? 1u : 0u, node, parent, header});
    put(rt, self + 0x14u, word(rt, self + 0x14u) + 1u);
    give(ctx, node);
}

// Assigns the `count` bytes at `begin` to the string at `self`. A source outside its buffer, or a buffer whose word at -4 is
// positive, is handed to 0x08B94540; otherwise the bytes are copied in place and self is returned.
void func_08B945C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 begin = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 data = word(rt, self);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 length = word(rt, data - 0xCu);
        if (0x3FFFFFFCu < count) call(rt, ctx, 0x08B5ADDCu, {0x08C9F6DCu});
        const bool outside = begin < data || data + length < begin;
        if (!outside && s32_at(rt, data - 4u) <= 0) {
            const u32 offset = begin - data;
            u32 target = data;
            if (offset >= count) {
                if (count == 1u) {
                    put8(rt, data, u8_at(rt, begin));
                } else {
                    call(rt, ctx, guest::memcpy, {data, begin, count});
                }
                target = word(rt, self);
            } else if (offset != 0u) {
                if (count == 1u) {
                    put8(rt, data, u8_at(rt, begin));
                } else {
                    call(rt, ctx, guest::memmove, {data, begin, count});
                }
                target = word(rt, self);
            }
            put(rt, target - 4u, 0u);
            put(rt, target - 0xCu, count);
            put8(rt, target + count, u8_at(rt, 0x08CBF760u));
            give(ctx, self);
            return;
        }
        give(ctx, outside ? 1u : word(rt, data - 4u));
    }
    tail_call(ctx, 0x08B94540u, {self, 0u, word(rt, data - 0xCu), begin, count});
}

} // namespace st_08B8D750
} // namespace gt::game

GT_DECOMP(0x08B8D750u, gt::game::st_08B8D750::func_08B8D750, gt::ReturnKind::Word);
GT_DECOMP(0x08B8D96Cu, gt::game::st_08B8D750::func_08B8D96C, gt::ReturnKind::Word);
GT_DECOMP(0x08B8DA64u, gt::game::st_08B8D750::func_08B8DA64, gt::ReturnKind::Word);
GT_DECOMP(0x08B8E500u, gt::game::st_08B8D750::func_08B8E500, gt::ReturnKind::Word);
GT_DECOMP(0x08B8E65Cu, gt::game::st_08B8D750::func_08B8E65C, gt::ReturnKind::Word);
GT_DECOMP(0x08B8ED98u, gt::game::st_08B8D750::func_08B8ED98, gt::ReturnKind::Word);
GT_DECOMP(0x08B8F2B4u, gt::game::st_08B8D750::func_08B8F2B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B8FF64u, gt::game::st_08B8D750::func_08B8FF64, gt::ReturnKind::Word);
GT_DECOMP(0x08B93734u, gt::game::st_08B8D750::func_08B93734, gt::ReturnKind::Word);
GT_DECOMP(0x08B93BCCu, gt::game::st_08B8D750::func_08B93BCC, gt::ReturnKind::Word);
GT_DECOMP(0x08B93F38u, gt::game::st_08B8D750::func_08B93F38, gt::ReturnKind::Word);
GT_DECOMP(0x08B945C4u, gt::game::st_08B8D750::func_08B945C4, gt::ReturnKind::Word);
