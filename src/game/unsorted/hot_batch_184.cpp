// Hot batch 184: nineteen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_184 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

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

// Call the virtual at `slot` of every object on the intrusive list whose head is the word at `head` (v0 starts as the `lui` half).
void walk_global_list(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 head, u32 slot) {
    ctx.gpr[2] = high_half(head);
    for (u32 node = word(rt, head); node != 0u; node = word(rt, node)) {
        const u32 object = word(rt, node + 4u);
        call_indirect(rt, ctx, word(rt, word(rt, object) + slot), {object});
    }
}
// A vtable, a flag at +4 and a handle at +8 returned by 0x08B61BD0(&{value}) (frame slot).
void construct_with_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 slot) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 4u, ctx.gpr[6] != 0u ? 1u : 0u);
    put(rt, self, vtable);
    put(rt, slot, ctx.gpr[5]);
    put(rt, self + 8u, call(rt, ctx, 0x08B61BD0u, {slot}));
}

// A vtable, flag/value fields and 0x...(self, 0, 0): `flag_at_4` is a1 != 0 (or a2 != 0 in the second layout).
void construct_flag_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 value_at_4, u32 value_at_8, u32 init) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 4u, value_at_4);
    put(rt, self, vtable);
    put(rt, self + 8u, value_at_8);
    call(rt, ctx, init, {self, 0u, 0u});
}
// `0x08966174(self)` accepts, and every bit of `mask` is set in the word +0x30 of word(self + 0x80).
void state_has_all(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 mask) {
    const u32 self = ctx.gpr[4];
    u32 result = 1u;
    if (call(rt, ctx, 0x08966174u, {self}) == 0u) result = 0u;
    else if ((word(rt, word(rt, self + 0x80u) + 0x30u) & mask) != mask) result = 0u;
    ctx.gpr[2] = result;
}
// `base(self, kind, a1)`, then the vtable; the caller tail-calls 0x08A90480(self + 0xC, a2).
void construct_kind(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 kind, u32 vtable) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A644FCu, {self, kind, ctx.gpr[5]});
    put(rt, self, vtable);
}
// Handler at +0x14 (when set) called on the object at +0xC; the caller tail-calls 0x08A5BB5C.
void run_handler(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 handler = word(rt, self + 0x14u);
    ctx.gpr[2] = vtable;
    put(rt, self, vtable);
    if (handler != 0u) {
        const u32 object = word(rt, self + 0xCu);
        if (object != 0u) call_indirect(rt, ctx, handler, {object});
    }
}
// The object at word(owner + 0x1C), or word(word(owner + 0x18) + 0xC) with the "missing" complaint when that is unset.
u32 owner_target(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 owner, u32 text) {
    const u32 direct = word(rt, owner + 0x1Cu);
    ctx.gpr[2] = direct;
    if (direct != 0u) return direct;
    const u32 holder = word(rt, owner + 0x18u);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {text});
    return word(rt, holder + 0xCu);
}
// Call the virtual at +0xC of every object on the global list at 0x08CFFA28 (v0 starts as the `lui` half).
void walk_objects(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = high_half(0x08CFFA28u);
    for (u32 node = word(rt, 0x08CFFA28u); node != 0u; node = word(rt, node + 4u)) {
        const u32 object = word(rt, node);
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
    }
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

void func_08805BC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    constexpr u32 kHolder = 0x08CE28A0u;
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A5BCFCu);
    call(rt, ctx, 0x08A9BA9Cu, {slot, 0x08CF6ED8u});
    ctx.gpr[2] = kHolder;
    if (slot != kHolder) call(rt, ctx, 0x08A5BAD8u, {kHolder, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_08809574(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08808F2Cu, {slot, ctx.gpr[5], ctx.gpr[6], 0u, 0x08808640u});
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_0885D480(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (source == 0u) {
            ctx.gpr[4] = self + 4u;
            ctx.gpr[6] = 0x11u;
        } else {
            call(rt, ctx, 0x08B7C830u, {self + 4u, source, 0x10u});
            set_byte(rt, self + 0x13u, 0u);
            return;
        }
    }
    tail_call(ctx, 0x08B36018u, {self + 4u, source, 0x11u});
}
void func_0887C89C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 size = ctx.gpr[4];
    const u32 block = call(rt, ctx, 0x08B2B4D8u, {0x10u, size});
    call(rt, ctx, 0x08B36018u, {block, 0u, size});
    ctx.gpr[2] = block;
}
void func_0887D034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 block = call(rt, ctx, 0x0887C89Cu, {0x3FCu});
    put(rt, self, block);
    if (block != 0u) call(rt, ctx, 0x0887CDA4u, {block});
    put(rt, self + 4u, block);
}
// func_0887D034 with other constants:
void func_0887D0A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 block = call(rt, ctx, 0x0887C89Cu, {0x3FCu});
    put(rt, self, block);
    if (block != 0u) call(rt, ctx, 0x0887CDA4u, {block});
    put(rt, self + 4u, block);
}
void func_088A4218(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    u32 result = 0u;
    if (call_indirect(rt, ctx, word(rt, word(rt, self) + 0x64u), {self}) != 0u && byte_at(rt, self + 0x2F8u) != 0u)
        result = byte_at(rt, word(rt, self + 0x1E4u) + 0x43Fu);
    ctx.gpr[2] = result;
}
void func_088A444C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, self + offset, 0u);
    const u32 owner = word(rt, ctx.gpr[5] + 0x18u);
    if (owner != 0u) call(rt, ctx, 0x08955358u, {owner, self});
    ctx.gpr[2] = self;
}
void func_088A7398(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 argument = ctx.gpr[4];
    const u32 block = call(rt, ctx, 0x08B62344u, {0x4D8u});
    call(rt, ctx, 0x088A7310u, {block});
    call(rt, ctx, 0x088A5450u, {block, argument});
    ctx.gpr[2] = block;
}
void func_088D0A14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.fpr[12] = float_at(rt, self + 0xCu);
    const u32 previous = word(rt, self + 0x2Cu);
    const u32 current = call(rt, ctx, 0x088FB1B4u, {ctx.gpr[5]});
    put(rt, self + 0x2Cu, current);
    if (previous != current) {
        ctx.gpr[2] = 1u;
        set_byte(rt, self + 0x34u, 1u);
        put(rt, self + 0x30u, previous);
    }
}
void func_088D0D78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[6];
    set_byte(rt, self + 0x59u, byte_at(rt, self + 0x58u));
    const u32 object = call(rt, ctx, 0x088DCD28u, {argument});
    if (object != 0u) set_byte(rt, self + 0x58u, call_indirect(rt, ctx, word(rt, word(rt, object) + 0x20u), {object}));
}
void func_088D435C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 base = ctx.gpr[4];
    if (base != 0u)
        for (u32 index = 3u; index != 0u; --index) call(rt, ctx, 0x08B09290u, {base + (index - 1u) * 0x28u});
}
void func_088D44BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 destination = ctx.gpr[4];
    u32 source = ctx.gpr[5];
    for (; source != ctx.gpr[5] + 0x80u; source += 0x10u, destination += 0x10u) {
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        const u32 third = word(rt, source + 8u);
        const u32 fourth = word(rt, source + 0xCu);
        put(rt, destination, first);
        put(rt, destination + 4u, second);
        put(rt, destination + 8u, third);
        put(rt, destination + 0xCu, fourth);
    }
    const u32 tail_high = word(rt, source + 4u);
    const u32 tail_low = word(rt, source);
    put(rt, destination + 4u, tail_high);
    put(rt, destination, tail_low);
    ctx.gpr[2] = tail_high;
}
void func_088D8074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x148u);
    if (object != 0u) call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    ctx.gpr[2] = 0u;
    put(rt, self + 0x708u, 0u);
    put(rt, self + 0x70Cu, 0u);
}
void func_088DC8C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = word(rt, self + 0xC0u) + ctx.gpr[5] * 0x2F8u;
    u32 result = 1u;
    if (word(rt, record + 0x1Cu) != 0u && (word(rt, record + 0x2E4u) == 0u || byte_at(rt, self + 0x5BCu) == 0u)) result = 0u;
    ctx.gpr[2] = result;
}
void func_088E72E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    u32 result = 0u;
    const u32 owner = word(rt, self + 8u);
    if (owner != 0u) {
        const u32 table = call(rt, ctx, 0x088DF13Cu, {owner, word(rt, self + 4u)});
        result = word(rt, (index << 2) + table + 0x144u);
    }
    ctx.gpr[2] = result;
}
void func_088E8348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    u32 result = 1u;
    if (word(rt, self + 0x1Cu) != 0u) {
        result = 0u;
        if (word(rt, self + 0x2E4u) != 0u && word(rt, self + 0x24u) != 0u)
            result = byte_at(rt, call(rt, ctx, 0x088E7EA0u, {self}) + 5u) != 0u ? 1u : 0u;
    }
    ctx.gpr[2] = result;
}
void func_088F1C40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 owner = word(rt, self + 8u);
    ctx.gpr[2] = byte_at(rt, owner + 0x9C4u);
    if (ctx.gpr[2] == 0u) {
        const u32 found = call(rt, ctx, 0x088F61C0u, {owner + 0x844u, 0x80u});
        ctx.gpr[2] = 1u;
        if (found != 0u) set_byte(rt, word(rt, self + 8u) + 0x9C4u, 1u);
    }
}
void func_088F2CEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    put(rt, self + 0x28u, 0xFFFFFFFFu);
    put(rt, self + 0x24u, argument);
    ctx.gpr[2] = argument;
    if (argument != 0u) put(rt, self + 0x28u, call(rt, ctx, 0x08AF6EA8u, {argument, 0x08CA0B7Cu}));
}
void func_088FBBB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        target = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x30u), {self, argument});
    }
    if (target != 0u) tail_call(ctx, 0x08961374u, {target + 0x540u, argument});
}
void func_0890B06C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    constexpr u32 kTable = 0x08CDD7E8u;
    constexpr u32 kEnd = kTable + 8u;
    put(rt, frame.at(0x0u), ctx.gpr[4]);
    const u32 found = call(rt, ctx, 0x08BDA464u, {kTable, kEnd, frame.at(0x0u)});
    ctx.gpr[2] = found != kEnd ? word(rt, found + 4u) : 0xFFFFFFFFu;
}
void release_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 4u);
    put(rt, self, 0x08CC6110u);
    ctx.gpr[2] = 0x08CC6110u;
    if (object != 0u) {
        call_indirect(rt, ctx, word(rt, word(rt, object) + 4u), {object});
        put(rt, self + 4u, 0u);
    }
}
void func_08925F98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { release_object(rt, ctx); }
void func_08926250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { release_object(rt, ctx); }
void func_08938638(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, self + 4u);
        put(rt, self, 0x08CC67E8u);
        ctx.gpr[2] = 0x08CC67E8u;
        if (object != 0u) call(rt, ctx, 0x08938E48u, {object});
        call(rt, ctx, 0x0893A068u, {self + 0x28u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_0880AE0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x0880AD24u); G[4] = 0x08C98334u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = word(rt, G[16] + 0xE8u); call_here(rt, ctx, 0x0880AA94u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// (a0 - a1) / (a2 - a3) as a float, where the numerator is the (a0 - a1) - a3 or (a0 - a1) + a3 that the sign of a0 - a1
// selects (0 when the selected one is on the other side of zero).
void func_0887BF80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const u32 x = ctx.gpr[4] - ctx.gpr[5];
    const u32 low = x - ctx.gpr[7];
    const u32 high = x + ctx.gpr[7];
    float numerator = 0.0f;
    if (static_cast<s32>(x) > 0) {
        if (static_cast<s32>(low) >= 0) numerator = static_cast<float>(static_cast<s32>(low));
    } else if (static_cast<s32>(high) <= 0) {
        numerator = static_cast<float>(static_cast<s32>(high));
    }
    ctx.gpr[6] -= ctx.gpr[7];
    ctx.gpr[4] = x;
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
    ctx.fpr[2] = numerator;
    ctx.fpr[0] = numerator / static_cast<float>(static_cast<s32>(ctx.gpr[6]));
}
void func_088B160C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC3050u; G[3] = 5u; G[7] = word(rt, G[4]); put(rt, frame.at(8u), G[5]); G[8] = G[4]; G[6] = frame.at(0u); put(rt, frame.at(4u), 5u); G[4] = G[7]; put(rt, frame.at(0u), G[2]); G[3] = word(rt, G[7]); G[2] = word(rt, G[3] + 0x30u); G[5] = word(rt, G[8] + 4u); call_here(rt, ctx, G[2]); }
// The signed byte at a0 + 1 as a float, times 0.01, plus 1.0 and not below 0.1, times f12.
void func_088BD23C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 value = sext(load8(ctx.gpr[4] + 1u), 8u);
    ctx.gpr[4] = value;
    const float scaled = psp_mul(static_cast<float>(static_cast<s32>(value)), std::bit_cast<float>(0x3C23D70Au)) + 1.0f;
    const float floor_value = std::bit_cast<float>(0x3DCCCCCDu);
    ctx.fpr[0] = psp_mul(scaled < floor_value ? floor_value : scaled, ctx.fpr[12]);
}
void func_088CF4AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[1] = float_at(rt, G[4] + 0x2Cu); G[1] = 0x3F800000u; ctx.fpr[2] = 1.0f; if (!(ctx.fpr[12] <= ctx.fpr[1])) { ctx.fpr[0] = float_at(rt, G[4] + 0x30u); ctx.fpr[2] = 0.0f; const bool past = ctx.fpr[0] <= ctx.fpr[12]; ctx.fpr[1] = ctx.fpr[0] - ctx.fpr[1]; ctx.fpr[12] = ctx.fpr[0] - ctx.fpr[12]; if (!past) { ctx.fpr[0] = 1.0f; ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[1]; ctx.fpr[2] = psp_mul(ctx.fpr[12], ctx.fpr[0]); } } ctx.fpr[0] = ctx.fpr[2]; }
// 0 when word(a0 + 0xC0) < word(a0 + 0x64) (signed); otherwise word(a0 + 0xB8) as a float times the float result of
// 0x088CF8B0, truncated toward zero. f20 is the caller's and comes back unchanged.
void func_088CF978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float saved_f20 = ctx.fpr[20];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, frame.at(0x10u), bits_of(saved_f20));
        const u32 self = ctx.gpr[4];
        const bool below = static_cast<s32>(word(rt, self + 0xC0u)) < static_cast<s32>(word(rt, self + 0x64u));
        ctx.gpr[6] = 0u;
        if (!below) {
            ctx.fpr[0] = float_at(rt, self + 0xB8u);
            ctx.fpr[20] = static_cast<float>(static_cast<s32>(bits_of(ctx.fpr[0])));
            call_here(rt, ctx, 0x088CF8B0u);
            ctx.fpr[20] = psp_mul(ctx.fpr[20], ctx.fpr[0]);
            result = static_cast<u32>(trunc_w_s(ctx.fpr[20]));
        }
        ctx.gpr[6] = result;
        ctx.gpr[2] = result;
    }
    ctx.fpr[20] = saved_f20;
}
void func_088D0C80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[4] = G[5]; call_here(rt, ctx, 0x088D201Cu); ctx.fpr[0] = 60.0f; ctx.fpr[20] = ctx.fpr[20] / ctx.fpr[0]; G[1] = 0x447A0000u; ctx.fpr[1] = 1000.0f; ctx.fpr[20] = psp_mul(ctx.fpr[20], ctx.fpr[1]); G[3] = static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[20])); ctx.fpr[0] = std::bit_cast<float>(G[3]); } ctx.fpr[20] = f20; G[2] += G[3]; }
// (count at +0x40 minus start at +0x38) / 59.94 as a float, truncated toward zero; -1 when the count is 0.
void func_088DADB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = word(rt, self + 0x40u);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = count;
    if (count == 0u) return;
    const u32 start = word(rt, self + 0x38u);
    const u32 span = count - start;
    ctx.gpr[2] = start;
    ctx.gpr[3] = span;
    ctx.fpr[0] = std::bit_cast<float>(span);
    ctx.fpr[1] = static_cast<float>(static_cast<s32>(span));
    ctx.fpr[12] = ctx.fpr[1] / std::bit_cast<float>(0x426FC28Fu);
    call_here(rt, ctx, 0x08B661E8u);
    const u32 whole = static_cast<u32>(trunc_w_s(ctx.fpr[0]));
    ctx.gpr[2] = whole;
    ctx.fpr[0] = std::bit_cast<float>(whole);
}
// Stores a2, a3, a1 (halfword) and t0, t1 (bytes) in a frame at sp, then calls the virtual at +0xF4 of the object at +0x538
// of a0 with (object, 0, -1, 5, sp, 0x10) as its arguments.
void func_088ED088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 t1 = ctx.gpr[9];
    put(rt, frame.at(0u), a2);
    put(rt, frame.at(4u), a3);
    store16(frame.at(8u), a1);
    store8(frame.at(0xAu), t0);
    store8(frame.at(0xBu), t1);
    const u32 object = word(rt, ctx.gpr[4] + 0x538u);
    const u32 target = word(rt, word(rt, object) + 0xF4u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0xFFFFFFFFu;
    ctx.gpr[7] = 5u;
    ctx.gpr[8] = frame.at(0u);
    ctx.gpr[9] = 0x10u;
    call_indirect(rt, ctx, target, {});
}
// Dispatch through the 8-byte entry (target, flags) of the table at 0x08CDD78C selected by byte +0x100 of a0. A zero target
// returns. Otherwise a0 moves by flags >> 1, and with flags bit 0 set the target is first read through the word at a0 + target.
// Then it jumps to the target.
void func_088F7490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 entry = (static_cast<u32>(load8(ctx.gpr[4] + 0x100u)) << 3) + 0x08CDD78Cu;
    ctx.gpr[2] = entry;
    u32 target = word(rt, entry);
    const u32 flags = word(rt, entry + 4u);
    ctx.gpr[3] = flags;
    ctx.gpr[25] = target;
    if (target == 0u) return;
    ctx.gpr[7] = sra(flags, 1u);
    ctx.gpr[4] += ctx.gpr[7];
    ctx.gpr[3] = flags & 1u;
    if ((flags & 1u) != 0u) {
        ctx.gpr[2] = word(rt, ctx.gpr[4]) + target;
        target = word(rt, ctx.gpr[2]);
    }
    ctx.gpr[25] = target;
    jump(ctx, target);
}
// Dispatch through the 8-byte entry (target, flags) of the table at 0x08CDD784 selected by byte +0x100 of a0. A zero target
// returns. Otherwise a0 moves by flags >> 1, and with flags bit 0 set the target is first read through the word at a0 + target.
// Then it jumps to the target.
void func_088F74DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 entry = (static_cast<u32>(load8(ctx.gpr[4] + 0x100u)) << 3) + 0x08CDD784u;
    ctx.gpr[2] = entry;
    u32 target = word(rt, entry);
    const u32 flags = word(rt, entry + 4u);
    ctx.gpr[3] = flags;
    ctx.gpr[25] = target;
    if (target == 0u) return;
    ctx.gpr[7] = sra(flags, 1u);
    ctx.gpr[4] += ctx.gpr[7];
    ctx.gpr[3] = flags & 1u;
    if ((flags & 1u) != 0u) {
        ctx.gpr[2] = word(rt, ctx.gpr[4]) + target;
        target = word(rt, ctx.gpr[2]);
    }
    ctx.gpr[25] = target;
    jump(ctx, target);
}
// Float of the record at word(a0 + 0xC): the rows at a half-index (a1 >> 1) and its 0x360-offset record, as
// -f(0x10) - (f(0x318) - f(0x330)) + f(0xC).
void func_0893C91C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = sra(ctx.gpr[5], 1u);
    const u32 scaled = index << 2;
    const u32 record_offset = (((index << 5) - scaled + index) << 2) + 0x360u;
    const u32 base = word(rt, ctx.gpr[4] + 0xCu);
    const u32 a = base + scaled;
    const u32 b = base + record_offset;
    const float first = -float_at(rt, b + 0x10u);
    const float second = float_at(rt, a + 0x318u) - float_at(rt, a + 0x330u);
    ctx.fpr[0] = (first - second) + float_at(rt, b + 0xCu);
    ctx.gpr[5] = index;
    ctx.gpr[6] = a;
    ctx.gpr[3] = b;
    ctx.gpr[2] = record_offset;
}
// Copies the eight words of the block at a1 (+0x00..+0x1C) to fields +0x4D0..+0x4EC of the block at word(a0 + 8), and clears
// its word at +0x72C. Returns the block in v0.
void func_08945E80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[5];
    const u32 target = word(rt, ctx.gpr[4] + 8u);
    u32 words[8];
    for (unsigned i = 0; i < 8; ++i) words[i] = word(rt, source + 4u * i);
    for (unsigned i = 0; i < 8; ++i) put(rt, target + 0x4D0u + 4u * i, words[i]);
    put(rt, target + 0x72Cu, 0u);
    ctx.gpr[2] = target;
}
// For the object at word(a0 + 8) whose table at word(a0 + 0xC) has its kind byte (+0x140F) below 9 and in mask 0x166: its
// float at +0x68C grows by f12 times the table's float at +0x141C times the object's float at +0x610.
void func_089582AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4] + 0xCu);
    const u32 object = word(rt, ctx.gpr[4] + 8u);
    ctx.gpr[5] = table;
    ctx.gpr[4] = object;
    const u32 kind = load8(table + 0x140Fu);
    const u32 mask = (1u << (kind & 31u)) & 0x166u;
    const bool in_range = kind < 9u;
    ctx.gpr[2] = mask;
    ctx.gpr[3] = in_range ? 1u : 0u;
    if (!in_range || mask == 0u) return;
    ctx.fpr[0] = float_at(rt, table + 0x141Cu);
    ctx.fpr[2] = float_at(rt, object + 0x610u);
    ctx.fpr[1] = float_at(rt, object + 0x68Cu);
    ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[12]);
    ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[2]);
    ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0];
    put(rt, object + 0x68Cu, bits_of(ctx.fpr[1]));
}
// Calls 0x08959180 on a0; when the object it returns has -1 at +0x9C, that word becomes 0x08958D40's result for a0.
void func_0895936C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = self;
        call_here(rt, ctx, 0x08959180u);
        const u32 object = ctx.gpr[2];
        ctx.gpr[17] = object;
        ctx.gpr[3] = word(rt, object + 0x9Cu);
        ctx.gpr[2] = 0xFFFFFFFFu;
        ctx.gpr[4] = self;
        if (ctx.gpr[3] == ctx.gpr[2]) {
            call_here(rt, ctx, 0x08958D40u);
            put(rt, object + 0x9Cu, ctx.gpr[2]);
        }
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
}
void func_08959AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 8u); ctx.fpr[1] = float_at(rt, G[2] + 0x708u); ctx.fpr[0] = float_at(rt, G[2] + 0x6FCu); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[1]; ctx.fpr[1] = 0.0f; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[12]); G[2] = high_half(0x08CF3548u); if (ctx.fpr[1] < ctx.fpr[0]) { ctx.fpr[0] = float_at(rt, 0x08CF3548u); G[1] = 0xBC88AB7Cu; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[12], ctx.fpr[0]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[12] = ctx.fpr[12] + ctx.fpr[0]; } ctx.fpr[0] = ctx.fpr[12]; }
void func_08959B0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 8u); ctx.fpr[1] = float_at(rt, G[2] + 0x70Cu); ctx.fpr[0] = float_at(rt, G[2] + 0x700u); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[1]; ctx.fpr[1] = 0.0f; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[12]); G[2] = high_half(0x08CF3544u); if (ctx.fpr[1] < ctx.fpr[0]) { ctx.fpr[0] = float_at(rt, 0x08CF3544u); G[1] = 0xBC88AB7Cu; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[12], ctx.fpr[0]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[12] = ctx.fpr[12] + ctx.fpr[0]; } ctx.fpr[0] = ctx.fpr[12]; }
void func_08966370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    state_has_all(rt, ctx, 0x280u);
}
void func_08966434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    state_has_all(rt, ctx, 0x140u);
}
// Calls 0x08A5B9EC on a0 + 0x24 when a0 is not 0, then jumps to 0x08A5BC54 with a0, a1 = 0x2C and a2 = 4.
void func_08968F98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = self;
        ctx.gpr[4] = self + 0x24u;
        if (self != 0u) {
            call_here(rt, ctx, 0x08A5B9ECu);
            ctx.gpr[4] = self;
            ctx.gpr[5] = 0x2Cu;
            ctx.gpr[6] = 4u;
            tail = true;
        }
    }
    ctx.gpr[16] = saved_s0;
    if (tail) jump(ctx, 0x08A5BC54u);
}
void func_08994D78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC8EC0u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CC9118u; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x11Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x118u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A0298Cu); }
void func_08994DC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC8EC0u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CC9118u; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x11Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x118u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A0298Cu); }
// Calls 0x08B344E0 and 0x08B3457C on the global 0x08CF4598, with the float at +0x178 of a0 read between them; returns it in f0.
void func_08996308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kGlobal = 0x08CF4598u;
    const float saved_f20 = ctx.fpr[20];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = high_half(kGlobal);
        ctx.gpr[17] = self;
        ctx.gpr[4] = kGlobal;
        put(rt, frame.at(0x10u), bits_of(saved_f20));
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = kGlobal;
        ctx.fpr[20] = float_at(rt, self + 0x178u);
        call_here(rt, ctx, 0x08B3457Cu);
        ctx.fpr[0] = ctx.fpr[20];
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.fpr[20] = saved_f20;
}
// Calls 0x08BF738C on the block at a0 + 0x154 (its word at +8 as the second argument), then points its links at a0 + 0x158:
// +0x10 and +0xC get that address, +0x14 and +0x8 get 0.
void func_089A5314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 base = ctx.gpr[4] + 0x154u;
        const u32 head = ctx.gpr[4] + 0x158u;
        ctx.gpr[17] = head;
        ctx.gpr[16] = base;
        ctx.gpr[4] = base;
        ctx.gpr[5] = word(rt, base + 8u);
        call_here(rt, ctx, 0x08BF738Cu);
        put(rt, base + 0x10u, head);
        put(rt, base + 0x14u, 0u);
        put(rt, base + 0xCu, head);
        put(rt, base + 8u, 0u);
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
}
void func_089A56E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x170u; G[16] = G[4] + 0x16Cu; G[4] = G[16]; G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08BF7980u); put(rt, G[16] + 0x10u, G[17]); put(rt, G[16] + 0x14u, 0u); put(rt, G[16] + 0xCu, G[17]); put(rt, G[16] + 8u, 0u); } G[16] = s0; G[17] = s1; }
// Calls 0x08B344E0 and 0x08B3457C on the global 0x08CF4994, with the word at +0x18 of a0 read between them; returns it in v0.
void func_089A6EA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kGlobal = 0x08CF4994u;
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = high_half(kGlobal);
        ctx.gpr[17] = self;
        ctx.gpr[4] = kGlobal;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = kGlobal;
        ctx.gpr[18] = word(rt, self + 0x18u);
        call_here(rt, ctx, 0x08B3457Cu);
        ctx.gpr[2] = ctx.gpr[18];
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
}
// Calls 0x08B344E0 and 0x08B3457C on the global 0x08CF4994, with the word at +0x1C of a0 read between them; returns it in v0.
void func_089A6F38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kGlobal = 0x08CF4994u;
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = high_half(kGlobal);
        ctx.gpr[17] = self;
        ctx.gpr[4] = kGlobal;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = kGlobal;
        ctx.gpr[18] = word(rt, self + 0x1Cu);
        call_here(rt, ctx, 0x08B3457Cu);
        ctx.gpr[2] = ctx.gpr[18];
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
}
// Calls 0x08B344E0 and 0x08B3457C on the global 0x08CF4994, with the word at +0x14 of a0 read between them; returns it in v0.
void func_089A70D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kGlobal = 0x08CF4994u;
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = high_half(kGlobal);
        ctx.gpr[17] = self;
        ctx.gpr[4] = kGlobal;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = kGlobal;
        ctx.gpr[18] = word(rt, self + 0x14u);
        call_here(rt, ctx, 0x08B3457Cu);
        ctx.gpr[2] = ctx.gpr[18];
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
}
// Calls 0x08B344E0 on the global 0x08CF5134u, then 0x089CDFC4u on a0 and keeps its result; that result is then passed through 0x08B3457C on the
// global again, and returned in v0.
void func_089CDFF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kGlobal = 0x08CF5134u;
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = high_half(kGlobal);
        ctx.gpr[17] = self;
        ctx.gpr[4] = kGlobal;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x089CDFC4u);
        const u32 kept = ctx.gpr[2];
        ctx.gpr[17] = kept;
        ctx.gpr[4] = kGlobal;
        call_here(rt, ctx, 0x08B3457Cu);
        ctx.gpr[2] = kept;
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
}
// Calls 0x08B344E0 on the global 0x08CF5134u, then 0x089CE0F8u on a0 and keeps its result; that result is then passed through 0x08B3457C on the
// global again, and returned in v0.
void func_089CE124(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kGlobal = 0x08CF5134u;
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = high_half(kGlobal);
        ctx.gpr[17] = self;
        ctx.gpr[4] = kGlobal;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x089CE0F8u);
        const u32 kept = ctx.gpr[2];
        ctx.gpr[17] = kept;
        ctx.gpr[4] = kGlobal;
        call_here(rt, ctx, 0x08B3457Cu);
        ctx.gpr[2] = kept;
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
}
void func_089E8848(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x089BD668u); G[5] = G[2]; G[4] = G[17]; G[6] = G[16]; G[7] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x089E8408u); }
// Copies the float at a1 + 4 * a2 + 0x20 into a frame block, then calls 0x08A87EEC(block) with f12 = that float,
// 0x08A76ABC(a0, block) and 0x08A5B9EC(block); returns a0 in v0.
void func_08A03ABC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[6] <<= 2;
        ctx.gpr[5] += ctx.gpr[6];
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = self;
        const u32 block = frame.at(0u);
        ctx.gpr[4] = block;
        ctx.fpr[12] = float_at(rt, ctx.gpr[5] + 0x20u);
        call_here(rt, ctx, 0x08A87EECu);
        ctx.gpr[4] = self;
        ctx.gpr[5] = block;
        call_here(rt, ctx, 0x08A76ABCu);
        ctx.gpr[4] = block;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[2] = self;
    }
    ctx.gpr[16] = saved_s0;
}
void func_08A0AD9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 a1 = G[5];
        const u32 a2 = G[6];
        const u32 a3 = G[7];
        G[16] = a1;
        G[17] = a2;
        G[18] = a3;
        call_here(rt, ctx, 0x0896422Cu);
        G[4] = G[2];
        G[5] = a1;
        G[6] = a2;
        G[7] = a3;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    jump(ctx, 0x08B2A034u);
}
// Calls 0x0896422C with a0 unchanged, then tail-jumps to 0x08B2A034 with its result as a0 and the original a1..a3.
void func_08A135B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x10u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[4] = G[17]; G[18] = word(rt, G[16] + 0x1C0u); call_here(rt, ctx, 0x08B34B24u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A139E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x10u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[4] = G[17]; G[18] = load8(G[16] + 0x782u); call_here(rt, ctx, 0x08B34B24u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08B34888 and then 0x08B34B24 on this+0x10, reading the byte at this+0x1F7 between them; returns that byte.
void func_08A13A30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 inner = self + 0x10u;
        G[16] = self;
        G[17] = inner;
        G[4] = inner;
        call_here(rt, ctx, 0x08B34888u);
        G[4] = inner;
        const u32 flag = load8(self + 0x1F7u);
        G[18] = flag;
        call_here(rt, ctx, 0x08B34B24u);
        G[2] = flag;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Calls 0x08B344E0 and then 0x08B3457C on this+0x68, reading the word at this+0x64 between them; returns that word.
void func_08A1AA6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 inner = self + 0x68u;
        G[16] = self;
        G[17] = inner;
        G[4] = inner;
        call_here(rt, ctx, 0x08B344E0u);
        G[4] = inner;
        const u32 value = word(rt, self + 0x64u);
        G[18] = value;
        call_here(rt, ctx, 0x08B3457Cu);
        G[2] = value;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// func_08A1AA6C with other constants:
void func_08ACC8F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 inner = self + 0x60u;
        G[16] = self;
        G[17] = inner;
        G[4] = inner;
        call_here(rt, ctx, 0x08B34888u);
        G[4] = inner;
        const u32 value = word(rt, self + 0x94u);
        G[18] = value;
        call_here(rt, ctx, 0x08B34B24u);
        G[2] = value;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// func_08A1AA6C with other constants:
void func_08ACB30C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 inner = self + 0x60u;
        G[16] = self;
        G[17] = inner;
        G[4] = inner;
        call_here(rt, ctx, 0x08B34888u);
        G[4] = inner;
        const u32 value = word(rt, self + 0x90u);
        G[18] = value;
        call_here(rt, ctx, 0x08B34B24u);
        G[2] = value;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
void func_08ACC458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 inner = self + 0x60u;
        G[16] = self;
        G[17] = inner;
        G[4] = inner;
        call_here(rt, ctx, 0x08B34888u);
        G[4] = inner;
        const u32 value = word(rt, self + 0x90u);
        G[18] = value;
        call_here(rt, ctx, 0x08B34B24u);
        G[2] = value;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// func_08A1AA6C with other constants:
void func_08A17CD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4]); G[2] = G[6]; G[11] = G[5]; G[10] = word(rt, G[3]); G[3] = G[7]; G[4] = G[5]; G[5] = G[6]; G[6] = G[7]; G[7] = G[2]; G[2] = G[8]; G[8] = G[3]; if (G[10] == 0u) { G[7] = G[2]; G[8] = G[9]; } else { G[4] = G[11]; G[5] = G[2]; G[6] = G[9]; } jump(ctx, 0x08966B20u); }
// Tail-jumps to 0x08A0D048 with the arguments shifted up one register. The word behind a0 (word(word(a0))) picks the
// layout: zero shifts a1..a3 and t0 into a0..a3 and t1 into t0; non-zero passes a1 as a0, t0 as a1, t1 as a2, a2 as a3, a3 as t0.
void func_08A17EBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a0 = G[4];
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    const u32 t0 = G[8];
    const u32 t1 = G[9];
    const u32 flag = word(rt, word(rt, a0));
    G[2] = t0;
    if (flag == 0u) {
        G[4] = a1;
        G[5] = a2;
        G[6] = a3;
        G[7] = t0;
        G[8] = t1;
    } else {
        G[4] = a1;
        G[5] = t0;
        G[6] = t1;
        G[7] = a2;
        G[8] = a3;
    }
    jump(ctx, 0x08A0D048u);
}
// Calls 0x08A237A8 on this, then 0x08B35840 with a0 = 0x80 and a1 = the original a1; stores the result at this+0x6C and
// tail-jumps to 0x08AB9144 with this as a0, the result as a1 and the original a1 as a2.
void func_08A237EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 arg = G[5];
        G[16] = self;
        G[17] = arg;
        call_here(rt, ctx, 0x08A237A8u);
        G[5] = arg;
        G[4] = 0x80u;
        call_here(rt, ctx, 0x08B35840u);
        const u32 block = G[2];
        put(rt, self + 0x6Cu, block);
        G[4] = self;
        G[5] = block;
        G[6] = arg;
    }
    G[16] = s0;
    G[17] = s1;
    jump(ctx, 0x08AB9144u);
}
// 0x08A33228 (a0 = the object; v0 =): 0x08B1B40C(object + 0x14) gives a word; two more than it is reduced modulo 7 by the asm's signed
// multiply-and-shift sequence: the dividend minus 7 times the quotient the 0x92492493 magic and the two arithmetic shifts give.
void func_08A33228(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 dividend = call_set(rt, ctx, 0x08B1B40Cu, {ctx.gpr[4] + 0x14u}) + 0x2u;
    const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(dividend)) * static_cast<s32>(0x92492493u);
    const u32 high = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
    const u32 quotient = sra(high + dividend, 2u) - sra(dividend, 31u);
    ctx.gpr[2] = dividend - ((quotient << 3) - quotient);
}
// Initialises the object at a0: calls 0x08A76ACC on it, sets the vtable 0x08CD1B20 at +0, zeroes +0x14, calls 0x08A76AAC
// on +0x18 (a1 = 0x08CF6ED8), then zeroes +0x20 and +0x1C.
void func_08A342CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        G[16] = self;
        call_here(rt, ctx, 0x08A76ACCu);
        const u32 vtable = 0x08CD1B20u;
        G[2] = vtable;
        put(rt, self, G[2]);
        G[4] = self + 0x18u;
        G[5] = 0x08CF6ED8u;
        put(rt, self + 0x14u, 0u);
        call_here(rt, ctx, 0x08A76AACu);
        put(rt, self + 0x20u, 0u);
        put(rt, self + 0x1Cu, 0u);
    }
    G[16] = s0;
}
// func_08A342CC with other constants:
void func_08A34280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        G[16] = self;
        call_here(rt, ctx, 0x08A76ACCu);
        const u32 vtable = 0x08CD1B20u;
        G[2] = vtable;
        put(rt, self, G[2]);
        G[4] = self + 0x18u;
        G[5] = 0x08CF6ED8u;
        put(rt, self + 0x14u, 0u);
        call_here(rt, ctx, 0x08A76AACu);
        put(rt, self + 0x20u, 0u);
        put(rt, self + 0x1Cu, 0u);
    }
    G[16] = s0;
}
// Sets the vtable 0x08CD1B20 at +0, calls 0x08B2E28C on the member at +0x14 when it is set, then calls 0x08A5B9EC on
// +0x18 and tail-jumps to 0x08A780B0 with this as a0.
void func_08A34B04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        G[16] = self;
        const u32 member = word(rt, self + 0x14u);
        G[2] = 0x08CD1B20u;
        put(rt, self, G[2]);
        G[3] = member;
        G[4] = member;
        if (member != 0u) call_here(rt, ctx, 0x08B2E28Cu);
        G[4] = self + 0x18u;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = self;
    }
    G[16] = s0;
    jump(ctx, 0x08A780B0u);
}
void func_08A35114(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; call_here(rt, ctx, 0x08A34E98u); G[4] = G[16]; call_here(rt, ctx, 0x08A35088u); G[16] = word(rt, G[16] + 0x1Cu); G[4] = 0x08CACEC8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A3A6FCu); }
void func_08A35848(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCE588u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08A35114u); G[4] = G[16] + 0x1Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A780B0u); }
// When the member at +0x14 is set and the word at +0x18 is zero, calls 0x08ABC958 with f12 = the float at +0x20 and
// a2 = the byte at +0x24, stores its result at +0x18 and clears the byte at +0x2C.
void func_08A3A398(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        G[16] = self;
        const u32 member = word(rt, self + 0x14u);
        G[4] = member;
        if (member != 0u) {
            G[2] = word(rt, self + 0x18u);
            if (G[2] == 0u) {
                ctx.fpr[12] = float_at(rt, self + 0x20u);
                G[6] = load8(self + 0x24u);
                call_here(rt, ctx, 0x08ABC958u);
                put(rt, self + 0x18u, G[2]);
                store8(self + 0x2Cu, 0u);
            }
        }
    }
    G[16] = s0;
}
// When the member at +0x14 is set and the word at +0x18 is zero, calls 0x08ABCA10 with f13 = the float at +0x20 and
// a2 = the byte at +0x24, stores its result at +0x18 and clears the byte at +0x2C.
void func_08A3A434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        G[16] = self;
        const u32 member = word(rt, self + 0x14u);
        G[4] = member;
        if (member != 0u) {
            G[2] = word(rt, self + 0x18u);
            if (G[2] == 0u) {
                ctx.fpr[13] = float_at(rt, self + 0x20u);
                G[6] = load8(self + 0x24u);
                call_here(rt, ctx, 0x08ABCA10u);
                put(rt, self + 0x18u, G[2]);
                store8(self + 0x2Cu, 0u);
            }
        }
    }
    G[16] = s0;
}
// 0x08A3A73C: builds 0x08A3A6FC(self), then stores 0x08ABC844(a1, a2)'s word at self + 0x14.
void func_08A3A73C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 header = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    call_here(rt, ctx, 0x08A3A6FCu);
    ctx.gpr[4] = header;
    ctx.gpr[5] = value;
    call_here(rt, ctx, 0x08ABC844u);
    put(rt, self + 0x14u, ctx.gpr[2]);
}
// 0x08A3DA14: builds a temporary at sp with 0x08A3D8B0, takes its owner (0x08CAD8CC's complaint when there is
// none), passes the owner's +0x14 to 0x08A3D718 and destroys the temporary with 0x08A5B9EC.
void func_08A3DA14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A3D8B0u); G[4] = 0x08CAD8CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A3D718u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x08A4C88C: 0x08B3412C()'s word inverted, top bit only, into 0x08A85B1C(sp); the other object goes to
// 0x08A5BAD8 when it is not the temporary, which 0x08A5B9EC then destroys.
void func_08A4C88C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    call_here(rt, ctx, 0x08B3412Cu);
    const u32 inverted_top = (~ctx.gpr[2]) >> 31;
    ctx.gpr[4] = frame.at(0x0u);
    ctx.gpr[5] = inverted_top;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = self;
    if (self != frame.at(0x0u)) {
        ctx.gpr[5] = word(rt, frame.at(0x0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0x0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08A4DD6C: relinks the record at word(self + 8) (self + 0xC advanced by its length, self + 8 pointed at the
// block), hands it to 0x08AF771C and tail-calls 0x08AF7B0C with -1.
void func_08A4DD6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 block = self + word(rt, self + 8u);
    const u32 limit = self + word(rt, self + 0xCu);
    put(rt, self + 0xCu, limit);
    put(rt, self + 8u, block);
    ctx.gpr[4] = block;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08AF771Cu);
    tail_call(ctx, 0x08AF7B0Cu, {block, 0xFFFFFFFFu});
}
// 0x08A4FD08: 0x08B93CD8(self, a1, sp), clears self + 4..7, + 8 and + 0xC, then stores 0x08A4F580()'s
// halfword at self + 0x10 and 0 at + 0x12.
void func_08A4FD08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    ctx.gpr[6] = frame.at(0x0u);
    call_here(rt, ctx, 0x08B93CD8u);
    set_byte(rt, self + 4u, 0u);
    set_byte(rt, self + 5u, 0u);
    set_byte(rt, self + 6u, 0u);
    set_byte(rt, self + 7u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    call_here(rt, ctx, 0x08A4F580u);
    store16(self + 0x10u, ctx.gpr[2]);
    store16(self + 0x12u, 0u);
}
// 0x08A50198: 0x08B0C778() on the object at a1, then its vtable entry at +4; answers 0x80460006 when a1 is
// unset and 0 after the release.
void func_08A50198(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    ctx.gpr[2] = 0x80460006u;
    ctx.gpr[4] = object;
    if (object != 0u) {
        call_here(rt, ctx, 0x08B0C778u);
        call_here(rt, ctx, word(rt, word(rt, object) + 4u));
        ctx.gpr[2] = 0u;
    }
}
void func_08A57F2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        run_handler(rt, ctx, 0x08CD2100u);
    }
    tail_call(ctx, 0x08A5BB5Cu, {self});
}
// 0x08A58928: calls the virtual at +4 of the object at self + 0x38 (when set), then stores a1 there; v0 is that
// word, or the call's result in the other path.
void func_08A58928(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 object = word(rt, self + 0x38u);
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) {
        call_here(rt, ctx, word(rt, word(rt, object) + 4u));
    }
    put(rt, self + 0x38u, value);
}
void func_08A58FC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, owner_target(rt, ctx, ctx.gpr[5], 0x08CAF864u), 0u);
}
// 0x08A5D684: replaces the vtable, releases the object at self + 0x10 (when set) with 0x08A5B930, clears
// self + 0xC with 0x08A69D68 and tail-calls 0x08A5BB5C(self).
void func_08A5D684(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    put(rt, self, 0x08CD2578u);
    const u32 object = word(rt, self + 0x10u);
    if (object != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08A5B930u);
    }
    ctx.gpr[4] = self + 0xCu;
    call_here(rt, ctx, 0x08A69D68u);
    tail_call(ctx, 0x08A5BB5Cu, {self});
}
// 0x08A60E10: 0x08A76ACC(self), the vtable, 0x08A61BC0(self + 0x14, 0x08CF6ED8), and a two-word ring at
// self + 0x18 pointing at itself (v0 = self + 0x18).
void func_08A60E10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CD2468u);
    ctx.gpr[4] = self + 0x14u;
    ctx.gpr[5] = 0x08CF6ED8u;
    call_here(rt, ctx, 0x08A61BC0u);
    const u32 ring = self + 0x18u;
    put(rt, self + 0x18u, ring);
    put(rt, ring + 4u, ring);
    ctx.gpr[2] = ring;
}
void func_08A64754(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_kind(rt, ctx, 0x14u, 0x08CD2BB0u);
    }
    tail_call(ctx, 0x08A90480u, {self + 0xCu, argument});
}
void func_08A64A00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_kind(rt, ctx, 0xAu, 0x08CD2A20u);
    }
    tail_call(ctx, 0x08A90480u, {self + 0xCu, argument});
}
// 0x08A66DB8: a constructor: byte 0x24 stored at self + 4 with only the low byte of the word kept, the
// vtable, 0x08A75D04(self + 8) and zero at self + 0x14.
void func_08A66DB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x24u; G[16] = G[4]; store8(G[4] + 4u, G[2]); G[2] = 0x08CD2E30u; G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[4] += 8u; G[3] &= 0xFFu; put(rt, G[16] + 4u, G[3]); call_here(rt, ctx, 0x08A75D04u); put(rt, G[16] + 0x14u, 0u); } G[16] = s0; }
// 0x08A670C0: a constructor: byte 0x26 stored at self + 4 with only the low byte of the word kept, the
// vtable, 0x08A75D04(self + 8) and zero at self + 0x14.
void func_08A670C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x26u; G[16] = G[4]; store8(G[4] + 4u, G[2]); G[2] = 0x08CD2E80u; G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[4] += 8u; G[3] &= 0xFFu; put(rt, G[16] + 4u, G[3]); call_here(rt, ctx, 0x08A75D04u); put(rt, G[16] + 0x14u, 0u); } G[16] = s0; }
// 0x08A81288: replaces the vtable, clears self + 0x30 and self + 0x2C with 0x08A5B9EC, empties the list at
// self + 0x14 with 0x08C28648(self + 0x14, word(self + 0x1C)) and tail-calls 0x08A780B0(self).
void func_08A81288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    put(rt, self, 0x08CB8798u);
    ctx.gpr[4] = self + 0x30u;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = self + 0x2Cu;
    call_here(rt, ctx, 0x08A5B9ECu);
    const u32 list = self + 0x14u;
    ctx.gpr[4] = list;
    ctx.gpr[5] = word(rt, list + 8u);
    call_here(rt, ctx, 0x08C28648u);
    tail_call(ctx, 0x08A780B0u, {self});
}
// 0x08A85278: replaces the vtable, calls the virtual at +4 of the object at self + 0x14 (when set), then
// tail-calls 0x08A780B0(self).
void func_08A85278(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 object = word(rt, self + 0x14u);
    put(rt, self, 0x08CBEA58u);
    if (object != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, word(rt, word(rt, object) + 4u));
    }
    tail_call(ctx, 0x08A780B0u, {self});
}
// 0x08A948DC: builds a temporary from the byte at word(a1 + 0x14) + a2 with 0x08A85B1C(sp), appends it to self
// with 0x08A76ABC(self, sp), destroys it and answers self.
void func_08A948DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 entry = word(rt, ctx.gpr[5] + 0x14u) + ctx.gpr[6];
    ctx.gpr[4] = frame.at(0x0u);
    ctx.gpr[5] = byte_at(rt, entry);
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(0x0u);
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[4] = frame.at(0x0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = self;
}
// 0x08A9A948: 0x08C2F2E4(a1 + 0x14, word(a1 + 0x14)) then 0x08A76ABC(self, a2); answers self.
void func_08A9A948(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    ctx.gpr[4] = source + 0x14u;
    ctx.gpr[5] = word(rt, source + 0x14u);
    call_here(rt, ctx, 0x08C2F2E4u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = argument;
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[2] = self;
}
// 0x08AA1A8C: a1's low 16 bits are split big-endian into the two bytes at sp+0 and sp+1, and the object's vtable
// entry at +0x10C is called with a0 = the object, a1 = that buffer, a2 = 2 (v0 is its result).
void func_08AA1A8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 value = ctx.gpr[5] & 0xFFFFu;
    store8(frame.at(0x0u), value >> 8);
    store8(frame.at(0x1u), value);
    call_set(rt, ctx, word(rt, word(rt, ctx.gpr[4]) + 0x10Cu), {ctx.gpr[4], frame.at(0x0u), 2u});
}
// 0x08AAB940: builds a temporary with 0x08B37640(sp, 0x08CB3198), takes 0x08B35F60(sp)'s word as a2 and passes
// it to 0x08BEED1C(self, sp, word); answers self.
void func_08AAB940(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {31u, 0x24u}});
    ctx.gpr[4] = frame.at(0x0u);
    ctx.gpr[5] = 0x08CB3198u;
    call_here(rt, ctx, 0x08B37640u);
    ctx.gpr[4] = frame.at(0x0u);
    call_here(rt, ctx, 0x08B35F60u);
    const u32 value = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(0x0u);
    ctx.gpr[6] = value;
    call_here(rt, ctx, 0x08BEED1Cu);
    ctx.gpr[2] = self;
}
// 0x08AAE288: initialises the list at self + 0x24 with 0x08C2AE10(head, word(head + 8)) and makes its two-word
// ring point at self + 0x28.
void func_08AAE288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 head = self + 0x24u;
    const u32 tail = self + 0x28u;
    ctx.gpr[4] = head;
    ctx.gpr[5] = word(rt, head + 8u);
    call_here(rt, ctx, 0x08C2AE10u);
    put(rt, head + 0x10u, tail);
    put(rt, head + 0x14u, 0u);
    put(rt, head + 0xCu, tail);
    put(rt, head + 8u, 0u);
}
void func_08ABA314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    walk_objects(rt, ctx);
}
// 0x08ABA360: calls the virtual at +0x10 of word(node) for every node of the global list at 0x08CFFA24, following
// the +8 link; v0 starts as the list's `lui` half.
void func_08ABA360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08CFFA24u); G[16] = word(rt, 0x08CFFA24u); while (G[16] != 0u) { G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x10u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 0x8u); G[16] = G[3]; } } G[16] = s0; }
// 0x08ABA3AC: calls the virtual at +0x14 of word(node) for every node of the global list at 0x08CFFA28, following
// the +4 link; v0 starts as the list's `lui` half.
void func_08ABA3AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08CFFA28u); G[16] = word(rt, 0x08CFFA28u); while (G[16] != 0u) { G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x14u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 0x4u); G[16] = G[3]; } } G[16] = s0; }
void func_08ABC650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    walk_global_list(rt, ctx, 0x08D7718Cu, 0xCu);
}
void func_08ABC69C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    walk_global_list(rt, ctx, 0x08D7718Cu, 0x10u);
}
// 0x08ABCDE0: calls the virtual at +8 of word(node + 4) for every node of the global list at 0x08D77190, following
// the +0 link, then tail-calls 0x08ABB298 with the last object in a0.
void func_08ABCDE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08D77190u); G[16] = word(rt, 0x08D77190u); while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x8u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); } } G[16] = s0; jump(ctx, 0x08ABB298u); }
void func_08ABDF48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    walk_global_list(rt, ctx, 0x08D77194u, 0xCu);
}
// Resets the object at a0: calls 0x08B28DCC, then clears the byte and word fields and sets the word at +0x2C to -1 (v0).
void func_08AC6974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08B28DCCu);
    ctx.gpr[2] = 0xFFFFFFFFu;
    set_byte(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, ctx.gpr[2]);
    put(rt, self + 0x44u, 0u);
    put(rt, self + 0x30u, 0u);
    set_byte(rt, self + 0x29u, 0u);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);
    put(rt, self + 0x40u, 0u);
}
// Releases the handle at +0x2C of the object at a0 when it is valid (>= 0): 0x08B344E0 on the object, 0x08C7AB38 on
// the handle (after marking the field -1), then 0x08B3457C on the object. Returns 1 either way.
void func_08AC7140(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 0x2Cu); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x2Cu, G[2]); call_here(rt, ctx, 0x08C7AB38u); G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); } G[2] = 1u; } G[16] = s0; }
// Calls 0x08ACA30C(self, buffer, 0x40) with a 0x40-byte stack buffer; when it returns >= 0 calls
// 0x08ACAA20(self, buffer, self, 8, self+0x220).
void func_08ACAC0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x50u); G[5] = frame.at(0u); G[6] = 0x40u; G[16] = G[4]; call_here(rt, ctx, 0x08ACA30Cu); G[4] = G[16]; G[5] = frame.at(0u); G[6] = G[16]; G[7] = 8u; G[8] = G[16] + 0x220u; if (static_cast<std::int32_t>(G[2]) >= 0) call_here(rt, ctx, 0x08ACAA20u); } G[16] = s0; }
// Constructs the object at a0: 0x08ABFD0C(self, 0x08D77204, 0x08D771D0), sets its vtable word to 0x08CD6A18,
// clears the two bytes at +0xA4/+0xA5, then tail-jumps to 0x08B28D34 on the sub-object at self+0xA8.
void func_08ACB73C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[5] = 0x08D77204u;
        ctx.gpr[6] = 0x08D771D0u;
        call_here(rt, ctx, 0x08ABFD0Cu);
        ctx.gpr[2] = 0x08CD6A18u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self + 0xA8u;
        set_byte(rt, self + 0xA4u, 0u);
        set_byte(rt, self + 0xA5u, 0u);
    }
    jump(ctx, 0x08B28D34u);
}
// func_08ACB73C with other constants:
void func_08ACBA80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[5] = 0x08D77204u;
        ctx.gpr[6] = 0x08D771D0u;
        call_here(rt, ctx, 0x08ABFD0Cu);
        ctx.gpr[2] = 0x08CD6A18u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self + 0xA8u;
        set_byte(rt, self + 0xA4u, 0u);
        set_byte(rt, self + 0xA5u, 0u);
    }
    jump(ctx, 0x08B28D34u);
}
// Calls 0x08B34888 and 0x08C7B1E8 on the sub-object at a0+0xA8, then 0x08B34B24 on it again; returns 1 when the
// second call's result is non-negative, else 0 (the sign bit is kept across the third call).
void func_08ACBBA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0xA8u; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); call_here(rt, ctx, 0x08C7B1E8u); G[16] = G[2]; G[4] = G[17]; G[16] >>= 31; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16] ^ 1u; } G[16] = s0; G[17] = s1; }
// Walks the node chain at `head`: each node is stored in the array at a0 while the word at its +8 is non-negative
// (a negative +8 ends the chain). Returns the count; a0 is left past the last entry, v1 = 0.
u32 copy_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 head) {
    u32 out = ctx.gpr[4];
    u32 count = 0u;
    u32 node = word(rt, head);
    if (static_cast<s32>(word(rt, node + 8u)) < 0) node = 0u;
    while (node != 0u) {
        put(rt, out, node);
        count += 1u;
        out += 4u;
        node = word(rt, node + 4u);
        if (static_cast<s32>(word(rt, node + 8u)) < 0) node = 0u;
    }
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0u;
    ctx.gpr[4] = out;
    ctx.gpr[5] = count;
    return count;
}
// Copies the chain at the global 0x08D40638 into the array at a0 (see copy_chain); returns the count.
void func_08ADB39C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_chain(rt, ctx, 0x08D40638u);
}
// Copies the chain at the global 0x08D4067C into the array at a0 (see copy_chain); returns the count.
void func_08ADE268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_chain(rt, ctx, 0x08D4067Cu);
}
// Frees the object held in the global at `slot` when it is set: 0x08AD85C8 on the word at slot+`field`, then
// 0x08B36018(slot, 0, `size`). v0 is the high half of slot either way.
void release_global(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 field, u32 size) {
    ctx.gpr[2] = high_half(slot);
    ctx.gpr[3] = word(rt, slot);
    if (ctx.gpr[3] == 0u) return;
    ctx.gpr[4] = word(rt, slot + field);
    call_here(rt, ctx, 0x08AD85C8u);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = size;
    call_here(rt, ctx, 0x08B36018u);
}
// Releases the object held in the global 0x08D40628 when it is set (see release_global).
void func_08ADB4BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_global(rt, ctx, 0x08D40628u, 4u, 0x4Cu);
}
// Releases the object held in the global 0x08D40674 when it is set (see release_global).
void func_08ADDF3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_global(rt, ctx, 0x08D40674u, 0x24u, 0x2BCu);
}
// Releases the object held in the global 0x08D40A38 when it is set (see release_global).
void func_08AE94DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_global(rt, ctx, 0x08D40A38u, 4u, 0x108Cu);
}
// While the head of the list at 0x08D40634 (its node at +4) is not negative at +8, calls 0x08ADBA04 on that node's
// +8 word. Returns v0 = 0 with v1 = the sign flag and a0 = the last node looked at.
void func_08ADBAD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 head = 0x08D40634u;
    for (;;) {
        const u32 node = word(rt, head + 4u);
        const bool negative = static_cast<s32>(word(rt, node + 8u)) < 0;
        ctx.gpr[4] = node;
        ctx.gpr[3] = negative ? 1u : 0u;
        ctx.gpr[2] = negative ? 0u : node;
        if (ctx.gpr[2] == 0u) break;
        ctx.gpr[4] = word(rt, ctx.gpr[2] + 8u);
        call_here(rt, ctx, 0x08ADBA04u);
    }
}
// 0x08AE4778: builds a three-word record on the frame (0xF, a1, a2) and either hands it to 0x08AE4568(a0, record)
// when a3 is set, or to 0x08AE85E8(sign-extended half at a0+0x1A, record) when it is not.
void func_08AE4778(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x40u}});
    put(rt, frame.at(0x0u), 0xFu);
    put(rt, frame.at(0x4u), ctx.gpr[5]);
    put(rt, frame.at(0x8u), ctx.gpr[6]);
    if (ctx.gpr[7] != 0u) {
        call_set(rt, ctx, 0x08AE4568u, {ctx.gpr[4], frame.at(0x0u)});
        return;
    }
    call_set(rt, ctx, 0x08AE85E8u, {signed_half(rt, ctx.gpr[4] + 0x1Au), frame.at(0x0u)});
}
// When the global at 0x08D41AC4 is set: 0x08AD85C8 on the word at its +4, then clear the global and its +4 and +8 words.
void func_08AEA0A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = 0x08D41AC4u;
    ctx.gpr[2] = word(rt, slot);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = word(rt, slot + 4u);
        call_here(rt, ctx, 0x08AD85C8u);
        put(rt, slot, 0u);
        put(rt, slot + 8u, 0u);
        put(rt, slot + 4u, 0u);
    }
}
// Calls 0x08AEDA20(0x08C92364, a1 as a1) and, when it returns an object, stores min(a1, 0x4000) as a halfword at its
// +0x60A4 (1 when a1 <= 0); v0 is that value, or 0 when there is no object.
void func_08AEDBF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 count = ctx.gpr[5];
    ctx.gpr[5] = 0x08C92364u;
    call_here(rt, ctx, 0x08AEDA20u);
    const u32 object = ctx.gpr[2];
    ctx.gpr[3] = object;
    if (object != 0u) {
        u32 value = static_cast<s32>(count) < 0x4000 ? count : 0x4000u;
        if (static_cast<s32>(count) <= 0) value = 1u;
        ctx.gpr[2] = value;
        store16(object + 0x60A4u, value);
    }
}
void func_08AFBAB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD7738u);
        put(rt, self + 0x28u, 0x08CD777Cu);
        call(rt, ctx, 0x08AFACA4u, {self});
        put(rt, self + 0x28u, 0x08CBF428u);
        ctx.gpr[2] = 0x08CBF428u;
    }
    tail_call(ctx, 0x08AFB02Cu, {self});
}
// func_08AFBAB0 with other constants:
void func_08AFBA64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD7738u);
        put(rt, self + 0x28u, 0x08CD777Cu);
        call(rt, ctx, 0x08AFACA4u, {self});
        put(rt, self + 0x28u, 0x08CBF428u);
        ctx.gpr[2] = 0x08CBF428u;
    }
    tail_call(ctx, 0x08AFB02Cu, {self});
}
// Scans the 16-byte entries at a0 .. a0 + ((word(a0+0x1FC) >> 8) & 0xF) * 16 and returns the address of the entry
// with the smallest float at +4 (the first one on ties).
void func_08B03124(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 end = base + ((((word(rt, base + 0x1FCu) >> 8) & 0xFu)) << 4);
    u32 best = base;
    u32 item = base;
    if (end != base) {
        ctx.fpr[1] = float_at(rt, best + 4u);
        for (;;) {
            ctx.fpr[0] = float_at(rt, item + 4u);
            if (ctx.fpr[0] < ctx.fpr[1]) best = item;
            item += 0x10u;
            if (item == end) break;
            ctx.fpr[1] = float_at(rt, best + 4u);
        }
    }
    ctx.gpr[2] = best;
    ctx.gpr[3] = item;
    ctx.gpr[4] = end;
    ctx.gpr[5] = best;
}
// Copies 0x20 bytes (two 16-byte blocks) from a1 to a0.
void func_08B09298(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 from = ctx.gpr[5];
    u32 to = ctx.gpr[4];
    const u32 end = ctx.gpr[5] + 0x20u;
    u32 w0 = 0u, w1 = 0u, w2 = 0u, w3 = 0u;
    do {
        w0 = word(rt, from);
        w1 = word(rt, from + 4u);
        w2 = word(rt, from + 8u);
        w3 = word(rt, from + 0xCu);
        put(rt, to, w0);
        put(rt, to + 4u, w1);
        put(rt, to + 8u, w2);
        put(rt, to + 0xCu, w3);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    ctx.gpr[2] = word(rt, from + 4u);
    ctx.gpr[3] = word(rt, from);
    put(rt, to + 4u, ctx.gpr[2]);
    put(rt, to, ctx.gpr[3]);
    ctx.gpr[4] = w2;
    ctx.gpr[5] = w3;
    ctx.gpr[6] = from;
    ctx.gpr[7] = to;
    ctx.gpr[8] = end;
}
// Searches the table at word(a0+4): its count is the big-endian word at +0xC and its entries (16 bytes, from +0x20) hold
// a big-endian id at +4 and value at +8. Returns the value of the first entry whose id is a1, or 0 when none.
void func_08B0B294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[5];
    const u32 table = word(rt, ctx.gpr[4] + 4u);
    if (table == 0u) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = 0u;
        ctx.gpr[4] = 0u;
        return;
    }
    const s32 count = static_cast<s32>(__builtin_bswap32(word(rt, table + 0xCu)));
    ctx.gpr[6] = static_cast<u32>(count);
    u32 entry = table + 0x20u;
    s32 index = 0;
    while (index < count) {
        index += 1;
        if (__builtin_bswap32(word(rt, entry + 4u)) == key) {
            ctx.gpr[2] = __builtin_bswap32(word(rt, entry + 8u));
            ctx.gpr[3] = entry;
            ctx.gpr[4] = static_cast<u32>(index);
            return;
        }
        entry += 0x10u;
    }
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = entry;
    ctx.gpr[4] = static_cast<u32>(index + 1);
}
// Calls the virtual at +0x3C of the object at a0; when it returns 0, tail-jumps to the object's virtual at +0x60.
// Otherwise returns the value.
void func_08B0D01C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 vtable = word(rt, self);
        ctx.gpr[3] = vtable;
        const u32 method = word(rt, vtable + 0x3Cu);
        ctx.gpr[2] = method;
        call_here(rt, ctx, method);
        ctx.gpr[4] = self;
        if (ctx.gpr[2] == 0u) {
            ctx.gpr[2] = word(rt, self);
            ctx.gpr[25] = word(rt, ctx.gpr[2] + 0x60u);
            tail = true;
        }
    }
    if (tail) jump(ctx, ctx.gpr[25]);
}
void func_08B0D828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    walk_global_list(rt, ctx, 0x08D7734Cu, 0x20u);
}
void func_08B0D874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    walk_global_list(rt, ctx, 0x08D7734Cu, 0x10u);
}
// Calls the virtual at +0xC of the object at +4 of every node of the list at 0x08D7734C (the node's next word at +0).
void func_08B0D8C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08D7734Cu); G[16] = word(rt, 0x08D7734Cu); while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); } } G[16] = s0; }
// Calls the virtual at +0x8 of the object at +4 of every node of the list at 0x08D7734C (the node's next word at +0).
void func_08B0D90C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08D7734Cu); G[16] = word(rt, 0x08D7734Cu); while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x8u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); } } G[16] = s0; }
void func_08B1F12C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    walk_global_list(rt, ctx, 0x08D773ECu, 0xCu);
}
// Sets the vtable words of the object at a0 (0x08CD7C68 at +0, 0x08CD7C98 at +0xF8), calls 0x08B1FD74 on its
// sub-object at +0xF8 and 0x08B0DDDC on the object, then tail-jumps to 0x08B64654.
void func_08B0E964(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CD7C68u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[2] = 0x08CD7C98u;
        put(rt, self + 0xF8u, ctx.gpr[2]);
        ctx.gpr[4] = self + 0xF8u;
        call_here(rt, ctx, 0x08B1FD74u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B0DDDCu);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// Sets the vtables 0x08CD9588 at +0 and 0x08CD95A0 at +0x2C, calls 0x08B1FD74 on +0x2C and 0x08B28DC4 on +4, then
// tail-jumps to 0x08B64654 with this as a0.
void func_08B22B34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        G[16] = self;
        G[2] = 0x08CD9588u;
        put(rt, self, G[2]);
        G[2] = 0x08CD95A0u;
        put(rt, self + 0x2Cu, G[2]);
        G[4] = self + 0x2Cu;
        call_here(rt, ctx, 0x08B1FD74u);
        G[4] = self + 4u;
        call_here(rt, ctx, 0x08B28DC4u);
        G[4] = self;
    }
    G[16] = s0;
    jump(ctx, 0x08B64654u);
}
void func_08B17240(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = high_half(0x08D61100u); G[16] = G[4]; G[4] = 0x08D61100u; call_here(rt, ctx, 0x08B34888u); G[2] = 0x08D51100u; G[4] = G[16]; put(rt, G[16] + 0x10u, G[2]); call_here(rt, ctx, 0x08B181E0u); G[4] = 0x08D61100u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B34B24u); }
// 0x08B18BF0: compares the word a0 points at with the word a1 points at; equal, the first object's vtable entry at
// +0x20 is called (a0 = that word, a1 = a0's +4, a2 = a1's +4) and the function returns 1, otherwise 0.
void func_08B18BF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 left = ctx.gpr[4], right = ctx.gpr[5];
    const u32 left_value = word(rt, left), right_value = word(rt, right);
    if (left_value != right_value) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, word(rt, word(rt, left_value) + 0x20u), {left_value, word(rt, left + 0x4u), word(rt, right + 0x4u)});
    ctx.gpr[2] = 1u;
}
void func_08B1AB08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = high_half(0x08D689E4u); G[4] = 0x08D689E4u; call_here(rt, ctx, 0x08B344E0u); G[4] = load8(0x08D68A2Eu); G[3] = 1u; G[2] = high_half(0x08D68A2Du); store8(0x08D68A2Du, G[3]); if (G[4] == 0u) call_here(rt, ctx, 0x08B1A9E4u); G[4] = 0x08D689E4u; } G[16] = s0; jump(ctx, 0x08B3457Cu); }
// Calls 08B1BE58 on a1, then 08B1BAA4 on (this, that result); returns the first result when the second is nonzero, else -1.
void func_08B1BE60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        G[17] = self;
        G[4] = G[5];
        call_here(rt, ctx, 0x08B1BE58u);
        const u32 first_result = G[2];
        G[5] = first_result;
        G[4] = self;
        G[16] = first_result;
        call_here(rt, ctx, 0x08B1BAA4u);
        G[3] = G[2] != 0u ? first_result : 0xFFFFFFFFu;
        G[2] = G[3];
    }
    G[16] = s0;
    G[17] = s1;
}
// Calls 08B1BE38 on a1, then 08B1C140 on (this, that result); returns the first result when the second is nonzero, else -1.
void func_08B1C158(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        G[17] = self;
        G[4] = G[5];
        call_here(rt, ctx, 0x08B1BE38u);
        const u32 first_result = G[2];
        G[5] = first_result;
        G[4] = self;
        G[16] = first_result;
        call_here(rt, ctx, 0x08B1C140u);
        G[3] = G[2] != 0u ? first_result : 0xFFFFFFFFu;
        G[2] = G[3];
    }
    G[16] = s0;
    G[17] = s1;
}
// When a1 is nonzero, stores 0x08B1C1A4's result (called on this) at +8 and 0x08B1C158's result (called on this with a1)
// at +0xC.
void func_08B1C218(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 arg = G[5];
        G[16] = self;
        G[17] = arg;
        if (arg != 0u) {
            call_here(rt, ctx, 0x08B1C1A4u);
            put(rt, self + 8u, G[2]);
            G[5] = arg;
            G[4] = self;
            call_here(rt, ctx, 0x08B1C158u);
            put(rt, self + 0xCu, G[2]);
        }
    }
    G[16] = s0;
    G[17] = s1;
}
// 0x08B1EF70 (f0 =): 0x08B1EEF0()'s word is taken as a float's bit pattern; a non-negative one is converted to float as it is, a negative one
// has the word shifted right by one with its lowest bit ORed back, converted and doubled, and the value is multiplied by the float whose bits
// are 0x2F800000.
void func_08B1EF70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    // a0 is still the caller's word at the jal
    const u32 raw = call_set(rt, ctx, 0x08B1EEF0u, {ctx.gpr[4]});
    const u32 halved = (raw >> 1) | (raw & 0x1u);
    const bool negative = static_cast<s32>(raw) < 0;
    float converted = static_cast<float>(static_cast<s32>(negative ? halved : raw));
    if (negative) converted = converted + converted;
    ctx.fpr[0] = psp_mul(converted, std::bit_cast<float>(0x2F800000u));
}
// Calls 0x08B22C04 on (this, a1), then sets the vtables 0x08C9376C at +8 and 0x08CD94F8 at +0 and stores a1 at +0xC.
void func_08B20D10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 arg = G[5];
        G[16] = self;
        G[17] = arg;
        call_here(rt, ctx, 0x08B22C04u);
        G[2] = 0x08C9376Cu;
        G[3] = 0x08CD94F8u;
        put(rt, self + 8u, G[2]);
        put(rt, self, G[3]);
        put(rt, self + 0xCu, arg);
    }
    G[16] = s0;
    G[17] = s1;
}
// func_08B20D10 with other constants:
void func_08B213AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 arg = G[5];
        G[16] = self;
        G[17] = arg;
        call_here(rt, ctx, 0x08B22C04u);
        G[2] = 0x08C9376Cu;
        G[3] = 0x08CD94F8u;
        put(rt, self + 8u, G[2]);
        put(rt, self, G[3]);
        put(rt, self + 0xCu, arg);
    }
    G[16] = s0;
    G[17] = s1;
}
// Leaf: reads the halfword at a1 rounded down to even, shifted right (arithmetic) by 8 when a1 is odd. Stores it at +4,
// the negated shift as a halfword at +0x20, the next halfword address at +8 and a1 + a2 at +0xC. When a2 >= 0 and
// a1 + a2 differs from (a1 + a2 + 1) rounded down to even, +0xC takes that even address instead.
void func_08B26B28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 start = G[5];
    const u32 odd = start & 1u;
    const u32 base = start - odd;
    const u32 shift = odd << 3;
    const u32 end = start + G[6];
    const u32 next = (end + 1u) & ~1u;
    const u32 value = sra(load16(base), shift & 31u);
    G[2] = 0u - shift;
    G[3] = value;
    G[5] = end;
    G[7] = base + 2u;
    G[8] = next;
    put(rt, G[4] + 4u, value);
    store16(G[4] + 0x20u, G[2]);
    put(rt, G[4] + 8u, G[7]);
    put(rt, G[4] + 0xCu, end);
    if (static_cast<std::int32_t>(G[6]) >= 0 && end != next) put(rt, G[4] + 0xCu, next);
}
// Tail-jumps to 0x08C4FD3C with a3 = 0x08B2A3D0 when t0 is zero. Otherwise saves a3 and t0 in the frame and calls 0x08C4FD6C
// with a3 = 0x08B2A3D0 and t0 = the frame address.
void func_08B2A3EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 t0 = G[8];
        const u32 a3 = G[7];
        G[2] = t0;
        G[3] = a3;
        G[7] = 0x08B2A3D0u;
        G[8] = frame.at(0u);
        if (t0 == 0u) {
            tail = true;
        } else {
            put(rt, frame.at(0u), a3);
            put(rt, frame.at(4u), t0);
            call_here(rt, ctx, 0x08C4FD6Cu);
        }
    }
    if (tail) jump(ctx, 0x08C4FD3Cu);
}
// Tail-jumps to 0x08C501D8 with a3 = 0x08B2A3D0 when t0 is zero. Otherwise saves a3 and t0 in the frame and calls 0x08C501E0
// with a3 = 0x08B2A3D0 and t0 = the frame address.
void func_08B2A634(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 t0 = G[8];
        const u32 a3 = G[7];
        G[2] = t0;
        G[3] = a3;
        G[7] = 0x08B2A3D0u;
        G[8] = frame.at(0u);
        if (t0 == 0u) {
            tail = true;
        } else {
            put(rt, frame.at(0u), a3);
            put(rt, frame.at(4u), t0);
            call_here(rt, ctx, 0x08C501E0u);
        }
    }
    if (tail) jump(ctx, 0x08C501D8u);
}
void func_08B2B330(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    walk_global_list(rt, ctx, 0x08D773F4u, 0xCu);
}
void func_08B2D78C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[5] = 0x03416102u; G[2] = 1u; G[6] = frame.at(0u); G[7] = 4u; G[8] = 0u; G[9] = 0u; put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08C7A828u); if (static_cast<std::int32_t>(G[2]) < 0) { G[4] = 7u; G[3] = high_half(0x08D68CF8u); put(rt, 0x08D68CF8u, G[4]); } } }
void func_08B2D7D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[5] = 0x03416102u; G[2] = 2u; G[6] = frame.at(0u); G[7] = 4u; G[8] = 0u; G[9] = 0u; put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08C7A828u); if (static_cast<std::int32_t>(G[2]) < 0) { G[4] = 7u; G[3] = high_half(0x08D68CF8u); put(rt, 0x08D68CF8u, G[4]); } } }
// Calls 0x08B34D40 on the fixed object 0x08D691D8, copies its words +0x10 and +0x14 to the words 0 and 4 at a0, then
// tail-jumps to 0x08B34D80.
void func_08B332DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 out = G[4];
        const u32 table = 0x08D691D8u;
        G[17] = out;
        G[4] = table;
        G[16] = table;
        call_here(rt, ctx, 0x08B34D40u);
        G[4] = table;
        G[2] = word(rt, table + 0x10u);
        G[3] = word(rt, table + 0x14u);
        put(rt, out, G[2]);
        put(rt, out + 4u, G[3]);
    }
    G[16] = s0;
    G[17] = s1;
    jump(ctx, 0x08B34D80u);
}
// Calls 0x08B79A88 with a0 = word(this+4), a1 unchanged and a2 = word(this+0xC); then stores a2 and a3 (the values
// they had on entry) at this+0x18 and this+0x1C.
void func_08B3E670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s2 = G[18];
    const std::uint32_t s3 = G[19];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 arg2 = G[6];
        const u32 arg3 = G[7];
        G[19] = arg3;
        G[18] = arg2;
        G[16] = self;
        G[6] = word(rt, self + 0xCu);
        G[4] = word(rt, self + 4u);
        call_here(rt, ctx, 0x08B79A88u);
        put(rt, self + 0x18u, arg2);
        put(rt, self + 0x1Cu, arg3);
    }
    G[16] = s0;
    G[18] = s2;
    G[19] = s3;
}
void func_08B3EA3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[4] + 0x640u); G[2] = static_cast<std::int32_t>(G[5]) < 100 ? 1u : 0u; G[8] = G[4]; if (G[2] == 0u) { put(rt, G[4] + 0x640u, 0u); G[5] = 0u; } G[2] = word(rt, G[8] + 0x644u); G[3] = (G[5] << 3) + G[8]; G[5] += 1u; G[9] = G[2] + 1u; G[2] = static_cast<std::int32_t>(G[2]) < 100 ? 1u : 0u; put(rt, G[3], G[6]); put(rt, G[3] + 4u, G[7]); put(rt, G[8] + 0x640u, G[5]); if (G[2] != 0u) put(rt, G[8] + 0x644u, G[9]); jump(ctx, 0x08B3E908u); }
// Calls 0x08B3E714 on 32 consecutive 0x18-byte entries starting at a0; each call gets its entry address as a0.
void func_08B3EAE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        u32 entry = G[4];
        for (u32 index = 1u; index <= 0x20u; ++index) {
            G[16] = entry;
            G[17] = index;
            G[18] = 0x20u;
            G[4] = entry;
            call_here(rt, ctx, 0x08B3E714u);
            entry += 0x18u;
        }
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
void func_08B42310(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        ctx.gpr[2] = 0x08CDA9A0u;
        put(rt, self, ctx.gpr[2]);
        call_here(rt, ctx, 0x08B404C8u);
        ctx.gpr[4] = self + 0x12Cu;
        call_here(rt, ctx, 0x08B28DC4u);
        ctx.gpr[4] = self + 0xCCu;
        call_here(rt, ctx, 0x08B2C3BCu);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B08420u);
        ctx.gpr[4] = self;
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_08B46328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        ctx.gpr[2] = word(rt, self);
        ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x14u);
        call_here(rt, ctx, ctx.gpr[3]);
        const u32 object = word(rt, self);
        ctx.gpr[5] = object;
        set_byte(rt, self + 0x8Cu, 0u);
        ctx.gpr[2] = word(rt, object + 0x4Cu);
        ctx.gpr[4] = self;
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[3] = word(rt, self);
        target = word(rt, ctx.gpr[3] + 0x18u);
        ctx.gpr[25] = target;
    }
    tail_call(ctx, target, {self});
}
void func_08B4D434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    for (unsigned column = 0u; column < 3u; ++column) {
        for (unsigned row = 0u; row < 3u; ++row) {
            const float value = float_at(rt, source + column * 0xCu + row * 4u);
            put_float(rt, destination + row * 0xCu + column * 4u, value);
            if (((column * 3u + row) & 1u) == 0u) ctx.fpr[1] = value;
            else ctx.fpr[0] = value;
        }
    }
}
// 0x08B42310 (a0 = an object): writes the vtable 0x08CDA9A0 at +0, builds the member at +0x12C through 0x08B28DC4,
// the one at +0xCC through 0x08B2C3BC and the base through 0x08B404C8, calls 0x08B08420(object) and tail-calls
// 0x08B64654(object) after restoring the frame.
// 0x08B46328 (a0 = an object): calls its virtual at +0x14, clears the byte at +0x8C, calls the virtual at +0x4C of the
// object the vtable word points to (that word passed in a1 too), and tail-calls the virtual at +0x18 of the current
// vtable word.
// 0x08B4D434 (a0 = a destination matrix, a1 = a source matrix): a0 gets a1's nine floats transposed, one source column
// at a time (a1+0,4,8 -> a0+0,0xC,0x18; a1+0xC,0x10,0x14 -> a0+4,0x10,0x1C; a1+0x18,0x1C,0x20 -> a0+8,0x14,0x20). The
// original alternates its loads between f1 and f0 and ends with f1 = a1[0x20], f0 = a1[0x1C].
void func_08B5A4FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = high_half(0x08D6CE00u); G[16] = 0x08D6CE00u; G[4] = G[16]; call_here(rt, ctx, 0x08C7AA38u); G[4] = word(rt, G[16] + 0x30u); call_here(rt, ctx, 0x08C7AC28u); G[4] = word(rt, G[16] + 0x24u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08B84B5Cu); G[3] = high_half(0x08D6E0F0u); store8(0x08D6E0F0u, 0u); } G[16] = s0; }
// 0x08B5DDFC: fills the two-word object at 0x08D726DC through 0x08B5D788(object, 2), records it in the globals at
// 0x08D6E120 and 0x08D6E124 and tail-calls 0x08B5C14C(0x08D726D8, object), the `lui` halves of those two stores in v0/v1.
void func_08B5DDFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kObject = 0x08D726DCu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        ctx.gpr[16] = kObject;
        call_set(rt, ctx, 0x08B5D788u, {kObject, 2u});
        ctx.gpr[16] = kObject;
        ctx.gpr[2] = high_half(0x08D6E124u);
        ctx.gpr[3] = high_half(0x08D6E120u);
        put(rt, 0x08D6E124u, kObject);
        put(rt, 0x08D6E120u, kObject);
    }
    tail_call(ctx, 0x08B5C14Cu, {0x08D726D8u, kObject});
}
void func_08B64824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_with_handle(rt, ctx, 0x08CDC110u, frame.at(0x0u));
}
void func_08B64890(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_with_handle(rt, ctx, 0x08CDC110u, frame.at(0x0u));
}
void func_08B648FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDC110u);
        call(rt, ctx, 0x08B61BC8u, {self + 8u});
        put(rt, self, 0x08CDB768u);
        ctx.gpr[2] = 0x08CDB768u;
    }
    tail_call(ctx, 0x08B5C280u, {self});
}
// 0x08B64968 (a0 = an object): writes the vtable 0x08CDC110, builds the member at +8 through 0x08B61BC8, swaps the vtable for
// 0x08CDB768 and tail-calls 0x08B5C280(object) with 0x08CDB768 left in v0.
void func_08B64968(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, self, 0x08CDC110u);
        call_set(rt, ctx, 0x08B61BC8u, {self + 8u});
        put(rt, self, 0x08CDB768u);
        ctx.gpr[2] = 0x08CDB768u;
    }
    tail_call(ctx, 0x08B5C280u, {self});
}
// 0x08B76858 (a0 = an object; v0 =): with a nonzero word at +0 it allocates 0x18 bytes through 0x08B35DA0 and tail-calls
// 0x08B7684C(object, block); with 0 there it returns 0.
void func_08B76858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 block = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (word(rt, self) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        block = call_set(rt, ctx, 0x08B35DA0u, {0x18u});
    }
    tail_call(ctx, 0x08B7684Cu, {self, block});
}
// 0x08B78E7C (a0, a1, a2): 0x08B796C4(a0, a1, a2) gives the value the tail call to 0x08B789A4(value, a0, a1, a2) starts from.
void func_08B78E7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], second = ctx.gpr[5], third = ctx.gpr[6];
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        value = call_set(rt, ctx, 0x08B796C4u, {self, second, third});
    }
    tail_call(ctx, 0x08B789A4u, {value, self, second, third});
}
// 0x08B7DFC8 (a0, a1, a2): the same shape as 0x08B78E7C, with 0x08B796C4(a0, a1, a2) feeding the tail call to
// 0x08B7E014(value, a0, a1, a2).
void func_08B7DFC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], second = ctx.gpr[5], third = ctx.gpr[6];
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        value = call_set(rt, ctx, 0x08B796C4u, {self, second, third});
    }
    tail_call(ctx, 0x08B7E014u, {value, self, second, third});
}
// 0x08B7B298 (a0 = a reader: the position at +0, the remaining count at +4; v0 = the byte or -1): 0x08B7B0CC(object) nonzero
// gives 0xFFFFFFFF, otherwise the byte at the position, which advances with the count decremented.
void func_08B7B298(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (call_set(rt, ctx, 0x08B7B0CCu, {self}) != 0u) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            return;
        }
        const u32 position = word(rt, self);
        put(rt, self + 4u, word(rt, self + 4u) - 1u);
        put(rt, self, position + 1u);
        ctx.gpr[2] = byte_at(rt, position);
    }
}
// 0x08B7DC58 (a0, a1): 0x08B796C4(a0, a1), then 0x08B7CABC(value, a0, a1), whose v0 and v1 are handed to 0x08B71EC8.
void func_08B7DC58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        call_set(rt, ctx, 0x08B796C4u, {self, argument});
        call_set(rt, ctx, 0x08B7CABCu, {ctx.gpr[2], self, argument});
        call_set(rt, ctx, 0x08B71EC8u, {ctx.gpr[2], ctx.gpr[3]});
    }
}
// 0x08B840AC (a0, a1; v0 =): when the handler stored at 0x08D740F8 is set, 0x08C7B0B0(0x08D74100, a0, a1, 0x80420100) gives
// the result; otherwise 0x80420100 is the result (and v1 stays 0x80420000).
void func_08B840AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4], second = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    constexpr u32 kBase = 0x80420000u;
    constexpr u32 kArgument = kBase | 0x100u;
    u32 result = kArgument;
    ctx.gpr[3] = kBase;
    if (word(rt, 0x08D740F8u) != 0u) result = call_set(rt, ctx, 0x08C7B0B0u, {0x08D74100u, first, second, kArgument});
    ctx.gpr[2] = result;
}
void func_08B86C5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = owner_target(rt, ctx, ctx.gpr[4], 0x08C97DBCu);
}
// 0x08B891EC (a0 = source, a1 = end, a2 = destination; v0 = destination after the last record): copies 16-byte records from
// a0 up to a1 into a2 -- a null destination only walks the source -- advancing both by 0x10 until the source reaches the end.
void func_08B891EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = G[4]; G[9] = G[5]; G[7] = G[6]; if (G[4] != G[5]) { do { if (G[7] == 0u) G[8] += 0x10u; else { G[2] = word(rt, G[8]); G[3] = word(rt, G[8] + 4u); G[4] = word(rt, G[8] + 8u); G[5] = word(rt, G[8] + 0xCu); put(rt, G[7], G[2]); put(rt, G[7] + 4u, G[3]); put(rt, G[7] + 8u, G[4]); put(rt, G[7] + 0xCu, G[5]); G[8] += 0x10u; } G[7] += 0x10u; } while (G[9] != G[8]); } G[2] = G[7]; }
// 0x08B9EC14 (a0 = a 16-byte source; v0 = the copy): allocates 16 bytes through 0x08B62344, writes the vtable 0x08CC0D38 and
// the source's words at +4, +8 and +0xC.
void func_08B9EC14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 block = call_set(rt, ctx, 0x08B62344u, {0x10u});
        const u32 second = word(rt, source + 4u), third = word(rt, source + 8u), fourth = word(rt, source + 0xCu);
        put(rt, block, 0x08CC0D38u);
        put(rt, block + 4u, second);
        put(rt, block + 8u, third);
        put(rt, block + 0xCu, fourth);
        ctx.gpr[2] = block;
    }
}
// 0x08BEFE64 (a0 = an object, a1 = a holder; v0 = the object): initialises the 0x30-byte frame block with 0x0896418C, copies
// the holder's word at +0x10 into the block's +0x10, then calls 0x08A044D4(object, block).
void func_08BEFE64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    ctx.gpr[4] = frame.at(0x0u);
    call_here(rt, ctx, 0x0896418Cu);
    put(rt, frame.at(0x10u), word(rt, holder + 0x10u));
    call_set(rt, ctx, 0x08A044D4u, {self, frame.at(0x0u)});
    ctx.gpr[2] = self;
}
// 0x08BF8D48 (a0 = an object, a1 = a byte offset, a2 = the new a1; v0 = the callee's): resolves the vtable word at +4, an odd
// value at +8 adding the word at a1 + (+8 >> 1) to it, and calls that entry with a1 = a2.
void func_08BF8D48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[7] = G[4]; G[3] = word(rt, G[4] + 8u); G[2] = sra(G[3], 1u); G[3] &= 1u; G[4] = G[5] + G[2]; if (G[3] != 0u) { G[3] = word(rt, G[7] + 4u); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else G[2] = word(rt, G[7] + 4u); G[5] = G[6]; call_here(rt, ctx, G[2]); } }
// 0x08C00980 (a0 = a node of a circular list): frees every following node with 0x08A5BC54(node, 0xC, 4) until the walk comes
// back to a0.
void func_08C00980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4]); if (G[4] != G[17]) { do { G[16] = word(rt, G[4]); G[5] = 0xCu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// 0x08C2AB00 (a0 = a node of a circular list): frees every following node with 0x08A5BC54(node, 0xC, 4) until the walk comes
// back to a0.
void func_08C2AB00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4]); if (G[4] != G[17]) { do { G[16] = word(rt, G[4]); G[5] = 0xCu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// 0x08C2AB4C (a0 = a node of a circular list): frees every following node with 0x08A5BC54(node, 0xC, 4) until the walk comes
// back to a0.
void func_08C2AB4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4]); if (G[4] != G[17]) { do { G[16] = word(rt, G[4]); G[5] = 0xCu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// 0x08C2AB98 (a0 = a node of a circular list): frees every following node with 0x08A5BC54(node, 0xC, 4) until the walk comes
// back to a0.
void func_08C2AB98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4]); if (G[4] != G[17]) { do { G[16] = word(rt, G[4]); G[5] = 0xCu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// 0x08C2F9A4 (a0 = a node of a circular list): frees every following node with 0x08A5BC54(node, 0xC, 4) until the walk comes
// back to a0.
void func_08C2F9A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4]); if (G[4] != G[17]) { do { G[16] = word(rt, G[4]); G[5] = 0xCu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// 0x08C15E30 (a0 = an object): writes the vtable 0x08CD04B0, clears +0x14, builds the members at +0xD8 and +0xAC
// (0x08B28BE0) and +0x18 (0x08A1A9A0), then tail-calls 0x08A2A4B0(object).
void func_08C15E30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put(rt, self, 0x08CD04B0u);
        put(rt, self + 0x14u, 0u);
        call_set(rt, ctx, 0x08B28BE0u, {self + 0xD8u});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0xACu});
        call_set(rt, ctx, 0x08A1A9A0u, {self + 0x18u});
    }
    tail_call(ctx, 0x08A2A4B0u, {self});
}
// 0x08C1CC84 (a0 = first entry, a1 = one past the last, a2 = a key pointer; v0 = the entry to insert before): lower bound over
// 32-bit entries; the key is the 16-bit value at a2, compared as a signed word with each entry.
void func_08C1CC84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 begin = ctx.gpr[4];
    s32 count = static_cast<s32>(ctx.gpr[5] - ctx.gpr[4]) >> 2;
    if (count <= 0) {
        ctx.gpr[2] = begin;
        return;
    }
    const s32 key = static_cast<s32>(load16(ctx.gpr[6]));
    while (count > 0) {
        const s32 half = count >> 1;
        const u32 entry = begin + static_cast<u32>(half) * 4u;
        const bool before = static_cast<s32>(word(rt, entry)) < key;
        count = count - half - 1;
        if (before) begin = entry + 4u;
        else count = half;
    }
    ctx.gpr[2] = begin;
}
// 0x08C1CD28 (a0 = first entry, a1 = one past the last, a2 = a key pointer; v0 = the entry to insert before): lower bound over
// 32-bit entries; the key is the word at a2, compared as a signed word with each entry.
void func_08C1CD28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 begin = ctx.gpr[4];
    s32 count = static_cast<s32>(ctx.gpr[5] - ctx.gpr[4]) >> 2;
    if (count <= 0) {
        ctx.gpr[2] = begin;
        return;
    }
    const s32 key = static_cast<s32>(word(rt, ctx.gpr[6]));
    while (count > 0) {
        const s32 half = count >> 1;
        const u32 entry = begin + static_cast<u32>(half) * 4u;
        const bool before = static_cast<s32>(word(rt, entry)) < key;
        count = count - half - 1;
        if (before) begin = entry + 4u;
        else count = half;
    }
    ctx.gpr[2] = begin;
}
// For each 12-byte element from a0 up to a1 (a1 is the end and stays in a1): 0x08A5B9EC(element + 8), then 0x08A69D68(element).
void func_08C2B500(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; if (G[5] != G[4]) { do { G[4] = G[16] + 8u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; G[16] += 0xCu; call_here(rt, ctx, 0x08A69D68u); } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// Walks the records from a0 to end = a0 + 8 * a1, calling 0x08C3FC14(a0, end, sp-block) with a3 and a2 as its two stack words.
// v0 is the callee's answer, or 0 when a0 is null or the answer is the end itself.
void func_08C3FD78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 end = object + (ctx.gpr[5] << 3);
    const u32 extra = ctx.gpr[6];
    const u32 stack_args = frame.at(0u);
    ctx.gpr[16] = end;
    ctx.gpr[5] = end;
    ctx.gpr[6] = stack_args;
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, frame.at(4u), extra);
    put(rt, frame.at(0u), ctx.gpr[7]);
    call_here(rt, ctx, 0x08C3FC14u);
    if (ctx.gpr[16] == ctx.gpr[2]) ctx.gpr[2] = 0u;
}
void func_08C4605C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[1] = 0.0f; ctx.fpr[0] = float_at(rt, G[4]); G[2] = 1u; if (ctx.fpr[0] == ctx.fpr[1]) { ctx.fpr[0] = float_at(rt, G[4] + 4u); G[2] = 0u; if (!(ctx.fpr[0] == ctx.fpr[1])) G[2] = 1u; else { ctx.fpr[0] = float_at(rt, G[4] + 8u); G[2] = ctx.fpr[0] == ctx.fpr[1] ? 0u : 1u; } } }
// Copies a 3x3 float matrix from a1 to a0 transposed (element row*3+col goes to col*3+row). f1 and f0 end as elements 8 and 7.
void func_08C464BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[5];
    const u32 destination = ctx.gpr[4];
    for (u32 i = 0; i < 9u; ++i) {
        const unsigned reg = (i % 2u == 0u) ? 1u : 0u;
        ctx.fpr[reg] = float_at(rt, source + i * 4u);
        put_float(rt, destination + ((i % 3u) * 3u + i / 3u) * 4u, ctx.fpr[reg]);
    }
}
// Copies the 8-byte records from a0 up to a1 to a2, four halfwords each; with a null destination the record is skipped but the
// destination still advances. v0 is the destination after the last record.
void func_08C47104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = ctx.gpr[5];
    u32 destination = ctx.gpr[6];
    for (u32 source = ctx.gpr[4]; source != end; source += 8u) {
        if (destination != 0u) {
            const std::uint16_t h0 = load16(source);
            const std::uint16_t h1 = load16(source + 2u);
            const std::uint16_t h2 = load16(source + 4u);
            const std::uint16_t h3 = load16(source + 6u);
            store16(destination, h0);
            store16(destination + 2u, h1);
            store16(destination + 4u, h2);
            store16(destination + 6u, h3);
        }
        destination += 8u;
    }
    ctx.gpr[2] = destination;
}
// Same copy as func_08C47104 (records from a0 up to a1 into a2, skipped while the destination is null); v0 = the destination after the last record.
void func_08C49EC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = ctx.gpr[5];
    u32 destination = ctx.gpr[6];
    for (u32 source = ctx.gpr[4]; source != end; source += 8u) {
        if (destination != 0u) {
            const std::uint16_t h0 = load16(source);
            const std::uint16_t h1 = load16(source + 2u);
            const std::uint16_t h2 = load16(source + 4u);
            const std::uint16_t h3 = load16(source + 6u);
            store16(destination, h0);
            store16(destination + 2u, h1);
            store16(destination + 4u, h2);
            store16(destination + 6u, h3);
        }
        destination += 8u;
    }
    ctx.gpr[2] = destination;
}
// Compares the word at +8 of the object at a0 with a value from record a1: the value is 0x08B1AC1C(record + 0x14) when the words
// at +0x14 and +4 of the record differ, else 0. v0 = 1 when they are equal, else 0.
void func_08C4F420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 at_14 = word(rt, record + 0x14u);
    const u32 at_4 = word(rt, record + 4u);
    ctx.gpr[16] = object;
    ctx.gpr[4] = record + 0x14u;
    ctx.gpr[3] = at_14;
    ctx.gpr[2] = at_4;
    ctx.gpr[5] = 0u;
    u32 value = 0u;
    if (at_14 != at_4) {
        call_here(rt, ctx, 0x08B1AC1Cu);
        value = ctx.gpr[2];
    }
    ctx.gpr[5] = value;
    ctx.gpr[2] = (value ^ word(rt, object + 8u)) == 0u ? 1u : 0u;
}
// Object constructor: base constructor 0x08B65660(object), then the vtable 0x08CDB088 at +0 and zeroed fields (words at
// +0x70, +0x78, +0x7C, +0x80, +0x84; bytes at +0x74 and +0x75). v0 = the vtable.
void func_08C546DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    ctx.gpr[16] = object;
    call_here(rt, ctx, 0x08B65660u);
    constexpr u32 vtable = 0x08CDB088u;
    ctx.gpr[2] = vtable;
    put(rt, object, vtable);
    put(rt, object + 0x84u, 0u);
    put(rt, object + 0x70u, 0u);
    store8(object + 0x74u, 0u);
    store8(object + 0x75u, 0u);
    put(rt, object + 0x78u, 0u);
    put(rt, object + 0x7Cu, 0u);
    put(rt, object + 0x80u, 0u);
}
// Same object constructor as func_08C546DC: base constructor 0x08B65660(object), vtable 0x08CDB088, zeroed fields. v0 = the vtable.
void func_08C54728(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    ctx.gpr[16] = object;
    call_here(rt, ctx, 0x08B65660u);
    constexpr u32 vtable = 0x08CDB088u;
    ctx.gpr[2] = vtable;
    put(rt, object, vtable);
    put(rt, object + 0x84u, 0u);
    put(rt, object + 0x70u, 0u);
    store8(object + 0x74u, 0u);
    store8(object + 0x75u, 0u);
    put(rt, object + 0x78u, 0u);
    put(rt, object + 0x7Cu, 0u);
    put(rt, object + 0x80u, 0u);
}
// Fills the object at a0 from the descriptor at a1: words from the descriptor's +0, +4, +8, +0xC, +0x10, +0x14 and from the
// words at -0xC of its +0, +4, +0xC pointers. v0 = object + the first offset, v1 = the value stored there.
void func_08C553B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = word(rt, G[5] + 0xCu); G[10] = word(rt, G[5] + 4u); G[3] = word(rt, G[5]); G[6] = word(rt, G[9] - 0xCu); G[7] = word(rt, G[10] - 0xCu); G[2] = word(rt, G[3] - 0xCu); G[11] = word(rt, G[5] + 8u); G[3] = word(rt, G[5] + 0x14u); G[8] = word(rt, G[5] + 0x10u); G[2] = G[4] + G[2]; G[6] = G[4] + G[6]; G[7] = G[4] + G[7]; put(rt, G[2], G[3]); put(rt, G[4] + 4u, 0u); put(rt, G[4] + 8u, G[9]); put(rt, G[6] + 8u, G[8]); put(rt, G[4], G[10]); put(rt, G[7], G[11]); }
// Calls 0x08C5477C(object + the offset-to-top word at the vtable's -0xC, 0xA), then tail-calls 0x08C56DDC(object, a1, the result).
void func_08C57034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[16] = object;
        ctx.gpr[17] = argument;
        ctx.gpr[5] = 0xAu;
        ctx.gpr[2] = word(rt, object);
        ctx.gpr[4] = object + word(rt, ctx.gpr[2] - 0xCu);
        call_here(rt, ctx, 0x08C5477Cu);
        result = ctx.gpr[2];
    }
    tail_call(ctx, 0x08C56DDCu, {object, argument, result});
}
void func_08C5A97C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_with_handle(rt, ctx, 0x08CDB7C0u, frame.at(0x0u));
}
void func_08C5E450(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_with_handle(rt, ctx, 0x08CDB7C0u, frame.at(0x0u));
}
void func_08C5D248(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_flag_object(rt, ctx, 0x08CDB838u, ctx.gpr[5] != 0u ? 1u : 0u, 0u, 0x08B60910u);
}
void func_08C5D2A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_flag_object(rt, ctx, 0x08CDB838u, ctx.gpr[5] != 0u ? 1u : 0u, 0u, 0x08B60910u);
}
void func_08C5D478(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_flag_object(rt, ctx, 0x08CDB800u, ctx.gpr[5] != 0u ? 1u : 0u, 0u, 0x08B60C98u);
}
void func_08C5D4D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_flag_object(rt, ctx, 0x08CDB800u, ctx.gpr[5] != 0u ? 1u : 0u, 0u, 0x08B60C98u);
}
void func_08C5D308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_flag_object(rt, ctx, 0x08CDB838u, ctx.gpr[6] != 0u ? 1u : 0u, ctx.gpr[5], 0x08B60910u);
}
void func_08C5D368(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_flag_object(rt, ctx, 0x08CDB838u, ctx.gpr[6] != 0u ? 1u : 0u, ctx.gpr[5], 0x08B60910u);
}
// Object setup: vtable 0x08CDB800 at +0, flag (a2 != 0) at +4, a1 at +8; then base constructor 0x08B60C98(object, 0, 0).
// v0 / v1 as the callee leaves them.
void func_08C5D538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    const u32 flag = ctx.gpr[6] != 0u ? 1u : 0u;
    constexpr u32 vtable = 0x08CDB800u;
    ctx.gpr[17] = object;
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = flag;
    put(rt, object + 8u, ctx.gpr[5]);
    ctx.gpr[6] = 0u;
    put(rt, object + 4u, flag);
    put(rt, object, vtable);
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08B60C98u);
}
// Same object setup as func_08C5D538: vtable 0x08CDB800, flag (a2 != 0) at +4, a1 at +8, then 0x08B60C98(object, 0, 0).
void func_08C5D598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    const u32 flag = ctx.gpr[6] != 0u ? 1u : 0u;
    constexpr u32 vtable = 0x08CDB800u;
    ctx.gpr[17] = object;
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = flag;
    put(rt, object + 8u, ctx.gpr[5]);
    ctx.gpr[6] = 0u;
    put(rt, object + 4u, flag);
    put(rt, object, vtable);
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08B60C98u);
}
// Same as func_08C57034 (0x08C5477C(object + offset, 0xA), then the result), but tail-calls 0x08B5F7EC(object, a1, the result).
void func_08C6F4DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[5] = 0xAu; G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C5477Cu); G[6] = G[2]; G[4] = G[16]; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B5F7ECu); }
// Calls the virtual at +0x24 of the object at a0 (v1 = its vtable). Unless it answers -1, returns the byte at the object's cursor
// word +8 and advances the cursor; otherwise -1. v0 = the byte or -1.
void func_08C72FC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x24u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[3] = 0xFFFFFFFFu; G[4] = 0xFFFFFFFFu; if (G[2] != G[3]) { G[2] = word(rt, G[16] + 8u); G[3] = G[2] + 1u; G[4] = load8(G[2]); put(rt, G[16] + 8u, G[3]); } G[2] = G[4]; } G[16] = s0; }
// Calls 0x08C78130(object + offset); when it answers 0, tail-calls 0x08C54CFC(base, word(base + 0x14) | 4), where base is the
// object plus the offset-to-top word at the vtable's -0xC. Otherwise returns the callee's answer.
static void forward_to_base(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[16] = object;
        ctx.gpr[4] = object + offset;
        call_here(rt, ctx, 0x08C78130u);
        if (ctx.gpr[2] != 0u) return;
    }
    const u32 base = object + word(rt, word(rt, object) - 0xCu);
    tail_call(ctx, 0x08C54CFCu, {base, word(rt, base + 0x14u) | 4u});
}
// Forwards to the base at this + 0xC (see forward_to_base).
void func_08C78278(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_to_base(rt, ctx, 0xCu); }
// Forwards to the base at this + 0x4 (see forward_to_base).
void func_08C782C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_to_base(rt, ctx, 0x4u); }
// Forwards to the base at this + 0x8 (see forward_to_base).
void func_08C78310(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_to_base(rt, ctx, 0x8u); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_184
} // namespace gt::game

