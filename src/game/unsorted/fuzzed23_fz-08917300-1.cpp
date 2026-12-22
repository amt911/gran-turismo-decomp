// New batch (main session, 3443): functions no route reaches, drafted for the formal proof (tools.equiv).
// Structured C from tools.disasm; every exit leaves v0 as the asm does, calls pass every argument register the
// callee reads, and each body allocates the original's frame.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3443_f23 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 call_with_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                    std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// The value a relocated `lui` leaves in its register: the high half of the address its pair builds, rounded up when
// the low half is negative (the read the asm's already-initialised path returns).
inline constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

// func_0884F2C4(this = a0, argument = a1): 0x08A76ACC, the vtable 0x08CBD018 at +0x18, a 0x30-byte block
// (0x08B62344) built by 0x08897D9C(block, argument) and stored at +0x14; the function-local static at 0x08D751D8
// (its vtable 0x08CBEDC8 set once behind the guard byte 0x08D751D0 through 0x08B6441C / 0x08B64494) at +0x18.
// v0 is the guard call's answer, or the lui's high half when the guard was already set.

// func_08857D64(this = a0, flag = a1 as a byte): the same construction with vtable 0x08CBD238, an 8-byte block
// built by 0x088A79AC(block, flag), and the static 0x08D751E8 (vtable 0x08CBF2D8) behind the guard 0x08D751E0.

// func_0888ACDC(this = a0): 20, 4, 3 and 4 members of 0xA8 bytes each from +0, +0xD78, +0x1018 and +0x12B8 go
// through 0x0888A86C, the byte at +0x1C34 is cleared, and the object tail-calls 0x0888AB4C with (this, 0).

// func_08AE1554(this = a0, amount = a1 signed, f12 = a scale): 0x08AEB808(this, amount), then a 4-byte-per-entry
// scratch buffer (the word at 0x08D4069C entries, rounded up to 16) on the stack: 0x08ADE4AC(buffer, this, 0)
// fills it and 0x08AEB82C(buffer) makes the reader; the amount is clamped to [-0x80, 0x80], 0x08ADFC5C(clamped)
// converts it, and 0x08AE0F64(buffer, filled, converted, scale) is the result.

// func_08A90F2C(this = a0, value = a1): 0x08A76ACC, vtable 0x08CB6C98, +0x14/+0x18 and +0x24 (their words +0x1C/+0x20
// and +0x28/+0x2C) cleared; 0x08A5BC20(0x3C, 4) and 0x08AB50FC(value) build a value object, 0x08A5BAB8(+0x30, sp)
// assigns it to the member at +0x30 (reported through 0x08A5BB7C(0x08CB1E08) when null), whose +0x34 becomes value.
// v0 is the assignment's answer (the report's when the member was null).

// func_08A94498(this = a0, first = a1, count = a2, pointer = a3): 0x08A76ACC, vtable 0x08CBE0E0, +0x14 = 0,
// +0x18 = +0x1C = count, +0x20 = pointer; nothing more when count is 0 (v0 = the vtable). Otherwise
// 0x08B35840(pointer, count) copies into +0x14 and the object tail-calls 0x08B79A88(buffer, first, count) when
// first is set, else 0x08B36018(buffer, 0, count).

// func_08B296C8(object = a0, start = a1, length = a2, a3 unused, key_offset = t0, word = t1): 0x08B2933C(object,
// word << 26, (key_offset >> 6) | (word << 26), word >> 6) and 0x08B2936C(object, sp) set up a 0x40-byte keystream
// on the stack; every byte of [start, start + length) is xored with keystream[key_offset & 0x3F], wrapping through
// 0x08B29348(object) / 0x08B2936C(object, sp) each 0x40. v0 is sp + the keystream index, or 0 when the range is empty.

