// Main-session batch 21: emitted functions of 124-133 instructions, written by hand as structured C from
// `tools.disasm` (drafts — Claude runs the gate). No name has evidence, so they keep the recompiler's
// func_XXXXXXXX names. Every exit path leaves v0 as the asm does: a call's result where the asm ends with a
// call, the loaded word where it loads one before returning, and 0 on an early return through a beqz of a 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_21 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
          std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (or whatever the caller
// left in v0), and a callee that never writes v0 returns that.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 v0, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = v0;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }
// Arithmetic shift right, as `sra`.
s32 sar(s32 value, unsigned bits) { return static_cast<s32>(value >> bits); }

// The callee-saved registers (s0-s7, fp) the original saves in its prologue and restores before returning.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegs(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// --- 0x089A71C8 ---
// a0 = object, a1 = a context. Takes the lock 0x08CF4994, then for six fields of a0 (0x20, 0x24, 0x28, 0x2C, 0x30,
// 0x34) builds a temporary string from a name constant, formats it over the field and destroys it; the two
// pointer fields 0x20/0x24 are released through their vtable (+0x1B8). 0x089A717C may answer null: then nothing
// happens at all (v0 = 0). v0 = 0x08B3457C's result (the unlock) on the main path.
void log_field(Runtime &rt, AllegrexContext &ctx, u32 writer, u32 object, u32 offset, u32 name, u32 temp) {
    call(rt, ctx, 0x08A69B3Cu, {temp, name});
    call(rt, ctx, 0x08A7BFD0u, {writer, object + offset, temp});
    call(rt, ctx, 0x08A69D68u, {temp});
}
void release_member(Runtime &rt, AllegrexContext &ctx, u32 member) {
    const u32 vtable = word(rt, member);
    call_virtual(rt, ctx, vtable, word(rt, vtable + 0x1B8u), {member});
}
// --- 0x08B01B2C ---
// --- 0x08B01D1C ---
// a0 = a pointer to the container, a1 = where the result goes, a2..a3, t0..t3 and four stack words (sp+0x40,
// 0x44, 0x48, 0x4C) complete the element description. Looks the element up or inserts it, then stamps the new
// element (its index in the half at +4 of the container's base, the three structs' first three words at
// +0x00/+0x0C and +0x18/+0x20). v0 = the element, or 0 when it could not be made.

// --- 0x08B987B8, 0x08B99ED0, 0x08BAFF8C ---
// A destructor shape (a0 = object): stores the vtable at *object and releases four reference-counted members
// (0x28, 0x20, 0x14, 0x0C, in that order). A member's count at +4 drops; when it was the last one the member's
// vtable +8 runs, its count at +8 drops and at zero the vtable +0xC runs. For the fourth member that +0xC call is
// the function's tail call instead (the frame is popped first). v0 = the vtable word when nothing was released,
// 1 when a count was not the last one, otherwise the last call's result.
u32 decrement_refcount(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}
void destroy_reference_members(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 object = ctx.gpr[4];
    u32 v0 = vtable;
    bool tail = false;
    u32 tail_target = 0u;
    u32 tail_v0 = 0u;
    u32 tail_argument = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        put(rt, object, vtable);
        const u32 offsets[4] = {0x28u, 0x20u, 0x14u, 0x0Cu};
        for (unsigned i = 0; i < 4u; ++i) {
            const u32 member = word(rt, object + offsets[i]);
            if (member == 0u) continue;
            if (decrement_refcount(rt, member + 4u) != 1u) {
                v0 = 1u;
                continue;
            }
            v0 = call_virtual(rt, ctx, word(rt, member), word(rt, word(rt, member) + 8u), {member});
            if (decrement_refcount(rt, member + 8u) != 1u) {
                v0 = 1u;
                continue;
            }
            tail_v0 = word(rt, member);
            const u32 target = word(rt, tail_v0 + 0xCu);
            if (i != 3u) {
                v0 = call_virtual(rt, ctx, tail_v0, target, {member});
                continue;
            }
            tail = true;
            tail_target = target;
            tail_argument = member;
        }
    }
    if (tail) {
        ctx.gpr[2] = tail_v0;
        tail_call(ctx, tail_target, {tail_argument});
        return;
    }
    ctx.gpr[2] = v0;
}
// --- 0x08C2EF40 ---
// a0 = begin, a1 = end, a2 = depth limit, a3 = comparator object. A quicksort over 4-byte elements: fewer than 17
// elements returns the count, the depth limit hands the range to 0x08C2EDC4, otherwise a pivot is chosen through
// 0x08C2E994 and the right part recurses while the left one stays in the loop. The element before the pivot is
// picked by 08B35FD8-free comparisons the comparator object's vtable +8 answers (0 when equal).
u32 compare_elements(Runtime &rt, AllegrexContext &ctx, u32 object, u32 left, u32 right) {
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + 8u);
    return call_virtual(rt, ctx, target, target, {object, left, right});
}
// --- 0x08C70A50 ---
// --- 0x089C9F24 ---

