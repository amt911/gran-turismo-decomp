// Hot batch 205: forty-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_205 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;
// A `jal` with a0.. loaded from `arguments` first (the registers the original sets before it); v0 / v1 / f0 as the callee left them.
u32 call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// A `lw v0, slot(vtable); jalr v0` call: v0 holds the target when the callee starts.
u32 call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = target;
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// Two bound member calls in a row (a1 holds both: function +0x14 / adjustment +0x18, function +0x1C / adjustment +0x20; an odd
// adjustment marks a virtual one): the first is called on a2 (+ the adjustment), the second on its result (+ its adjustment)
// with a0 as the argument. Answers a0.
void call_bound_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 bound = ctx.gpr[5];
    const u32 base = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 first_adjust = word(rt, bound + 0x18u);
    const u32 first_this = base + sra(first_adjust, 1);
    const u32 first_function = word(rt, bound + 0x14u);
    u32 first_target = first_function;
    if ((first_adjust & 1u) != 0u) first_target = word(rt, word(rt, first_this) + first_function);
    const u32 result = call_virtual(rt, ctx, first_target, {first_this, first_function});
    const u32 second_adjust = word(rt, bound + 0x20u);
    const u32 second_this = result + sra(second_adjust, 1);
    u32 second_target = word(rt, bound + 0x1Cu);
    if ((second_adjust & 1u) != 0u) second_target = word(rt, word(rt, second_this) + second_target);
    call_virtual(rt, ctx, second_target, {self, second_this});
    ctx.gpr[2] = self;
}
// Descent of a binary tree (header at a0 + 4, root at +8, children at +0xC (smaller) and +8, key string at +0x10 whose length is the
// word before its data) for the lowest node whose key is not below the string a1 points at (compared by 0x08B36170 over the
// shorter length, then by length); the header when none.
void lower_bound_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 tree = ctx.gpr[4];
    const u32 key_ref = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    u32 node = word(rt, tree + 8u);
    u32 result = tree + 4u;
    if (node != 0u) {
        const u32 key = word(rt, key_ref);
        do {
            const u32 text = word(rt, node + 0x10u);
            const u32 length = word(rt, text - 0xCu);
            const u32 key_length = word(rt, key - 0xCu);
            const u32 shorter = key_length < length ? key_length : length;
            s32 order = static_cast<s32>(length - key_length);
            const u32 compared = call_args(rt, ctx, 0x08B36170u, {text, key, shorter});
            if (compared != 0u) order = static_cast<s32>(compared);
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                result = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    ctx.gpr[2] = result;
}
// A function-local static object: once the guard byte at `guard` is clear and its acquire (0x08B6441C) succeeds, the object at
// `slot` is constructed (`construct` with the type text and `size`), gets the vtable `vtable` and 4 at +0x10, and 0x08B9D88C
// registers it; the guard is then released by a tail call to 0x08B64494 (a0 = guard) that leaves v0 as the last call put it.
void init_static_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 guard, u32 slot, u32 text, u32 size,
                        u32 construct, u32 vtable) {
    bool release = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08D70000u;
        ctx.gpr[3] = sext(rt.memory().load8(guard), 8);
        ctx.gpr[4] = guard;
        if (ctx.gpr[3] == 0u) {
            call_here(rt, ctx, 0x08B6441Cu);
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[5] = text;
                ctx.gpr[4] = slot;
                ctx.gpr[6] = size;
                // (the original tests slot != 0 here; the slot is a fixed address.)
                call_here(rt, ctx, construct);
                ctx.gpr[2] = vtable;
                ctx.gpr[3] = 4u;
                put(rt, slot + 0x10u, 4u);
                put(rt, slot, vtable);
                call_here(rt, ctx, 0x08B9D88Cu);
                ctx.gpr[4] = guard;
                release = true;
            }
        }
    }
    if (release) jump(ctx, 0x08B64494u);
}

