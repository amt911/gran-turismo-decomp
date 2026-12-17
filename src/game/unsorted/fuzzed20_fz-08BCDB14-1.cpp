// New batch, main session 40: functions nothing in `src/` defines or registers yet, written from `tools.disasm` by hand as
// structured C. No names: none of them has evidence; the comments describe only access shapes.
//
// Not written, still recompiled: 0x08867268 (global state at 0x08CE2E00 / 0x08CE2E0C / 0x08CFFAAC, a heap struct built on the
// stack and handed to 0x08AFD0EC with six float arguments, and two alternate entrances into the same block), 0x08A2BDF0 (a
// variable-length stack allocation, `subu $sp, $sp, $ins(4 * (n - 1) + 0x22)`, so its frame is not a constant and its loop
// walks the VLA), 0x089B1874 (a std::vector merge/sort sequence over three iterators, whose every step is a small helper).
//
// Conventions as in hot_batch_100: `call_set` writes the argument registers the original sets before a `jal` (a0-a3, t0-t3),
// `call_keep` leaves v0 / v1 / f0 as the callee does, `call_virtual` sets v1 = vtable and v0 = the slot's function like the
// compiler does before a `jalr`. The callee-saved registers are never written (the originals save and restore them), so there
// is no SavedRegs; the frames the callees read or write are reproduced with `GuestFrame` at the original's offsets, and the
// dead stack below the caller's sp is not. The delay slot of a `jal` / `jalr` runs BEFORE the call, and the delay slot of a
// `bnel` / `beql` only when the branch is taken.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_40_f20 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The argument registers set like the original sets them before the jal; the ones it leaves alone keep the caller's value.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A virtual call: v1 = the object's vtable, v0 = the slot's function, then jalr v0 (a callee that never writes v0 hands the
// function's address on, so both registers are set like the original sets them).
inline u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_set(rt, ctx, function, arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }
inline void copy_words(Runtime &rt, u32 destination, u32 source, u32 count) {
    for (u32 index = 0u; index < count; ++index) put(rt, destination + 4u * index, word(rt, source + 4u * index));
}

// --- 0x08BC2B1C, 0x08BCD250, 0x08BCDB14: one destructor body, three instances (the three disassemblies are identical apart
// from their own branch targets). v0 = the tail-called 0x08B64654's answer. ---

// A strong/weak reference release as the originals issue it with ll/sc: the strong count at +4 goes down by one, and only when
// it reached zero does the object tear down through its virtual slots +8 and +0xC (the second one guarded by the weak count
// at +8). Single-threaded here, so the atomic pair is a load, a subtract and a store.
void release_refcounted(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    const u32 strong = word(rt, object + 4u);
    put(rt, object + 4u, strong - 1u);
    if (strong != 1u) return;
    call_virtual(rt, ctx, object, 8u, {object});
    const u32 weak = word(rt, object + 8u);
    put(rt, object + 8u, weak - 1u);
    if (weak == 1u) call_virtual(rt, ctx, object, 0xCu, {object});
}

