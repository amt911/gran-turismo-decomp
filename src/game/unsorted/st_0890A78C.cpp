// Structured rewrites of functions from 0890A78C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890A78C {

using namespace gt::game::structured;

namespace {

// Lowers the count at block+0x2C; when it hits zero, takes the child (+0x34) and extra (+0x38) out and drops them, then
// unlocks the block (0x08B34B24) and disposes of the taken pair through their tables.
static void lower_block_count_549(Runtime &rt, AllegrexContext &ctx, u32 block, u32 &child, u32 &extra) {
    put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) - 1u);
    child = 0u;
    extra = 0u;
    if (word(rt, block + 0x2Cu) == 0u) {
        if (word(rt, block + 0x34u) != 0u) {
            extra = word(rt, block + 0x38u);
            child = word(rt, block + 0x34u);
            put(rt, block + 0x34u, 0u);
            put(rt, block + 0x38u, 0u);
        }
        if (u8_at(rt, block + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {block});
    }
    call(rt, ctx, 0x08B34B24u, {block});
    if (child != 0u) call_pointer(rt, ctx, word(rt, word(rt, child) + 8u), {child});
    if (extra != 0u) call_pointer(rt, ctx, word(rt, word(rt, extra)), {extra, child});
}

// Unlocks the block (0x08B34B24), drops the child at +0x38 through slot 0 of its table (passing the +0x34 word as a1),
// then tears the block down with 0x08B28BE0 and 0x08B64654.
static void unlock_and_drop_549(Runtime &rt, AllegrexContext &ctx, u32 block) {
    call(rt, ctx, 0x08B34B24u, {block});
    const u32 child = word(rt, block + 0x38u);
    if (child != 0u) {
        call_pointer(rt, ctx, word(rt, word(rt, child)), {child, word(rt, block + 0x34u)});
        put(rt, block + 0x38u, 0u);
        put(rt, block + 0x34u, 0u);
    }
    call(rt, ctx, 0x08B28BE0u, {block});
    call(rt, ctx, 0x08B64654u, {block});
}

} // namespace