// func_088B31D0(this = a0): the destructor: vtables 0x08CC30A0 then 0x08CC30B8 at +0/+4, the blocks at +0x318,
// +0x310, +0x2F0 and +0x2E4 released through 0x08B61FC0 (their +4 words cleared), then the vector at +0x2DC: its
// count at -4 gives the end, each 0x400-byte element from the last down to the first goes through its virtual 0,
// and the block at (first element - 4) is released; +0x2DC/+0x2E0 cleared, 0x08AF20E8(+4) runs, vtable 0x08CC31A0.

// The list build func_08A4646C, func_08A46598 and func_08A467F0 share: 0x08A69B3C(sp, message) opens a string,
// 0x08A5BC20(0x38, 4) and 0x08A7E914(object, sp) make a node, 0x08A76AB4(sp + 0xC, sp + 4) holds it, 0x08A69D68(sp)
// finishes the string; every 8-byte entry [first, end) of the table then goes 0x08A85B1C(sp + 8, entry[1]),
// 0x08B86E98(list, entry[0], sp + 8) and 0x08A5B9EC(sp + 8) (with 0x08A5BB7C(message) when the list is null);
// finally the holder's word goes 0x08A7CE50(word, sp + 0xC) and 0x08A5B9EC(sp + 0xC) releases it.
void build_list(Runtime &rt, AllegrexContext &ctx, u32 message, u32 table, u32 table_end) {
    const u32 holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    (void)call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), message});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    (void)call(rt, ctx, 0x08A7E914u, {object, frame.at(0u)});
    put(rt, frame.at(4u), object);
    (void)call(rt, ctx, 0x08A76AB4u, {frame.at(0xCu), frame.at(4u)});
    (void)call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    for (u32 entry = table; entry != table_end; entry += 8u) {
        const u32 list = word(rt, frame.at(0xCu));
        const u32 name = word(rt, entry);
        const u32 argument = word(rt, entry + 4u);
        if (list == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {message});
        (void)call(rt, ctx, 0x08A85B1Cu, {frame.at(8u), argument});
        (void)call(rt, ctx, 0x08B86E98u, {list, name, frame.at(8u)});
        (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    }
    const u32 member = word(rt, holder);
    if (member == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {message});
    (void)call(rt, ctx, 0x08A7CE50u, {member, frame.at(0xCu)});
    (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
}

// func_08A4646C(holder = a0): the list build with 0x08CAE358 and the 12 entries at 0x08CDEF40.

// func_08A46598(holder = a0): the list build with 0x08CAE3C4 and the 7 entries at 0x08CDEFA0.

// func_08A467F0(holder = a0): the list build with 0x08CAE464 and the 4 entries at 0x08CDF018.

// func_0880FEE4(this = a0): 0x0896BDF8(this), vtables 0x08CB97A8 at +0 and 0x08CB99E0 at +0x38, a 0x2E0-byte block
// (0x08B62344) cleared and set up (its +0x230 and +0x23C pairs zeroed, +0x26C = -1, +0x290 = 0x5B8D7F,
// +0x2CA = 4, +0x2D4 = 1.0f, +0x2C8 = 0, then 0x08A76AA0(block + 0x2D8)) and stored at +0xE8; the static at
// 0x08D75110 (vtable 0x08CBCFE8) behind the guard 0x08D75108 goes at +0xEC.

// func_08AF2D98(out = a0, first = a1, second = a2): a 0xA8-byte block (0x08B62344) taking (first, second) at +0/+4,
// 0.5f at +0x18, 2000.0f at +0x60, 1.0f at +0x50/+0x58/+0x5C, bytes 1 at +0x4C/+0x54/+0x55 and its words zeroed,
// stored at *out; the static 0x08D77288 (vtable 0x08CD7138) behind the guard 0x08D77280 goes at out + 4.

// func_08917300(container = a0, count = a1 signed): clears +0/+4/+8 and the bytes +0x18/+0x19, then 0x08BDC338
// (container, 0, count, sp + 8) offers a temporary whose second word at sp + 0xC is released (refcount at +4, then
// the virtual 8 and the refcount at +8 with the virtual 0xC) when set; `count` times: a 0x18-byte node
// (0x08B62344, 0x08916A50) and a 0x10-byte reference (0x08B62344) with vtable 0x08CC5890, counts 1/1 and the node at
// +0xC, held at sp+4 by 0x08B8E380(sp + 4, node, node); the pair at container->array + 8*i is swapped for
// (node, reference), the old reference released the same way, the node's word 0 links the previous node, and the
// new node becomes the previous one. +0x14, +0xC and +0x10 end as the last node. v0 is array + 8*(count-1) (the
// temporary's release answer when count <= 0).
void func_08917300(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x40u);
    rt.memory().store8(self + 0x19u, 1u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    rt.memory().store8(self + 0x18u, 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    ctx.gpr[2] = 1u;  // 0x08917308; still there after the call when the count is 0 (0x08BDC338 returns at once and leaves v0)
    (void)call(rt, ctx, 0x08BDC338u, {self, 0u, ctx.gpr[5], frame.at(8u)});
    const u32 temporary = word(rt, frame.at(0xCu));
    if (temporary != 0u) {
        const u32 old = word(rt, temporary + 4u);
        put(rt, temporary + 4u, old - 1u);
        ctx.gpr[2] = 1u;
        if (old == 1u) {
            (void)call_indirect(rt, ctx, word(rt, word(rt, temporary) + 8u), {temporary});
            const u32 second = word(rt, temporary + 8u);
            put(rt, temporary + 8u, second - 1u);
            ctx.gpr[2] = 1u;
            if (second == 1u) (void)call_indirect(rt, ctx, word(rt, word(rt, temporary) + 0xCu), {temporary});
        }
    }
    u32 previous = 0u;
    if (count > 0) {
        u32 list = word(rt, self);
        for (s32 index = 0; index != count; ++index) {
            const u32 node = call(rt, ctx, 0x08B62344u, {0x18u});
            (void)call(rt, ctx, 0x08916A50u, {node});
            put(rt, frame.at(0u), node);
            const u32 reference = call(rt, ctx, 0x08B62344u, {0x10u});
            put(rt, reference, 0x08CC5890u);
            put(rt, reference + 4u, 1u);
            put(rt, reference + 8u, 1u);
            put(rt, reference + 0xCu, node);
            put(rt, frame.at(4u), reference);
            (void)call(rt, ctx, 0x08B8E380u, {frame.at(4u), node, node});
            const u32 element = list + static_cast<u32>(index) * 8u;
            const u32 old_element = word(rt, element);
            const u32 held_node = word(rt, frame.at(0u));
            put(rt, frame.at(0u), old_element);
            put(rt, element, held_node);
            const u32 held_reference = word(rt, frame.at(4u));
            const u32 old_reference = word(rt, element + 4u);
            put(rt, frame.at(4u), old_reference);
            put(rt, element + 4u, held_reference);
            if (old_reference != 0u) {
                const u32 old = word(rt, old_reference + 4u);
                put(rt, old_reference + 4u, old - 1u);
                if (old == 1u) {
                    (void)call_indirect(rt, ctx, word(rt, word(rt, old_reference) + 8u), {old_reference});
                    const u32 second = word(rt, old_reference + 8u);
                    put(rt, old_reference + 8u, second - 1u);
                    if (second == 1u) {
                        (void)call_indirect(rt, ctx, word(rt, word(rt, old_reference) + 0xCu), {old_reference});
                    }
                }
            }
            const u32 base_after = word(rt, self);
            put(rt, word(rt, base_after + static_cast<u32>(index) * 8u), previous);
            list = word(rt, self);
            previous = word(rt, list + static_cast<u32>(index) * 8u);
            ctx.gpr[2] = list + static_cast<u32>(index) * 8u;
        }
    }
    put(rt, self + 0x14u, previous);
    put(rt, self + 0xCu, previous);
    put(rt, self + 0x10u, previous);
}

} // namespace
} // namespace new_batch_main_3443_f23
} // namespace gt::game

#define NEW3443(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3443_f23::name, gt::ReturnKind::kind)
NEW3443(0x08917300u, func_08917300, Word);
