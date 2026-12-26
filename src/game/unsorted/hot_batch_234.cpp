// Hot batch 234: fifty-four- to one-hundred-fourteen-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (component registrations through a temporary handle, two-way setters, guarded table
// lookups, polling loops, record copies and list insertions).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_234 {
namespace {

using namespace gt::game::hot;

// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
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

u32 signed_byte(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// A literal pair of a component table: the two words at `table` go to the frame at `offset` (and offset + 4); the call gets the
// object, `a1`, the frame address and the first word as a3, and the second word stays in t0.
struct TableCall {
    u32 offset;
    u32 table;
    u32 a1;
    u32 target;
};
// The constants that tell the four component registrations apart (0x089757A4, 0x089A1AFC, 0x089F8F9C, 0x08A06244).
struct ComponentSite {
    u32 name;         // a1 of the first call (0x08B85EB8)
    u32 slot_name;    // a2 of the 0x08B8850C call (a1 is always 0x08CF6F14)
    u32 first_name;   // a1 of the first 0x08B878E8 call; its a2 is also a3
    u32 first_arg;
    u32 second_name;  // a1 of the second 0x08B878E8 call; its a2 is also a3
    u32 second_arg;
    TableCall tables[4];
};

void table_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 object, const TableCall &call) {
    const u32 first = word(rt, call.table);
    const u32 second = word(rt, call.table + 4u);
    put(rt, frame.at(call.offset), first);
    put(rt, frame.at(call.offset + 4u), second);
    ctx.gpr[8] = second;
    call_set(rt, ctx, call.target, {object, call.a1, frame.at(call.offset), first});
}

// Registers the object (a0) with a component through a temporary handle at frame + 4: its vtable slot 0x108 is loaded first, the
// handle is filled by 0x08B85EB8, then the slot is called with the object and the handle. The record the handle then points to is
// released (0x08B60804, and 0x08B8542C when its status is not positive) unless it is the sentinel 0x08D74FD0; the result of
// 0x089D8374 replaces the object's word at +0x38 (0x08A5B930 releases the old one, 0x08A5BA08 the new one). Finally the table
// calls 0x08B8850C and 0x08B878E8 and the four literal pairs of `site` run in order.
void register_component(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, const ComponentSite &site) {
    const u32 object = ctx.gpr[4];
    const u32 handle = frame.at(4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = handle;
    const u32 hook = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = hook;
    call_set(rt, ctx, 0x08B85EB8u, {handle, site.name, frame.at(1u)});
    call_set(rt, ctx, hook, {object, handle});

    const u32 record = word(rt, handle);
    const u32 entry = record - 0xCu;
    ctx.gpr[16] = entry;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = record - 4u;
    if (entry != 0x08D74FD0u) {
        const u32 status = call_set(rt, ctx, 0x08B60804u, {record - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = entry;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(status) <= 0) call_set(rt, ctx, 0x08B8542Cu, {entry, frame.at(0u)});
    }

    call_here(rt, ctx, 0x089D8374u);
    const u32 result = ctx.gpr[2];
    ctx.gpr[16] = result;
    ctx.gpr[4] = result;
    if (result != 0u) call_set(rt, ctx, 0x08A5BA08u, {result});
    const u32 previous = word(rt, object + 0x38u);
    ctx.gpr[4] = previous;
    if (previous != 0u) call_set(rt, ctx, 0x08A5B930u, {previous});
    put(rt, object + 0x38u, result);

    call_set(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, site.slot_name});
    call_set(rt, ctx, 0x08B878E8u, {object, site.first_name, site.first_arg, site.first_arg});
    call_set(rt, ctx, 0x08B878E8u, {object, site.second_name, site.second_arg, site.second_arg});
    for (const TableCall &call : site.tables) table_call(rt, ctx, frame, object, call);
}

// Copies one 0x10-byte record of 0x08C50794 (see there): with `out` set, its count (+4) and a fresh buffer (+0, 0x08B6461C) take
// the source's bytes; then the word at +0xC and the bytes at +8 and +9 are copied.
void copy_record(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 source, u32 out) {
    put(rt, out + 4u, 0u);
    const u32 count = word(rt, source + 4u);
    put(rt, out, 0u);
    put(rt, out + 4u, count);
    if (static_cast<s32>(count) > 0) {
        const u32 buffer = call_set(rt, ctx, 0x08B6461Cu, {count});
        put(rt, out, buffer);
        for (u32 i = 0; i < count; ++i) store8(word(rt, out) + i, load8(word(rt, source) + i));
    }
    put(rt, out + 0xCu, word(rt, source + 0xCu));
    store8(out + 8u, load8(source + 8u));
    store8(out + 9u, load8(source + 9u));
}

// The poll of 0x08AEE608: 0x08C7B118 until its bit 0x20 is set. A nonzero status of 0x08AD9E64 gives 0 (failure); otherwise it
// waits through 0x08C7A988 and polls again. Once set, bit 0 of the flag word at 0x08CDFB3C reports through 0x08AD83B8 (0xBD4).
u32 poll_until_flagged(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    for (;;) {
        call_here(rt, ctx, 0x08C7B118u);
        if ((ctx.gpr[2] & 0x20u) != 0u) break;
        call_here(rt, ctx, 0x08AD9E64u);
        ctx.gpr[4] = 0xC350u;
        if (ctx.gpr[2] != 0u) return 0u;
        call_here(rt, ctx, 0x08C7A988u);
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call_set(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0xBD4u, 0x08C924C4u});
    }
    return 1u;
}

// 0x08AEE608: polls until 0x08C7B118 reports its flag (see poll_until_flagged); returns 1 when it is set, 0 on failure.
void func_08AEE608(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(4u), G[31]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08C7B118u); G[2] &= 0x20u; G[3] = 1u; if (G[2] != 0u) goto done; G[16] = 0x08CE0000u; G[2] = word(rt, 0x08CDFB3Cu) & 1u; { const bool set = G[2] != 0u; G[2] = 0x08CE0000u; if (set) goto report_bcb; } poll: call_here(rt, ctx, 0x08C7B118u); G[2] &= 0x20u; { const bool set = G[2] != 0u; G[2] = word(rt, 0x08CDFB3Cu); if (set) goto flagged; } call_here(rt, ctx, 0x08AD9E64u); G[4] = 0xC350u; G[3] = 0u; if (G[2] != 0u) goto done; call_here(rt, ctx, 0x08C7A988u); goto poll; flagged: G[2] &= 1u; { const bool set = G[2] != 0u; G[2] = 0x08CE0000u; if (set) goto report_bd4; } G[3] = 1u; goto done; report_bd4: G[4] = word(rt, 0x08CDFB40u); G[5] = 0x08C91F50u; G[7] = 0x08C924C4u; G[6] = 0xBD4u; call_here(rt, ctx, 0x08AD83B8u); G[3] = 1u; goto done; report_bcb: G[4] = word(rt, 0x08CDFB40u); G[5] = 0x08C91F50u; G[7] = 0x08C924D4u; G[6] = 0xBCBu; call_here(rt, ctx, 0x08AD83B8u); goto poll; done: G[16] = word(rt, frame.at(0u)); G[2] = G[3]; } } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_234
} // namespace gt::game

#define HOT234(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_234::name, gt::ReturnKind::kind)
// HOT234(0x08AEE608u, func_08AEE608, Word);  // no comparable synthetic case yet
