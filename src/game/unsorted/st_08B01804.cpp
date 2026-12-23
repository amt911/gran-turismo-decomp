// Structured rewrites of functions from 08B01804 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B01804 {

using namespace gt::game::structured;

namespace {

// The caller's stack pointer (the word at entry sp holds the caller's first stack argument).
static u32 frame_pointer_401(const AllegrexContext &ctx) {
    return ctx.gpr[29];
}

} // namespace

// Looks up the node of the 8-byte-record list at owner+0x44 (walked by the signed halfword link at +6) whose signed halfword at
// +2 equals `key`, starting from the signed halfword slot at +0xEC of the 240-byte table entry `index` (negative: none).
// Answers the node, or 0; also fills the caller's walk state at the frame's sp.
void func_08B01804(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const s32 slot = s16_at(rt, word(rt, owner) + index * 240u + 0xECu);
    if (slot < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 links = owner + 0x44u;
    const u32 base = word(rt, links);
    const u32 first = base + static_cast<u32>(slot) * 8u;
    const u32 scratch = word(rt, frame.at(0u));
    put(rt, frame.at(0x20u), scratch);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(8u), first);
    put(rt, frame.at(4u), links);
    put(rt, frame.at(0x10u), scratch);
    put(rt, frame.at(0x14u), links);
    put(rt, frame.at(0x18u), first);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x24u), links);
    put(rt, frame.at(0x28u), first);
    put(rt, frame.at(0x2Cu), 0u);
    for (u32 node = first; node != 0u;) {
        if (s16_at(rt, node + 2u) == static_cast<s32>(key)) {
            give(ctx, node);
            return;
        }
        const s32 link = s16_at(rt, node + 6u);
        if (link < 0) break;
        node = base + static_cast<u32>(link) * 8u;
    }
    give(ctx, 0u);
}

// (record, first, second): adds the 14-bit field at +2 of `second` into the one at +2 of `first`, writes each node of the chain
// at *(record) + 240 * signed halfword `second[0]` its +0xEA halfword (the difference (first - record[0x7C]) / 3) stepping by
// 0x08C46D74's signed halfword index, then builds the two blocks on the frame, runs 0x08C48EC4 on them, copies second[0] to
// first[0], sets bit 15 of second+2 and returns `first`.
void func_08B02D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0xA0u);
    const u32 block = frame.at(0x70u);
    const u32 first_flags = u16_at(rt, first + 2u);
    const u32 second_flags = u16_at(rt, second + 2u);
    const s32 first_field = static_cast<s16>(first_flags << 18);
    const s32 second_field = static_cast<s16>(second_flags << 18);
    put16(rt, first + 2u, with_bit_field(first_flags, static_cast<u32>(first_field + second_field), 0u, 14u));
    put8(rt, frame.at(0x50u), static_cast<u32>(second_field));
    const u32 record_offset = word(rt, record + 0x7Cu);
    const u32 scaled = static_cast<u32>(signed_of(first - record_offset) >> 1) * 0xAAAAAAABu;
    const u32 base = word(rt, record);
    const u32 walk_start = base + static_cast<u32>(s16_at(rt, second)) * 240u;
    const u32 spill = word(rt, frame.at(0x50u));
    put(rt, frame.at(0x70u), spill);
    put(rt, frame.at(0x78u), walk_start);
    put(rt, frame.at(0x5Cu), 0u);
    put(rt, frame.at(0x58u), walk_start);
    put(rt, frame.at(0x54u), record);
    put(rt, frame.at(0x60u), spill);
    put(rt, frame.at(0x64u), record);
    put(rt, frame.at(0x68u), walk_start);
    put(rt, frame.at(0x6Cu), 0u);
    put(rt, frame.at(0x74u), record);
    put(rt, frame.at(0x7Cu), 0u);
    while (word(rt, frame.at(0x78u)) != 0u) {
        const u32 node = word(rt, frame.at(0x78u));
        put16(rt, node + 0xEAu, scaled);
        put(rt, frame.at(0x7Cu), node);
        const s32 step = static_cast<s16>(call(rt, ctx, 0x08C46D74u, {node, block, record}));
        u32 next = 0u;
        if (step >= 0) next = word(rt, word(rt, frame.at(0x74u))) + static_cast<u32>(step) * 240u;
        put(rt, frame.at(0x78u), next);
    }
    const u32 first_k = static_cast<u32>(s16_at(rt, first));
    const u32 second_k = static_cast<u32>(s16_at(rt, second));
    put8(rt, frame.at(0x30u), record);
    put8(rt, frame.at(0x20u), record);
    const u32 first_offset = first_k * 240u;
    const u32 second_offset = second_k * 240u;
    const u32 record_base = word(rt, record);
    const u32 spilled_record = word(rt, frame.at(0x30u));
    const u32 zero_record = word(rt, frame.at(0x20u));
    const u32 end_a = record_base + second_offset;
    const u32 end_b = record_base + first_offset;
    put(rt, frame.at(0x0u), zero_record);
    put(rt, frame.at(0x4u), record);
    put(rt, frame.at(0x34u), record);
    put(rt, frame.at(0x44u), record);
    put(rt, frame.at(0x14u), record);
    put(rt, frame.at(0x24u), record);
    put(rt, frame.at(0x10u), spilled_record);
    put(rt, frame.at(0x18u), end_b);
    put(rt, frame.at(0x8u), end_a);
    put(rt, frame.at(0x3Cu), 0u);
    put(rt, frame.at(0x38u), end_b);
    put(rt, frame.at(0x40u), spilled_record);
    put(rt, frame.at(0x48u), end_b);
    put(rt, frame.at(0x4Cu), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    put(rt, frame.at(0x28u), end_a);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08C48EC4u, {frame.at(0x10u), frame.at(0u), block, end_b});
    put16(rt, first, u16_at(rt, second));
    put16(rt, second + 2u, u16_at(rt, second + 2u) | 0x8000u);
    give(ctx, first);
}