#define HOT184(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_184::name, gt::ReturnKind::kind)
HOT184(0x08805BC0u, func_08805BC0, Word);
HOT184(0x08809574u, func_08809574, Word);
// HOT184(0x0880AE0Cu, func_0880AE0C, Word);  // no comparable synthetic case yet
HOT184(0x0885D480u, func_0885D480, Word);
HOT184(0x0887BF80u, func_0887BF80, Float);
HOT184(0x0887C89Cu, func_0887C89C, Word);
HOT184(0x0887D034u, func_0887D034, Word);
HOT184(0x0887D0A8u, func_0887D0A8, Word);
HOT184(0x088A4218u, func_088A4218, Word);
HOT184(0x088A444Cu, func_088A444C, Word);
HOT184(0x088A7398u, func_088A7398, Word);
// HOT184(0x088B160Cu, func_088B160C, Word);  // no comparable synthetic case yet
HOT184(0x088BD23Cu, func_088BD23C, Float);
HOT184(0x088CF4ACu, func_088CF4AC, Float);
HOT184(0x088CF978u, func_088CF978, Word);
HOT184(0x088D0A14u, func_088D0A14, Word);
HOT184(0x088D0C80u, func_088D0C80, Word);
HOT184(0x088D0D78u, func_088D0D78, Word);
HOT184(0x088D435Cu, func_088D435C, Word);
HOT184(0x088D44BCu, func_088D44BC, Word);
HOT184(0x088D8074u, func_088D8074, Word);
HOT184(0x088DADB4u, func_088DADB4, Word);
HOT184(0x088DC8C0u, func_088DC8C0, Word);
HOT184(0x088E72E0u, func_088E72E0, Word);
HOT184(0x088E8348u, func_088E8348, Word);
HOT184(0x088ED088u, func_088ED088, Word);
HOT184(0x088F1C40u, func_088F1C40, Word);
HOT184(0x088F2CECu, func_088F2CEC, Word);
HOT184(0x088F7490u, func_088F7490, Word);
HOT184(0x088F74DCu, func_088F74DC, Word);
HOT184(0x088FBBB0u, func_088FBBB0, Word);
HOT184(0x0890B06Cu, func_0890B06C, Word);
HOT184(0x08925F98u, func_08925F98, Word);
HOT184(0x08926250u, func_08926250, Word);
HOT184(0x08938638u, func_08938638, Word);
HOT184(0x0893C91Cu, func_0893C91C, Float);
HOT184(0x08945E80u, func_08945E80, Word);
HOT184(0x089582ACu, func_089582AC, Word);
HOT184(0x0895936Cu, func_0895936C, Word);
HOT184(0x08959AC0u, func_08959AC0, Float);
HOT184(0x08959B0Cu, func_08959B0C, Float);
HOT184(0x08966370u, func_08966370, Word);
HOT184(0x08966434u, func_08966434, Word);
HOT184(0x08968F98u, func_08968F98, Word);
HOT184(0x08994D78u, func_08994D78, Word);
// HOT184(0x08994DC4u, func_08994DC4, Word);  // no comparable synthetic case yet
HOT184(0x08996308u, func_08996308, Float);
HOT184(0x089A5314u, func_089A5314, Word);
HOT184(0x089A56E0u, func_089A56E0, Word);
HOT184(0x089A6EA4u, func_089A6EA4, Word);
HOT184(0x089A6F38u, func_089A6F38, Word);
HOT184(0x089A70D4u, func_089A70D4, Word);
HOT184(0x089CDFF0u, func_089CDFF0, Word);
HOT184(0x089CE124u, func_089CE124, Word);
// HOT184(0x089E8848u, func_089E8848, Word);  // no comparable synthetic case yet
HOT184(0x08A03ABCu, func_08A03ABC, Word);
HOT184(0x08A0AD9Cu, func_08A0AD9C, Word);
// HOT184(0x08A135B8u, func_08A135B8, Word);  // no comparable synthetic case yet
// HOT184(0x08A139E4u, func_08A139E4, Word);  // no comparable synthetic case yet
HOT184(0x08A13A30u, func_08A13A30, Word);
HOT184(0x08A1AA6Cu, func_08A1AA6C, Word);
HOT184(0x08ACC8F0u, func_08ACC8F0, Word);
HOT184(0x08ACB30Cu, func_08ACB30C, Word);
HOT184(0x08ACC458u, func_08ACC458, Word);
// HOT184(0x08A17CD8u, func_08A17CD8, Word);  // no comparable synthetic case yet
HOT184(0x08A17EBCu, func_08A17EBC, Word);
HOT184(0x08A237ECu, func_08A237EC, Word);
HOT184(0x08A33228u, func_08A33228, Word);
HOT184(0x08A342CCu, func_08A342CC, Word);
HOT184(0x08A34280u, func_08A34280, Word);
HOT184(0x08A34B04u, func_08A34B04, Word);
// HOT184(0x08A35114u, func_08A35114, Word);  // no comparable synthetic case yet
// HOT184(0x08A35848u, func_08A35848, Word);  // no comparable synthetic case yet
HOT184(0x08A3A398u, func_08A3A398, Word);
HOT184(0x08A3A434u, func_08A3A434, Word);
HOT184(0x08A3A73Cu, func_08A3A73C, Word);
// HOT184(0x08A3DA14u, func_08A3DA14, Word);  // no comparable synthetic case yet
HOT184(0x08A4C88Cu, func_08A4C88C, Word);
HOT184(0x08A4DD6Cu, func_08A4DD6C, Word);
HOT184(0x08A4FD08u, func_08A4FD08, Word);
HOT184(0x08A50198u, func_08A50198, Word);
HOT184(0x08A57F2Cu, func_08A57F2C, Word);
HOT184(0x08A58928u, func_08A58928, Word);
HOT184(0x08A58FC8u, func_08A58FC8, Word);
HOT184(0x08A5D684u, func_08A5D684, Word);
HOT184(0x08A60E10u, func_08A60E10, Word);
HOT184(0x08A64754u, func_08A64754, Word);
HOT184(0x08A64A00u, func_08A64A00, Word);
// HOT184(0x08A66DB8u, func_08A66DB8, Word);  // no comparable synthetic case yet
HOT184(0x08A670C0u, func_08A670C0, Word);
HOT184(0x08A81288u, func_08A81288, Word);
HOT184(0x08A85278u, func_08A85278, Word);
HOT184(0x08A948DCu, func_08A948DC, Word);
HOT184(0x08A9A948u, func_08A9A948, Word);
HOT184(0x08AA1A8Cu, func_08AA1A8C, Word);
HOT184(0x08AAB940u, func_08AAB940, Word);
HOT184(0x08AAE288u, func_08AAE288, Word);
HOT184(0x08ABA314u, func_08ABA314, Word);
// HOT184(0x08ABA360u, func_08ABA360, Word);  // no comparable synthetic case yet
// HOT184(0x08ABA3ACu, func_08ABA3AC, Word);  // no comparable synthetic case yet
HOT184(0x08ABC650u, func_08ABC650, Word);
HOT184(0x08ABC69Cu, func_08ABC69C, Word);
// HOT184(0x08ABCDE0u, func_08ABCDE0, Word);  // no comparable synthetic case yet
HOT184(0x08ABDF48u, func_08ABDF48, Word);
HOT184(0x08AC6974u, func_08AC6974, Word);
HOT184(0x08AC7140u, func_08AC7140, Word);
// HOT184(0x08ACAC0Cu, func_08ACAC0C, Word);  // no comparable synthetic case yet
HOT184(0x08ACB73Cu, func_08ACB73C, Word);
HOT184(0x08ACBA80u, func_08ACBA80, Word);
// HOT184(0x08ACBBA8u, func_08ACBBA8, Word);  // no comparable synthetic case yet
HOT184(0x08ADB39Cu, func_08ADB39C, Word);
HOT184(0x08ADE268u, func_08ADE268, Word);
HOT184(0x08ADB4BCu, func_08ADB4BC, Word);
HOT184(0x08ADDF3Cu, func_08ADDF3C, Word);
HOT184(0x08AE94DCu, func_08AE94DC, Word);
HOT184(0x08ADBAD0u, func_08ADBAD0, Word);
HOT184(0x08AE4778u, func_08AE4778, Word);
HOT184(0x08AEA0A4u, func_08AEA0A4, Word);
HOT184(0x08AEDBF8u, func_08AEDBF8, Word);
HOT184(0x08AFBAB0u, func_08AFBAB0, Word);
HOT184(0x08AFBA64u, func_08AFBA64, Word);
HOT184(0x08B03124u, func_08B03124, Word);
HOT184(0x08B09298u, func_08B09298, Word);
HOT184(0x08B0B294u, func_08B0B294, Word);
HOT184(0x08B0D01Cu, func_08B0D01C, Word);
HOT184(0x08B0D828u, func_08B0D828, Word);
HOT184(0x08B0D874u, func_08B0D874, Word);
// HOT184(0x08B0D8C0u, func_08B0D8C0, Word);  // no comparable synthetic case yet
// HOT184(0x08B0D90Cu, func_08B0D90C, Word);  // no comparable synthetic case yet
HOT184(0x08B1F12Cu, func_08B1F12C, Word);
HOT184(0x08B0E964u, func_08B0E964, Word);
HOT184(0x08B22B34u, func_08B22B34, Word);
// HOT184(0x08B17240u, func_08B17240, Word);  // no comparable synthetic case yet
HOT184(0x08B18BF0u, func_08B18BF0, Word);
// HOT184(0x08B1AB08u, func_08B1AB08, Word);  // no comparable synthetic case yet
HOT184(0x08B1BE60u, func_08B1BE60, Word);
HOT184(0x08B1C158u, func_08B1C158, Word);
HOT184(0x08B1C218u, func_08B1C218, Word);
HOT184(0x08B1EF70u, func_08B1EF70, Float);
HOT184(0x08B20D10u, func_08B20D10, Word);
HOT184(0x08B213ACu, func_08B213AC, Word);
HOT184(0x08B26B28u, func_08B26B28, Word);
HOT184(0x08B2A3ECu, func_08B2A3EC, Word);
HOT184(0x08B2A634u, func_08B2A634, Word);
HOT184(0x08B2B330u, func_08B2B330, Word);
// HOT184(0x08B2D78Cu, func_08B2D78C, Word);  // no comparable synthetic case yet
// HOT184(0x08B2D7D8u, func_08B2D7D8, Word);  // no comparable synthetic case yet
HOT184(0x08B332DCu, func_08B332DC, Word);
HOT184(0x08B3E670u, func_08B3E670, Word);
// HOT184(0x08B3EA3Cu, func_08B3EA3C, Word);  // no comparable synthetic case yet
HOT184(0x08B3EAE4u, func_08B3EAE4, Word);
HOT184(0x08B42310u, func_08B42310, Word);
HOT184(0x08B46328u, func_08B46328, Word);
HOT184(0x08B4D434u, func_08B4D434, Word);
// HOT184(0x08B5A4FCu, func_08B5A4FC, Word);  // no comparable synthetic case yet
HOT184(0x08B5DDFCu, func_08B5DDFC, Word);
HOT184(0x08B64824u, func_08B64824, Word);
HOT184(0x08B64890u, func_08B64890, Word);
HOT184(0x08B648FCu, func_08B648FC, Word);
HOT184(0x08B64968u, func_08B64968, Word);
HOT184(0x08B76858u, func_08B76858, Word);
HOT184(0x08B78E7Cu, func_08B78E7C, Word);
HOT184(0x08B7DFC8u, func_08B7DFC8, Word);
HOT184(0x08B7B298u, func_08B7B298, Word);
HOT184(0x08B7DC58u, func_08B7DC58, Word);
HOT184(0x08B840ACu, func_08B840AC, Word);
HOT184(0x08B86C5Cu, func_08B86C5C, Word);
HOT184(0x08B891ECu, func_08B891EC, Word);
HOT184(0x08B9EC14u, func_08B9EC14, Word);
HOT184(0x08BEFE64u, func_08BEFE64, Word);
HOT184(0x08BF8D48u, func_08BF8D48, Word);
// HOT184(0x08C00980u, func_08C00980, Word);  // no comparable synthetic case yet
// HOT184(0x08C2AB00u, func_08C2AB00, Word);  // no comparable synthetic case yet
// HOT184(0x08C2AB4Cu, func_08C2AB4C, Word);  // no comparable synthetic case yet
// HOT184(0x08C2AB98u, func_08C2AB98, Word);  // no comparable synthetic case yet
// HOT184(0x08C2F9A4u, func_08C2F9A4, Word);  // no comparable synthetic case yet
HOT184(0x08C15E30u, func_08C15E30, Word);
HOT184(0x08C1CC84u, func_08C1CC84, Word);
HOT184(0x08C1CD28u, func_08C1CD28, Word);
HOT184(0x08C2B500u, func_08C2B500, Word);
HOT184(0x08C3FD78u, func_08C3FD78, Word);
HOT184(0x08C4605Cu, func_08C4605C, Word);
HOT184(0x08C464BCu, func_08C464BC, Word);
HOT184(0x08C47104u, func_08C47104, Word);
HOT184(0x08C49EC8u, func_08C49EC8, Word);
HOT184(0x08C4F420u, func_08C4F420, Word);
HOT184(0x08C546DCu, func_08C546DC, Word);
HOT184(0x08C54728u, func_08C54728, Word);
// HOT184(0x08C553B0u, func_08C553B0, Word);  // no comparable synthetic case yet
HOT184(0x08C57034u, func_08C57034, Word);
HOT184(0x08C5A97Cu, func_08C5A97C, Word);
HOT184(0x08C5E450u, func_08C5E450, Word);
HOT184(0x08C5D248u, func_08C5D248, Word);
HOT184(0x08C5D2A8u, func_08C5D2A8, Word);
HOT184(0x08C5D478u, func_08C5D478, Word);
HOT184(0x08C5D4D8u, func_08C5D4D8, Word);
HOT184(0x08C5D308u, func_08C5D308, Word);
HOT184(0x08C5D368u, func_08C5D368, Word);
HOT184(0x08C5D538u, func_08C5D538, Word);
HOT184(0x08C5D598u, func_08C5D598, Word);
// HOT184(0x08C6F4DCu, func_08C6F4DC, Word);  // no comparable synthetic case yet
HOT184(0x08C72FC4u, func_08C72FC4, Word);
HOT184(0x08C78278u, func_08C78278, Word);
// HOT184(0x08C782C4u, func_08C782C4, Word);  // no comparable synthetic case yet
HOT184(0x08C78310u, func_08C78310, Word);