// Counted-pointer constructor of a 0x14C-byte object: takes a reference on the counted body of the {block, body} pair
// (t1), allocates and fills the object from a0 (stored at +0x40), a1 (four words copied to +0x44, counted ones at +4/+0xC
// retained), a2 (builds +0x54 through 0x08B93CD8), the flag byte a3 (builds +0x64 through 0x0890AD68) and t0 (holder whose
// word is the control block), then hands the object to a 0x14-byte holder and drops the temporaries. v0: last release.
void func_0890A78C(Runtime &rt, AllegrexContext &ctx) {
    const u32 at_40 = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 built_from = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 holder_slot = argument(ctx, 4);
    const u32 pair = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    Saved saved(rt, ctx, frame, {{19u, 0x1Cu}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u},
                                 {17u, 0x14u}, {16u, 0x10u}, {31u, 0x30u}, {18u, 0x18u}});

    const u32 body = word(rt, pair + 4u);
    const u32 pair_block = word(rt, pair);
    retain_block(rt, ctx, body);

    const u32 object = call(rt, ctx, 0x08B62344u, {0x14Cu});
    call(rt, ctx, 0x08AC0640u, {object});
    put(rt, object + 0x30u, 0x08BD7974u);
    put(rt, object + 0x00u, 0x08CC5608u);
    put(rt, object + 0x38u, pair_block);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x24u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    put(rt, object + 0x34u, 0u);
    put(rt, object + 0x3Cu, body);
    retain_block(rt, ctx, body);
    put(rt, object + 0x40u, at_40);
    const u32 fields = object + 0x44u;
    put(rt, fields, word(rt, source));
    const u32 first_counted = word(rt, source + 4u);
    put(rt, fields + 4u, first_counted);
    retain_block(rt, ctx, first_counted);
    put(rt, fields + 8u, word(rt, source + 8u));
    const u32 second_counted = word(rt, source + 0xCu);
    put(rt, fields + 0xCu, second_counted);
    retain_block(rt, ctx, second_counted);
    call(rt, ctx, 0x08B93CD8u, {object + 0x54u, built_from, frame.at(0u)});
    put(rt, object + 0x64u, 0u);
    put(rt, object + 0x68u, 0u);
    put(rt, object + 0x13Cu, 0u);
    put(rt, object + 0x140u, 0u);
    put(rt, object + 0x144u, 0u);
    put(rt, object + 0x148u, 0u);
    if (flag != 0u) {
        const u32 built = call(rt, ctx, 0x0890AD68u, {object + 0x58u, object + 0x68u, word(rt, object + 0x54u)});
        put(rt, object + 0x64u, built);
    }

    const u32 block = word(rt, holder_slot);
    call(rt, ctx, 0x08B34888u, {block});
    put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {block});
    call(rt, ctx, 0x08B34888u, {block});
    put(rt, frame.at(4u), object);
    put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {block});
    call(rt, ctx, 0x08B34888u, {block});
    put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {block});
    const u32 holder = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, holder + 4u, 1u);
    put(rt, holder + 8u, 1u);
    put(rt, holder + 0u, 0x08CC5648u);
    put(rt, holder + 0xCu, object);
    call(rt, ctx, 0x08B34888u, {block});
    put(rt, holder + 0x10u, block);
    put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {block});
    call(rt, ctx, 0x08B34888u, {block});
    put(rt, frame.at(8u), holder);

    // The +0x2C count is the holder's reference on the block: lower it, and on zero take the child (+0x34) and extra (+0x38).
    u32 child = 0u, extra = 0u;
    if (word(rt, block + 0x2Cu) != 0u) {
        lower_block_count_549(rt, ctx, block, child, extra);
    } else {
        unlock_and_drop_549(rt, ctx, block);
        give(ctx, word(rt, frame.at(8u)));
    }

    if (word(rt, frame.at(8u)) == 0u) call_pointer(rt, ctx, word(rt, word(rt, object) + 4u), {object});

    call(rt, ctx, 0x08B34888u, {block});
    if (word(rt, block + 0x2Cu) != 0u) {
        lower_block_count_549(rt, ctx, block, child, extra);
    } else {
        unlock_and_drop_549(rt, ctx, block);
    }

    call(rt, ctx, 0x08BD668Cu, {frame.at(8u), object + 0x20u, object});
    call(rt, ctx, 0x08BD7974u, {word(rt, frame.at(4u))});
    release_block(rt, ctx, word(rt, frame.at(8u)));

    call(rt, ctx, 0x08B34888u, {block});
    if (word(rt, block + 0x2Cu) != 0u) {
        lower_block_count_549(rt, ctx, block, child, extra);
    } else {
        unlock_and_drop_549(rt, ctx, block);
    }

    release_block(rt, ctx, body);
}

// Clears the word at a1, then asks 0x08AB7EC4(global, a2) for a handle; a handle fills a0 (word 1, handle at +4, 0x20 at +8),
// stores 0x08AB7F5C(global, a2) at a1 and returns a0, otherwise returns 0.
void func_0890AD68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 word_pointer = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x10u}});
    put(rt, word_pointer, 0u);
    const u32 global = word(rt, 0x08CE9F68u);
    if (global == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 handle = call(rt, ctx, 0x08AB7EC4u, {global, third});
    if (handle == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, object, 0x1u);
    put(rt, object + 0x4u, handle);
    put(rt, object + 0x8u, 0x20u);
    const u32 value = call(rt, ctx, 0x08AB7F5Cu, {word(rt, 0x08CE9F68u), third});
    put(rt, word_pointer, value);
    give(ctx, object);
}

// Tests bit (0x0890B06C(a1) & 31) of the word pointed to by the object read from *a0: returns 1 when set, 0 otherwise.
void func_0890B0B8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 object = word(rt, argument(ctx, 0));
    const u32 bit = call(rt, ctx, 0x0890B06Cu, {argument(ctx, 1)});
    const u32 mask = 1u << (bit & 31u);
    const u32 bits = word(rt, object);
    give(ctx, (bits & mask) != 0u ? 1u : 0u);
}

// Sets (low byte of a2 non-zero) or clears bit (0x0890B06C(a1) & 31) of the word pointed to by the object read from *a0
// before the call; returns the updated word.
void func_0890B0F4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const u32 object = word(rt, argument(ctx, 0));
    const u32 index = call(rt, ctx, 0x0890B06Cu, {argument(ctx, 1)});
    const u32 mask = 1u << (index & 31u);
    const u32 updated = flag != 0u ? (word(rt, object) | mask) : (word(rt, object) & ~mask);
    put(rt, object, updated);
    give(ctx, updated);
}