// (object, point, direction, entry_out, exit_out): clips the parameter range [0, 1] against the planes of `object` (count in
// bits 12-15 of word(object+0x1FC), 16-byte records from object+0xE0, cursor at frame+0): d = 0x08C46364(0x08C45D84(&cursor),
// point), n = 0x08BBBEC4(0x08C45D7C(&cursor), direction); n == 0 rejects when d >= 0, else t = -d / n raises the entry when
// n < 0 or lowers the exit when n >= 0, and an entry at or above the exit rejects. Stores entry/exit when non-null; returns
// 1 when accepted, 0 when rejected.
void func_08B032A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 point = argument(ctx, 1);
    const u32 direction = argument(ctx, 2);
    const u32 entry_out = argument(ctx, 3);
    const u32 exit_out = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 begin = object + 0xE0u;
    float entry = 0.0f;
    float exit = 1.0f;
    const u32 end = object + 0xE0u + bit_field(word(rt, object + 0x1FCu), 12u, 4u) * 16u;
    put(rt, frame.at(0u), begin);
    if (end != begin) {
        for (;;) {
            const u32 plane = call(rt, ctx, 0x08C45D84u, {frame.at(0u)});
            const float distance = call_float(rt, ctx, 0x08C46364u, {plane, point});
            const u32 normal = call(rt, ctx, 0x08C45D7Cu, {frame.at(0u)});
            const float slope = call_float(rt, ctx, 0x08BBBEC4u, {normal, direction});
            if (slope == 0.0f) {
                if (!(distance < 0.0f)) {
                    give(ctx, 0u);
                    return;
                }
            } else {
                const float t = -distance / slope;
                if (slope < 0.0f) {
                    if (entry < t) entry = t;
                } else if (t < exit) {
                    exit = t;
                }
                if (!(exit > entry)) {
                    give(ctx, 0u);
                    return;
                }
            }
            const u32 next = word(rt, frame.at(0u)) + 0x10u;
            put(rt, frame.at(0u), next);
            if (end == next) break;
        }
    }
    if (entry_out != 0u) put_float(rt, entry_out, entry);
    if (exit_out != 0u) put_float(rt, exit_out, exit);
    give(ctx, 1u);
}