// --- 0x08AF5D60 ---
// a0 = owner (word at +0x9C is the table), a1 = index, a2 = first 4-float destination, a3 = second 3-float
// destination, t0/t1 = two tables. Reads the 0x20-byte entry at table + index*0x80 (+0x1C is a flag): the flag
// clear copies the entry's two vectors and runs 0x08B4BAA8 / 0x08B4AA34 / 0x08B4B858, otherwise copies them
// directly; then 0x08C3FBBC and 0x08C3FB94 publish the two pointers, and the halves at +8 (with the same two
// vectors) and +6 (the results) recurse into this function itself.

// --- 0x08B98B8C, 0x08B98D98, 0x08BA6C60, 0x08BA6E6C ---
// a0 = object: stores `first_vtable` at *object, releases the handler at +8 through `release` (a1 = 0 for two of
// them), stores 0x08CC2F78 and releases the four reference-counted members (0x28, 0x20, 0x14, 0x0C). With
// `member_tail` the fourth member's vtable +0xC call is the function's tail call; otherwise the four are plain calls
// and the function ends with a tail call to 0x08B64654 with the object.
void destroy_object(Runtime &rt, AllegrexContext &ctx, u32 first_vtable, u32 release, bool clear_argument, bool member_tail) {
    const u32 self = ctx.gpr[4];
    u32 tail_target = 0u;
    u32 tail_v0 = 0u;
    u32 tail_argument = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        put(rt, self, first_vtable);
        const u32 handler = word(rt, self + 0x8u);
        if (handler != 0u) {
            if (clear_argument) call(rt, ctx, release, {handler, 0u});
            else call(rt, ctx, release, {handler});
        }
        put(rt, self, 0x08CC2F78u);
        const u32 offsets[4] = {0x28u, 0x20u, 0x14u, 0x0Cu};
        for (unsigned i = 0; i < 4u; ++i) {
            const u32 member = word(rt, self + offsets[i]);
            if (member == 0u) continue;
            if (decrement_refcount(rt, member + 4u) != 1u) continue;
            call_virtual(rt, ctx, word(rt, member), word(rt, word(rt, member) + 8u), {member});
            if (decrement_refcount(rt, member + 8u) != 1u) continue;
            const u32 table = word(rt, member);
            if (member_tail && i == 3u) {
                tail_target = word(rt, table + 0xCu);
                tail_v0 = table;
                tail_argument = member;
                break;
            }
            call_virtual(rt, ctx, table, word(rt, table + 0xCu), {member});
        }
    }
    if (tail_target != 0u) {
        ctx.gpr[2] = tail_v0;
        tail_call(ctx, tail_target, {tail_argument});
    } else if (!member_tail) {
        tail_call(ctx, 0x08B64654u, {self});
    }
}
// --- 0x089F3D20, 0x089F3F30 ---
// a0 = object: stores the two vtables (at +0 and +0x38), destroys the eight temporaries at +0x24C..+0x268 through
// 0x08A5B9EC, then releases the eight holders at +0x22C..+0x248 (each skipped when it is the empty holder
// 0x08D74FD0, and freed through 0x08B8542C only when 0x08B60804 does not take it), and finally runs 0x089E2430.
// v0 = 0x089E2430's result.
void destroy_object_with_members(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CC8288u);
    put(rt, self + 0x38u, 0x08CC84C4u);
    for (u32 offset = 0x268u; offset >= 0x24Cu; offset -= 4u) call(rt, ctx, 0x08A5B9ECu, {self + offset});
    const u32 offsets[8] = {0x248u, 0x244u, 0x240u, 0x23Cu, 0x238u, 0x234u, 0x230u, 0x22Cu};
    for (unsigned i = 0; i < 8u; ++i) {
        const u32 value = word(rt, self + offsets[i]);
        const u32 object = value - 0xCu;
        if (object == 0x08D74FD0u) continue;
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {value - 0x4u, 0xFFFFFFFFu})) > 0) continue;
        call(rt, ctx, 0x08B8542Cu, {object, frame.at(7u - i)});
    }
    ctx.gpr[2] = call(rt, ctx, 0x089E2430u, {self});
}
// --- 0x088CFEB0 ---
// a0 = object, a1 = a source object: reads the vectors at sp+0x28/+0 through 0x088FAB84 / 0x088FAC80, takes the
// heading from 0x088D390C into +0x148/+0x14C, asks the object's +0x14C holder for the +0x150 value (its virtual
// +0x1C), then stores the path distance through 0x088D2DE0 at +0x140 (as a magnitude) and +0x144, the height
// difference through 0x088FB100 at +0x154 (floored at 0) and the source's +0xC at +0x158.
// v0 = 0x088FB100's result.

