// Structured rewrites of functions from 08BCCDE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BCCDE4 {

using namespace gt::game::structured;

namespace {

// The destructor of the composite object at `self`, shared by 0x08BCCDE4 and 0x08BCD6A8 (the two copies are the same code).
// It sets the object's vtable, releases its members and the owner at +4, and ends in a tail call as the original does.
static void destroy_composite_436(Runtime &rt, AllegrexContext &ctx, u32 self) {
    u32 owner = word(rt, self + 4u);
    u32 released = 0u;  // the owner's held value, taken when the owner's count reaches zero
    u32 block = 0u;     // the block tail-called with (block, released)
    bool to_owner_destructor = false;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC4310u);
        call(rt, ctx, 0x08B34888u, {owner});
        if (word(rt, owner + 0x2Cu) != 0u && u8_at(rt, owner + 0x30u) == 0u) {
            put8(rt, owner + 0x30u, 1u);
            call(rt, ctx, 0x08B34B2Cu, {owner});
            put8(rt, owner + 0x30u, 0u);
        }
        call(rt, ctx, 0x08B34B24u, {owner});
        call(rt, ctx, 0x08BBC0A0u, {self + 0x540u});
        release_block(rt, ctx, word(rt, self + 0x53Cu));
        const u32 pair = word(rt, self + 0x52Cu);
        if (pair != 0u) {
            call_virtual(rt, ctx, pair, 0u, {pair, word(rt, self + 0x528u)});
            put(rt, self + 0x52Cu, 0u);
            put(rt, self + 0x528u, 0u);
        }
        put(rt, self + 0x74u, 0x08CC5454u);
        put(rt, self + 0x70u, 0x08CC5438u);
        put(rt, self + 0x74u, 0x08CC4320u);
        put(rt, self + 0x70u, 0x08CD7118u);
        put(rt, self + 0x6Cu, 0x08CC4338u);
        put(rt, self + 0x3Cu, 0x08CC4358u);
        release_block(rt, ctx, word(rt, self + 0x38u));
        release_block(rt, ctx, word(rt, self + 0x2Cu));
        release_block(rt, ctx, word(rt, self + 0x1Cu));
        release_block(rt, ctx, word(rt, self + 0x14u));
        release_block(rt, ctx, word(rt, self + 0xCu));
        owner = word(rt, self + 4u);  // reloaded: the releases above may have changed it
        call(rt, ctx, 0x08B34888u, {owner});
        if (word(rt, owner + 0x2Cu) != 0u) {
            put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
            if (word(rt, owner + 0x2Cu) == 0u) {
                const u32 held = word(rt, owner + 0x34u);
                if (held != 0u) {
                    block = word(rt, owner + 0x38u);
                    released = held;
                    put(rt, owner + 0x34u, 0u);
                    put(rt, owner + 0x38u, 0u);
                }
                if (u8_at(rt, owner + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
            }
            call(rt, ctx, 0x08B34B24u, {owner});
            if (released != 0u) call_virtual(rt, ctx, released, 8u, {released});
            if (block == 0u) return;  // the original returns here with the last call's v0
        } else {
            call(rt, ctx, 0x08B34B24u, {owner});
            const u32 held = word(rt, owner + 0x38u);
            if (held != 0u) {
                call_virtual(rt, ctx, held, 0u, {held, word(rt, owner + 0x34u)});
                put(rt, owner + 0x38u, 0u);
                put(rt, owner + 0x34u, 0u);
            }
            call(rt, ctx, 0x08B28BE0u, {owner});
            to_owner_destructor = true;
        }
    }
    // The frame is closed here, so the tail jumps leave the stack as the original does.
    if (to_owner_destructor) {
        tail_call(ctx, 0x08B64654u, {owner});
        return;
    }
    const u32 table = word(rt, block);
    give(ctx, table);  // v0 holds the table at the jump
    tail_call(ctx, word(rt, table), {block, released});
}

// Shared by 0x08BD3008 and 0x08BD311C, which differ only in where the signed byte is read.
static void forward_pair_436(Runtime &rt, AllegrexContext &ctx, u32 self, u32 first, u32 second, u32 value_offset) {
    u32 table = 0u;
    u32 inner = 0u;
    u32 answer = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08AF8904u, {word(rt, word(rt, self + 4u)), 0u});
        table = word(rt, self + 4u);
        const u32 value = static_cast<u32>(s8_at(rt, self + value_offset));
        inner = word(rt, table);
        answer = call(rt, ctx, 0x08BD2DC4u, {first, value});
    }
    tail_call(ctx, 0x08AFA170u, {inner, second, table, answer});
}

} // namespace

// The destructor of the composite object a0: its members are released and its owner at +4 is detached (see destroy_composite_436).
// Returns the last call's v0; a block handed out at the end is tail-called with the table of that block.
void func_08BCCDE4(Runtime &rt, AllegrexContext &ctx) {
    destroy_composite_436(rt, ctx, argument(ctx, 0));
}

// The same destructor as 0x08BCCDE4, a second copy of the same code: a0 is the composite object (see destroy_composite_436).
void func_08BCD6A8(Runtime &rt, AllegrexContext &ctx) {
    destroy_composite_436(rt, ctx, argument(ctx, 0));
}

// Builds a temporary in the frame with 0x08BBD250, then returns 0x08BCE37C(word at a0, temporary) and destroys the temporary with 0x08B18A98.
void func_08BCF5D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    call(rt, ctx, 0x08BBD250u, {slot});
    const u32 result = call(rt, ctx, 0x08BCE37Cu, {word(rt, self), slot});
    call(rt, ctx, 0x08B18A98u, {slot});
    give(ctx, result);
}

