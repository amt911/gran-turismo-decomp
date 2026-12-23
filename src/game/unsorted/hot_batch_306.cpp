// Hot batch 306: eighty-five and eighty-six-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bindings and property accessors, number formatting, qualified-name building,
// a sound-bank destructor, a table reset, a list compare and buffer concatenation).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_306 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap), and a
// zero divisor leaves hi = the dividend and lo = -1 (dividend >= 0) or 1, as Allegrex does.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
    if (b == 0) { ctx.lo = a >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = dividend; return; }
    if (b == -1) { ctx.lo = static_cast<std::uint32_t>(0u - dividend); ctx.hi = 0u; return; }
    ctx.lo = static_cast<std::uint32_t>(a / b);
    ctx.hi = static_cast<std::uint32_t>(a % b);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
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
u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x0898071C (a0 = object, a2 = mode, a3 = slot): mode 0 takes a value from 0x0897E844 and passes it to 0x08A6D2D4 with a cell of
// the frame, releases the slot's cell unless it is the object, then releases the frame's cells. Mode 1 does the same through the
// pointer in the slot (virtual +0x0C), stores the mode byte at object +0x1B4 and releases the frame's header unless it is the empty one
// (0x08D74FD0). Any other mode leaves v0 = 1.
void func_0898071C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}, {17u, 0x24u}, {20u, 0x30u}, {31u, 0x34u}});
    ctx.gpr[19] = object;
    ctx.gpr[18] = mode;
    ctx.gpr[16] = slot;
    if (mode == 0) {
        ctx.gpr[18] = frame.at(0xCu);
        call_set(rt, ctx, 0x0897E844u, {frame.at(0xCu), ctx.gpr[5]});
        const u32 value = word(rt, frame.at(0xCu));
        ctx.gpr[16] = frame.at(0x10u);
        if (value == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA3400u});
        ctx.gpr[17] = value;
        call_set(rt, ctx, 0x08A6D2D4u, {frame.at(0x10u), value + 0x120u});
        const u32 cell = word(rt, frame.at(0x10u));
        if (object != frame.at(0x10u)) call_set(rt, ctx, 0x08A5BAD8u, {object, cell});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    } else if (mode == 1) {
        ctx.gpr[20] = frame.at(0x8u);
        call_set(rt, ctx, 0x0897E844u, {frame.at(0x8u), ctx.gpr[5]});
        const u32 self = word(rt, frame.at(0x8u));
        ctx.gpr[19] = self;
        if (self == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA3400u});
        const u32 pointer = word(rt, slot);
        ctx.gpr[17] = pointer;
        if (pointer == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA3390u});
        const u32 vtable = word(rt, pointer);
        ctx.gpr[16] = frame.at(0x4u);
        const u32 method = word(rt, vtable + 0xCu);
        ctx.gpr[17] = self + 0xF0u;
        call_set(rt, ctx, method, {frame.at(0x4u), pointer});
        call_set(rt, ctx, 0x08B855E0u, {self + 0x120u, frame.at(0x4u)});
        store8(self + 0x1B4u, mode);
        const u32 data = word(rt, frame.at(0x4u));
        const u32 header = data - 0xCu;
        ctx.gpr[16] = header;
        if (header != 0x08D74FD0u) {
            const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
    } else {
        ctx.gpr[2] = 1u;
    }
}
// func_0898071C with other constants:
void func_089905CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}, {17u, 0x24u}, {20u, 0x30u}, {31u, 0x34u}});
    ctx.gpr[19] = object;
    ctx.gpr[18] = mode;
    ctx.gpr[16] = slot;
    if (mode == 0) {
        ctx.gpr[18] = frame.at(0xCu);
        call_set(rt, ctx, 0x0898E170u, {frame.at(0xCu), ctx.gpr[5]});
        const u32 value = word(rt, frame.at(0xCu));
        ctx.gpr[16] = frame.at(0x10u);
        if (value == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA3CB8u});
        ctx.gpr[17] = value;
        call_set(rt, ctx, 0x08A6D2D4u, {frame.at(0x10u), value + 0x160u});
        const u32 cell = word(rt, frame.at(0x10u));
        if (object != frame.at(0x10u)) call_set(rt, ctx, 0x08A5BAD8u, {object, cell});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    } else if (mode == 1) {
        ctx.gpr[20] = frame.at(0x8u);
        call_set(rt, ctx, 0x0898E170u, {frame.at(0x8u), ctx.gpr[5]});
        const u32 self = word(rt, frame.at(0x8u));
        ctx.gpr[19] = self;
        if (self == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA3CB8u});
        const u32 pointer = word(rt, slot);
        ctx.gpr[17] = pointer;
        if (pointer == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA3C7Cu});
        const u32 vtable = word(rt, pointer);
        ctx.gpr[16] = frame.at(0x4u);
        const u32 method = word(rt, vtable + 0xCu);
        ctx.gpr[17] = self + 0x130u;
        call_set(rt, ctx, method, {frame.at(0x4u), pointer});
        call_set(rt, ctx, 0x08B855E0u, {self + 0x160u, frame.at(0x4u)});
        store8(self + 0x1F4u, mode);  // 0x089906C4: s1 (self + 0x130) + 0xC4
        const u32 data = word(rt, frame.at(0x4u));
        const u32 header = data - 0xCu;
        ctx.gpr[16] = header;
        if (header != 0x08D74FD0u) {
            const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
    } else {
        ctx.gpr[2] = 1u;
    }
}
// 0x0898B53C (a0 = object, a2 = mode, a3 = slot): the same as 0x0898071C with 0x089896CC in place of 0x0897E844 and the other
// panic strings of its asm (0x08CA39F0, 0x08CA39E8); mode 0 and mode 1 as there, other modes leave v0 = 1.
void func_0898B53C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}, {17u, 0x24u}, {20u, 0x30u}, {31u, 0x34u}});
    ctx.gpr[19] = object;
    ctx.gpr[18] = mode;
    ctx.gpr[16] = slot;
    if (mode == 0) {
        ctx.gpr[18] = frame.at(0xCu);
        call_set(rt, ctx, 0x089896CCu, {frame.at(0xCu), ctx.gpr[5]});
        const u32 value = word(rt, frame.at(0xCu));
        ctx.gpr[16] = frame.at(0x10u);
        if (value == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA39F0u});
        ctx.gpr[17] = value;
        call_set(rt, ctx, 0x08A6D2D4u, {frame.at(0x10u), value + 0x120u});
        const u32 cell = word(rt, frame.at(0x10u));
        if (object != frame.at(0x10u)) call_set(rt, ctx, 0x08A5BAD8u, {object, cell});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    } else if (mode == 1) {
        ctx.gpr[20] = frame.at(0x8u);
        call_set(rt, ctx, 0x089896CCu, {frame.at(0x8u), ctx.gpr[5]});
        const u32 self = word(rt, frame.at(0x8u));
        ctx.gpr[19] = self;
        if (self == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA39F0u});
        const u32 pointer = word(rt, slot);
        ctx.gpr[17] = pointer;
        if (pointer == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA39E8u});
        const u32 vtable = word(rt, pointer);
        ctx.gpr[16] = frame.at(0x4u);
        const u32 method = word(rt, vtable + 0xCu);
        ctx.gpr[17] = self + 0xF0u;
        call_set(rt, ctx, method, {frame.at(0x4u), pointer});
        call_set(rt, ctx, 0x08B855E0u, {self + 0x120u, frame.at(0x4u)});
        store8(self + 0x1B4u, mode);
        const u32 data = word(rt, frame.at(0x4u));
        const u32 header = data - 0xCu;
        ctx.gpr[16] = header;
        if (header != 0x08D74FD0u) {
            const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
    } else {
        ctx.gpr[2] = 1u;
    }
}
// 0x08A1FCEC (a0 = object, a1 = count, a2 = slot): when count > 0, the slot's pointer goes through 0x08A76F20 with the cell of 0x08A82A5C;
// its virtual +0x40 (test set) or +0x3C (test clear) result goes to 0x08ABE178 (frame +0xC, 0x80), then the frame cells are passed to
// 0x08B85EB8, 0x08A6D2D4, 0x08A5BAD8 and 0x08A5B9EC, and the header at frame +4 is released unless it is the empty one.
void func_08A1FCEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 ptr = ctx.gpr[6];
    GuestFrame frame(ctx, 0xA0u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x98u}, {16u, 0x90u}, {31u, 0x9Cu}, {17u, 0x94u}});
    ctx.gpr[18] = object;
    ctx.gpr[16] = ptr;
    if (static_cast<s32>(count) > 0) {
        const u32 cell = word(rt, ptr);
        ctx.gpr[17] = cell;
        if (cell == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
        call_here(rt, ctx, 0x08A82A5Cu);
        const u32 second = ctx.gpr[2];
        const u32 test = call_set(rt, ctx, 0x08A76F20u, {cell, second});
        const u32 target = word(rt, ptr);
        ctx.gpr[16] = target;
        if (test != 0) {
            if (target == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
            const u32 vtable = word(rt, target);
            ctx.gpr[17] = frame.at(0xCu);
            ctx.gpr[3] = vtable; // a method that returns only v0 hands the vtable on as the high word
            const u32 r = call_set(rt, ctx, word(rt, vtable + 0x40u), {target});
            call_set(rt, ctx, 0x08ABE178u, {r, frame.at(0xCu), 0x80u});
        } else {
            if (target == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
            const u32 vtable = word(rt, target);
            ctx.gpr[17] = frame.at(0xCu);
            const u32 r = call_set(rt, ctx, word(rt, vtable + 0x3Cu), {target});
            call_set(rt, ctx, 0x08ABE178u, {r, frame.at(0xCu), 0x80u});
        }
        ctx.gpr[16] = frame.at(0x4u);
        ctx.gpr[17] = frame.at(0x8u);
        call_set(rt, ctx, 0x08B85EB8u, {frame.at(0x4u), frame.at(0xCu), frame.at(0x1u)});
        call_set(rt, ctx, 0x08A6D2D4u, {frame.at(0x8u), frame.at(0x4u)});
        const u32 cell2 = word(rt, frame.at(0x8u));
        if (object != frame.at(0x8u)) call_set(rt, ctx, 0x08A5BAD8u, {object, cell2});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
        const u32 data = word(rt, frame.at(0x4u));
        const u32 header = data - 0xCu;
        ctx.gpr[2] = 0x08D74FD0u;
        if (header != 0x08D74FD0u) {
            const u32 count2 = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(count2) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    }
}
// 0x08918998 (a0 = object): sets the object's vtable to 0x08CC58E0; when its sub-object (+8) is set, fills the sub-object's vtables and
// function slots, calls 0x08925AE4, 0x08925B48, 0x0891C6B0, 0x0891A724, 0x08925FF8 (x5), 0x0891A344 (x2), 0x0891A5B8, 0x0891A4C4, 0x0891C588,
// 0x0891FDE8 and 0x08B64654 on its parts, and clears +8; then sets the object's vtable to 0x08CC5A98 and clears +0xC.
void func_08918998(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
    ctx.gpr[17] = object;
    put(rt, object, 0x08CC58E0u);
    const u32 sub = word(rt, object + 0x8u);
    ctx.gpr[16] = sub;
    if (sub != 0) {
        put(rt, sub + 0x2174u, 0x08CC5950u);
        put(rt, sub + 0x216Cu, 0x08CC2760u);
        put(rt, sub + 0x2164u, 0x08CC5978u);
        put(rt, sub + 0x2160u, 0x08CBF428u);
        put(rt, sub + 0x2010u, 0x08CC5990u);
        call_set(rt, ctx, 0x08925AE4u, {sub + 0x2010u});
        call_set(rt, ctx, 0x08925B48u, {sub + 0x1FD4u});
        call_set(rt, ctx, 0x0891C6B0u, {sub + 0x1D30u});
        call_set(rt, ctx, 0x0891A724u, {sub + 0x1B20u});
        put(rt, sub + 0x1920u, 0x08CC5B40u);
        call_set(rt, ctx, 0x08925FF8u, {sub + 0x1920u});
        put(rt, sub + 0x1720u, 0x08CC6020u);
        call_set(rt, ctx, 0x08925FF8u, {sub + 0x1720u});
        put(rt, sub + 0x1520u, 0x08CC59D0u);
        call_set(rt, ctx, 0x08925FF8u, {sub + 0x1520u});
        put(rt, sub + 0x1320u, 0x08CC5A28u);
        call_set(rt, ctx, 0x08925FF8u, {sub + 0x1320u});
        call_set(rt, ctx, 0x0891A344u, {sub + 0xF00u});
        put(rt, sub + 0xD00u, 0x08CC5D18u);
        call_set(rt, ctx, 0x08925FF8u, {sub + 0xD00u});
        call_set(rt, ctx, 0x0891A5B8u, {sub + 0xB00u});
        call_set(rt, ctx, 0x0891A4C4u, {sub + 0x900u});
        call_set(rt, ctx, 0x0891A344u, {sub + 0x4E0u});
        call_set(rt, ctx, 0x0891C588u, {sub + 0x290u});
        call_set(rt, ctx, 0x0891FDE8u, {sub});
        call_set(rt, ctx, 0x08B64654u, {sub});
        put(rt, object + 0x8u, 0u);
    }
    put(rt, object, 0x08CC5A98u);
    put(rt, object + 0x1Cu, 0x08CC5A80u);
    put(rt, object + 0xCu, 0u);
    ctx.gpr[2] = 0x08CC5A98u;
    ctx.gpr[3] = 0x08CC5A80u;
}
// 0x08805D9C (a0 = object): calls 0x08B36018(object, 0, 0x10488), then clears 90 blocks of 10 records (0x18 bytes) at object +0x5550
// and +0x10050 (word triples: 0x0C each), writing -1 and the flag 0x481907FF into them, and fills 102 pairs (-1, flag) at object +0xFD20.
// Returns the flag in v0 and 0x66 in v1.
void func_08805D9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    ctx.gpr[17] = object;
    call_set(rt, ctx, 0x08B36018u, {object, 0u, 0x00010488u});
    const u32 flag = 0x481907FFu;
    u32 cursor = object + 0x10050u;
    u32 record_base = 0u;
    u32 list_base = 0u;
    for (u32 block = 0; block < 0x5Au; ++block) {
        u32 cell = object + list_base;
        u32 row = object + record_base + 0x5550u;
        for (u32 k = 0; k < 10u; ++k) {
            put(rt, cell, 0xFFFFFFFFu);
            put(rt, cell + 0x4u, 0xFFFFFFFFu);
            put(rt, cell + 0x10u, 0u);
            put(rt, cell + 0x14u, 0u);
            put(rt, cell + 0x8u, flag);
            store8(cell + 0xCu, 0xFFu);
            store8(cell + 0xDu, 0xFFu);
            store8(cell + 0xEu, 0xFFu);
            store8(cell + 0xFu, 0xFFu);
            cell += 0x18u;
            put(rt, row - 0xE0u, 0u);
            put(rt, row - 0xDCu, 0u);
            put(rt, row + 0x10u, 0u);
            put(rt, row + 0x14u, 0u);
            put(rt, row - 0xF0u, 0xFFFFFFFFu);
            put(rt, row - 0xECu, 0xFFFFFFFFu);
            put(rt, row - 0xE8u, 0xFFFFFFFFu);
            store8(row - 0xE4u, 0xFFu);
            store8(row - 0xE3u, 0xFFu);
            store8(row - 0xE2u, 0xFFu);
            store8(row - 0xE1u, 0xFFu);
            put(rt, row, 0xFFFFFFFFu);
            put(rt, row + 0x4u, 0xFFFFFFFFu);
            put(rt, row + 0x8u, 0xFFFFFFFFu);
            store8(row + 0xCu, 0xFFu);
            store8(row + 0xDu, 0xFFu);
            store8(row + 0xEu, 0xFFu);
            store8(row + 0xFu, 0xFFu);
            row += 0x18u;
        }
        put(rt, cursor, 4u);
        list_base += 0xF0u;
        record_base += 0x1E0u;
        put(rt, cursor + 0x4u, 0u);
        put(rt, cursor + 0x8u, 0u);
        cursor += 0xCu;
    }
    u32 entry = object + 0xFD20u;
    for (u32 k = 0; k < 0x66u; ++k) {
        put(rt, entry, 0xFFFFFFFFu);
        put(rt, entry + 0x4u, flag);
        entry += 0x8u;
    }
    ctx.gpr[2] = flag;
    ctx.gpr[3] = 0x66u;
}
// 0x08AAECB0 (a0 = dest, a1 = source): writes dest's header (0x08D74FD0 + 0xC), then walks the chain of the source: 0x08AAE358 fills a
// cell, and when the cell holds a block it recurses (0x08AAECB0) on the next cell and releases the blocks (0x08B89054, 0x08B60804 and
// 0x08B8542C when the header is not the empty one); the second pass is 0x08AAE224. Returns dest in v0.
void func_08AAECB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dest = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 empty = 0x08D74FD0u;
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x2Cu}, {17u, 0x24u}, {18u, 0x28u}, {16u, 0x20u}, {20u, 0x30u}, {21u, 0x34u}, {31u, 0x38u}});
    ctx.gpr[19] = empty;
    ctx.gpr[20] = source;
    ctx.gpr[18] = dest;
    put(rt, dest, empty + 0xCu);
    call_set(rt, ctx, 0x08AAE358u, {frame.at(0x10u), ctx.gpr[5]});
    const u32 first = word(rt, frame.at(0x10u));
    ctx.gpr[16] = first;
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
    if (first != 0) {
        const u32 tail = frame.at(0x8u);
        call_set(rt, ctx, 0x08AAE358u, {tail, source});
        const u32 r = word(rt, frame.at(0x8u));
        if (r == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB39A4u});
        call_set(rt, ctx, 0x08AAECB0u, {frame.at(0xCu), r});
        call_set(rt, ctx, 0x08B89054u, {dest, frame.at(0xCu)});
        const u32 block = word(rt, frame.at(0xCu));
        const u32 header = block - 0xCu;
        ctx.gpr[4] = block - 4u;
        if (header != empty) {
            const u32 count = call_set(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu});
            ctx.gpr[4] = header;
            if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0x1u)});
        }
        call_set(rt, ctx, 0x08A5B9ECu, {tail});
        call_set(rt, ctx, 0x08BEED1Cu, {dest, 0x08CB39C8u, 2u});
    }
    ctx.gpr[16] = frame.at(0x4u);
    call_set(rt, ctx, 0x08AAE224u, {frame.at(0x4u), source});
    call_set(rt, ctx, 0x08B89054u, {dest, frame.at(0x4u)});
    const u32 block2 = word(rt, frame.at(0x4u));
    const u32 header2 = block2 - 0xCu;
    if (header2 != empty) {
        const u32 count2 = call_set(rt, ctx, 0x08B60804u, {block2 - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count2) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header2, frame.at(0x0u)});
    }
    ctx.gpr[2] = dest;
}
// 0x0881E458 (a0 = object, a2 = count, a3 = slot): when count > 0, takes two pointers from frame cells (0x0881BD98 fills each; a null one
// goes through 0x08A5BB7C with 0x08C98F48), releases them with 0x0881B068 (the results) and 0x08A5B9EC, then 0x0881B950 on the results,
// 0x08A98C1C, and the release chain 0x08A85B1C / 0x08A5BAD8 / 0x08A5B9EC on the cells the last call wrote.
void func_0881E458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x30u}, {17u, 0x24u}, {31u, 0x34u}, {19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}});
    ctx.gpr[20] = object;
    ctx.gpr[17] = slot;
    if (static_cast<s32>(count) > 0) {
        ctx.gpr[18] = frame.at(0xCu);
        call_set(rt, ctx, 0x0881BD98u, {frame.at(0xCu), ctx.gpr[5]});
        const u32 first = word(rt, frame.at(0xCu));
        ctx.gpr[16] = first;
        if (first == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
        const u32 r1 = call_set(rt, ctx, 0x0881B068u, {first});
        ctx.gpr[19] = r1;
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
        ctx.gpr[18] = frame.at(0x8u);
        call_set(rt, ctx, 0x0881BD98u, {frame.at(0x8u), slot});
        const u32 second = word(rt, frame.at(0x8u));
        ctx.gpr[16] = second;
        if (second == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
        const u32 r2 = call_set(rt, ctx, 0x0881B068u, {second});
        ctx.gpr[16] = r2;
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
        ctx.gpr[18] = frame.at(0x18u);
        call_set(rt, ctx, 0x0881B950u, {r1, r2, frame.at(0x10u), frame.at(0x14u)});
        call_set(rt, ctx, 0x08A98C1Cu, {frame.at(0x18u), 2u});
        const u32 w18 = word(rt, frame.at(0x18u));
        const u32 a1first = word(rt, frame.at(0x10u));
        ctx.gpr[16] = frame.at(0x4u);
        ctx.gpr[17] = word(rt, w18 + 0x14u);
        call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0x4u), a1first});
        if (ctx.gpr[17] != frame.at(0x4u)) call_set(rt, ctx, 0x08A5BAD8u, {ctx.gpr[17], word(rt, frame.at(0x4u))});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
        const u32 w18b = word(rt, frame.at(0x18u));
        const u32 a1b = word(rt, frame.at(0x14u));
        ctx.gpr[16] = word(rt, w18b + 0x14u) + 4u;
        call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0x0u), a1b});
        if (ctx.gpr[16] != frame.at(0x0u)) call_set(rt, ctx, 0x08A5BAD8u, {ctx.gpr[16], word(rt, frame.at(0x0u))});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
        if (object != frame.at(0x18u)) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, frame.at(0x18u))});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
    }
}
// 0x089185DC (a0 = object): the same as 0x08918998 (vtable, sub-object part, vtable and +0xC of the object), then the object is passed
// as the argument of the tail call 0x08B64654.
void func_089185DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
        ctx.gpr[17] = object;
        put(rt, object, 0x08CC58E0u);
        const u32 sub = word(rt, object + 0x8u);
        ctx.gpr[16] = sub;
        if (sub != 0) {
            put(rt, sub + 0x2174u, 0x08CC5950u);
            put(rt, sub + 0x216Cu, 0x08CC2760u);
            put(rt, sub + 0x2164u, 0x08CC5978u);
            put(rt, sub + 0x2160u, 0x08CBF428u);
            put(rt, sub + 0x2010u, 0x08CC5990u);
            call_set(rt, ctx, 0x08925AE4u, {sub + 0x2010u});
            call_set(rt, ctx, 0x08925B48u, {sub + 0x1FD4u});
            call_set(rt, ctx, 0x0891C6B0u, {sub + 0x1D30u});
            call_set(rt, ctx, 0x0891A724u, {sub + 0x1B20u});
            put(rt, sub + 0x1920u, 0x08CC5B40u);
            call_set(rt, ctx, 0x08925FF8u, {sub + 0x1920u});
            put(rt, sub + 0x1720u, 0x08CC6020u);
            call_set(rt, ctx, 0x08925FF8u, {sub + 0x1720u});
            put(rt, sub + 0x1520u, 0x08CC59D0u);
            call_set(rt, ctx, 0x08925FF8u, {sub + 0x1520u});
            put(rt, sub + 0x1320u, 0x08CC5A28u);
            call_set(rt, ctx, 0x08925FF8u, {sub + 0x1320u});
            call_set(rt, ctx, 0x0891A344u, {sub + 0xF00u});
            put(rt, sub + 0xD00u, 0x08CC5D18u);
            call_set(rt, ctx, 0x08925FF8u, {sub + 0xD00u});
            call_set(rt, ctx, 0x0891A5B8u, {sub + 0xB00u});
            call_set(rt, ctx, 0x0891A4C4u, {sub + 0x900u});
            call_set(rt, ctx, 0x0891A344u, {sub + 0x4E0u});
            call_set(rt, ctx, 0x0891C588u, {sub + 0x290u});
            call_set(rt, ctx, 0x0891FDE8u, {sub});
            call_set(rt, ctx, 0x08B64654u, {sub});
            put(rt, object + 0x8u, 0u);
        }
        put(rt, object + 0x1Cu, 0x08CC5A80u);
        put(rt, object, 0x08CC5A98u);
        put(rt, object + 0xCu, 0u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
// 0x089B99E4 (a0 = object): 0x08B85EB8 formats the text on the frame (+4), the object's virtual +0x108 is called with (object, text), the
// text is released (unless it is the empty header 0x08D74FD0), then 0x089BA3DC gives a handle that is released (0x08A5BA08) and stored at
// object +0x38 (the old one is released by 0x08A5B930); 0x08B8850C, 0x08B8D51C (x4) finish the object.
void func_089B99E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    ctx.gpr[18] = self;
    ctx.gpr[16] = frame.at(0x4u);
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x108u);
    ctx.gpr[17] = method;
    call_set(rt, ctx, 0x08B85EB8u, {frame.at(0x4u), 0x08CA5B6Cu, frame.at(0x1u)});
    call_set(rt, ctx, method, {self, frame.at(0x4u)});
    const u32 data = word(rt, frame.at(0x4u));
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    ctx.gpr[4] = data - 4u;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = header;
        ctx.gpr[5] = frame.at(0x0u);
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    } else {
        ctx.gpr[5] = 0xFFFFFFFFu;
    }
    call_here(rt, ctx, 0x089BA3DCu);
    const u32 fresh = ctx.gpr[2];
    ctx.gpr[16] = fresh;
    ctx.gpr[4] = fresh;
    if (fresh != 0) call_set(rt, ctx, 0x08A5BA08u, {fresh});
    const u32 old = word(rt, self + 0x38u);
    ctx.gpr[4] = old;
    if (old != 0) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, self + 0x38u, fresh);
    call_set(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x089B98C8u});
    call_set(rt, ctx, 0x08B8D51Cu, {self, 0x08CA5B78u, 0x089B9794u, 0u});
    call_set(rt, ctx, 0x08B8D51Cu, {self, 0x08CA5B80u, 0x089B9700u, 0u});
    call_set(rt, ctx, 0x08B8D51Cu, {self, 0x08CA5B88u, 0x089B9794u, 0u});
    call_set(rt, ctx, 0x08B8D51Cu, {self, 0x08CA5B94u, 0x089B9700u, 0u});
}
// 0x0883E9A8 (a0 = object, a1 = count, a2 = slot): when count > 0, the slot's pointer goes through 0x08A6BF34 (cell) and 0x08A76F20; the
// pointed object's virtual +0x50 (when the 0x08A76F20 result is 0) or +0x0C (otherwise) runs first, then 0x08A5DEE8 (frame +8 or +4, 4 args) and the release chain
// 0x08A5BAD8 / 0x08A5B9EC; in the second case 0x08930308, then the header at frame +0xC is released unless it is the empty one.
void func_0883E9A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 ptr = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {16u, 0x10u}, {31u, 0x1Cu}, {17u, 0x14u}});
    ctx.gpr[18] = object;
    ctx.gpr[16] = ptr;
    if (static_cast<s32>(count) > 0) {
        const u32 cell = word(rt, ptr);
        ctx.gpr[17] = cell;
        if (cell == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
        call_here(rt, ctx, 0x08A6BF34u);
        const u32 second = ctx.gpr[2];
        const u32 test = call_set(rt, ctx, 0x08A76F20u, {cell, second});
        const u32 target = word(rt, ptr);
        ctx.gpr[16] = target;
        if (test == 0) {
            if (target == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
            const u32 vtable = word(rt, target);
            ctx.gpr[16] = frame.at(0x8u);
            ctx.gpr[3] = vtable;  // the high word of a method that returns none
            const u32 r = call_set(rt, ctx, word(rt, vtable + 0x50u), {target});
            call_set(rt, ctx, 0x08A5DEE8u, {frame.at(0x8u), ctx.gpr[5], r, ctx.gpr[3]});
            if (object != frame.at(0x8u)) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, frame.at(0x8u))});
            call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
        } else {
            if (target == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
            const u32 vtable = word(rt, target);
            ctx.gpr[16] = frame.at(0x4u);
            ctx.gpr[3] = vtable;  // v1 runs through both calls to the value's high word
            call_set(rt, ctx, word(rt, vtable + 0xCu), {frame.at(0xCu), target});
            const u32 r2 = call_set(rt, ctx, 0x08930308u, {word(rt, frame.at(0xCu))});
            call_set(rt, ctx, 0x08A5DEE8u, {frame.at(0x4u), ctx.gpr[5], r2, ctx.gpr[3]});
            if (object != frame.at(0x4u)) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, frame.at(0x4u))});
            call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
            const u32 data = word(rt, frame.at(0xCu));
            const u32 header = data - 0xCu;
            if (header != 0x08D74FD0u) {
                const u32 count2 = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
                if (static_cast<s32>(count2) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
            }
        }
    }
}
// 0x08A53D4C (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08CAF5A0, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08A5261C() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then 0x08B8850C(object, 0x08CF6F14, 0x08A54FA4), 0x08B8A004(object, 0x08CF6F24, 0x08A53C58) and 0x08B87108(object, 0x08CAF5AC,
// 0x08A53814); the two 8-byte pairs at 0x08C8E9C0 (frame +0x10) and 0x08C8E9B8 (frame +8) go to 0x08C1DCAC(object, 0x08CAF5B4, +0x10, +8).
void func_08A53D4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}, {17u, 0x24u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CAF5A0u, frame.at(0x1u)});
    call_set(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call_set(rt, ctx, 0x08A5261Cu, {});
    ctx.gpr[16] = handle;
    if (handle != 0u) call_set(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call_set(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A54FA4u});
    call_set(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A53C58u});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CAF5ACu, 0x08A53814u});
    auto copy_pair = [&](u32 source, u32 slot) {
        put(rt, frame.at(slot), word(rt, source));
        put(rt, frame.at(slot + 0x4u), word(rt, source + 0x4u));
    };
    copy_pair(0x08C8E9C0u, 0x10u);
    copy_pair(0x08C8E9B8u, 0x8u);
    call_set(rt, ctx, 0x08C1DCACu, {object, 0x08CAF5B4u, frame.at(0x10u), frame.at(0x8u)});
}
// 0x08A1F8FC (a0 = object, a1 = count, a2 = slot): the same as 0x08A1FCEC except its virtual calls: with test set (virtual +0x40)
// the result goes to 0x08ABE53C with (v1 of the call, frame +0xC, 0x80); with test clear (virtual +0x3C) to 0x08ABE760 (frame +0xC, 0x80).
void func_08A1F8FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 ptr = ctx.gpr[6];
    GuestFrame frame(ctx, 0xA0u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x98u}, {16u, 0x90u}, {31u, 0x9Cu}, {17u, 0x94u}});
    ctx.gpr[18] = object;
    ctx.gpr[16] = ptr;
    if (static_cast<s32>(count) > 0) {
        const u32 cell = word(rt, ptr);
        ctx.gpr[17] = cell;
        if (cell == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
        call_here(rt, ctx, 0x08A82A5Cu);
        const u32 second = ctx.gpr[2];
        const u32 test = call_set(rt, ctx, 0x08A76F20u, {cell, second});
        const u32 target = word(rt, ptr);
        ctx.gpr[16] = target;
        if (test != 0) {
            if (target == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
            const u32 vtable = word(rt, target);
            ctx.gpr[17] = frame.at(0xCu);
            ctx.gpr[3] = vtable; // a method that returns only v0 hands the vtable on as the high word
            const u32 r = call_set(rt, ctx, word(rt, vtable + 0x40u), {target});
            call_set(rt, ctx, 0x08ABE53Cu, {r, ctx.gpr[3], frame.at(0xCu), 0x80u});
        } else {
            if (target == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
            const u32 vtable = word(rt, target);
            ctx.gpr[17] = frame.at(0xCu);
            const u32 r = call_set(rt, ctx, word(rt, vtable + 0x3Cu), {target});
            call_set(rt, ctx, 0x08ABE760u, {r, frame.at(0xCu), 0x80u});
        }
        ctx.gpr[16] = frame.at(0x4u);
        ctx.gpr[17] = frame.at(0x8u);
        call_set(rt, ctx, 0x08B85EB8u, {frame.at(0x4u), frame.at(0xCu), frame.at(0x1u)});
        call_set(rt, ctx, 0x08A6D2D4u, {frame.at(0x8u), frame.at(0x4u)});
        const u32 cell2 = word(rt, frame.at(0x8u));
        if (object != frame.at(0x8u)) call_set(rt, ctx, 0x08A5BAD8u, {object, cell2});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
        const u32 data = word(rt, frame.at(0x4u));
        const u32 header = data - 0xCu;
        if (header != 0x08D74FD0u) {
            const u32 count2 = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(count2) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    }
}
// 0x089E7AF4 (a0 = self, a1, a2, a3): 0x08969188 and 0x08B344E0 are called first; 0x089E6B00(a1) gives a limit and the flag is
// 0 <= a2 < limit (signed). With the flag: 0x089E5814(a1, a2) and, when self is not its +0xC, 0x08A5BAD8. Then 0x08B3457C, v0 = self, and
// with a3 != 0 and a non-zero word at self the result is that word; otherwise 0x089E5D98, 0x08A77444, 0x08969244, 0x08A5BAD8 and 0x08A5B9EC
// (x3) release the frame cells and 0x089E778C(a1, a2, a3, self) runs; v0 = self.
void func_089E7AF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[19] = G[5]; G[5] = 0x08CF6ED8u; G[20] = 0x08CF0000u; G[21] = G[7]; G[18] = G[6]; G[17] = G[4]; call_here(rt, ctx, 0x08969188u); G[4] = 0x08CF575Cu; call_here(rt, ctx, 0x08B344E0u); G[4] = G[19]; G[16] = ~G[18]; call_here(rt, ctx, 0x089E6B00u); G[16] >>= 31; G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[16] &= G[2]; G[4] = G[19]; if (G[16] != 0u) { G[5] = G[18]; call_here(rt, ctx, 0x089E5814u); G[3] = G[2]; G[2] += 0xCu; if (G[17] != G[2]) { G[5] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } } G[4] = 0x08CF575Cu; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; if (G[16] != 0u && G[21] != 0u) { G[2] = word(rt, G[17]); bool empty = G[2] == 0u; G[2] = G[17]; if (empty) { G[4] = frame.at(0u); G[5] = G[19]; call_here(rt, ctx, 0x089E5D98u); G[16] = word(rt, frame.at(0u)); G[20] = frame.at(4u); if (G[16] == 0u) { G[4] = 0x08CA7A08u; call_here(rt, ctx, 0x08A5BB7Cu); } G[5] = G[16]; G[4] = G[20]; G[16] = frame.at(8u); call_here(rt, ctx, 0x08A77444u); G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08969244u); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; G[5] = G[18]; G[6] = G[21]; G[7] = G[17]; call_here(rt, ctx, 0x089E778Cu); G[2] = G[17]; } } G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[21] = word(rt, frame.at(0x24u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x08A7C6D4 (a3 = slot, a2 = mode): 0x08A7C3A4 fills a frame cell (+0x10); mode 1 reads the object from the slot and calls its virtual
// +0x5C with (+0xC, object), then 0x08A76AA0, 0x08C2045C (cell, +0xC, +8) and releases +8 and +0xC; mode 2 does the same through the slot's
// object with (+4, object) and 0x08A76ABC, 0x08C2045C and 0x08A69D68. Other modes only release the cell. Ends with 0x08A5B9EC on the cell.
void func_08A7C6D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[6];
    const u32 slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x30u}, {18u, 0x28u}, {16u, 0x20u}, {31u, 0x34u}, {19u, 0x2Cu}, {17u, 0x24u}});
    ctx.gpr[20] = frame.at(0x10u);
    ctx.gpr[18] = slot;
    ctx.gpr[16] = mode;
    call_set(rt, ctx, 0x08A7C3A4u, {frame.at(0x10u), ctx.gpr[5]});
    if (mode == 1) {
        const u32 first = word(rt, frame.at(0x10u));
        ctx.gpr[19] = first;
        if (first == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB1360u});
        const u32 obj = word(rt, slot);
        ctx.gpr[16] = obj;
        if (obj == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB1350u});
        const u32 vtable = word(rt, obj);
        ctx.gpr[17] = frame.at(0xCu);
        ctx.gpr[16] = frame.at(0x8u);
        call_set(rt, ctx, word(rt, vtable + 0x5Cu), {frame.at(0xCu), obj});
        call_set(rt, ctx, 0x08A76AA0u, {frame.at(0x8u)});
        call_set(rt, ctx, 0x08C2045Cu, {first, frame.at(0xCu), frame.at(0x8u)});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
        call_set(rt, ctx, 0x08A69D68u, {frame.at(0xCu)});
    } else if (mode == 2) {
        const u32 first = word(rt, frame.at(0x10u));
        ctx.gpr[19] = first;
        if (first == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB1360u});
        const u32 obj = word(rt, slot);
        ctx.gpr[17] = obj;
        if (obj == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB1350u});
        const u32 vtable = word(rt, obj);
        ctx.gpr[16] = frame.at(0x4u);
        call_set(rt, ctx, word(rt, vtable + 0x5Cu), {frame.at(0x4u), obj});
        call_set(rt, ctx, 0x08A76ABCu, {frame.at(0x0u), slot + 0x4u});
        call_set(rt, ctx, 0x08C2045Cu, {first, frame.at(0x4u), frame.at(0x0u)});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
        call_set(rt, ctx, 0x08A69D68u, {frame.at(0x4u)});
    }
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
}
// 0x08A84B28 (a0 = object): 0x08B85EB8 formats the text on the frame (+4), the object's virtual +0x108 is called with (object, text),
// the text is released (unless it is the empty header 0x08D74FD0), 0x08A5CF74 gives a handle that is released (0x08A5BA08) and stored at
// object +0x38 (the old one is released by 0x08A5B930); then 0x08C2A004 twice with the two 16-byte blocks of the frame (+0x20/+0x18, +0x10/+8).
void func_08A84B28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x3Cu}, {18u, 0x38u}, {16u, 0x30u}, {17u, 0x34u}});
    ctx.gpr[18] = object;
    ctx.gpr[16] = frame.at(0x4u);
    const u32 vtable = word(rt, object);
    const u32 method = word(rt, vtable + 0x108u);
    ctx.gpr[17] = method;
    call_set(rt, ctx, 0x08B85EB8u, {frame.at(0x4u), 0x08CB176Cu, frame.at(0x1u)});
    call_set(rt, ctx, method, {object, frame.at(0x4u)});
    const u32 data = word(rt, frame.at(0x4u));
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    ctx.gpr[4] = data - 4u;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = header;
        ctx.gpr[5] = frame.at(0x0u);
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    } else {
        ctx.gpr[5] = 0xFFFFFFFFu;
    }
    call_here(rt, ctx, 0x08A5CF74u);
    const u32 handle = ctx.gpr[2];
    ctx.gpr[16] = handle;
    ctx.gpr[4] = handle;
    if (handle != 0) call_set(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    ctx.gpr[4] = old;
    if (old != 0) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    const u32 v0a = word(rt, 0x08C8F364u);
    const u32 t0a = word(rt, 0x08C8F368u);
    const u32 t1a = word(rt, 0x08C8F360u);
    const u32 v1a = word(rt, 0x08C8F35Cu);
    put(rt, frame.at(0x20u), v0a);
    put(rt, frame.at(0x24u), t0a);
    put(rt, frame.at(0x18u), v1a);
    put(rt, frame.at(0x1Cu), t1a);
    call_set(rt, ctx, 0x08C2A004u, {object, 0x08CB177Cu, frame.at(0x20u), frame.at(0x18u)});
    const u32 v0b = word(rt, 0x08C8F354u);
    const u32 t0b = word(rt, 0x08C8F358u);
    const u32 t1b = word(rt, 0x08C8F350u);
    const u32 v1b = word(rt, 0x08C8F34Cu);
    put(rt, frame.at(0x10u), v0b);
    put(rt, frame.at(0x14u), t0b);
    put(rt, frame.at(0x8u), v1b);
    put(rt, frame.at(0xCu), t1b);
    call_set(rt, ctx, 0x08C2A004u, {object, 0x08CB1784u, frame.at(0x10u), frame.at(0x8u)});
}
void func_08A95220(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x14u), G[17]); G[22] = G[5]; G[20] = G[7]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); G[18] = G[4]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[20]); G[19] = G[2]; if (G[16] == 0u) { G[4] = 0x08CB211Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[19] + G[2]; G[4] = frame.at(0u); G[21] = G[2]; call_here(rt, ctx, 0x08A951B8u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CB2180u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[18]); G[5] = word(rt, G[17]); G[4] = G[18]; G[2] = word(rt, G[3] + 0xDCu); G[16] = word(rt, G[5] + 0xE0u); G[5] = 0u; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[17]; G[5] = 0u; G[7] = G[19]; call_here(rt, ctx, G[16]); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CB2180u; call_here(rt, ctx, 0x08A5BB7Cu); } G[2] = word(rt, G[17]); G[16] = word(rt, G[20]); G[18] = word(rt, G[2] + 0xE0u); if (G[16] == 0u) { G[4] = 0x08CB211Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[17]; G[5] = G[19]; G[7] = G[21]; call_here(rt, ctx, G[18]); G[5] = word(rt, frame.at(0u)); if (G[22] != frame.at(0u)) { G[4] = G[22]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[22] = word(rt, frame.at(0x28u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[21] = word(rt, frame.at(0x24u)); G[17] = word(rt, frame.at(0x14u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_306
} // namespace gt::game

#define HOT306(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_306::name, gt::ReturnKind::kind)
HOT306(0x0898071Cu, func_0898071C, Word);
HOT306(0x089905CCu, func_089905CC, Word);
HOT306(0x0898B53Cu, func_0898B53C, Word);
HOT306(0x08A1FCECu, func_08A1FCEC, Word);
HOT306(0x08918998u, func_08918998, Word);
HOT306(0x08805D9Cu, func_08805D9C, Word);
HOT306(0x08AAECB0u, func_08AAECB0, Word);
HOT306(0x0881E458u, func_0881E458, Word);
HOT306(0x089185DCu, func_089185DC, Word);
HOT306(0x089B99E4u, func_089B99E4, Word);
HOT306(0x0883E9A8u, func_0883E9A8, Word);
HOT306(0x08A53D4Cu, func_08A53D4C, Word);
HOT306(0x08A1F8FCu, func_08A1F8FC, Word);
HOT306(0x089E7AF4u, func_089E7AF4, Word);
HOT306(0x08A7C6D4u, func_08A7C6D4, Word);
HOT306(0x08A84B28u, func_08A84B28, Word);
// HOT306(0x08A95220u, func_08A95220, Word);  // no comparable synthetic case yet