// (pool, ...description arguments incl. three on the stack): builds the description at frame+0x10 with 0x08B0029C, adds an
// item for it to the pool's list with 0x08B02938 (taking the list's first entry with 0x08AFD748 when non-empty), and returns
// the item's index among the 240-byte items, or -1 when none was added.
void func_08B03BD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 pool = argument(ctx, 0);
    const u32 list = word(rt, pool);
    const u32 stack = frame_pointer_401(ctx);
    const u32 extra0 = u8_at(rt, stack);
    const u32 extra1 = word(rt, stack + 4u);
    const u32 extra2 = u8_at(rt, stack + 8u);
    GuestFrame frame(ctx, 0x110u);
    put(rt, frame.at(0u), extra0);
    put(rt, frame.at(4u), extra1);
    put(rt, frame.at(8u), extra2);
    call(rt, ctx, 0x08B0029Cu,
         {frame.at(0x10u), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5),
          argument(ctx, 6) & 0xFFu, argument(ctx, 7) & 0xFFu});
    const u32 item = call(rt, ctx, 0x08B02938u, {list, frame.at(0x10u)});
    give(ctx, 0xFFFFFFFFu);
    if (item == 0u) return;
    u32 owner = word(rt, pool);
    if (const u32 first = word(rt, owner + 0x38u); first != word(rt, owner + 0x3Cu)) {
        call(rt, ctx, 0x08AFD748u, {item, word(rt, first)});
        owner = word(rt, pool);
    }
    give(ctx, static_cast<u32>(signed_of(item - word(rt, owner)) >> 4) * 0xEEEEEEEFu);
}

// (holder, a1, a2): runs 0x08B03B98(holder, a1) to get a record, 0x08B04A40(*holder, record, a2) on it; if bit 0x4000 of
// record+0xE2 is set, walks the 240-byte-node chain starting at the item *(holder)+0x7C indexed by record+0xEA, calling
// 0x08B03E1C(*holder, a1, node, a2) for nodes other than the record and stepping by 0x08C46D74's signed halfword index.
void func_08B04B40(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 first_arg = argument(ctx, 1);
    const u32 second_arg = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 sp = frame.at(0u);
    const u32 record = call(rt, ctx, 0x08B03B98u, {holder, first_arg});
    call(rt, ctx, 0x08B04A40u, {word(rt, holder), record, second_arg});
    if ((u16_at(rt, record + 0xE2u) & 0x4000u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 list = word(rt, holder);
    const s32 index = s16_at(rt, record + 0xEAu);
    const u32 table = word(rt, list + 0x7Cu);
    const u32 node_index = static_cast<u32>(s16_at(rt, table + static_cast<u32>(index) * 6u));
    const u32 base = word(rt, list);
    put8(rt, sp, record);
    const u32 byte_word = word(rt, sp);
    const u32 node = base + node_index * 240u;
    put(rt, sp + 0x20u, byte_word);
    put(rt, sp + 0x24u, list);
    put(rt, sp + 0x28u, node);
    put(rt, sp + 0xCu, 0u);
    put(rt, sp + 8u, node);
    put(rt, sp + 4u, list);
    put(rt, sp + 0x10u, byte_word);
    put(rt, sp + 0x14u, list);
    put(rt, sp + 0x18u, node);
    put(rt, sp + 0x1Cu, 0u);
    put(rt, sp + 0x2Cu, 0u);
    for (;;) {
        const u32 current = word(rt, sp + 0x28u);
        give(ctx, current);
        if (current == 0u) return;
        if (current != record) call(rt, ctx, 0x08B03E1Cu, {word(rt, holder), first_arg, current, second_arg});
        const u32 element = word(rt, sp + 0x28u);
        put(rt, sp + 0x2Cu, element);
        const s32 step = static_cast<s16>(call(rt, ctx, 0x08C46D74u, {element, sp + 0x20u, record}));
        u32 next = 0u;
        if (step >= 0) next = word(rt, word(rt, sp + 0x24u)) + static_cast<u32>(step) * 240u;
        put(rt, sp + 0x28u, next);
    }
}

} // namespace st_08B01804
} // namespace gt::game

GT_DECOMP(0x08B01804u, gt::game::st_08B01804::func_08B01804, gt::ReturnKind::Word);
GT_DECOMP(0x08B02D8Cu, gt::game::st_08B01804::func_08B02D8C, gt::ReturnKind::Word);
GT_DECOMP(0x08B032A8u, gt::game::st_08B01804::func_08B032A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B03BD0u, gt::game::st_08B01804::func_08B03BD0, gt::ReturnKind::Word);
GT_DECOMP(0x08B04B40u, gt::game::st_08B01804::func_08B04B40, gt::ReturnKind::Word);