// a0 = self. Retains the holder at +0x2C, calls the method at +0x30 (through the table when bit 0 of the flags at +0x34 is set) on
// this = base + (flags >> 1), with base = the word at +0x28, then releases the holder and returns the word at +0x1C.
void func_08BD0364(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = word(rt, self + 0x2Cu);
    retain_block(rt, ctx, holder);
    const u32 flags = word(rt, self + 0x34u);
    put8(rt, self + 0xEu, 0u);
    put(rt, self + 0x1Cu, 0u);
    const u32 base = word(rt, self + 0x28u);
    const u32 entry = word(rt, self + 0x30u);
    const u32 this_ptr = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 target = (flags & 1u) != 0u ? word(rt, word(rt, this_ptr) + entry) : entry;
    call(rt, ctx, target, {this_ptr, flags, base});
    const u32 result = word(rt, self + 0x1Cu);
    release_block(rt, ctx, holder);
    give(ctx, result);
}

// Forwards to 0x08BBD0E4 with the eight argument registers a0-t3, after storing a2-t3 in the frame's outgoing slots (a2 is then 0).
void func_08BD2B14(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    for (unsigned n = 2u; n < 8u; ++n) put(rt, frame.at(0x18u + 4u * (n - 2u)), argument(ctx, n));
    call(rt, ctx, 0x08BBD0E4u,
         {argument(ctx, 0), argument(ctx, 1), 0u, argument(ctx, 3), argument(ctx, 4), argument(ctx, 5), argument(ctx, 6), argument(ctx, 7)});
}

// Allocates 12 bytes (0x08AF1060). When that gives a block: word +0 = 0x08CC54C8, +4 = a0, +8 = the word at a1. Returns the block (0 if none).
void func_08BD2EB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08AF1060u, {0xCu});
    if (block != 0u) {
        put(rt, block, 0x08CC54C8u);
        put(rt, block + 4u, owner);
        put(rt, block + 8u, word(rt, source));
    }
}

// a0 = self, a1 / a2 = two values. 0x08AF8904(word at *(self+4)) runs, then 0x08BD2DC4(a1, the signed byte at self+0x24), and the
// result goes with the table in *(self+4) into the tail call 0x08AFA170(*table, a2, table, answer).
void func_08BD3008(Runtime &rt, AllegrexContext &ctx) {
    forward_pair_436(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), 0x24u);
}

// The same as 0x08BD3008 with the signed byte at self+0x14 instead of self+0x24.
void func_08BD311C(Runtime &rt, AllegrexContext &ctx) {
    forward_pair_436(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), 0x14u);
}

// Allocates 12 bytes (0x08AF1060). When that gives a block: word +0 = 0x08CC5500, +4 = a0, halfword +8 = the halfword at a1.
// Returns the block (0 if none).
void func_08BD32A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08AF1060u, {0xCu});
    if (block != 0u) {
        put(rt, block, 0x08CC5500u);
        put(rt, block + 4u, owner);
        put16(rt, block + 8u, u16_at(rt, source));
    }
}

// Walks the list whose sentinel is the node at a0 + 0x98. Each node's string (word at +8, length at -0xC) is compared with the key
// string at *a1 over the shorter length; an equal string of equal length ends the walk. Returns the node reached (the sentinel if none).
void func_08BD5D54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key_holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 sentinel = self + 0x98u;
    u32 node = word(rt, self + 0x98u);
    if (node != sentinel) {
        const u32 key = word(rt, key_holder);
        do {
            const u32 value = word(rt, node + 8u);
            const u32 value_length = word(rt, value - 0xCu);
            const u32 key_length = word(rt, key - 0xCu);
            const u32 shortest = key_length < value_length ? key_length : value_length;
            const u32 compared = call(rt, ctx, guest::memcmp, {value, key, shortest});
            if (compared == 0u && value_length == key_length) break;
            node = word(rt, node);
        } while (node != sentinel);
    }
    give(ctx, node);
}

} // namespace st_08BCCDE4
} // namespace gt::game

GT_DECOMP(0x08BCCDE4u, gt::game::st_08BCCDE4::func_08BCCDE4, gt::ReturnKind::Word);
GT_DECOMP(0x08BCD6A8u, gt::game::st_08BCCDE4::func_08BCD6A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BCF5D8u, gt::game::st_08BCCDE4::func_08BCF5D8, gt::ReturnKind::Word);
GT_DECOMP(0x08BD0364u, gt::game::st_08BCCDE4::func_08BD0364, gt::ReturnKind::Word);
GT_DECOMP(0x08BD2B14u, gt::game::st_08BCCDE4::func_08BD2B14, gt::ReturnKind::Word);
GT_DECOMP(0x08BD2EB4u, gt::game::st_08BCCDE4::func_08BD2EB4, gt::ReturnKind::Word);
GT_DECOMP(0x08BD3008u, gt::game::st_08BCCDE4::func_08BD3008, gt::ReturnKind::Word);
GT_DECOMP(0x08BD311Cu, gt::game::st_08BCCDE4::func_08BD311C, gt::ReturnKind::Word);
GT_DECOMP(0x08BD32A8u, gt::game::st_08BCCDE4::func_08BD32A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BD5D54u, gt::game::st_08BCCDE4::func_08BD5D54, gt::ReturnKind::Word);
