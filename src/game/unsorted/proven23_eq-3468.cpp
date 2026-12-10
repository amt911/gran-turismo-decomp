// New batch main-3468: functions drafted for the formal proof (tools.equiv). Structured C from tools.disasm.
// Skipped, unsure: 089128E8 (float registers and a vtable tail call).
// Calls keep the callee's v0, v1 and $a1 (call_guest hands back a GuestResult); a2/a3/t0 left by a callee are not modelled.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3468_p23 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;

// Calls the guest function and keeps what the original leaves in v0, v1 and a1 after the call.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// Returns -1 in v0 and v1 (the original's failure exits).
void fail(AllegrexContext &ctx) {
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = 0xFFFFFFFFu;
}

// func_0888ED2C: allocates the 0x1D8-byte object, clears its tables, stores it at *a0 and the field at +4.

// func_08AD2E04 and func_08AD272C: the same code at two addresses. Tears down a slot table, then the owned object.
void destroy_slot_table(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 owner = self + 0x40B0u;
    const u32 holder = self + 0x29Cu;
    const u32 table = self + 0x2A4u;
    call(rt, ctx, 0x08B344E0u, {owner});
    call(rt, ctx, 0x08AD5EC8u, {word(rt, holder)});
    const s32 first_index = signed_half(rt, table);
    if (first_index >= 0) {
        u32 entry = table + static_cast<u32>(first_index) * 124u + 12u;
        while (entry != 0u) {
            call(rt, ctx, 0x08AD22D4u, {self, entry});
            const s32 next_index = signed_half(rt, entry + 6u);
            entry = table + static_cast<u32>(next_index) * 124u + 12u;
            if (next_index < 0) break;
        }
    }
    call(rt, ctx, 0x08AD5ED0u, {word(rt, holder)});
    call(rt, ctx, 0x08B3457Cu, {owner});
    call(rt, ctx, 0x08B28DC4u, {owner});
    const u32 first = table + 0xCu;
    const u32 last = table + 0x3E0Cu;
    ctx.gpr[2] = first;
    if (first != 0u && first != last) {
        u32 slot = table + 0x3D90u;
        u32 pos = last;
        u32 count = 0x80u;
        do {
            const u32 object = word(rt, slot);
            pos -= 0x7Cu;
            --count;
            call(rt, ctx, word(rt, object), {pos});
            slot -= 0x7Cu;
        } while (count != 0u);
    }
    const u32 owned = word(rt, holder + 4u);
    if (owned != 0u) {
        call(rt, ctx, word(rt, word(rt, owned)), {owned, word(rt, holder)});
        put(rt, holder, 0u);
        put(rt, holder + 4u, 0u);
    }
}

// func_089F11A0: allocates count words, copies the source list into it, and calls func_08A5BAD8 for each slot that differs.

// func_0885A6BC, func_0885AEF0, func_08A466C4: build a 0x38-byte entry for a type name, link it, then walk a 3-entry
// table of (object, callback) pairs and release the list head.
void walk_table_entries(Runtime &rt, AllegrexContext &ctx, u32 type_name, u32 table_begin, u32 table_end, u32 error_text) {
    const u32 owner = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 sp = frame.at(0);
    call(rt, ctx, 0x08A69B3Cu, {sp, type_name});
    const u32 entry = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    const u32 made = call(rt, ctx, 0x08A7E914u, {entry, sp});
    put(rt, sp + 4u, made);
    call(rt, ctx, 0x08A76AB4u, {sp + 0xCu, sp + 4u});
    call(rt, ctx, 0x08A69D68u, {sp});
    u32 cursor = table_begin;
    do {
        const u32 head = word(rt, sp + 0xCu);
        if (head == 0u) call(rt, ctx, 0x08A5BB7Cu, {error_text});
        const u32 object = word(rt, cursor);
        const u32 argument = word(rt, cursor + 4u);
        cursor += 8u;
        call(rt, ctx, 0x08A85B1Cu, {sp + 8u, argument});
        call(rt, ctx, 0x08B86E98u, {head, object, sp + 8u});
        call(rt, ctx, 0x08A5B9ECu, {sp + 8u});
    } while (cursor != table_end);
    const u32 owned = word(rt, owner);
    if (owned == 0u) call(rt, ctx, 0x08A5BB7Cu, {error_text});
    call(rt, ctx, 0x08A7CE50u, {owned, sp + 0xCu});
    call(rt, ctx, 0x08A5B9ECu, {sp + 0xCu});
}




