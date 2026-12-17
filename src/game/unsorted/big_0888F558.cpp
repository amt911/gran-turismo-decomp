// 0x0888F558: builds a big-endian "RLPY" data block (see the comment on the function). Written against the asm (tools.disasm).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0888F558 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// wsbw: the output buffer holds big-endian words.
u32 swapped(u32 v) { return (v << 24u) | ((v & 0xFF00u) << 8u) | ((v >> 8u) & 0xFF00u) | (v >> 24u); }

// Builds a big-endian "RLPY"-tagged data block (header, tables and per-entry records) in the buffer *arg0 points to.
// Arguments: a0 = stream {buffer, end}, a1..t3 = source objects and counts, one stack byte.
// The stack slots are the original's: callees may write them, so every value kept there is read back from there.
void func_0888F558(Runtime &rt, AllegrexContext &ctx) {
    // Callee-saved registers and ra, spilled at 0x70..0x94 as the prologue does.
    static constexpr u32 kSaved[10] = {16u, 17u, 18u, 19u, 20u, 21u, 22u, 23u, 30u, 31u};
    static constexpr u32 kSlot[10] = {0x70u, 0x74u, 0x78u, 0x7Cu, 0x80u, 0x84u, 0x88u, 0x8Cu, 0x90u, 0x94u};
    const u32 entry_sp = ctx.gpr[29];
    GuestFrame frame(ctx, 0xA0u);
    const auto get = [&](u32 offset) { return word(rt, frame.at(offset)); };
    const auto set = [&](u32 offset, u32 value) { put(rt, frame.at(offset), value); };

    const u32 source = ctx.gpr[5];
    for (u32 n = 0u; n < 8u; ++n) set(0x44u + 4u * n, ctx.gpr[4u + n]);
    for (u32 n = 0u; n < 10u; ++n) set(kSlot[n], ctx.gpr[kSaved[n]]);

    const u32 stack_byte = rt.memory().load8(entry_sp);
    u32 result = call(rt, ctx, 0x088DA160u, {source});
    const u32 source_again = get(0x48u);
    set(0x40u, result);
    result = call(rt, ctx, 0x088DAAA4u, {source_again});
    set(0x3Cu, result);
    {
        const s32 selected = static_cast<s32>(get(0x60u));
        const u32 count = get(0x40u);
        set(0x0u, count);
        if (selected >= 0) {
            set(0x40u, 1u);
            set(0x0u, 1u);
        }
    }
    const u32 base_size = call(rt, ctx, 0x088D4800u);  // s3
    result = call(rt, ctx, 0x0888F390u);
    set(0x38u, result);
    result = call(rt, ctx, 0x08894020u);
    {
        const u32 arg = get(0x58u);
        set(0x34u, result);
        result = call(rt, ctx, 0x08893DBCu, {arg});
    }
    set(0x30u, result);
    result = call(rt, ctx, 0x088A1978u);
    set(0x2Cu, result);
    result = call(rt, ctx, 0x088A6C78u);
    set(0x28u, result);
    result = call(rt, ctx, 0x088A1954u);
    set(0x24u, result);
    const u32 extra_size = call(rt, ctx, 0x088D06A4u);                 // s5
    const u32 table_size = call(rt, ctx, 0x08898874u, {get(0x40u)});   // s6
    const u32 record_size = call(rt, ctx, 0x088975C8u);                // s7
    result = call(rt, ctx, 0x08898230u);
    {
        const u32 a2 = get(0x58u);
        const u32 a0 = get(0x44u);
        const u32 a1 = get(0x48u);
        const u32 a3 = get(0x5Cu);
        set(0x20u, result);
        result = call(rt, ctx, 0x0888F3E8u, {a0, a1, a2, a3});
    }

    // Header.
    const u32 stream = get(0x44u);
    set(0x1Cu, result);
    const u32 out = word(rt, stream);  // fp
    put(rt, out, swapped(0x52504C59u));
    u32 header_size;  // s4
    {
        const u32 a3 = get(0x5Cu);
        const u32 count = get(0x0u);
        put(rt, out + 8u, swapped(100u));
        u32 v = (a3 + count) << 1u;
        const u32 kind = get(0x3Cu);
        put(rt, out + 4u, 0u);
        v += kind;
        header_size = v << 4u;
    }
    const u32 data_start = header_size + 0x198u;  // s2
    {
        const u32 end = swapped(word(rt, stream + 4u));
        put(rt, out + 0xCu, end);
    }
    result = call(rt, ctx, 0x088A364Cu);
    put(rt, out + 0x10u, swapped(result));
    result = call(rt, ctx, 0x08936408u);
    put(rt, out + 0x14u, swapped(result));
    put(rt, out + 0x18u, 0u);
    put(rt, out + 0x1Cu, 0u);
    result = call(rt, ctx, 0x08936410u);
    call(rt, ctx, 0x08B7C830u, {out + 0x20u, result, 0x40u});
    {
        const u32 object = get(0x44u);
        const u32 byte_word = swapped(stack_byte);
        const u32 end = swapped(word(rt, object + 4u));
        put(rt, out + 0x60u, end);
        put(rt, out + 0x68u, byte_word);
        put(rt, out + 0x64u, 0u);
        put(rt, out + 0x6Cu, 0u);
    }
    for (u32 n = 0u; n < 4u; ++n) {
        rt.memory().store16(out + 0x70u + 2u * n, 0xFFFFu);
        put(rt, out + 0x78u + 4u * n, 0u);
        put(rt, out + 0x88u + 4u * n, 0u);
    }

    // Offset table at out + 0x98.
    u32 fixed_size;  // s1
    {
        const u32 size28 = get(0x28u);
        const u32 size24 = get(0x24u);
        const u32 count40 = get(0x40u);
        const u32 count0 = get(0x0u);
        u32 sum = size28 + size24;
        const u32 size38 = get(0x38u);
        const u32 size34 = get(0x34u);
        sum = extra_size + sum;
        const u32 end1 = base_size + size38;   // a1
        const u32 end2 = size34 + end1;        // a2
        const u32 kind = get(0x3Cu);
        const u32 product = count40 * sum;
        const u32 records = ((kind + (count0 << 1u)) << 4u) + 0x178u;
        const u32 size30 = get(0x30u);
        const u32 size2c = get(0x2Cu);
        put(rt, out + 0xECu, swapped(records));
        const u32 end3 = size30 + end2;        // a3
        fixed_size = product;

        const u32 size20 = get(0x20u);
        u32 total = size2c + end3;
        total += fixed_size;
        const u32 again38 = get(0x38u);
        const u32 again0 = get(0x0u);
        const u32 w_d4 = swapped(size20);
        const u32 w_a4 = swapped(base_size + data_start);
        const u32 w_a0 = swapped(data_start);
        total = data_start + total;
        const u32 w_f4 = swapped(header_size + 0x178u);
        const u32 w_ac = swapped(data_start + end1);
        const u32 again28 = get(0x28u);
        const u32 w_b4 = swapped(data_start + end2);
        const u32 w_bc = swapped(data_start + end3);
        const u32 again30 = get(0x30u);
        const u32 again34 = get(0x34u);
        const u32 w_e4 = swapped(extra_size);
        const u32 w_9c = swapped(again38);
        const u32 again24 = get(0x24u);
        const u32 w_b0 = swapped(again30);
        const u32 w_98 = swapped(base_size);
        const u32 w_c0 = swapped(again28);
        const u32 again2c = get(0x2Cu);
        const u32 w_d8 = swapped(again0);
        const u32 again5c = get(0x5Cu);
        const u32 w_a8 = swapped(again34);
        const u32 w_b8 = swapped(again2c);
        put(rt, out + 0x98u, w_98);
        const u32 w_c4 = swapped(again24);
        const u32 w_cc = swapped(total);
        const u32 w_e8 = swapped(again5c);
        const u32 w_d0 = swapped(record_size);
        const u32 w_c8 = swapped(table_size);
        set(0x18u, out + 0x178u);
        put(rt, out + 0x9Cu, w_9c);
        put(rt, out + 0xA4u, w_a4);
        put(rt, out + 0xA8u, w_a8);
        put(rt, out + 0xA0u, w_a0);
        put(rt, out + 0xB0u, w_b0);
        put(rt, out + 0xBCu, w_bc);
        put(rt, out + 0xACu, w_ac);
        put(rt, out + 0xB4u, w_b4);
        put(rt, out + 0xB8u, w_b8);
        put(rt, out + 0xC0u, w_c0);
        put(rt, out + 0xC4u, w_c4);
        put(rt, out + 0xC8u, w_c8);
        put(rt, out + 0xCCu, w_cc);
        put(rt, out + 0xD4u, w_d4);
        put(rt, out + 0xDCu, swapped(0x178u));
        put(rt, out + 0xE0u, 0u);
        put(rt, out + 0xE4u, w_e4);
        put(rt, out + 0xF0u, swapped(2u));
        put(rt, out + 0xF4u, w_f4);
        put(rt, out + 0xD0u, w_d0);
        put(rt, out + 0xE8u, w_e8);
        put(rt, out + 0xD8u, w_d8);
    }
    {
        const GuestResult pair = call_guest(rt, ctx, 0x08B0E9B0u, {0x08CA0790u}, {});
        ctx.gpr[2] = pair.v0;
        put(rt, out + 0xF8u, swapped(pair.v1));
        put(rt, out + 0xFCu, swapped(pair.v0));
        call(rt, ctx, 0x08B36018u, {out + 0x100u, 0u, 0x78u});
    }

    // Cursors: 0x18 = index records, 0x14 / 0x10 = trailer entries, s7 = entry records.
    u32 entry;  // s7
    {
        const u32 count0 = get(0x0u);
        const u32 kind = get(0x3Cu);
        const u32 records = get(0x18u);
        const u32 count5c = get(0x5Cu);
        const u32 object = get(0x48u);
        entry = records + (count0 << 5u);
        const u32 trailer = entry + (kind << 4u);
        const u32 second = trailer + (count5c << 5u);
        set(0x10u, second);
        set(0x14u, trailer);
        result = call(rt, ctx, 0x088D53FCu, {object + 4u, second + 0x20u});
    }
    const u32 name_size = result;  // s0
    result = call(rt, ctx, 0x088D9FFCu, {get(0x48u), result});
    call(rt, ctx, 0x088DA064u, {get(0x48u), result});
    {
        const u32 size38 = get(0x38u);
        result = call(rt, ctx, 0x088941A0u, {get(0x54u), size38 + name_size});
    }
    result = call(rt, ctx, 0x08893DD0u, {get(0x58u), result});
    result = call(rt, ctx, 0x088A1980u, {get(0x4Cu), result});
    {
        const u32 a0 = get(0x50u);
        const u32 a2 = get(0x40u);
        const u32 a1 = fixed_size + result;
        set(0xCu, result);
        result = call(rt, ctx, 0x08898D30u, {a0, a1, a2});
    }
    u32 data = result;  // s5

    // One selected car (index >= 0) or four slots.
    u32 car = 0u;  // s4
    bool any = true;
    if (static_cast<s32>(get(0x60u)) >= 0) {
        const u32 first = get(0x60u);
        const u32 last = first + 1u;
        any = static_cast<s32>(first) < static_cast<s32>(last);
        if (any) {
            car = first;
            set(0x64u, last - first);
            set(0x8u, first);
        }
    } else {
        set(0x8u, 0u);
        set(0x64u, 4u);
    }
    if (any) {
        do {
            const u32 found = call(rt, ctx, 0x088DCD90u, {get(0x48u), car});
            if (found != 0u) {
                const u32 record = get(0x18u);  // s2
                const u32 start = get(0xCu);
                put(rt, record, swapped(car));
                const u32 offset = swapped(start - out);
                const u32 start_again = get(0xCu);
                put(rt, record + 4u, offset);
                result = call(rt, ctx, 0x088A6F74u, {found + 8u, start_again});
                put(rt, record + 8u, swapped(result - out));
                u32 parts = 0u;  // s6
                result = call(rt, ctx, 0x088A220Cu, {get(0x4Cu), car, result});
                put(rt, record + 0xCu, swapped(result - out));
                result = call(rt, ctx, 0x088DF1F4u, {get(0x48u), car, result});
                set(0xCu, result);
                const u32 entries = swapped(entry - out);
                put(rt, record + 0x14u, entries);
                set(0x4u, 0u);
                set(0x18u, record + 0x20u);
                put(rt, record + 0x18u, 0u);
                put(rt, record + 0x1Cu, 0u);
                for (u32 slot = 0u; slot != 2u;) {  // s3
                    const u32 item = call(rt, ctx, 0x088984CCu, {get(0x50u), car, slot});  // s0
                    const u32 position = swapped(data - out);
                    const u32 here = entry;  // s1
                    ++slot;
                    if (item != 0u) {
                        put(rt, entry, position);
                        result = call(rt, ctx, 0x088975D0u, {item + 0x20u, data});
                        put(rt, entry + 4u, swapped(result - out));
                        const u32 zero = get(0x4u);
                        ++parts;
                        put(rt, entry + 0xCu, zero);
                        put(rt, here + 8u, zero);
                        const u32 table = word(rt, item);
                        const u32 method = word(rt, table + 0x6Cu);
                        entry += 0x10u;
                        data = call(rt, ctx, method, {item, car, result});
                    }
                }
                put(rt, record + 0x10u, swapped(parts));
            }
            const u32 span = get(0x64u);
            const u32 first = get(0x8u);
            ++car;
            if (span + first == car) break;
        } while (true);
    }

    // Trailer entries.
    const u32 object = get(0x44u);
    const s32 count = static_cast<s32>(get(0x5Cu));
    const u32 start = get(0x1Cu);
    const u32 end = word(rt, object + 4u);
    const s32 divisor = static_cast<s32>((static_cast<u32>(count) << 3u) + 4u);  // 4 mod 8: never 0 or -1
    u32 position = data;  // a1
    const u32 unit = static_cast<u32>(static_cast<s32>(end - start) / divisor) & ~0xFu;
    const u32 small_size = unit << 1u;  // t1
    const u32 large_size = unit << 3u;  // a0
    if (count > 0) {
        u32 n = 0u;
        const u32 large_word = swapped(large_size);
        do {
            const u32 at = get(0x14u);
            put(rt, at + 8u, swapped(position - out));
            ++n;
            const u32 next = get(0x14u) + 0x20u;
            set(0x14u, next);
            put(rt, at + 0xCu, 0u);
            put(rt, at, large_word);
            put(rt, at + 4u, 0u);
            const u32 limit = get(0x5Cu);
            position = large_size + position;
            if (limit == n) break;
        } while (true);
    }
    u32 last_offset = 0u;
    const u32 small_word = swapped(small_size);
    for (u32 left = 2u; left != 0u;) {
        const u32 at = get(0x10u);
        last_offset = swapped(position - out);
        put(rt, at + 8u, last_offset);
        --left;
        position = small_size + position;
        put(rt, at, small_word);
        put(rt, at + 4u, 0u);
        put(rt, at + 0xCu, 0u);
        set(0x10u, at + 0x10u);
    }

    for (u32 n = 0u; n < 10u; ++n) ctx.gpr[kSaved[n]] = get(kSlot[n]);
    ctx.gpr[3] = 0u;
    ctx.gpr[2] = last_offset;
}

}  // namespace
}  // namespace big_0888F558
}  // namespace gt::game


GT_DECOMP(0x0888F558u, gt::game::big_0888F558::func_0888F558, gt::ReturnKind::Word);
