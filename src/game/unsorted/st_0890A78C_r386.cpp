// Structured rewrites of functions from 0890A78C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890A78C_r386 {

using namespace gt::game::structured;

namespace {

// Lowers the lock count at block+0x2C; when it hits zero, takes the child (+0x34) and extra (+0x38) out, drops them
// through their tables and clears the flag byte at +0x30; then unlocks the block (0x08B34B24).
static void lower_block_count_r386(Runtime &rt, AllegrexContext &ctx, u32 block, u32 &child, u32 &extra) {
    put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) - 1u);
    child = 0u;
    extra = 0u;
    if (word(rt, block + 0x2Cu) == 0u) {
        const u32 first = word(rt, block + 0x34u);
        if (first != 0u) {
            extra = word(rt, block + 0x38u);
            child = first;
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
static void unlock_and_drop_r386(Runtime &rt, AllegrexContext &ctx, u32 block) {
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
        lower_block_count_r386(rt, ctx, block, child, extra);
    } else {
        unlock_and_drop_r386(rt, ctx, block);
        give(ctx, word(rt, frame.at(8u)));
    }

    if (word(rt, frame.at(8u)) == 0u) call_pointer(rt, ctx, word(rt, word(rt, object) + 4u), {object});

    call(rt, ctx, 0x08B34888u, {block});
    if (word(rt, block + 0x2Cu) != 0u) {
        lower_block_count_r386(rt, ctx, block, child, extra);
    } else {
        unlock_and_drop_r386(rt, ctx, block);
    }

    call(rt, ctx, 0x08BD668Cu, {frame.at(8u), object + 0x20u, object});
    call(rt, ctx, 0x08BD7974u, {word(rt, frame.at(4u))});
    release_block(rt, ctx, word(rt, frame.at(8u)));

    call(rt, ctx, 0x08B34888u, {block});
    if (word(rt, block + 0x2Cu) != 0u) {
        lower_block_count_r386(rt, ctx, block, child, extra);
    } else {
        unlock_and_drop_r386(rt, ctx, block);
    }

    release_block(rt, ctx, body);
}

// (a0 = object, f12 = float; returns f0 = a scaled float): polls 0x08B1ED60 / 0x08B1EFF8 to get a level; when the byte at
// 0x08CF28AC is set the result is the object's +4 float times 0.00390625. Otherwise the word at +0x2C counts to 2 (then
// resets); on the reset with a level above 0.836 the poll runs again and the +8 float becomes its answer times 256.0, and
// f12 above 1.0 sets +8 to 256.0. Then 0x08926564(object) runs with f12 = (+8) - (+4), +4 grows by (+0xC times the
// constant at 0x08CDDD68), and the result is the new +4 times 0.00390625.
void func_08926D84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float requested = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    put_float(rt, frame.at(0x10u), float_argument(ctx, 4));  // the prologue spills f20 here
    call(rt, ctx, 0x08B1ED60u, {0x08CF28A8u});
    const GuestResult polled = call_full(rt, ctx, 0x08B1EFF8u, {given(ctx)});
    const float level = polled.f0;
    give(ctx, 0x08CF0000u);
    if (u8_at(rt, 0x08CF28ACu) != 0u) {
        give_float(ctx, float_at(rt, self + 4u) * float_of(0x3B800000u));
        return;
    }
    const u32 counter = word(rt, self + 0x2Cu);
    const bool loud = float_of(0x3F55F92Du) < level;
    if (signed_of(counter) < 2) {
        put(rt, self + 0x2Cu, counter + 1u);
    } else {
        put(rt, self + 0x2Cu, 0u);
        if (loud) {
            call(rt, ctx, 0x08B1ED60u, {0x08CF28A8u});
            const float fresh = call_float(rt, ctx, 0x08B1EFF8u, {given(ctx)});
            put_float(rt, self + 8u, psp_mul(fresh, float_of(0x43800000u)));
        }
    }
    if (1.0f < requested) put_float(rt, self + 8u, float_of(0x43800000u));
    const float top = float_at(rt, self + 8u);
    const float base = float_at(rt, self + 4u);
    call_full(rt, ctx, 0x08926564u, {self}, {top - base});
    const float increment = float_at(rt, self + 0xCu) * float_at(rt, 0x08CDDD68u);
    const float total = float_at(rt, self + 4u) + increment;
    put_float(rt, self + 4u, total);
    give(ctx, 0x08CE0000u);
    give_float(ctx, psp_mul(total, float_of(0x3B800000u)));
}

// a0 = vector of 28-byte elements, a1 = record {count, list}: resizes the vector to `count` elements (erasing the tail or
// appending copies of a temporary built from the record), then hands element i the i-th word of the list.
void func_0892A454(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 prototype = frame.at(4u);
    const u32 wanted = word(rt, record);
    call(rt, ctx, 0x0892A424u, {prototype, record});
    const u32 end = word(rt, vector + 4u);
    const u32 begin = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) / 28);
    if (wanted < size) {
        call(rt, ctx, 0x08BDEE7Cu, {vector, begin + wanted * 28u, end, end});
    } else {
        call(rt, ctx, 0x08BDF434u, {vector, end, wanted - size, prototype});
    }
    call(rt, ctx, 0x08BDD7C8u, {word(rt, frame.at(0x14u)), word(rt, frame.at(0x18u)), frame.at(1u)});
    const u32 second_buffer = word(rt, frame.at(0x14u));
    if (second_buffer != 0u) call(rt, ctx, 0x08B35254u, {second_buffer});
    call(rt, ctx, 0x08BDD7B8u, {word(rt, frame.at(8u)), word(rt, frame.at(0xCu)), frame.at(0u)});
    const u32 first_buffer = word(rt, frame.at(8u));
    if (first_buffer != 0u) {
        call(rt, ctx, 0x08B35254u, {first_buffer});
    }
    const u32 count = word(rt, record);
    if (count == 0u) {
        give(ctx, count);
        return;
    }
    u32 index = 0u;
    u32 offset = 0u;
    do {
        const u32 value = word(rt, word(rt, record + 4u) + index * 4u);
        call(rt, ctx, 0x0892A37Cu, {word(rt, vector) + offset, value});
        ++index;
        offset += 28u;
    } while (index < word(rt, record));
    give(ctx, index < word(rt, record) ? 1u : 0u);
}

// When self+0xB0 and self+0xB4 are both -1 returns -1; otherwise fills a stack record from that pair through
// 0x089363FC and 0x08936584 and returns the record's byte at +2.
void func_089333A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 field_b0 = word(rt, self + 0xB0u);
    if (field_b0 == 0xFFFFFFFFu && word(rt, self + 0xB4u) == field_b0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 handle = call(rt, ctx, 0x089363FCu, {0xFFFFFFFFu});
    const u32 field_b4 = word(rt, self + 0xB4u);
    call(rt, ctx, 0x08936584u, {handle, argument(ctx, 1), field_b0, field_b4, frame.at(0u)});
    give(ctx, u8_at(rt, frame.at(2u)));
}

} // namespace st_0890A78C_r386
} // namespace gt::game

GT_DECOMP(0x0890A78Cu, gt::game::st_0890A78C_r386::func_0890A78C, gt::ReturnKind::Void);
GT_DECOMP(0x08926D84u, gt::game::st_0890A78C_r386::func_08926D84, gt::ReturnKind::Float);
GT_DECOMP(0x0892A454u, gt::game::st_0890A78C_r386::func_0892A454, gt::ReturnKind::Word);
GT_DECOMP(0x089333A0u, gt::game::st_0890A78C_r386::func_089333A0, gt::ReturnKind::Word);