// func_08AA6A4C: rebuilds the vector at self+0x1C, relinks the list at self+0x10 and calls func_08AA6178 for each index.

// func_088E16D4: looks up entry a1 in the table at self+0xC0 (760-byte records), checks it, and returns a 64-bit
// difference of a product and a callee's 64-bit result, or -1 on every failure exit.

// func_089C970C: builds a 0x80-byte record on the stack, links it into the global list and returns 1 when the list head moved.

// func_08B04908: a2 < 0 or a1 < a2 or not, calls func_08B01804 on *a0; on a non-zero answer tail-calls one of three
// callees with the scaled values (240 * a1 or 240 * a2 added to the field at **a0).

// func_08B04B40: calls func_08B03B98 and func_08B04A40, and when the flag bit is set walks a linked list of records
// through func_08B03E1C and func_08C46D74, accumulating a 240-scaled value into a stack slot.
void func_08B04B40(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    const u32 sp = frame.at(0);
    const u32 s0 = call(rt, ctx, 0x08B03B98u, {holder, a1});
    call(rt, ctx, 0x08B04A40u, {word(rt, holder), s0, a2});
    const u32 flags = rt.memory().load16(s0 + 0xE2u) & 0x4000u;
    if (flags == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 target_list = word(rt, holder);
    const s32 index = signed_half(rt, s0 + 0xEAu);
    const u32 table = word(rt, target_list + 0x7Cu);
    const s32 value = signed_half(rt, table + static_cast<u32>(index) * 6u);
    const u32 base = word(rt, target_list);
    put8(rt, sp, s0);
    const u32 byte_word = word(rt, sp);
    const u32 combined = base + static_cast<u32>(value) * 240u;
    put(rt, sp + 0x20u, byte_word);
    put(rt, sp + 0x24u, target_list);
    put(rt, sp + 0x28u, combined);
    put(rt, sp + 0xCu, 0u);
    put(rt, sp + 8u, combined);
    put(rt, sp + 4u, target_list);
    put(rt, sp + 0x10u, byte_word);
    put(rt, sp + 0x14u, target_list);
    put(rt, sp + 0x18u, combined);
    put(rt, sp + 0x1Cu, 0u);
    put(rt, sp + 0x2Cu, 0u);
    ctx.gpr[3] = static_cast<u32>(value) << 4;
    for (;;) {
        const u32 current = word(rt, sp + 0x28u);
        ctx.gpr[5] = a1;
        ctx.gpr[7] = a2;
        ctx.gpr[6] = current;
        ctx.gpr[2] = current;
        if (current == 0u) return;
        if (current != s0) call(rt, ctx, 0x08B03E1Cu, {word(rt, holder), a1, current, a2});
        const u32 element = word(rt, sp + 0x28u);
        put(rt, sp + 0x2Cu, element);
        const u32 r = call(rt, ctx, 0x08C46D74u, {element, sp + 0x20u, s0});
        const s32 half = static_cast<std::int16_t>(r);
        const u32 scaled = static_cast<u32>(half) * 240u;
        u32 v1 = 0u;
        if (half >= 0) v1 = word(rt, word(rt, sp + 0x24u)) + scaled;
        put(rt, sp + 0x28u, v1);
        ctx.gpr[3] = v1;
    }
}


} // namespace
} // namespace new_batch_main_3468_p23
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3468_p23::name, gt::ReturnKind::Word)
NEWM(0x08B04B40u, func_08B04B40);