// --- 0x088E4168 ---
// a0 = object, a1 = a 0x200-byte area: asks the object's virtual +0x44 to fill sp+0 (five bytes become parameters
// 0x34..0x38 through 0x088EF438), clears the area (0x08B36018) and, when virtual +0x48 answers a positive count,
// formats each 0x10-byte record's three words at +0, +0x100 and +0x200 (0x08B35F60 gives each length, 0x08B37640
// appends through 0x08CA0AB8), terminates the three strings and hands them over as 0x2B/0x2C/0x2D through
// 0x088EF430. v0 = the last call's result.

} // namespace
} // namespace new_batch_main_21
} // namespace gt::game

#define MAIN21(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_21::name, gt::ReturnKind::kind)

// ---- second slice: fifteen more functions of the batch list (drafted in a parallel pass) ----
// // Main-session batch 21b: fifteen emitted functions written by hand as structured C from `tools.disasm` (drafts —
// // the main session runs the gate). No name has evidence, so they keep the recompiler's func_XXXXXXXX names. Every
// // exit path leaves v0 as the asm does: a call's result where the asm ends with a call, the word it loads before
// // returning, the constant it leaves in v0, and the leftover of the last call where the asm never writes v0 (those
// // register themselves as Void). ReturnKind::Float is used where the result leaves in $f0.
// #include "decomp_registry.hpp"
// #include "gt/game/hot_common.hpp"
// #include "guest_call.hpp"
// 
// #include <cstdint>
// #include <initializer_list>
namespace gt::game {
namespace new_batch_main_21b {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
          std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The $f0 a `callf` leaves, for the callees whose answer is a float.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats = {}) {
    callf(rt, ctx, target, arguments, floats);
    return ctx.fpr[0];
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (or whatever the caller
// left in v0), and a callee that never writes v0 returns that.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 v0, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = v0;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }
// The compiler's word-at-a-time struct copy loops (4 bytes each, `bytes` a multiple of 4).
void copy_words(Runtime &rt, u32 dst, u32 src, u32 bytes) {
    for (u32 i = 0; i < bytes; i += 4u) put(rt, dst + i, word(rt, src + i));
}
// Arithmetic shift right, as `sra`.
s32 sar(s32 value, unsigned bits) { return static_cast<s32>(value >> bits); }
// `mult` + `mflo`: the low 32 bits of the signed product.
u32 mult_low(s32 a, s32 b) { return static_cast<u32>(static_cast<std::int64_t>(a) * static_cast<std::int64_t>(b)); }
// `%hi` of an address as a `lui`/`addiu` pair builds it: what the pair's `lui` leaves in the register when the
// `addiu` carries the signed `%lo`. The compiler reuses one such register for several addresses of the same 64 KiB
// page, and a branch that jumps over an `addiu` leaves the `lui` half in it.
constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
// `size` bits of `value` starting at `offset`, as the `ext` instruction takes them.
constexpr u32 extract_bits(u32 value, unsigned offset, unsigned size) {
    return (value >> offset) & ((1u << size) - 1u);
}
// The sign-extension of a value's low byte, as `seb` (no load, unlike `signed_byte`).
s32 signed_of_byte(u32 value) { return static_cast<std::int8_t>(value & 0xFFu); }

// An object's float through its vtable slot 0x54, after asserting the pointer (0x08CA9594's message).
float component(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA9594u});
    const u32 target = word(rt, word(rt, object) + 0x54u);
    call_virtual(rt, ctx, target, target, {object});
    return ctx.fpr[0];
}

// The callee-saved registers (s0-s7, fp) the original saves in its prologue and restores before returning.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegs(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// --- 0x08BDF848 ---

// --- 0x08C7125C ---
// a0 = object, a1 unused by the body, a2 and a3 = two more arguments for the virtual call: builds a temporary at
// sp+0x20 (08C70314) and, through vtable slot 0x14 (slot 0x18 when the sub-object's flag word masked with 0x4A is
// 0x40 or 8) of the holder at sub+0x80, hands the holder the temporary, the sub-object, its selector byte and a2/a3.
// A non-zero low byte of the answer's v1 sets bit 0 of the sub-object's +0x14 (08C54CFC). The tail clears the
// +0x2000 flag path through 08B62318. v0 = a0.

// --- 0x08A3C930 ---
// a0 and a1 unused by the body, a2 = 1, 2 or 3 (which of a3's three objects take part), a3 = three object pointers:
// builds a temporary at sp+0xC (08A3A9D0) and takes the code from 08A3A318 (kind 1, with 08A3A320's float) or from
// the slot 0x30 code of a3+4 masked to a byte (kinds 2 and 3, kind 3 also reading the slot 0x54 float of a3+8), then
// calls 08A3A520 with the temporary's object, the word at sp+8 and that code. Two reference-counted temporaries
// (sp+4, sp+8) are released and the temporary destroyed; v0 is never written.

// --- 0x08ACFAF0, 0x08ACFCF8 ---

// --- 0x08C454D0 ---
// No arguments: the guard chain of one group of static objects. Each guard byte (0x08D74F78, 0x08D74F98,
// 0x08D74FA8, 0x08D74FC8, 0x08D74FA0, 0x08D74F90, 0x08D74F70) is checked, 08B6441C acquires it, the object at
// 0x08D7729C / 0x08D772AC / 0x08D772D8 / 0x08D77300 gets its +0/+4/+8 words and 08B64494 releases the guard, and the
// objects are linked into their parents' +4 words. v0 = 0x08D77300.
void guard_fa0(Runtime &rt, AllegrexContext &ctx, u32 guard_argument) {
    if (rt.memory().load8(0x08D74FA0u) == 0u && call(rt, ctx, 0x08B6441Cu, {guard_argument}) != 0u) {
        put(rt, 0x08D772B4u, 0x08CD7988u);
        put(rt, 0x08D772B0u, 0x08D772B8u);
        put(rt, 0x08D772ACu, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D74FA0u});
    }
    put(rt, 0x08D772E4u, 0x08D772ACu);
    call(rt, ctx, 0x08B64494u, {0x08D74F98u});
}
void guard_f90(Runtime &rt, AllegrexContext &ctx, u32 guard_argument) {
    if (rt.memory().load8(0x08D74F90u) == 0u && call(rt, ctx, 0x08B6441Cu, {guard_argument}) != 0u) {
        put(rt, 0x08D772E0u, 0x08CD7994u);
        put(rt, 0x08D772DCu, 0x08D772E4u);
        put(rt, 0x08D772D8u, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D74F90u});
    }
}
void guard_f70(Runtime &rt, AllegrexContext &ctx, u32 guard_argument) {
    if (rt.memory().load8(0x08D74F70u) == 0u && call(rt, ctx, 0x08B6441Cu, {guard_argument}) != 0u) {
        put(rt, 0x08D77308u, 0x08CD799Cu);
        put(rt, 0x08D77304u, 0x08D7730Cu);
        put(rt, 0x08D77300u, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D74F70u});
    }
    ctx.gpr[2] = 0x08D77300u;
}
// --- 0x08C4D2E4 ---
} // namespace
} // namespace new_batch_main_21b
} // namespace gt::game

#define MAIN21B(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_21b::name, gt::ReturnKind::kind)