// Stores a clamped level byte at 0x08CDD81C + self*24 + index: level is 0x08B664A0() truncated to a signed byte, kept in
// -128..127 (below -128 clamps to -128, 127 or above keeps 127); returns the byte address.
void func_089107A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const float value = call_float(rt, ctx, 0x08B664A0u);
    u32 level = 0x7Fu;
    if (value < -128.0f) {
        level = static_cast<u32>(static_cast<s32>(static_cast<s8>(0xFFFFFF80u)));
    } else if (value < 127.0f) {
        level = static_cast<u32>(static_cast<s32>(static_cast<s8>(gt::trunc_word(value))));
    }
    const u32 address = self * 24u + 0x08CDD81Cu + index;
    put8(rt, address, level);
    give(ctx, address);
}

// Builds two names for the object: source->vtable[0x108](source) and source->vtable[0x10C](source) (low 2 bits stored at
// self+0x31); formats them through 0x08B3767C ("%s/%s/rtext.rt2" at 0x08CA19BC, name table 0x08CDD8E4 at 0x08CA19D4) and
// calls 0x08BC0808(self+0x34, a2, text, a1, 0x10, out) then 0x08BC0808(self+0x3C, ...), releasing each holder.
void func_08911B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 argument1 = argument(ctx, 1);
    const u32 argument2 = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 extra_arg = argument(ctx, 4);
    GuestFrame frame(ctx, 0x60u);
    Saved saved(rt, ctx, frame, {{31u, 0x50u}, {23u, 0x4Cu}, {22u, 0x48u}, {21u, 0x44u}, {20u, 0x40u},
                                 {19u, 0x3Cu}, {18u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}});
    const u32 out = frame.at(0x10u);
    const u32 first = call_virtual(rt, ctx, source, 0x108u, {source});
    const u32 second = call_virtual(rt, ctx, source, 0x10Cu, {source});
    put8(rt, self + 0x31u, second & 3u);
    call(rt, ctx, 0x08B3767Cu, {out, 0x20u, 0x08CA19BCu, first, 0x08C8A5F8u, extra_arg});
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08BC0808u, {self + 0x34u, argument2, out, argument1, 0x10u, frame.at(8u), 0u});
    release_block(rt, ctx, word(rt, frame.at(0xCu)));
    const u32 kind_name = word(rt, 0x08CDD8E4u + second * 4u);
    call(rt, ctx, 0x08B3767Cu, {out, 0x20u, 0x08CA19D4u, kind_name, first, 0x08C8A5F8u, extra_arg});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08BC0808u, {self + 0x3Cu, argument2, out, argument1, 0x10u, frame.at(0u), 0u});
    release_block(rt, ctx, word(rt, frame.at(4u)));
}

// Tears the object at a0 down: 0x08B344E0(a0), 0x08912F40(a0), 0x08AB93B4(a0+0xB0), clears byte a0+0x29, tail-calls 0x08B3457C(a0).
void func_0891352C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x08B344E0u, {self});
    call(rt, ctx, 0x08912F40u, {self});
    call(rt, ctx, 0x08AB93B4u, {self + 0xB0u});
    put8(rt, self + 0x29u, 0u);
    frame.release();
    tail_call(ctx, 0x08B3457Cu, {self});
}

} // namespace st_0890A78C
} // namespace gt::game

GT_DECOMP(0x0890A78Cu, gt::game::st_0890A78C::func_0890A78C, gt::ReturnKind::Void);
GT_DECOMP(0x0890AD68u, gt::game::st_0890A78C::func_0890AD68, gt::ReturnKind::Word);
GT_DECOMP(0x0890B0B8u, gt::game::st_0890A78C::func_0890B0B8, gt::ReturnKind::Word);
GT_DECOMP(0x0890B0F4u, gt::game::st_0890A78C::func_0890B0F4, gt::ReturnKind::Word);
GT_DECOMP(0x089107A0u, gt::game::st_0890A78C::func_089107A0, gt::ReturnKind::Word);
GT_DECOMP(0x08911B80u, gt::game::st_0890A78C::func_08911B80, gt::ReturnKind::Word);
GT_DECOMP(0x0891352Cu, gt::game::st_0890A78C::func_0891352C, gt::ReturnKind::Word);