void destroy_then_delete(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC4310u);
    u32 inner = word(rt, self + 4u);
    call_set(rt, ctx, 0x08B34888u, {inner});
    if (word(rt, inner + 0x2Cu) != 0u && byte_u(rt, inner + 0x30u) == 0u) {
        put8(rt, inner + 0x30u, 1u);
        call_set(rt, ctx, 0x08B34B2Cu, {inner});
        put8(rt, inner + 0x30u, 0u);
    }
    call_set(rt, ctx, 0x08B34B24u, {inner});
    call_set(rt, ctx, 0x08BBC0A0u, {self + 0x540u});
    release_refcounted(rt, ctx, word(rt, self + 0x53Cu));
    const u32 owned = word(rt, self + 0x52Cu);
    if (owned != 0u) {
        call_virtual(rt, ctx, owned, 0u, {owned, word(rt, self + 0x528u)});
        put(rt, self + 0x52Cu, 0u);
        put(rt, self + 0x528u, 0u);
    }
    put(rt, self + 0x74u, 0x08CC4320u);
    put(rt, self + 0x70u, 0x08CD7118u);
    put(rt, self + 0x6Cu, 0x08CC4338u);
    put(rt, self + 0x3Cu, 0x08CC4358u);
    release_refcounted(rt, ctx, word(rt, self + 0x38u));
    release_refcounted(rt, ctx, word(rt, self + 0x2Cu));
    release_refcounted(rt, ctx, word(rt, self + 0x1Cu));
    release_refcounted(rt, ctx, word(rt, self + 0x14u));
    release_refcounted(rt, ctx, word(rt, self + 0x0Cu));
    release_refcounted(rt, ctx, word(rt, self + 0x04u));
    inner = word(rt, self + 4u);
    call_set(rt, ctx, 0x08B34888u, {inner});
    if (word(rt, inner + 0x2Cu) == 0u) {
        call_set(rt, ctx, 0x08B34B24u, {inner});
        const u32 owner = word(rt, inner + 0x38u);
        if (owner != 0u) {
            call_virtual(rt, ctx, owner, 0u, {owner, word(rt, inner + 0x34u)});
            put(rt, inner + 0x38u, 0u);
            put(rt, inner + 0x34u, 0u);
        }
        call_set(rt, ctx, 0x08B28BE0u, {inner});
        call_set(rt, ctx, 0x08B64654u, {inner});
    } else {
        put(rt, inner + 0x2Cu, word(rt, inner + 0x2Cu) - 1u);
        u32 first = 0u;
        u32 second = 0u;
        if (word(rt, inner + 0x2Cu) == 0u) {
            const u32 pair = word(rt, inner + 0x34u);
            if (pair != 0u) {
                second = word(rt, inner + 0x38u);
                first = pair;
                put(rt, inner + 0x34u, 0u);
                put(rt, inner + 0x38u, 0u);
            }
            if (byte_u(rt, inner + 0x30u) != 0u) call_set(rt, ctx, 0x08B34C1Cu, {inner});
        }
        call_set(rt, ctx, 0x08B34B24u, {inner});
        if (first != 0u) call_virtual(rt, ctx, first, 8u, {first});
        if (second != 0u) call_virtual(rt, ctx, second, 0u, {second, first});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

void destroy_then_delete_db14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    // The prologue's stores of s1 / ra / s3 / s2 / s0 (the callee-saved registers are not changed here, so nothing to give back).
    put(rt, frame.at(4u), ctx.gpr[17]);
    put(rt, frame.at(0x10u), ctx.gpr[31]);
    put(rt, frame.at(0xCu), ctx.gpr[19]);
    put(rt, frame.at(8u), ctx.gpr[18]);
    put(rt, frame.at(0u), ctx.gpr[16]);
    put(rt, self, 0x08CC4310u);
    u32 inner = word(rt, self + 4u);
    call_set(rt, ctx, 0x08B34888u, {inner});
    if (word(rt, inner + 0x2Cu) != 0u && byte_u(rt, inner + 0x30u) == 0u) {
        put8(rt, inner + 0x30u, 1u);
        call_set(rt, ctx, 0x08B34B2Cu, {inner});
        put8(rt, inner + 0x30u, 0u);
    }
    call_set(rt, ctx, 0x08B34B24u, {inner});
    call_set(rt, ctx, 0x08BBC0A0u, {self + 0x540u});
    release_refcounted(rt, ctx, word(rt, self + 0x53Cu));
    const u32 owned = word(rt, self + 0x52Cu);
    if (owned != 0u) {
        call_virtual(rt, ctx, owned, 0u, {owned, word(rt, self + 0x528u)});
        put(rt, self + 0x52Cu, 0u);
        put(rt, self + 0x528u, 0u);
    }
    put(rt, self + 0x74u, 0x08CC4320u);
    put(rt, self + 0x70u, 0x08CD7118u);
    put(rt, self + 0x6Cu, 0x08CC4338u);
    put(rt, self + 0x3Cu, 0x08CC4358u);
    release_refcounted(rt, ctx, word(rt, self + 0x38u));
    release_refcounted(rt, ctx, word(rt, self + 0x2Cu));
    release_refcounted(rt, ctx, word(rt, self + 0x1Cu));
    release_refcounted(rt, ctx, word(rt, self + 0x14u));
    release_refcounted(rt, ctx, word(rt, self + 0x0Cu));
    // (the object at +4 is only loaded again below, not released)
    inner = word(rt, self + 4u);
    call_set(rt, ctx, 0x08B34888u, {inner});
    if (word(rt, inner + 0x2Cu) == 0u) {
        call_set(rt, ctx, 0x08B34B24u, {inner});
        const u32 owner = word(rt, inner + 0x38u);
        if (owner != 0u) {
            call_virtual(rt, ctx, owner, 0u, {owner, word(rt, inner + 0x34u)});
            put(rt, inner + 0x38u, 0u);
            put(rt, inner + 0x34u, 0u);
        }
        call_set(rt, ctx, 0x08B28BE0u, {inner});
        call_set(rt, ctx, 0x08B64654u, {inner});
    } else {
        put(rt, inner + 0x2Cu, word(rt, inner + 0x2Cu) - 1u);
        u32 first = 0u;
        u32 second = 0u;
        if (word(rt, inner + 0x2Cu) == 0u) {
            const u32 pair = word(rt, inner + 0x34u);
            if (pair != 0u) {
                second = word(rt, inner + 0x38u);
                first = pair;
                put(rt, inner + 0x34u, 0u);
                put(rt, inner + 0x38u, 0u);
            }
            if (byte_u(rt, inner + 0x30u) != 0u) call_set(rt, ctx, 0x08B34C1Cu, {inner});
        }
        call_set(rt, ctx, 0x08B34B24u, {inner});
        if (first != 0u) call_virtual(rt, ctx, first, 8u, {first});
        if (second != 0u) call_virtual(rt, ctx, second, 0u, {second, first});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

void func_08BCDB14(Runtime &rt, AllegrexContext &ctx) { destroy_then_delete_db14(rt, ctx); }

// --- 0x0884B478 (a0 = a string destination, a1 = an object, a2 = a count, a3 = an argument handed to 0x08A98674 / 0x08847008)
// ---
// Count > 0: 0x08A98674(sp + 0x20, a3) builds a holder; six virtual getters (slots +0, +4, +8, +0xC, +0x10, +0x14 of the
// object's field +0x14) are read (each null one reported through 0x08A5BB7C(0x08C9CB80) and then dereferenced anyway, as the
// original), 0x08847008(sp + 0x1C, a1) / 0x08846E50 turn a1 into a handle, and the six values are handed to the setters
// 0x088D4E68 / 0x088D4EE4 / 0x088D4F48 (index 0 for the first three, 1 for the last three). Both holders are released.
// Count <= 0: the handle comes from 0x08847008(sp + 0x18, a1) / 0x08846E50, the six values from 0x088D4E4C / 0x088D4EC8 /
// 0x088D4F2C (index 0, then 1), 0x08A98C1C(sp + 0x20, 6) builds the entry table, and the six strings of its field +0x14 are
// assigned from the temporaries at sp + 0x14 down to sp (a destination equal to its temporary is skipped), each converted by
// 0x08A85B1C and released by 0x08A5B9EC; a0 then receives the table's own string.

// --- 0x08B02938 (a0 = a container of 0xF0-byte elements, a1 = the element to copy in; v0 = the element handled, or 0) ---
// The halfword at +0xC is the selector. -1 appends: the element goes to the end pointer at +4 when it differs from the limit at
// +8 (a null end stores the literal size 0xF0 as the new end, as the original does), otherwise 0x08C48488(container, end,
// value) grows the vector. Any other value copies the element into the slot at *(*(container + 0x14)) + selector * 0xF0 (a
// negative selector leaves the slot at 0 and 0x08C48120(container + 0x0C, sp + 0x14) is given a zero slot; the two words it
// reads from sp + 0x44 and sp + 0x34 are stack garbage the original copies in, reproduced from the same offsets). The shared
// end stores the old selector at element + 0xE8, computes the element's index (the `>> 4` times 0xEEEEEEEF, 15's inverse
// modulo 2^32, that the asm's `mult`/`mflo` performs), writes it through the halfwords at container + 0x1C / + 0x1E and bumps
// the count at +0x20, and when bit 7 of the value's +0xE2 is clear pushes the index into the 2-byte vector at +0x2C
// (0x08C47EA4 grows it; a null end stores 2 as the new end without the store).

// --- 0x08837DB0 (a0 = an object, a1 = a holder, a2 = a parameter): a0's virtual slot +0x10 answers an object whose field +4
// holds a container of 0x10-byte elements; for each element, the halfword at its +0 is converted to a string (0x08A85B1C) and
// handed to the holder's virtual slot 0x9C (slot(sp + 0x2C, holder, the string), the string then released by 0x08A5B9EC), and
// the holder's answer at *(sp + 0x2C) is converted per 0x1C-byte sub-element of the element's +4 range: 0x088374A8 of the
// sub-element's word +0 goes through 0x08B85EB8 / 0x08A6D2D4 and the holder's slot 0x9C writes a holder at sp + 0x30, whose
// slot 0x3C supplies the bytes stored at +0 of the 2-byte entries of the sub-element's +4 and +0x10 ranges (the second pass
// converts the constant 0x08C9BB38 into a second string at sp + 4, the third 0x08C9BB40 into one at sp + 3). The three
// conversion temporaries (sp + 0x20, sp + 0x18, sp + 0xC) are released through 0x08B60804 / 0x08B8542C unless their buffer is
// 0x08D74FD0, and the holders (sp + 0x2C, sp + 0x38, sp + 0x34) through 0x08A5B9EC. The strided cursors live in C++ locals:
// the stack words at sp + 0x40 / 0x44 / 0x48 / 0x4C hold only this function's own cursors, which no callee sees.
void release_conversion(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 flag_offset) {
    const u32 buffer = word(rt, slot);
    if (buffer - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {buffer - 0xCu, slot + flag_offset});
}

// The holder's virtual slot 0x9C (a0 = out, a1 = the holder, a2 = the string).
u32 call_holder_slot(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 out, u32 first, u32 second) {
    const u32 table = word(rt, holder);
    const u32 slot = word(rt, table + 0x9Cu);
    ctx.gpr[3] = table;
    ctx.gpr[2] = slot;
    return call_set(rt, ctx, slot, {out, first, second});
}


// --- 0x08838380 (a0 = an object, a1 = a query object, a2 = a query argument; v0 = a0) ---
// a1's virtual slot 0x14 answers an object (a0 = a1, a1 = a2) whose field +4 is a container of 0x10-byte elements; a0 is first
// passed to 0x08A813F4. Per element: 0x08A813F4(sp + 0x34), then per 0x1C-byte sub-element 0x08A813F4(sp + 0x38) and
// (sp + 0x3C), the holder at sp + 0x38 reports through 0x08A5BB7C(0x08C9BB48) when null and its virtual slot 0xA0 is called as
// (holder, string, out): 0x08B85EB8 / 0x08A6D2D4 build a string from the constant 0x08C9BB38 (out sp + 0x3C), then for each
// 2-byte entry of the sub-element's +4 range the bytes at +1 and +0 become two strings handed to the same slot (out sp + 0x24,
// the second string's temporary), released by 0x08A5B9EC; then the same with the constant 0x08C9BB40 (out sp + 0x3C) over the
// +0x10 range (temporaries sp + 0x18 and sp + 0x14); then the sub-element's word +0 through 0x088374A8, whose answer becomes
// the string (out sp + 0x38) of the holder at sp + 0x34. Each conversion temporary (sp + 0x2C, sp + 0x1C, sp + 0xC) is released
// through 0x08B60804 / 0x08B8542C unless its buffer is 0x08D74FD0. The element's own halfword ends up as a string handed to the
// slot 0xA0 of the holder at *a0, out sp + 0x34, both then released by 0x08A5B9EC.
u32 call_holder_out(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 string, u32 out) {
    const u32 table = word(rt, holder);
    const u32 slot = word(rt, table + 0xA0u);
    ctx.gpr[3] = table;
    ctx.gpr[2] = slot;
    return call_set(rt, ctx, slot, {holder, string, out});
}
void report_null_holder(Runtime &rt, AllegrexContext &ctx) { call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BB48u}); }
// An operand of the two 0xA0 slot calls whose string is two bytes of a 2-byte entry.
void convert_entry_pair(Runtime &rt, AllegrexContext &ctx, u32 entry, u32 holder, u32 first_slot, u32 second_slot,
                        u32 out) {
    const u32 high = byte_u(rt, entry + 1u);
    const u32 low = byte_u(rt, entry);
    if (holder == 0u) report_null_holder(rt, ctx);
    const u32 table = word(rt, holder);
    const u32 slot = word(rt, table + 0xA0u);
    ctx.gpr[3] = table;
    ctx.gpr[2] = slot;
    call_set(rt, ctx, 0x08A85B1Cu, {first_slot, high});
    call_set(rt, ctx, 0x08A85B1Cu, {second_slot, low});
    call_set(rt, ctx, slot, {holder, first_slot, out});
    call_set(rt, ctx, 0x08A5B9ECu, {second_slot});
    call_set(rt, ctx, 0x08A5B9ECu, {first_slot});
}


} // namespace
} // namespace new_batch_main_40_f20
} // namespace gt::game

#define NEW40(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_40_f20::name, gt::ReturnKind::kind)
NEW40(0x08BCDB14u, func_08BCDB14, Word);