// With a count (a2) > 0: 0x088297A8 fills a scratch handle in the frame and 0x088294D0 turns the object it names into a value (a null
// handle is reported by 0x08A5BB7C with 0x08C9A2F8); the scratch is released (0x08A5B9EC); the virtual `slot` of the object at *a3
// (null reported with 0x08C9A2B4) answers an argument, and `target` is called with (value, argument).
void lookup_then_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 target) {
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = frame.at(0u);
    if (count <= 0) return;
    call_here(rt, ctx, 0x088297A8u);
    const u32 handle = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08C9A2F8u;
    if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 value = call_args(rt, ctx, 0x088294D0u, {handle});
    call_args(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    const u32 object = word(rt, list);
    ctx.gpr[4] = 0x08C9A2B4u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 argument = call_virtual(rt, ctx, word(rt, word(rt, object) + slot), {object});
    call_args(rt, ctx, target, {value, argument});
}
// Whether the key code a1 is one of a small set; the set depends on the flag at +0x120 of a0. Parameters are the codes the original
// compares with (`first`..`second` / `base` for the flagged set, `third`..`last` for the other).
void key_code_in_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first, u32 second, u32 base, u32 third, u32 fourth,
                     u32 fifth, u32 last) {
    const u32 code = ctx.gpr[5];
    bool inside = false;
    if (word(rt, ctx.gpr[4] + 0x120u) != 0u) {
        if (code == first) inside = true;
        else if (static_cast<s32>(first) < static_cast<s32>(code)) inside = code == second;
        else inside = code - base < 2u;
    } else {
        if (code == third) inside = true;
        else if (static_cast<s32>(third) < static_cast<s32>(code)) inside = code == fourth || code == fifth;
        else inside = code == last;
    }
    ctx.gpr[2] = inside ? 1u : 0u;
}
// Calls the null-pointer reporter (0x08A5BB7C) with `text` when `pointer` is null.
void report_if_null(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 pointer, u32 text) {
    ctx.gpr[4] = text;
    if (pointer == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Shared body of 0x088288DC, 0x0882897C and 0x08828A1C (frame 0x30). 0x088248E4 fills the slot at sp+4 with a record pointer;
// a null record first calls 0x08A5BB7C with the static 0x08C99B4C. The record's +0x14 word is the name, and the slot is destroyed
// with 0x08A5B9EC. When a2 is not positive: `make_target` on the name gives a value, `store_target` stores it with the slot at sp+0,
// the object in a0 is released with 0x08A5BAD8 when it is not that slot, and sp+0 is destroyed with 0x08A5B9EC.
void slot_record_store(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 make_target, u32 store_target) {
    const u32 object = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(4u);
    const u32 result_slot = frame.at(0u);
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x088248E4u);
    const u32 record = word(rt, frame.at(4u));
    if (record == 0u) {
        ctx.gpr[4] = 0x08C99B4Cu;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 name = word(rt, record + 0x14u);
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    if (static_cast<s32>(count) <= 0) {
        ctx.gpr[4] = name;
        call_here(rt, ctx, make_target);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = result_slot;
        call_here(rt, ctx, store_target);
        ctx.gpr[4] = object;
        if (object != result_slot) {
            ctx.gpr[5] = word(rt, result_slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = result_slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Looks up a record into a slot and, when a2 is not positive, stores a value built from its name (0x0885D210 / 0x08A85B1C);
// see slot_record_store.
void func_088288DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(4u); G[19] = G[4]; G[4] = G[18]; G[17] = G[6]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[18]; G[16] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[17]) <= 0) { G[4] = G[16]; call_here(rt, ctx, 0x0885D210u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BA31C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    init_static_object(rt, ctx, 0x08D75460u, 0x08D75D48u, 0x08CA02ACu, 0x50u, 0x08BA3184u, 0x08CC09A0u);
}
// Shared body of 0x08BFFC10, 0x08C0AF24, 0x08C0B204 and 0x08C1B07C (frame 0x20). `resolve` is called with a0 = the slot at
// sp+0, which holds an object on return. The bound record at t0 gives the function (+0) and the adjustment (+4; odd = virtual):
// that member is called on the object (+ adjustment >> 1, in a1), its result goes to 0x08A85B1C with the slot at sp+4, the
// object in a0 is released with 0x08A5BAD8 unless it is that slot, and both slots are destroyed with 0x08A5B9EC.
void bound_member_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 resolve) {
    const u32 object = ctx.gpr[4];
    const u32 bound_function = word(rt, ctx.gpr[8]);
    const u32 bound_adjust = word(rt, ctx.gpr[8] + 4u);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot0 = frame.at(0u);
    const u32 slot4 = frame.at(4u);
    ctx.gpr[4] = slot0;
    call_here(rt, ctx, resolve);
    const u32 self = word(rt, slot0);
    const u32 adjust = sra(bound_adjust, 1);
    const u32 this_ptr = self + adjust;
    u32 target = bound_function;
    if ((bound_adjust & 1u) != 0u) target = word(rt, word(rt, this_ptr) + bound_function);
    ctx.gpr[4] = this_ptr;
    ctx.gpr[5] = adjust;
    call_here(rt, ctx, target);
    ctx.gpr[4] = slot4;
    ctx.gpr[5] = ctx.gpr[2];
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = object;
    if (object != slot4) {
        ctx.gpr[5] = word(rt, slot4);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot4;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = slot0;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Resolves an object through 0x089BEE4C, then calls its bound member (see bound_member_release).
void func_08BFFC10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x089BEE4Cu); G[3] = word(rt, frame.at(0u)); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[16] &= 1u; G[8] = G[17]; G[4] = G[3] + G[5]; if (G[16] != 0u) { G[4] = G[3] + G[5]; G[2] = word(rt, G[4]); G[2] += G[17]; G[8] = word(rt, G[2]); } call_here(rt, ctx, G[8]); G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BA32CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    init_static_object(rt, ctx, 0x08D75468u, 0x08D75D5Cu, 0x08CA02B4u, 0x40u, 0x08BA3288u, 0x08CC0950u);
}
void func_08BA33D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    init_static_object(rt, ctx, 0x08D75470u, 0x08D75D70u, 0x08CA02BCu, 0x30u, 0x08BA338Cu, 0x08CC0900u);
}
void func_08BA34D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    init_static_object(rt, ctx, 0x08D75478u, 0x08D75D84u, 0x08CA02C8u, 0x20u, 0x08BA3490u, 0x08CC08B0u);
}
void func_08BA35D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    init_static_object(rt, ctx, 0x08D75480u, 0x08D75D98u, 0x08CA02D0u, 0x10u, 0x08BA3594u, 0x08CC0860u);
}
// Resolves an object through 0x089EE140, then calls its bound member (see bound_member_release).
void func_08C0AF24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x089EE140u); G[3] = word(rt, frame.at(0u)); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[16] &= 1u; G[8] = G[17]; G[4] = G[3] + G[5]; if (G[16] != 0u) { G[4] = G[3] + G[5]; G[2] = word(rt, G[4]); G[2] += G[17]; G[8] = word(rt, G[2]); } call_here(rt, ctx, G[8]); G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Resolves an object through 0x089EE140, then calls its bound member (see bound_member_release).
void func_08C0B204(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x089EE140u); G[3] = word(rt, frame.at(0u)); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[16] &= 1u; G[8] = G[17]; G[4] = G[3] + G[5]; if (G[16] != 0u) { G[4] = G[3] + G[5]; G[2] = word(rt, G[4]); G[2] += G[17]; G[8] = word(rt, G[2]); } call_here(rt, ctx, G[8]); G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Resolves an object through 0x08A33604, then calls its bound member (see bound_member_release).
void func_08C1B07C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x08A33604u); G[3] = word(rt, frame.at(0u)); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[16] &= 1u; G[8] = G[17]; G[4] = G[3] + G[5]; if (G[16] != 0u) { G[4] = G[3] + G[5]; G[2] = word(rt, G[4]); G[2] += G[17]; G[8] = word(rt, G[2]); } call_here(rt, ctx, G[8]); G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Same as 0x088288DC with 0x0885C0DC as the name builder (see slot_record_store).
void func_0882897C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(4u); G[19] = G[4]; G[4] = G[18]; G[17] = G[6]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[18]; G[16] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[17]) <= 0) { G[4] = G[16]; call_here(rt, ctx, 0x0885C0DCu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Same as 0x088288DC with 0x0885D248 as the name builder and 0x08A97A6C as the store (see slot_record_store).
void func_08828A1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(4u); G[19] = G[4]; G[4] = G[18]; G[17] = G[6]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[18]; G[16] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[17]) <= 0) { G[4] = G[16]; call_here(rt, ctx, 0x0885D248u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Calls slot +0x58 of the object at [a3] (0x08CB1BE8 and 0x08A5BB7C first when it is null), passes its answer to 0x08B71BD0 with
// the owner's fields at +0x18 / +0x1C, then 0x08A97A6C with a flag for a negative answer, and 0x08A5BAD8 / 0x08A5B9EC to finish.
void func_08A8B8FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71BD0u); G[5] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C0B060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x089EE140u); G[3] = word(rt, frame.at(0u)); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[16] &= 1u; G[8] = G[17]; G[4] = G[3] + G[5]; if (G[16] != 0u) { G[4] = G[3] + G[5]; G[2] = word(rt, G[4]); G[2] += G[17]; G[8] = word(rt, G[2]); } call_here(rt, ctx, G[8]); ctx.fpr[12] = ctx.fpr[0]; G[16] = frame.at(4u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[4] = G[18]; if (G[18] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Same as 0x08A6B880 with the buffer at this+0x14.
void func_08A6C528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[2] = G[5] + G[7]; G[20] = G[6]; G[6] = 0u; G[19] = G[7]; G[18] = G[5]; G[5] = G[2]; G[17] = G[4]; G[16] = G[4] + 0x14u; G[8] = word(rt, G[4] + 0x14u); G[3] = word(rt, G[8] - 0xCu); G[2] = G[3] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B86674u); G[8] = word(rt, G[17] + 0x14u); } G[2] = word(rt, G[8] - 4u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08B88FF8u); G[8] = word(rt, G[17] + 0x14u); } G[4] = G[8] + G[18]; G[5] = G[20]; G[6] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08B79A88u); }
void func_08C1984C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x08A23C8Cu); G[3] = word(rt, frame.at(0u)); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[16] &= 1u; G[8] = G[17]; G[4] = G[3] + G[5]; if (G[16] != 0u) { G[4] = G[3] + G[5]; G[2] = word(rt, G[4]); G[2] += G[17]; G[8] = word(rt, G[2]); } call_here(rt, ctx, G[8]); ctx.fpr[12] = ctx.fpr[0]; G[16] = frame.at(4u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[4] = G[18]; if (G[18] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// fopen-style mode text at a1 ("r", "w" or "a", then an optional "+" in either of the next two bytes): the open flags go to *a2 and
// the answer is the mode class (4, 8, 0x108, or 0x10 with "+"); anything else stores EINVAL (0x16) at *a0 and answers 0.
// Same as 0x08A8B8FC, with 0x08B71C58 and a flag for an answer below one.
void func_08A8B99C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71C58u); G[5] = static_cast<std::int32_t>(G[2]) < 1 ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Calls 0x088DF3CC on the service at [[a0] + 0x5AC]; a non-zero answer returns 1. Otherwise 0x088DA394 on the service gives a
// value and v3, which pick a wait (0x08B2E2B8 with 10000 or 1000, answer 0) or 0x088DC718 on the service (answer 1).
void func_0885EA5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4]); G[16] = word(rt, G[2] + 0x5ACu); G[4] = G[16]; call_here(rt, ctx, 0x088DF3CCu); G[3] = 1u; if (G[2] == 0u) { G[4] = G[16]; call_here(rt, ctx, 0x088DA394u); G[4] = G[2]; G[5] = G[3]; int path; if (static_cast<std::int32_t>(G[3]) > 0) path = 0; else if (G[3] == 0u) { G[2] = G[2] < 0x3A99u ? 1u : 0u; path = G[2] != 0u ? 1 : 0; } else { G[2] = G[2] < 0x3A99u ? 1u : 0u; path = 1; } if (path == 1) { if (static_cast<std::int32_t>(G[5]) > 0) path = 2; else if (G[5] != 0u || G[4] == 0u) path = 3; else path = 2; } if (path == 0) { G[4] = 0x2710u; call_here(rt, ctx, 0x08B2E2B8u); G[3] = 0u; } else if (path == 2) { G[4] = 0x3E8u; call_here(rt, ctx, 0x08B2E2B8u); G[3] = 0u; } else { G[4] = G[16]; call_here(rt, ctx, 0x088DC718u); G[3] = 1u; } } G[2] = G[3]; } G[16] = s0; }
// Four calls on a temporary at sp+4 and the owner (0x08AB85F0, 0x08AB856C twice, 0x088757EC on the second answer, 0x08879E14 with
// a1 kept); then the node at sp+4 is unlinked from the list headed at 0x08D75298 with 0x08B60804 and, when that does not answer
// above zero, 0x08B93554.
void func_0887A038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; G[18] = G[5]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088757ECu); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08879E14u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Resets the object at a0: fills its buffer (from [a0]+0x20, length [a0+4]-0x20) with 0x08B36018, then takes a block from
// 0x08894B60 and zeroes its fields (+0x14 byte-swapped), and clears the object's own fields, calling 0x0892B440 on the
// sub-block at +0x1C and +0x3C.
void func_08895BFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; G[6] = word(rt, G[4] + 4u); G[4] = word(rt, G[4]); G[6] -= 0x20u; G[4] += 0x20u; call_here(rt, ctx, 0x08B36018u); G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08894B60u); G[3] = 0u; put(rt, G[2] + 8u, G[3]); put(rt, G[2] + 0xCu, G[3]); put(rt, G[2] + 0x10u, G[3]); G[4] = word(rt, G[16] + 0x14u); put(rt, G[2] + 0x1Cu, G[3]); G[4] = __builtin_bswap32(G[4]); put(rt, G[2] + 0x14u, G[4]); put(rt, G[2] + 0x18u, G[3]); G[2] = 0x20u; G[17] = word(rt, G[16] + 0x1Cu); put(rt, G[16] + 0xCu, G[2]); G[4] = G[17]; put(rt, G[16] + 8u, 0u); put(rt, G[16] + 0x10u, 0u); call_here(rt, ctx, 0x0892B440u); G[4] = G[17] + 0x20u; call_here(rt, ctx, 0x0892B440u); put(rt, G[17] + 0x40u, 0u); store8(G[16] + 0x18u, 0u); put(rt, G[16] + 0x24u, 0u); } G[16] = s0; G[17] = s1; }
// Releases the two owned objects of this: the one at +0xD0 (its slot 0 with a1 = +0xD0 when set) and the one at +0x8C, each
// after 0x08B1C950 on the member at +0xDC / +0x98; then tail-calls 0x08898F78 on this.
void func_08896B40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC1F60u; G[16] = G[4]; G[18] = G[16] + 0x8Cu; G[17] = G[16] + 0xD0u; put(rt, G[4], G[2]); G[4] = G[4] + 0xDCu; call_here(rt, ctx, 0x08B1C950u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xD0u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0xD0u, 0u); } G[4] = G[16] + 0x98u; call_here(rt, ctx, 0x08B1C950u); G[3] = word(rt, G[18] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x8Cu); call_here(rt, ctx, G[2]); put(rt, G[18] + 4u, 0u); put(rt, G[16] + 0x8Cu, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08898F78u); }
// Answers 4 when the virtual call at +0xAC of the object at +0x538 says so (its arguments: the object and 64 * count, where count is
// 0x08B099A4's answer). Otherwise: 0 after a 0x08B0A998 report (0x2E when the call at +0xB8 is non-zero; 0x2D when 60 * count is below
// the word at +0x560), and 3 when neither applies.
void func_088EC09C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; G[5] = 0u; call_here(rt, ctx, 0x08B099A4u); G[4] = word(rt, G[16] + 0x538u); G[5] = G[2] << 6; G[2] <<= 2; G[3] = word(rt, G[4]); G[17] = G[5] - G[2]; G[2] = word(rt, G[3] + 0xACu); call_here(rt, ctx, G[2]); G[3] = 4u; if (G[2] == 0u) { G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xB8u); call_here(rt, ctx, G[2]); G[4] = 0x2Eu; bool call = true; if (G[2] == 0u) { G[2] = word(rt, G[16] + 0x560u); G[4] = 0x2Du; G[2] = G[17] < G[2] ? 1u : 0u; G[3] = 3u; if (G[2] == 0u) call = false; } if (call) { call_here(rt, ctx, 0x08B0A998u); G[3] = 0u; } } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
// Fills the record at a1 from the owner at a0: 0x089277B4 gives the unit, 0x08926AB8 links it to the record's +0x5C, then the owner's
// answers go to +0x6C (0x0892795C), +0x70 (the owner's +0x1FB0), +0x74 (the unit's virtual +8), +0x78 (0x089279E0), +0x7C and +0x80
// (floats from 0x089280F4 and 0x08928794) and +0x84 (0x08927904).
void func_08928880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x089277B4u); G[4] = G[2]; G[5] = G[16] + 0x5Cu; G[17] = G[2]; call_here(rt, ctx, 0x08926AB8u); G[4] = G[18]; call_here(rt, ctx, 0x0892795Cu); put(rt, G[16] + 0x6Cu, G[2]); G[2] = word(rt, G[18] + 0x1FB0u); put(rt, G[16] + 0x70u, G[2]); G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); put(rt, G[16] + 0x74u, G[2]); G[4] = G[18]; call_here(rt, ctx, 0x089279E0u); put(rt, G[16] + 0x78u, G[2]); G[4] = G[18]; call_here(rt, ctx, 0x089280F4u); put_float(rt, G[16] + 0x7Cu, ctx.fpr[0]); G[4] = G[18]; call_here(rt, ctx, 0x08928794u); put_float(rt, G[16] + 0x80u, ctx.fpr[0]); G[4] = G[18]; call_here(rt, ctx, 0x08927904u); put(rt, G[16] + 0x84u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Brackets the lookup 0x0893A55C of a0 (the pair a1 / a2) with 0x08939F4C and 0x08939F54. When it finds an entry (not -1), 0x0893A3DC,
// 0x08B79A88 (with a3, the answer and the word at the owner's +4) and 0x0893A13C run on it. Answers 1 when an entry was found, else 0.
void func_0893A61C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    call_here(rt, ctx, 0x08939F4Cu);
    const u32 entry = call_args(rt, ctx, 0x0893A55Cu, {owner, a1, a2});
    u32 found = 0u;
    if (entry != 0xFFFFFFFFu) {
        found = 1u;
        call_args(rt, ctx, 0x0893A3DCu, {owner, entry});
        const u32 answer = ctx.gpr[2];
        call_args(rt, ctx, 0x08B79A88u, {a3, answer, word(rt, owner + 4u)});
        call_args(rt, ctx, 0x0893A13Cu, {owner, entry});
    }
    call_args(rt, ctx, 0x08939F54u, {owner});
    ctx.gpr[2] = found;
}
// Clamp helper for 0899D174 / 0899D214: stores `value` at a0's +0x120, clamps it into the range +0x124 .. +0x128 (storing each clamp),
// and when the result is not `base` (the old +0x120) sets 0x60 in the flags at +0x13C. Answers bit 5 of the flags.
u32 store_clamped_field(psprecomp::Runtime &rt, u32 self, float base, float value) {
    put_float(rt, self + 0x120u, value);
    float clamped = value;
    const float lower = float_at(rt, self + 0x124u);
    if (value < lower) {
        clamped = lower;
        put_float(rt, self + 0x120u, lower);
    }
    const float upper = float_at(rt, self + 0x128u);
    if (upper < clamped) {
        clamped = upper;
        put_float(rt, self + 0x120u, upper);
    }
    u32 flags = word(rt, self + 0x13Cu);
    if (!(base == clamped)) {
        flags |= 0x60u;
        put(rt, self + 0x13Cu, flags);
    }
    return (flags >> 5) & 1u;
}
// Looks up the object for the record at sp+8 (0x089AB370 fills it; a null record is reported with 0x08CA50C4 through 0x08A5BB7C), turns it
// into a handle with 0x089AA5A0 and releases the record (0x08A5B9EC). A non-null handle is stored in the frame's +0 and handed to 0x08969188
// with the frame's +4 slot; the owner's word there is then released with 0x08A5BAD8 when it differs, and the slot with 0x08A5B9EC.
void func_089ADA98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(8u); G[18] = G[4]; G[4] = G[19]; G[17] = frame.at(4u); call_here(rt, ctx, 0x089AB370u); G[4] = 0x08CA50C4u; G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089AA5A0u); G[16] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = frame.at(0u); if (G[16] != 0u) { put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08969188u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Fills the record at a0 + 8 (a1 at +0x30, a3 at +0x60) and, when a2 points at a pair, fills it through 0x08B7C830 at a0 + 0x44 and + 0x54;
// then 0x08ACB5B4 on the record, and 0x08ACB1BC on a0 until it answers 0. Tail-calls 0x08A1CB1C.
void func_08A1D398(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 8u; G[18] = G[6]; G[17] = G[4]; G[4] = G[19]; G[16] = G[5]; G[20] = G[7]; call_here(rt, ctx, 0x08A1CDBCu); put(rt, G[19] + 0x30u, G[16]); if (G[18] != 0u) { G[5] = word(rt, G[18]); G[4] = G[17] + 0x44u; G[6] = 0xDu; call_here(rt, ctx, 0x08B7C830u); G[5] = word(rt, G[18] + 4u); G[4] = G[17] + 0x54u; G[6] = 0x14u; call_here(rt, ctx, 0x08B7C830u); } put(rt, G[19] + 0x60u, G[20]); G[5] = G[19]; G[4] = G[17]; call_here(rt, ctx, 0x08ACB5B4u); do { G[4] = G[17]; call_here(rt, ctx, 0x08ACB1BCu); G[4] = G[17]; } while (G[2] != 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08A1CB1Cu); }
// Resets the object at a0: vtable 0x08CB8AC8, the owner at +0x42C (its vtable slot +4 called, then cleared), then the range
// at +0x420..+0x428 handed to 0x08B876E0 and 0x08A5BC54, and 0x08A5B9EC / 0x08A780B0 on the parts at +0x14 and the object.
void func_08A32974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CB8AC8u; G[16] = G[4]; G[17] = G[4] + 0x420u; G[3] = word(rt, G[4] + 0x42Cu); put(rt, G[16], G[2]); G[4] = G[3]; if (G[3] != 0u) { G[2] = word(rt, G[3]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } put(rt, G[16] + 0x42Cu, 0u); G[6] = frame.at(0u); G[4] = word(rt, G[16] + 0x420u); G[5] = word(rt, G[17] + 4u); call_here(rt, ctx, 0x08B876E0u); G[2] = word(rt, G[16] + 0x420u); G[5] = word(rt, G[17] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
void func_08A3AD70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[1] = 0x40400000u; ctx.fpr[20] = std::bit_cast<float>(G[1]); if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); G[4] = 0x08CAD518u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[20] = ctx.fpr[0]; } G[4] = frame.at(0u); G[5] = G[17]; call_here(rt, ctx, 0x08A3A9D0u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CAD544u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; call_here(rt, ctx, 0x08A3A480u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; }
// Calls the virtual slot 0x28 of the object at a0. When it answers nonzero, 0x08A56884 yields an item (0x08CAF778 is the name
// used when it is null), whose virtual 0x58 is called, and 0x08A5B9EC releases the frame; otherwise 0x08A76E00 is called on
// the object. Answers v0 and v1 of that last result.
void func_08A575DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 vtable = word(rt, self);
    ctx.gpr[3] = vtable;
    const u32 answered = call_indirect(rt, ctx, word(rt, vtable + 0x28u), {self});
    const u32 holder = frame.at(0u);
    u32 result = 0u;
    u32 high = 0u;
    if (answered != 0u) {
        call_set(rt, ctx, 0x08A56884u, {holder, self});
        const u32 item = word(rt, holder);
        if (item == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAF778u});
        const u32 item_vtable = word(rt, item);
        const u32 method = word(rt, item_vtable + 0x58u);
        ctx.gpr[2] = item_vtable;
        result = call_set(rt, ctx, method, {item, method});
        high = ctx.gpr[3];
        call_set(rt, ctx, 0x08A5B9ECu, {holder});
    } else {
        result = call_set(rt, ctx, 0x08A76E00u, {self, self});
        high = ctx.gpr[3];
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = high;
}
// Reads the object at a3 (a vtable call on it, 0x5C, with the buffer at sp + 4 as its argument), then 0x08A97A6C compares the
// result with the limit at object + 0x14, 0x08A5BAD8 releases the buffer when it differs from a1's, and 0x08A5B9EC and
// 0x08A69D68 finish it. Callee-saved s0-s3 restored.
void func_08A6A038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[4]; G[4] = 0x08CB044Cu; G[19] = G[5]; G[18] = frame.at(4u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x14u); G[5] = word(rt, frame.at(0u)); G[4] = G[18]; G[5] = G[5] < G[3] ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Fills the table at a0 (entries at +0, count at +0xC): 0x08A728FC and 0x08A729F8 first, then for each entry 0x08A76AA0 on a
// temporary, 0x08A5BAD8 on the entry when it is not that temporary, and 0x08A5B9EC on the temporary, for every entry.
void func_08A72AF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[5] = 0u; G[17] = G[4]; call_here(rt, ctx, 0x08A728FCu); G[4] = G[17]; G[5] = 0u; call_here(rt, ctx, 0x08A729F8u); G[2] = word(rt, G[17] + 0xCu); if (static_cast<std::int32_t>(G[2]) > 0) { G[19] = frame.at(0u); G[18] = 0u; G[16] = word(rt, G[17]); for (;;) { G[2] = G[18] << 2; G[4] = frame.at(0u); G[16] += G[2]; G[18] += 1u; call_here(rt, ctx, 0x08A76AA0u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, G[17] + 0xCu); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) break; G[16] = word(rt, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Asks the object at a3 for its virtual 0x40 and compares the answer with the two words at a0 + 0x18 / + 0x1C (a flag for 0x08A97A6C);
// 0x08A5BAD8 releases the buffer when it is not a1, and 0x08A5B9EC finishes it.
void func_08A838C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); G[5] = 0u; if (G[2] != G[18] || G[3] != G[19]) G[5] = 1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Virtual 0x58 of the object at a3 (its answer goes to a2), then 0x08B71980 on a0 + 0x18 / + 0x1C with it and a3 = v1;
// the flag (answer < 1) goes to 0x08A97A6C, and the buffer is released as in the other object callers.
void func_08A8B678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71980u); G[5] = G[2] < 1u ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Same as 0x08A8B678 with 0x08B71A08 in place of 0x08B71980, and the flag is set when the answer is nonzero.
void func_08A8B718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71A08u); G[5] = G[2] != 0u ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Same as 0x08A8B678 with 0x08B71A90 in place of 0x08B71980, and the flag is set when the answer is above 0 (signed).
void func_08A8B7B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71A90u); G[5] = static_cast<std::int32_t>(G[2]) > 0 ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A8C384(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, self + 0x30u);
    report_if_null(rt, ctx, first, 0x08CB1CC0u);
    const u32 second = word(rt, first + 0x30u);
    report_if_null(rt, ctx, second, 0x08CB1CC8u);
    const u32 owner = word(rt, self + 0x30u);
    const u32 count = word(rt, second + 0x18u);
    report_if_null(rt, ctx, owner, 0x08CB1CC0u);
    const u32 inner = word(rt, owner + 0x30u);
    report_if_null(rt, ctx, inner, 0x08CB1CC8u);
    put(rt, inner + 0x18u, count + 1u);
    ctx.gpr[2] = count;
}
// Calls 0x08B85EB8 on a temporary (sp + 4, with sp + 1 as a2) and 0x08C31E0C on a0 + 8 with it; then the block released as in
// 0x08A6222C. Answers the word at +0x14 of the result, or 0 when the result is the head (a0 + 0xC).
void func_08AA9AC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[6] = frame.at(1u); G[18] = G[4]; G[16] = G[4] + 8u; G[4] = G[17]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08C31E0Cu); G[3] = word(rt, frame.at(4u)); G[17] = G[2]; G[16] = G[3] - 0xCu; G[2] = 0x08D74FD0u; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[18] + 0xCu; G[3] = 0u; if (G[2] != G[17]) G[3] = word(rt, G[17] + 0x14u); G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08AD5ED8 on the word at a0 + 0x29C with the record at a1 + 0x14; when that answers 0 and a slot there is set, 0x08AD6398
// releases it; then 0x08AD6D8C on the same word with a2 fills the slot, and when it is set the flag a3 is stored at +0x23 and a1 at +4.
// Answers 1 when it stored, 0 otherwise.
void func_08AD1F9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[7]; G[19] = G[5]; G[18] = G[6]; G[17] = G[5] + 0x14u; G[16] = G[4]; G[4] = word(rt, G[4] + 0x29Cu); G[5] = word(rt, G[17] + 8u); call_here(rt, ctx, 0x08AD5ED8u); G[3] = 1u; if (G[2] == 0u) { G[2] = word(rt, G[17] + 8u); G[5] = G[2]; if (G[2] != 0u) { G[4] = word(rt, G[16] + 0x29Cu); call_here(rt, ctx, 0x08AD6398u); G[4] = word(rt, G[16] + 0x29Cu); } G[5] = G[18]; call_here(rt, ctx, 0x08AD6D8Cu); put(rt, G[17] + 8u, G[2]); G[3] = 0u; if (G[2] != 0u) { store8(G[2] + 0x23u, G[20]); G[3] = 1u; put(rt, G[2] + 4u, G[19]); } } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Sets or clears bit 4 of the flags at a0 + 0x8A (and the bit of a1 in +0x8B that matches it) around 0x08AEB808 / 0x08AEB82C, then
// does the same on the word at +0xC with a1 (nonzero sets the bit, zero clears it).
void func_08ADFCEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    const u32 wanted = flag == 0u ? 0u : 4u;
    const u32 flags = self + 0x8Au;
    GuestFrame frame(ctx, 0x20u);
    const u32 current = sext(load8(flags + 1u), 8) & 4u;
    ctx.gpr[2] = current;
    if (current != wanted) {
        call_here(rt, ctx, 0x08AEB808u);
        store8(self + 0x8Au, load8(self + 0x8Au) | 4u);
        const u32 changed = (load8(flags + 1u) & ~4u) | wanted;
        ctx.gpr[3] = changed;
        store8(flags + 1u, changed);
        call_here(rt, ctx, 0x08AEB82Cu);
    }
    call_here(rt, ctx, 0x08AEB808u);
    const u32 state = word(rt, self + 0xCu);
    const u32 next = flag != 0u ? (state | 4u) : (state & ~4u);
    ctx.gpr[2] = next;
    put(rt, self + 0xCu, next);
    call_here(rt, ctx, 0x08AEB82Cu);
}
// Float: calls 0x08BBBEC4 for a0 with a1 = the object at +0x38 and again for a0+0xC with a1 = the object at +0x50, and answers
// (first + second) - clamp(f14, -f13 .. f13) * f12, where the clamp is f14 limited to [-f13, f13] (f13 is the width, f12 the scale).
// f20-f23 are saved in the frame and restored.
void func_08B05F9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); put_float(rt, frame.at(0x14u), ctx.fpr[21]); ctx.fpr[21] = ctx.fpr[13]; G[17] = G[4]; G[16] = G[5]; G[5] += 0x38u; put_float(rt, frame.at(0x1Cu), ctx.fpr[23]); ctx.fpr[23] = ctx.fpr[12]; put_float(rt, frame.at(0x18u), ctx.fpr[22]); ctx.fpr[22] = ctx.fpr[14]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); call_here(rt, ctx, 0x08BBBEC4u); G[4] = G[17] + 0xCu; G[5] = G[16] + 0x50u; ctx.fpr[20] = ctx.fpr[0]; call_here(rt, ctx, 0x08BBBEC4u); ctx.fpr[1] = -ctx.fpr[21]; const bool low = ctx.fpr[22] < ctx.fpr[1]; ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0]; if (!low) ctx.fpr[1] = ctx.fpr[22]; if (!(ctx.fpr[1] < ctx.fpr[21])) ctx.fpr[1] = ctx.fpr[21]; ctx.fpr[0] = ctx.fpr[1] * ctx.fpr[23]; ctx.fpr[0] = ctx.fpr[20] - ctx.fpr[0]; ctx.fpr[23] = float_at(rt, frame.at(0x1Cu)); ctx.fpr[22] = float_at(rt, frame.at(0x18u)); ctx.fpr[21] = float_at(rt, frame.at(0x14u)); ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; }
// Allocates a 0xC-byte block (align 0x10, 0x08B2CB18) from the pool at a0+0x28 and, when it is not null, stores a1, a2 and a3 in it; then
// allocates a second block the same way and, when that is not null, calls 0x08C524C4 with (second, first). Tail-calls 0x08B1FBEC with
// (a0+0xC, second).
void func_08B47FD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[6]; G[6] = 0x10u; G[19] = G[5]; G[5] = 0xCu; G[18] = G[4]; G[16] = G[7]; G[4] = word(rt, G[4] + 0x28u); call_here(rt, ctx, 0x08B2CB18u); G[17] = G[2]; G[5] = 0xCu; G[6] = 0x10u; if (G[2] != 0u) { put(rt, G[2], G[19]); put(rt, G[2] + 4u, G[20]); put(rt, G[2] + 8u, G[16]); } G[4] = word(rt, G[18] + 0x28u); call_here(rt, ctx, 0x08B2CB18u); G[16] = G[2]; G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08C524C4u); G[4] = G[18] + 0xCu; G[5] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08B1FBECu); }
// Looks up a handle for the mode a2 (0x08B613D8); when there is one and 0x08B61534 accepts (a0, a1), 0x08B78040(a1, handle) opens
// the file stored at *a0 and a flag byte 1 is set at +4 (with a null a1 0x08B7B3C0 also rewinds it); answers a0, or 0.
// The static object at 0x08D75DAC (vtable 0x08CC07A0, 4 at +0x10), constructed once from the text 0x08CA02D8, guarded by the byte at 0x08D75488.
void func_08BA3678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    init_static_object(rt, ctx, 0x08D75488u, 0x08D75DACu, 0x08CA02D8u, 0u, 0x08B9FF6Cu, 0x08CC07A0u);
}
// Walks the 0x1C-byte records from a0 up to a1. Each record's pair at +0xC/+0x10 goes to 0x08BDD7C8 and its pair at +0/+4
// to 0x08BDD7B8 (the third argument is a stack scratch slot: sp+1, then sp+0); a non-null pointer left at +0xC or +0 is freed by 0x08B35254.
void func_08BDDCC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[5]; G[17] = G[4]; if (G[5] != G[4]) { G[19] = frame.at(1u); G[16] = G[4] + 4u; G[4] = word(rt, G[16] + 0xCu); for (;;) { G[5] = word(rt, G[16] + 0x10u); G[6] = G[19]; G[17] += 0x1Cu; call_here(rt, ctx, 0x08BDD7C8u); G[2] = word(rt, G[16] + 0xCu); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[4] = word(rt, G[16]); G[5] = word(rt, G[16] + 4u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BDD7B8u); G[2] = word(rt, G[16]); G[16] += 0x1Cu; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); if (G[17] == G[18]) break; G[4] = word(rt, G[16] + 0xCu); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Walks entries down from a0 - 4 while the predicate (vtable slot +8 of the object in a2, arguments object, a1, entry) accepts
// them; each passed entry is handed on to 0x08A5BAD8 with the cursor (a0) as its first argument. When the walk stops above
// a1, the last cursor and the word at a1 go to 0x08A5BAD8 as a tail call.
void func_08C2E724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[5]; G[17] = G[4]; G[16] = G[4] - 4u; for (;;) { G[3] = word(rt, G[19]); G[4] = G[19]; G[6] = G[16]; G[2] = word(rt, G[3] + 8u); G[5] = G[18]; call_here(rt, ctx, G[2]); G[4] = G[17]; if (G[2] == 0u) break; const bool same = G[17] == G[16]; G[17] = G[16]; if (!same) { G[5] = word(rt, G[16]); call_here(rt, ctx, 0x08A5BAD8u); G[17] = G[16]; } G[16] -= 4u; } if (G[17] != G[18]) { G[5] = word(rt, G[18]); tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x08A5BAD8u); }
// Writes a run of bytes at a0. The signed length byte at a2 is read; when it is positive and below the room to the limit
// (a0 gets the low byte of a1 as the fill value), it recurses on a0 with a1 = fill, a2 + flag and a3 - flag (flag = (a3 ^ 1) != 0),
// then writes the fill byte at the returned pointer. Finally the bytes from the start (or limit - length) up to the limit are
// copied to the output. Answers the output end.
void func_08C5942C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = G[9] - G[8]; G[18] = sext(G[5] & 0xFFu, 8); G[5] = G[4]; G[17] = G[6]; G[16] = G[9]; G[3] = sext(load8(G[6]), 8); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[6] = G[8]; if (G[2] != 0u) { G[9] -= G[3]; if (static_cast<std::int32_t>(G[3]) > 0) { G[6] = G[7] ^ 1u; G[6] = G[6] != 0u ? 1u : 0u; G[7] -= G[6]; G[5] = G[18]; G[6] = G[17] + G[6]; call_here(rt, ctx, 0x08C5942Cu); G[3] = sext(load8(G[17]), 8); G[5] = G[2] + 1u; store8(G[2], G[18]); G[6] = G[16] - G[3]; } } G[8] = G[6]; G[9] = G[16]; do { G[2] = load8(G[8]); G[8] += 1u; store8(G[5], G[2]); G[5] += 1u; } while (G[8] != G[9]); G[2] = G[5]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08C74B68 with the arguments as they came in (a3 = t0), then, when t0 is nonzero, writes t0 bytes of the value
// at a3 through the pointer at a0 + a1: a single byte is stored directly, longer runs go to 0x08B79A88(dst, a3, t0).
// Answers a0.
void func_08C74D38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[7] = G[8]; G[16] = G[8]; G[18] = G[4]; G[17] = G[5]; call_here(rt, ctx, 0x08C74B68u); G[5] = G[19]; if (G[16] != 0u) { G[2] = word(rt, G[18]); G[6] = G[16]; G[3] = G[2] + G[17]; G[2] = 1u; G[4] = G[3]; if (G[16] == G[2]) { G[2] = load8(G[19]); store8(G[3], G[2]); } else call_here(rt, ctx, 0x08B79A88u); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_205
} // namespace gt::game

