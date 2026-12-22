// Hot batch 285: seventy-three-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (renderer defaults, state marks, a three-part number comparison and stream defaults).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_285 {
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

// 0x08A50B8C (a0 = the object): clears the object's word at +0x84, the words at +0x88 and +0x8C and the halfword at +0x90, then makes
// the renderer's default calls: 0x08B58874 with 0x8002 and with 2, 0x08B54FB8 with 0x6D, 0x08B58718 with 0x44 and f12 = 1.0, 0x08B55AAC
// with (2, 0x8000), (0, 1), (1, 0), (5, 1), (6, 1), (4, 1) and (3, 1), and 0x08B55B90 last. The table at 0x08CF68E8: a non-zero word at its
// +0x6C sends the frame's four words to 0x08B569A0. Otherwise 0x08B551D0 runs and the object's floats at +0x7C and +0x80 become the frame's
// words +8 and +0xC (read as integers) divided by the table's floats at +8 and +0xC.
void func_08A50B8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x18u}, {17u, 0x14u}});
    ctx.gpr[16] = object;
    ctx.gpr[17] = 0x08CF0000u;
    put(rt, object + 0x84u, 0u);
    put(rt, object + 0x88u, 0u);
    put(rt, object + 0x8Cu, 0u);
    store16(object + 0x90u, 0u);

    ctx.gpr[4] = 0x8002u;
    call_here(rt, ctx, 0x08B58874u);
    ctx.gpr[4] = 2u;
    call_here(rt, ctx, 0x08B58874u);
    ctx.gpr[4] = 0x6Du;
    call_here(rt, ctx, 0x08B54FB8u);
    ctx.fpr[12] = 1.0f;
    ctx.gpr[4] = 0x44u;
    call_here(rt, ctx, 0x08B58718u);
    ctx.gpr[4] = 2u;
    ctx.gpr[5] = 0x8000u;
    call_here(rt, ctx, 0x08B55AACu);
    ctx.gpr[4] = 0u;
    ctx.gpr[5] = 1u;
    call_here(rt, ctx, 0x08B55AACu);
    ctx.gpr[4] = 1u;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08B55AACu);
    ctx.gpr[4] = 5u;
    ctx.gpr[5] = 1u;
    call_here(rt, ctx, 0x08B55AACu);
    ctx.gpr[4] = 6u;
    ctx.gpr[5] = 1u;
    call_here(rt, ctx, 0x08B55AACu);
    ctx.gpr[4] = 4u;
    ctx.gpr[5] = 1u;
    call_here(rt, ctx, 0x08B55AACu);
    ctx.gpr[4] = 3u;
    ctx.gpr[5] = 1u;
    call_here(rt, ctx, 0x08B55AACu);
    call_here(rt, ctx, 0x08B55B90u);

    const u32 table = word(rt, 0x08CF68E8u);
    const u32 flag = word(rt, table + 0x6Cu);
    ctx.gpr[2] = table;
    ctx.gpr[3] = flag;
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = frame.at(4u);
    ctx.gpr[6] = frame.at(8u);
    ctx.gpr[7] = frame.at(0xCu);
    if (flag != 0u) {
        call_here(rt, ctx, 0x08B569A0u);
        return;
    }
    call_here(rt, ctx, 0x08B551D0u);
    ctx.fpr[1] = static_cast<float>(static_cast<s32>(word(rt, frame.at(0x8u))));
    ctx.gpr[2] = word(rt, 0x08CF68E8u);
    ctx.fpr[3] = float_at(rt, ctx.gpr[2] + 0x8u);
    ctx.fpr[1] = ctx.fpr[1] / ctx.fpr[3];
    ctx.fpr[2] = static_cast<float>(static_cast<s32>(word(rt, frame.at(0xCu))));
    put_float(rt, object + 0x7Cu, ctx.fpr[1]);
    ctx.gpr[2] = word(rt, 0x08CF68E8u);
    ctx.fpr[0] = float_at(rt, ctx.gpr[2] + 0xCu);
    ctx.fpr[2] = ctx.fpr[2] / ctx.fpr[0];
    put_float(rt, object + 0x80u, ctx.fpr[2]);
}
// 0x08ADF670 (a0 = the object, a1 = a flag, f12 = a float): with 0.0 below f12, 0x08AE0EB0(object, 0, 1) runs and nothing else. Otherwise the signed halfword
// at +0x22, when not below zero, goes to 0x08ADAFAC(object's halfword, 0, -1, -1, 0) first, then 0x08AD97CC()'s answer decides: non-zero starts the marking;
// zero runs 0x08AEB954() and 0x08AD9798() (different answers mark, equal ones ask again: the halfword at +0x22 not below zero marks, below it ends the
// function through 0x08ADE0E4(object, flag)). Marking reads the object's byte at +0x8A and its next byte: with the flag set bit 0x10 is set in both under
// 0x08AEB808() / 0x08AEB82C(), and bit 2 the same way when it is not already set.
void func_08ADF670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], flag = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {31u, 0xCu}, {16u, 0x0u}});
    ctx.gpr[17] = self;
    ctx.gpr[18] = flag;
    ctx.fpr[0] = 0.0f;
    if (0.0f < ctx.fpr[12]) {
        call_set(rt, ctx, 0x08AE0EB0u, {self, 0u, 1u});
        return;
    }
    const u32 field = sext(load16(self + 0x22u), 16);
    ctx.gpr[4] = field;
    if (static_cast<s32>(field) >= 0) call_set(rt, ctx, 0x08ADAFACu, {field, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, 0u});
    bool marks = call_set(rt, ctx, 0x08AD97CCu, {}) != 0u;
    if (!marks) {
        const u32 first = call_set(rt, ctx, 0x08AEB954u, {});
        ctx.gpr[16] = first;
        const u32 second = call_set(rt, ctx, 0x08AD9798u, {});
        if (first != second) {
            marks = true;
        } else {
            const u32 value = sext(load16(self + 0x22u), 16);
            ctx.gpr[2] = value;
            ctx.gpr[4] = self;
            if (static_cast<s32>(value) >= 0) marks = true;
            else call_set(rt, ctx, 0x08ADE0E4u, {self, flag});
        }
    }
    if (marks) {
        const u32 bits = self + 0x8Au;
        ctx.gpr[16] = bits;
        if (flag != 0u && (sext(load8(bits + 0x1u), 8) & 0x10u) == 0u) {
            call_set(rt, ctx, 0x08AEB808u, {});
            store8(self + 0x8Au, load8(self + 0x8Au) | 0x10u);
            store8(bits + 0x1u, load8(bits + 0x1u) | 0x10u);
            call_set(rt, ctx, 0x08AEB82Cu, {});
        }
        if ((sext(load8(bits + 0x1u), 8) & 0x2u) == 0u) {
            call_set(rt, ctx, 0x08AEB808u, {});
            store8(self + 0x8Au, load8(self + 0x8Au) | 0x2u);
            store8(bits + 0x1u, load8(bits + 0x1u) | 0x2u);
            call_set(rt, ctx, 0x08AEB82Cu, {});
        } else {
            ctx.gpr[2] = 0x2u;  // the tested bit is what stays in v0
        }
    }
}
// 0x08B42850 (a0 = the object, a3 = a pointer to two words, t0 must be 0x10, else it returns 0x10): 0x08B3F098 with the object at +0x8DC
// gives a count; zero returns it. Otherwise the object's method at +0x8C (through its vtable, a0 = the object) gives a pair (v0, v1). A frame
// struct is built by 0x08B47AB8, then 0x08B47AD4 (with 0x2712 at its +0x14 and size 0x20) and 0x08B47B40, which returns a record; the record
// gets zeros at +0, +4, +8.., the words of the a3 pointer at +8/+C, the pair at +0x10/+0x14, and the pair minus those words at +0x18/+0x1C
// (a 64-bit subtraction). Then 0x08B42618(object, count, frame, 1) runs and 0x08B47ACC(frame) last.
void func_08B42850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 bounds = ctx.gpr[7];
    GuestFrame frame(ctx, 0x550u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x53Cu}, {18u, 0x538u}, {31u, 0x544u}, {20u, 0x540u}, {17u, 0x534u}, {16u, 0x530u}});
    ctx.gpr[2] = 0x10u;
    if (ctx.gpr[8] != 0x10u) return;

    ctx.gpr[6] = ctx.gpr[10];
    ctx.gpr[7] = ctx.gpr[11];
    ctx.gpr[4] = object + 0x8DCu;
    call_here(rt, ctx, 0x08B3F098u);
    const u32 count = ctx.gpr[2];
    ctx.gpr[5] = 0u;
    if (count == 0u) return;

    ctx.gpr[4] = object;
    const u32 vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    const u32 method = word(rt, vtable + 0x8Cu);
    ctx.gpr[2] = method;
    call_here(rt, ctx, method);
    const u32 lo = ctx.gpr[2];
    const u32 hi = ctx.gpr[3];

    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B47AB8u);
    ctx.gpr[2] = 0x2712u;
    ctx.gpr[5] = 0x20u;
    ctx.gpr[4] = frame.at(0u);
    put(rt, frame.at(0x14u), 0x2712u);
    call_here(rt, ctx, 0x08B47AD4u);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08B47B40u);
    const u32 rec = ctx.gpr[2];

    for (const u32 offset : {0x8u, 0xCu, 0x10u, 0x14u, 0x18u, 0x1Cu, 0x0u, 0x4u}) put(rt, rec + offset, 0u);
    const u32 bounds_lo = word(rt, bounds + 0x8u);
    const u32 bounds_hi = word(rt, bounds + 0xCu);
    put(rt, rec + 0x8u, bounds_lo);
    put(rt, rec + 0xCu, bounds_hi);
    put(rt, rec + 0x10u, lo);
    put(rt, rec + 0x14u, hi);
    const u32 diff_lo = lo - bounds_lo;
    const u32 borrow = lo < diff_lo ? 1u : 0u;
    const u32 diff_hi = hi - bounds_hi - borrow;
    put(rt, rec + 0x18u, diff_lo);
    put(rt, rec + 0x1Cu, diff_hi);

    ctx.gpr[4] = object;
    ctx.gpr[5] = count;
    ctx.gpr[6] = frame.at(0u);
    ctx.gpr[7] = 1u;
    call_here(rt, ctx, 0x08B42618u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B47ACCu);
}
// 0x08B46C78 (a0 = the object, a1 = an id (its low 16 bits), a2 = a pointer used by the last call): returns 0 when the object's byte at +0x8C
// is zero. Otherwise 0x08C7AE58(object+0x70, id, 0x2000, 0x7A120) gives a status. A negative status calls 0x08C7AE00(id, 0) when it is
// 0x8041070A, and returns 0. Otherwise the object's vtable method at +0xA0 (a1 = 0x2400) returns a record: word 0 = the status, the
// block at record+4 goes to 0x08B3F8C0(block, object+0x70) and 0x08B3FA3C(block, id), bytes +0x30 and +0x31 of the record are set to 1,
// 0x08B46904(object, record) runs, 0x08B3F7CC(a2, block) runs last, and the function returns 1.
void func_08B46C78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 id = ctx.gpr[5] & 0xFFFFu;
    const u32 extra = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{22u, 0x18u}, {21u, 0x14u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x1Cu}, {20u, 0x10u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[7] = 0x7A120u;
    ctx.gpr[8] = 0x1Eu;
    ctx.gpr[9] = 5u;
    ctx.gpr[10] = 0u;
    if (load8(object + 0x8Cu) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[4] = object + 0x70u;
    ctx.gpr[5] = id;
    ctx.gpr[6] = 0x2000u;
    call_here(rt, ctx, 0x08C7AE58u);
    const u32 status = ctx.gpr[2];
    if (static_cast<s32>(status) < 0) {
        ctx.gpr[4] = id;
        ctx.gpr[5] = 0u;
        if (status == 0x8041070Au) call_here(rt, ctx, 0x08C7AE00u);
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[5] = 0x2400u;
    ctx.gpr[4] = object;
    const u32 vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    const u32 method = word(rt, vtable + 0xA0u);
    ctx.gpr[2] = method;
    call_here(rt, ctx, method);
    const u32 record = ctx.gpr[2];
    const u32 block = record + 4u;
    put(rt, record, status);
    ctx.gpr[4] = block;
    ctx.gpr[5] = object + 0x70u;
    call_here(rt, ctx, 0x08B3F8C0u);
    ctx.gpr[4] = block;
    ctx.gpr[5] = id;
    call_here(rt, ctx, 0x08B3FA3Cu);
    ctx.gpr[2] = 1u;
    store8(record + 0x30u, 1u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = record;
    store8(record + 0x31u, 1u);
    call_here(rt, ctx, 0x08B46904u);
    ctx.gpr[4] = extra;
    ctx.gpr[5] = block;
    call_here(rt, ctx, 0x08B3F7CCu);
    ctx.gpr[2] = 1u;
}
// 0x08B60DB8 (a0 = the object): when the object's pointer at +8 is null, 0x08B62344(0x68) allocates a block, which gets the vtable 0x08CDBAD8,
// zeroed fields and the flag bytes at +0x24, +0x25 and +0x64, and is stored at +8. Then the block at +8 gets its name bytes: 0x2E at +0x24,
// 0x2C at +0x25, the word 0x08C95DFC at +8, zero at +0xC and +0x10, the 0x24 bytes of the table at 0x08CE0E10 at +0x26 and the 0x1A bytes of
// the table at 0x08CE0E14 at +0x4A, and the words 0x08CB5980 (+0x14), 5 (+0x20), 4 (+0x18) and 0x08CB5988 (+0x1C). Returns 0x08CB5988.
void func_08B60DB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    u32 object = word(rt, self + 0x8u);
    if (object == 0u) {
        ctx.gpr[4] = 0x68u;
        call_here(rt, ctx, 0x08B62344u);
        object = ctx.gpr[2];
        store8(object + 0x24u, 0u);
        store8(object + 0x25u, 0u);
        put(rt, object, 0x08CDBAD8u);
        put(rt, object + 0x4u, 0u);
        put(rt, object + 0x8u, 0u);
        put(rt, object + 0xCu, 0u);
        store8(object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        store8(object + 0x64u, 0u);
        put(rt, self + 0x8u, object);
    }
    store8(object + 0x24u, 0x2Eu);
    put(rt, object + 0x8u, 0x08C95DFCu);
    store8(object + 0x25u, 0x2Cu);
    put(rt, object + 0xCu, 0u);
    store8(object + 0x10u, 0u);

    const u32 table_a = word(rt, 0x08CE0E10u);
    for (u32 i = 0; i < 0x24u; ++i) store8(object + 0x26u + i, load8(table_a + i));
    const u32 table_b = word(rt, 0x08CE0E14u);
    for (u32 i = 0; i < 0x1Au; ++i) store8(object + 0x4Au + i, load8(table_b + i));

    put(rt, object + 0x14u, 0x08CB5980u);
    put(rt, object + 0x20u, 5u);
    put(rt, object + 0x18u, 4u);
    put(rt, object + 0x1Cu, 0x08CB5988u);
    ctx.gpr[2] = 0x08CB5988u;
    ctx.gpr[3] = 4u;
}
// 0x08B72440 (a0 = A, a1 = B: each points at a record whose word +0 is its kind; a leaf, no calls): returns -1, 0 or 1 comparing the
// two records. A kind below 2 on either side gives 1. Kind 4 against kind 4 gives B's word +4 minus A's; kind 2 against kind 2 gives 0; a
// kind 4 or 2 on one side alone decides by the other side's word +4 being zero. Otherwise words +4 decide when they differ (-1 when A's is
// non-zero, else 1). When they are equal, the signed words +8 decide, then the unsigned words +0x10 and +0x14 (see the branches below).
// v1 is the kind of A, except for the kind-4 pair (B's word +4) and the +4 tie-break (A's word +4).
void func_08B72440(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a = ctx.gpr[4];
    const u32 b = ctx.gpr[5];
    const u32 one = 1u;
    const u32 minus_one = 0xFFFFFFFFu;
    const auto done = [&](u32 v0, u32 v1) {
        ctx.gpr[2] = v0;
        ctx.gpr[3] = v1;
    };

    const u32 kind_a = word(rt, a);
    if (kind_a < 2u) {
        done(one, kind_a);
        return;
    }
    const u32 kind_b = word(rt, b);
    if (kind_b < 2u) {
        done(one, kind_a);
        return;
    }
    if (kind_a == 4u) {
        if (kind_b == 4u) {
            const u32 b4 = word(rt, b + 0x4u);
            done(b4 - word(rt, a + 0x4u), b4);
            return;
        }
        done(word(rt, a + 0x4u) == 0u ? one : minus_one, kind_a);
        return;
    }
    if (kind_a == 2u) {
        if (kind_b == 2u) {
            done(0u, kind_a);
            return;
        }
        done(word(rt, b + 0x4u) == 0u ? minus_one : one, kind_a);
        return;
    }
    if (kind_b == 4u) {
        done(word(rt, b + 0x4u) == 0u ? minus_one : one, kind_a);
        return;
    }
    if (kind_b == 2u) {
        done(word(rt, a + 0x4u) == 0u ? one : minus_one, kind_a);
        return;
    }

    const u32 a4 = word(rt, a + 0x4u);
    const u32 b4 = word(rt, b + 0x4u);
    if (a4 != b4) {
        done(a4 == 0u ? one : minus_one, a4);
        return;
    }
    const s32 a8 = static_cast<s32>(word(rt, a + 0x8u));
    const s32 b8 = static_cast<s32>(word(rt, b + 0x8u));
    if (b8 < a8) {
        done(a4 != 0u ? minus_one : one, a4);
        return;
    }
    if (a8 < b8) {
        done(a4 == 0u ? minus_one : one, a4);
        return;
    }
    const u32 a14 = word(rt, a + 0x14u);
    const u32 b14 = word(rt, b + 0x14u);
    if (b14 < a14) {
        done(a4 != 0u ? minus_one : one, a4);
        return;
    }
    if (b14 != a14) {
        done(a4 == 0u ? minus_one : one, a4);
        return;
    }
    const u32 a10 = word(rt, a + 0x10u);
    const u32 b10 = word(rt, b + 0x10u);
    if (b10 < a10) {
        done(a4 != 0u ? minus_one : one, a4);
        return;
    }
    if (a10 < b10) {
        done(a4 == 0u ? minus_one : one, a4);
        return;
    }
    done(0u, a4);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_285
} // namespace gt::game

#define HOT285(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_285::name, gt::ReturnKind::kind)
HOT285(0x08A50B8Cu, func_08A50B8C, Word);
HOT285(0x08ADF670u, func_08ADF670, Word);
HOT285(0x08B42850u, func_08B42850, Word);
HOT285(0x08B46C78u, func_08B46C78, Word);
HOT285(0x08B60DB8u, func_08B60DB8, Word);
HOT285(0x08B72440u, func_08B72440, Word);