#define HOT205(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_205::name, gt::ReturnKind::kind)
// HOT205(0x088288DCu, func_088288DC, Word);  // no comparable synthetic case yet
HOT205(0x08BA31C8u, func_08BA31C8, Word);
// HOT205(0x08BFFC10u, func_08BFFC10, Word);  // no comparable synthetic case yet
HOT205(0x08BA32CCu, func_08BA32CC, Word);
HOT205(0x08BA33D0u, func_08BA33D0, Word);
HOT205(0x08BA34D4u, func_08BA34D4, Word);
HOT205(0x08BA35D8u, func_08BA35D8, Word);
// HOT205(0x08C0AF24u, func_08C0AF24, Word);  // no comparable synthetic case yet
// HOT205(0x08C0B204u, func_08C0B204, Word);  // no comparable synthetic case yet
// HOT205(0x08C1B07Cu, func_08C1B07C, Word);  // no comparable synthetic case yet
// HOT205(0x0882897Cu, func_0882897C, Word);  // no comparable synthetic case yet
// HOT205(0x08828A1Cu, func_08828A1C, Word);  // no comparable synthetic case yet
// HOT205(0x08A8B8FCu, func_08A8B8FC, Word);  // no comparable synthetic case yet
// HOT205(0x08C0B060u, func_08C0B060, Word);  // no comparable synthetic case yet
// HOT205(0x08A6C528u, func_08A6C528, Word);  // no comparable synthetic case yet
// HOT205(0x08C1984Cu, func_08C1984C, Word);  // no comparable synthetic case yet
// HOT205(0x08A8B99Cu, func_08A8B99C, Word);  // no comparable synthetic case yet
// HOT205(0x0885EA5Cu, func_0885EA5C, Word);  // no comparable synthetic case yet
// HOT205(0x0887A038u, func_0887A038, Word);  // no comparable synthetic case yet
// HOT205(0x08895BFCu, func_08895BFC, Word);  // no comparable synthetic case yet
// HOT205(0x08896B40u, func_08896B40, Word);  // no comparable synthetic case yet
// HOT205(0x088EC09Cu, func_088EC09C, Word);  // no comparable synthetic case yet
// HOT205(0x08928880u, func_08928880, Word);  // no comparable synthetic case yet
HOT205(0x0893A61Cu, func_0893A61C, Word);
// HOT205(0x089ADA98u, func_089ADA98, Word);  // no comparable synthetic case yet
// HOT205(0x08A1D398u, func_08A1D398, Word);  // no comparable synthetic case yet
// HOT205(0x08A32974u, func_08A32974, Word);  // no comparable synthetic case yet
// HOT205(0x08A3AD70u, func_08A3AD70, Word);  // no comparable synthetic case yet
HOT205(0x08A575DCu, func_08A575DC, DoubleWord);
// HOT205(0x08A6A038u, func_08A6A038, Word);  // no comparable synthetic case yet
// HOT205(0x08A72AF4u, func_08A72AF4, Word);  // no comparable synthetic case yet
// HOT205(0x08A838C0u, func_08A838C0, Word);  // no comparable synthetic case yet
// HOT205(0x08A8B678u, func_08A8B678, Word);  // no comparable synthetic case yet
// HOT205(0x08A8B718u, func_08A8B718, Word);  // no comparable synthetic case yet
// HOT205(0x08A8B7B8u, func_08A8B7B8, Word);  // no comparable synthetic case yet
HOT205(0x08A8C384u, func_08A8C384, Word);
// HOT205(0x08AA9AC8u, func_08AA9AC8, Word);  // no comparable synthetic case yet
// HOT205(0x08AD1F9Cu, func_08AD1F9C, Word);  // no comparable synthetic case yet
HOT205(0x08ADFCECu, func_08ADFCEC, Word);
// HOT205(0x08B05F9Cu, func_08B05F9C, Float);  // a synthetic case mismatched: two NaN inputs, the payload of the add.s depends on the host operand order (FINDINGS, NaN payload)
// HOT205(0x08B47FD8u, func_08B47FD8, Word);  // no comparable synthetic case yet
HOT205(0x08BA3678u, func_08BA3678, Word);
// HOT205(0x08BDDCC8u, func_08BDDCC8, Word);  // no comparable synthetic case yet
// HOT205(0x08C2E724u, func_08C2E724, Word);  // no comparable synthetic case yet
// HOT205(0x08C5942Cu, func_08C5942C, Word);  // no comparable synthetic case yet
// HOT205(0x08C74D38u, func_08C74D38, Word);  // no comparable synthetic case yet
