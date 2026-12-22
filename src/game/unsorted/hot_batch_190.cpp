// Hot batch 190: twenty-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_190 {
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
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Construct copies over [first, last) into `dest` with `construct(dest, source)` (a null destination slot is skipped), `step`
// bytes per element; v0 is the end of the destination.
void construct_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 construct, u32 step) {
    u32 source = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    u32 dest = ctx.gpr[6];
    if (source != last) {
        do {
            const u32 element = source;
            source += step;
            if (dest != 0u) call(rt, ctx, construct, {dest, element});
            dest += step;
        } while (source != last);
    }
    ctx.gpr[2] = dest;
}
// `0x08C7835C(self + offset, a1, flags)`; then the caller tail-calls 0x08C54CFC(object, state, flags) where the state is
// word(object + 0x14) | 4 when that call failed.
void stream_open(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 flag) {
    const u32 self = ctx.gpr[4];
    const u32 flags = ctx.gpr[6] | flag;
    ctx.gpr[6] = flags;
    const bool opened = call(rt, ctx, 0x08C7835Cu, {self + offset, ctx.gpr[5], flags}) != 0u;
    const u32 vtable = word(rt, self);
    ctx.gpr[2] = vtable;
    const u32 object = self + word(rt, vtable - 0xCu);
    tail_call(ctx, 0x08C54CFCu, {object, opened ? 0u : (word(rt, object + 0x14u) | 4u)});
}
// Ask each entry of the list at 0x08D74F44 (`word(word(entry + 4))`) until one answers non-zero; v0 is that answer.
void first_accepting(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[4];
    u32 node = word(rt, 0x08D74F44u);
    if (node == 0u) {
        ctx.gpr[2] = 0x08D68B74u;
        return;
    }
    for (;;) {
        const u32 entry = word(rt, node + 4u);
        if (call_indirect(rt, ctx, word(rt, entry), {argument}) != 0u) break;
        node = word(rt, node);
        if (node == 0u) break;
    }
}
// Store `a1` at 0x08D69204 and tell every listener on 0x08D77400 that has a handler (+8); v0 is 0.
void notify_listeners(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 value = ctx.gpr[5];
    u32 node = word(rt, 0x08D77400u);
    put(rt, 0x08D69204u, value);
    for (; node != 0u; node = word(rt, node)) {
        const u32 listener = word(rt, node + 4u);
        const u32 handler = word(rt, listener + 8u);
        if (handler != 0u) call_indirect(rt, ctx, handler, {value, word(rt, listener + 0xCu)});
    }
    ctx.gpr[2] = 0u;
}
// An 8-byte holder (vtable = `shared`) is allocated and `build(self, holder, 0)` run; the flag at +8 is set after. Returns self.
void build_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 shared, u32 build) {
    const u32 self = ctx.gpr[4];
    const u32 holder = call(rt, ctx, 0x08B62344u, {8u});
    ctx.gpr[3] = shared + 0xCu;
    put(rt, holder, shared + 0xCu);
    put(rt, holder + 4u, 0u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    rt.memory().store8(self + 8u, 0u);
    call(rt, ctx, build, {self, holder, 0u});
    rt.memory().store8(self + 8u, 1u);
    ctx.gpr[2] = self;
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

// Stores a1 into the object at a0 (through 0x08B2E434 and 0x08B36264 with the object's word), then 0x08805C70, then clears a
// two-word record on the stack and passes it to 0x08B19F10 with the result of 0x08B19FA4 as its first argument.
void func_08805B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[17] = G[5]; call_here(rt, ctx, 0x08B2E434u); G[4] = word(rt, G[16]); G[5] = G[17]; call_here(rt, ctx, 0x08B36264u); call_here(rt, ctx, 0x08805C70u); call_here(rt, ctx, 0x08B19FA4u); G[4] = G[2]; G[5] = frame.at(0u); G[6] = 0u; put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08B19F10u); } G[16] = s0; G[17] = s1; }
void func_08805C0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B1F12Cu); call_here(rt, ctx, 0x08AD0878u); call_here(rt, ctx, 0x08B0EC2Cu); call_here(rt, ctx, 0x08AD0830u); call_here(rt, ctx, 0x08B340D0u); call_here(rt, ctx, 0x08B336F0u); call_here(rt, ctx, 0x08B2DD88u); call_here(rt, ctx, 0x08B33294u); call_here(rt, ctx, 0x08AD0828u); call_here(rt, ctx, 0x08AD08D0u); } jump(ctx, 0x08AD096Cu); }
// Calls 0x0881B820 twice on the same a0 and a1 (the second with them swapped): the first result goes to the word at a2, the second to the word at a3.
void func_0881B950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[6] = 1u; G[19] = G[7]; G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x0881B820u); put(rt, G[18], G[2]); G[4] = G[16]; G[5] = G[17]; G[6] = 1u; call_here(rt, ctx, 0x0881B820u); put(rt, G[19], G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// When a2 > 0: 0x088297A8 leaves a pointer in a stack slot; if that pointer is null, 0x08A5BB7C runs with a message (0x08C9A2F8)
// first. Then the pointer goes to 0x088294D0 (its result replaces it), to 0x08A5B9EC with the slot's address, and to 0x0885E18C
// with a1 = 0.
void func_088298E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    G[4] = frame.at(0u);
    if (static_cast<s32>(G[6]) > 0) {
        call_here(rt, ctx, 0x088297A8u);
        u32 object = word(rt, frame.at(0u));
        G[16] = object;
        G[4] = 0x08C9A2F8u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[4] = object;
        call_here(rt, ctx, 0x088294D0u);
        object = G[2];
        G[16] = object;
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = object;
        G[5] = 0u;
        call_here(rt, ctx, 0x0885E18Cu);
    }
}
// Sets the object at a0 to vtable 0x08CBBBC0 and clears its word +0x14. When the list head at +0x18 holds an entry, calls the entry's
// vtable slot 0 (a0 = entry, a1 = word(+0x18)) and clears the entry link and +0x18. Then tail-calls 0x08A2A4B0 with the object as a0.
void func_0882C1D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const u32 object = G[4];
        const u32 head = object + 0x18u;
        G[16] = object;
        G[17] = head;
        put(rt, object, 0x08CBBBC0u);
        put(rt, object + 0x14u, 0u);
        const u32 entry = word(rt, head + 4u);
        if (entry != 0u) {
            G[4] = entry;
            G[5] = word(rt, object + 0x18u);
            const u32 vtable = word(rt, entry);
            call_here(rt, ctx, word(rt, vtable));
            put(rt, head + 4u, 0u);
            put(rt, object + 0x18u, 0u);
        }
        G[4] = object;
    }
    jump(ctx, 0x08A2A4B0u);
}
// Initialises the object at a0: calls 0x08A0FDD8 on it, then sets its vtable 0x08CBDDE8 and the vtable 0x08CBDFB4 at +0x38, clears +0x78,
// calls 0x08829680 with a0 = object + 0x7C and a1 = 0x08CF6ED8, then sets the float at +0x84 to 4.0 and clears the bytes at +0x80 and +0x81.
void func_08835550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 object = G[4];
    G[16] = object;
    call_here(rt, ctx, 0x08A0FDD8u);
    put(rt, object, 0x08CBDDE8u);
    put(rt, object + 0x38u, 0x08CBDFB4u);
    put(rt, object + 0x78u, 0u);
    G[4] = object + 0x7Cu;
    G[5] = 0x08CF6ED8u;
    call_here(rt, ctx, 0x08829680u);
    ctx.fpr[0] = 4.0f;
    put_float(rt, object + 0x84u, ctx.fpr[0]);
    store8(object + 0x80u, 0u);
    store8(object + 0x81u, 0u);
}
// Dispatches on a0: a0 - 1 below 7 (unsigned) calls 0x08B18A08 with it; otherwise a0 - 8 below 8 calls 0x08B18A18 with it; otherwise
// 0x08B18A28 is called with no argument. v0 is that call's result, or the word at 0x08CDC60C when the result is zero.
void func_088374A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 first = G[4] - 1u;
    const u32 second = G[4] - 8u;
    if (first < 7u) {
        G[4] = first;
        call_here(rt, ctx, 0x08B18A08u);
    } else if (second < 8u) {
        G[4] = second;
        call_here(rt, ctx, 0x08B18A18u);
    } else {
        call_here(rt, ctx, 0x08B18A28u);
    }
    if (G[2] == 0u) G[2] = word(rt, 0x08CDC60Cu);
}
// Initialises the object at a0 after 0x08A76ACC: vtable 0x08CBD348, then a2 at +0x18, a3 at +0x1C, the halfword t0 at +0x20
// and a zero halfword at +0x22.
void func_0884C590(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 object = G[4];
    const u32 arg2 = G[6];
    const u32 arg3 = G[7];
    const u32 arg4 = G[8];
    G[16] = object;
    G[17] = arg4;
    G[18] = arg2;
    G[19] = arg3;
    call_here(rt, ctx, 0x08A76ACCu);
    G[2] = 0x08CBD348u;
    put(rt, object, G[2]);
    put(rt, object + 0x18u, arg2);
    put(rt, object + 0x1Cu, arg3);
    store16(object + 0x20u, arg4);
    store16(object + 0x22u, 0u);
}
// 0x0884D3D8 is called on a0 and a1 (the source); its result is kept in s1. The source's word is the object (0x08C9D158 is the message
// passed to 0x08A5BB7C when that word is null), and the object's vtable slot +0xDC is called with a0 = object and a1 = 0. The result
// of that call becomes a1 for the tail call 0x088972BC with a0 = the result of 0x0884D3D8.
void func_0884D550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x0884D3D8u); G[4] = 0x08C9D158u; G[16] = word(rt, G[16]); G[17] = G[2]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x088972BCu); }
// 0x0885BCC0 (a0 = a holder; v0 = 1 when an entry was taken, else 0): the holder's base (a0's word +0) has a count at +0x30 and a cursor at
// +0x34; while the count is not zero and the cursor is below it (signed), the cursor is incremented and the entry at base + 8 * cursor passes its
// words +0x38 and +0x3C to 0x0885EBC4(holder's word +4, count, those two), answering 1.
void func_0885BCC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 base = word(rt, holder);
    const u32 count = word(rt, base + 0x30u), current = word(rt, base + 0x34u);
    u32 answer = 0u;
    if (count != 0u && static_cast<s32>(current) < static_cast<s32>(count)) {
        put(rt, base + 0x34u, current + 0x1u);
        const u32 reloaded = word(rt, holder);
        const u32 entry = (word(rt, reloaded + 0x34u) << 3) + reloaded;
        call_set(rt, ctx, 0x0885EBC4u, {word(rt, holder + 0x4u), count, word(rt, entry + 0x38u), word(rt, entry + 0x3Cu)});
        answer = 1u;
    }
    ctx.gpr[2] = answer;
}
// Calls 0x08897470 with a0 = a0 + 48 * a1 + 0x58 and a1 = a2. Then sets the byte at a0 + a1 + 0x40 to 1 and the word at
// a0 + 4 * a1 + 0x44 to -1 (both from the original a0 and a1).
void func_0885D868(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 table = G[4];
    const u32 slot = G[5];
    G[16] = table;
    G[17] = slot;
    G[4] = table + slot * 48u + 0x58u;
    G[5] = G[6];
    call_here(rt, ctx, 0x08897470u);
    G[4] = table + slot * 4u;
    G[17] = table + slot;
    G[2] = 1u;
    G[3] = 0xFFFFFFFFu;
    store8(G[17] + 0x40u, G[2]);
    put(rt, G[4] + 0x44u, G[3]);
}
// Leaf, no calls. For the two entries i = 0 and 1 of the table at a0: when the byte at a0 + i + 0x40 is non-zero and the word at
// a0 + 4i + 0x44 is not -1, the word becomes -1 and the byte 0. Then the two words at a0 + 0x118 and a0 + 0x11C become -1.
// Exit registers as the asm leaves them: v0 = 2, a0 = base + 8, a1 = -1.
void func_0885DA18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = G[4];
    u32 flag = base;
    u32 slot = base;
    u32 count = 0u;
    do {
        const std::uint8_t flag_byte = load8(flag + 0x40u);
        count += 1u;
        if (flag_byte != 0u && word(rt, slot + 0x44u) != 0xFFFFFFFFu) {
            put(rt, slot + 0x44u, 0xFFFFFFFFu);
            store8(flag + 0x40u, 0u);
        }
        flag += 1u;
        slot += 4u;
    } while (count != 2u);
    for (u32 i = 0u; i < 2u; ++i) put(rt, base + 0x118u + 4u * i, 0xFFFFFFFFu);
    G[2] = 2u;
    G[4] = base + 8u;
    G[5] = 0xFFFFFFFFu;
}
// When a2 is non-null and the signed byte at a2 + 3 is not -1, 0x08860AD0 is called with a2 = that byte (a0, a1 unchanged). Then the
// word at word(a0) + 0x5AC becomes a0 and the tail call 0x088D7560 runs with a1 and a2 as they came in.
void func_08860AD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[6] != 0u) { G[3] = sext(load8(G[6] + 3u), 8u); G[2] = 0xFFFFFFFFu; G[6] = G[3]; if (G[3] != G[2]) call_here(rt, ctx, 0x08860AD0u); } G[2] = word(rt, G[17]); G[5] = G[18]; G[6] = G[16]; G[4] = word(rt, G[2] + 0x5ACu); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x088D7560u); }
// Returns a small state code for the object at a0: when 0x08AF2924 on it answers non-zero the code is 0; otherwise the answer of
// 0x08AF2954 is kept when it is 1, 2 or 3, and anything else gives 0. The code is returned in v0 and a0.
void func_08884B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 object = G[4];
    G[16] = object;
    call_here(rt, ctx, 0x08AF2924u);
    u32 code = 0u;
    if (G[2] == 0u) {
        G[4] = object;
        call_here(rt, ctx, 0x08AF2954u);
        const u32 state = G[2];
        if (state == 1u || state == 2u || state == 3u) code = state;
    }
    G[4] = code;
    G[2] = code;
}
// Resets the object at a0: its vtable becomes 0x08CC16E8 while 0x0888598C runs on it; then, when the word at +0xC is set, 0x08885CEC and
// 0x08B64654 run on that word. Finally +0xC is cleared and the vtable becomes 0x08CBF428 (v0 holds that value).
void func_08885EB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC16E8u; G[17] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x0888598Cu); G[16] = word(rt, G[17] + 0xCu); G[4] = G[16]; if (G[16] != 0u) { call_here(rt, ctx, 0x08885CECu); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[2] = 0x08CBF428u; put(rt, G[17] + 0xCu, 0u); put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; }
// 0x0888FF7C is called on a0 and a1. When it answers non-zero, 0x0888FE78 runs on a0 and a1 (the same), and the answer is 1 when the
// signed a2 is below its result, 0 otherwise. When 0x0888FF7C answers 0 the answer is 0.
void func_08890004(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = G[4];
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    G[16] = object;
    G[17] = a1;
    G[18] = a2;
    call_here(rt, ctx, 0x0888FF7Cu);
    G[4] = object;
    G[5] = a1;
    u32 answer = 0u;
    if (G[2] != 0u) {
        call_here(rt, ctx, 0x0888FE78u);
        answer = static_cast<s32>(a2) < static_cast<s32>(G[2]) ? 1u : 0u;
    }
    G[2] = answer;
}
// 0x0888FC28 is called with a0 = a1 and a1 = a2. When it answers non-zero, the object at a0 gets a1 at +0 and a2 at +4, then 0x08890068
// runs on it, and the answer is 1. Otherwise the answer is 0.
void func_08890288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = G[4];
    const u32 first = G[5];
    const u32 second = G[6];
    G[16] = object;
    G[17] = first;
    G[18] = second;
    G[4] = first;
    G[5] = second;
    call_here(rt, ctx, 0x0888FC28u);
    G[4] = object;
    u32 answer = 0u;
    if (G[2] != 0u) {
        put(rt, object, first);
        put(rt, object + 4u, second);
        call_here(rt, ctx, 0x08890068u);
        answer = 1u;
    }
    G[2] = answer;
}
// Clears the byte at a0 + 0xF0. When the word at +0xEC is non-zero, tail-calls 0x08894E10 with a0 = a0 + 0xB4. Otherwise calls 0x08894EC4
// with a0 = a0 + 0xB4, then tail-calls 0x08894E8C with a0 = a0 + 0xB4 and a1 = the word at +0xF4.
void func_088963F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0x08894E10u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const u32 object = G[4];
        const u32 sub = object + 0xB4u;
        G[16] = object;
        G[17] = sub;
        G[4] = sub;
        G[2] = word(rt, object + 0xECu);
        store8(object + 0xF0u, 0u);
        if (G[2] == 0u) {
            call_here(rt, ctx, 0x08894EC4u);
            G[5] = word(rt, object + 0xF4u);
            G[4] = sub;
            target = 0x08894E8Cu;
        }
    }
    jump(ctx, target);
}
// Leaf: cross product of the three-float vectors at a1 (a) and a2 (b) stored at a0: x = a.y*b.z - a.z*b.y, y = a.z*b.x - a.x*b.z,
// z = a.x*b.y - a.y*b.x, with the multiplications and subtractions as the single-precision ops of the asm (f0 = z on exit).
void func_088996D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = G[4];
    const u32 a = G[5];
    const u32 b = G[6];
    const float ax = float_at(rt, a);
    const float ay = float_at(rt, a + 4u);
    const float az = float_at(rt, a + 8u);
    const float bx = float_at(rt, b);
    const float by = float_at(rt, b + 4u);
    const float bz = float_at(rt, b + 8u);
    const float x = psp_mul(ay, bz) - psp_mul(az, by);
    const float y = psp_mul(az, bx) - psp_mul(ax, bz);
    const float z = psp_mul(ax, by) - psp_mul(ay, bx);
    put_float(rt, out, x);
    put_float(rt, out + 4u, y);
    put_float(rt, out + 8u, z);
    ctx.fpr[0] = z;
}
// Zeroes the object at a0: its word at +0, then the words at +4 to +0x1C; 0x08B28DCC runs on the sub-object at +0x20. Then the word at
// +0x48 becomes -1, the byte at +0x2DC 0, and the words at +0x4C to +0x58 0.
void func_088AB1F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 object = G[4];
    G[16] = object;
    put(rt, object, 0u);
    G[4] = object + 0x20u;
    for (u32 offset = 0x4u; offset <= 0x1Cu; offset += 4u) put(rt, object + offset, 0u);
    call_here(rt, ctx, 0x08B28DCCu);
    G[2] = 0xFFFFFFFFu;
    put(rt, object + 0x48u, G[2]);
    store8(object + 0x2DCu, 0u);
    for (u32 offset = 0x4Cu; offset <= 0x58u; offset += 4u) put(rt, object + offset, 0u);
}
// Sets up the object at a0: 0x08B34888 runs on its sub-object at +0x20; then 0x08B9355C runs on the field at +8 with a1 = its word
// +8 (the field's own word is then set: +0x10 and +0xC to object + 0xC, +0x14 and +8 to 0). Tail-calls 0x08B34B24 with a0 = the sub-object.
void func_088B0754(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x20u; G[17] = G[4] + 8u; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[16] += 0xCu; G[5] = word(rt, G[17] + 8u); G[4] = G[17]; call_here(rt, ctx, 0x08B9355Cu); put(rt, G[17] + 0x10u, G[16]); G[4] = G[18]; put(rt, G[17] + 0x14u, 0u); put(rt, G[17] + 0xCu, G[16]); put(rt, G[17] + 8u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
// Stores a1 in the frame, runs 0x08BB0EA4 on (frame, object + 0x329), then 0x08BB0ED0 on (frame, frame + 8) and keeps the two words
// it wrote (+8 and +0xC) at object + 0x308 and + 0x30C. Then 0x088B4178 runs on (object + 0x310, frame) and 0x08BB0EFC on
// (frame, object + 0x32A).
void func_088B1A24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = frame.at(0u); put(rt, frame.at(0u), G[5]); G[5] = G[16] + 0x329u; call_here(rt, ctx, 0x08BB0EA4u); G[4] = frame.at(0u); G[5] = frame.at(8u); call_here(rt, ctx, 0x08BB0ED0u); G[2] = word(rt, frame.at(8u)); G[3] = word(rt, frame.at(0xCu)); G[5] = frame.at(0u); G[4] = G[16] + 0x310u; put(rt, G[16] + 0x308u, G[2]); put(rt, G[16] + 0x30Cu, G[3]); call_here(rt, ctx, 0x088B4178u); G[4] = frame.at(0u); G[5] = G[16] + 0x32Au; call_here(rt, ctx, 0x08BB0EFCu); } G[16] = s0; }
// 0x088B6600: the row of a0's 72-byte table at +0xA4 that the byte at a1 selects (row = a0 + 0xA4 + byte * 72). Byte 0xFF
// returns a0 + 0x88 when the halfword at a1 is non-zero after xor 0x1FF, else a0 + 0x90. Any other byte returns the row's slot
// (next byte + 1 when it is below the row count at +0x40 minus 1, else 0) times 8 past the row.
void func_088B6600(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 byte = load8(pointer);
    const u32 row = self + 0xA4u + (byte << 6) + (byte << 3);
    u32 result;
    if (byte != 0xFFu) {
        const u32 limit = word(rt, row + 0x40u) - 1u;
        const u32 next = load8(pointer + 1u);
        const u32 slot = next < limit ? next + 1u : 0u;
        result = row + (slot << 3);
    } else {
        const bool flagged = (load16(pointer) ^ 0x1FFu) != 0u;
        result = flagged ? self + 0x88u : self + 0x90u;
    }
    ctx.gpr[2] = result;
}
// 0x088CF9C4: when the word at +0xC0 is below the word at +0x64 (signed) returns 1 and only clears +0xD4 and +0xB8. Otherwise
// calls 0x088CF978, then 0x088CF2CC on (self, the word at +0xB4, its result) and stores that result at +0xB4, adds the float
// at +0xD4 to the float at +0xD0, and clears +0xD4 and +0xB8.
void func_088CF9C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const bool below = static_cast<s32>(word(rt, self + 0xC0u)) < static_cast<s32>(word(rt, self + 0x64u));
    if (!below) {
        call_here(rt, ctx, 0x088CF978u);
        const u32 result = call_set(rt, ctx, 0x088CF2CCu, {self, word(rt, self + 0xB4u), ctx.gpr[2]});
        put(rt, self + 0xB4u, result);
        const float step = float_at(rt, self + 0xD4u);
        const float sum = float_at(rt, self + 0xD0u) + step;
        ctx.fpr[1] = step;
        ctx.fpr[0] = sum;
        put_float(rt, self + 0xD0u, sum);
    } else {
        ctx.gpr[2] = 1u;
    }
    put(rt, self + 0xD4u, 0u);
    put(rt, self + 0xB8u, 0u);
}
// 0x088DB2E4: searches the indices below the count that 0x088D9F80 returns for a0 (re-asked each step) for the first one
// that 0x088DB2C8 accepts (a0, index); returns that index, or -1 when the count runs out first.
void func_088DB2E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[17] = self;
    u32 index = 0u;
    for (;;) {
        const s32 count = static_cast<s32>(call_set(rt, ctx, 0x088D9F80u, {self}));
        if (static_cast<s32>(index) >= count) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            return;
        }
        const u32 accepted = call_set(rt, ctx, 0x088DB2C8u, {self, index});
        if (accepted != 0u) {
            ctx.gpr[2] = index;
            return;
        }
        index += 1u;
    }
}
// 0x088ED6F4: stores a1 at +0x38 of the object at +0x114 of a0 and, when a1 is non-zero, first calls that object's vtable
// entry at +8 (with the object as a0 and a1 unchanged) and then tail-jumps to 0x088ECB0C with a0 = self, a1 = the object.
// When a1 is zero it clears the +0x38 word and tail-jumps to 0x088ECB14 with a0 = self, a1 = the object.
void func_088ED6F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0x088ECB14u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = self;
        const u32 value = ctx.gpr[5];
        if (value == 0u) {
            put(rt, word(rt, self + 0x114u) + 0x38u, 0u);
            ctx.gpr[5] = word(rt, self + 0x114u);
        } else {
            put(rt, word(rt, self + 0x114u) + 0x38u, value);
            const u32 object = word(rt, self + 0x114u);
            const u32 method = word(rt, word(rt, object) + 0x8u);
            ctx.gpr[4] = object;
            call_here(rt, ctx, method);
            ctx.gpr[5] = word(rt, self + 0x114u);
            ctx.gpr[4] = self;
            target = 0x088ECB0Cu;
        }
    }
    jump(ctx, target);
}
// 0x088FBE28: calls 0x08B1BE58 with the word at +0x10 of a1 and stores a0 + 0x10 + index * 8 at +0x1C of that address (a0 + 0x10),
// then tail-jumps to 0x088FBDC0 with the same a0, a1, a2; v0 is that stored address.
void func_088FBE28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        const u32 self = ctx.gpr[4];
        const u32 second = ctx.gpr[5];
        const u32 third = ctx.gpr[6];
        const u32 slots = self + 0x10u;
        ctx.gpr[16] = slots;
        ctx.gpr[17] = self;
        const u32 index = call_set(rt, ctx, 0x08B1BE58u, {word(rt, second + 0x10u)});
        const u32 slot = slots + (index << 3);
        put(rt, slots + 0x1Cu, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[4] = self;
        ctx.gpr[5] = second;
        ctx.gpr[6] = third;
    }
    jump(ctx, 0x088FBDC0u);
}
// 0x088FD9F0: a big-endian table at a0. The word at +4 becomes swap(swap(word at +4) + a1) (a1 added to the big-endian value),
// then for each entry i below the big-endian count at +0 the word at swap(word at +4) + 4 * i gets swap(a1 + its value) when
// its value (swapped) is non-zero. Returns 0 with the final index in a3. Leaf function.
void func_088FD9F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = __builtin_bswap32(word(rt, G[4] + 4u)); G[8] = word(rt, G[4]); G[7] = 0u; G[2] += G[5]; G[2] = __builtin_bswap32(G[2]); put(rt, G[4] + 4u, G[2]); for (;;) { G[2] = __builtin_bswap32(G[8]); G[2] = G[7] < G[2] ? 1u : 0u; G[3] = G[7] << 2; G[7] += 1u; if (G[2] == 0u) break; G[2] = __builtin_bswap32(word(rt, G[4] + 4u)); G[6] = G[3] + G[2]; G[3] = __builtin_bswap32(word(rt, G[6])); G[2] = G[5] + G[3]; G[2] = __builtin_bswap32(G[2]); if (G[3] != 0u) { put(rt, G[6], G[2]); G[8] = word(rt, G[4]); } } }
// 0x08900058: moves the table of entries at a0 by delta = a0 - the word at +4: stores a0 at +4, and rebases the entry table
// at +0x14 (base + delta) for the word at +0x10 entries. Each 32-byte entry gets its +4 and +0xC words shifted by delta.
// Leaf function: no calls, no frame.
void func_08900058(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 oldLink = word(rt, self + 4u);
    const u32 count = word(rt, self + 0x10u);
    const u32 oldTable = word(rt, self + 0x14u);
    const u32 delta = self - oldLink;
    put(rt, self + 4u, self);
    u32 table = oldTable + delta;
    put(rt, self + 0x14u, table);
    G[2] = oldLink;
    G[3] = count;
    if (static_cast<s32>(count) > 0) {
        u32 i = 0u;
        do {
            const u32 entry = table + (i << 5);
            G[3] = entry;
            const u32 second = delta + word(rt, entry + 0xCu);
            const u32 first = delta + word(rt, entry + 4u);
            i += 1u;
            put(rt, entry + 4u, first);
            put(rt, entry + 0xCu, second);
            table = word(rt, self + 0x14u);
            G[2] = static_cast<s32>(i) < static_cast<s32>(word(rt, self + 0x10u)) ? 1u : 0u;
        } while (G[2] != 0u);
    }
}
void func_0890103C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[3] = float_at(rt, G[4] + 0x14u); if (ctx.fpr[3] < ctx.fpr[12]) { ctx.fpr[0] = ctx.fpr[12] / ctx.fpr[3]; ctx.fpr[2] = std::bit_cast<float>(static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[0]))); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[2]))); ctx.fpr[1] = psp_mul(ctx.fpr[3], ctx.fpr[1]); ctx.fpr[12] = ctx.fpr[12] - ctx.fpr[1]; } else { ctx.fpr[0] = 0.0f; if (ctx.fpr[12] < ctx.fpr[0]) { ctx.fpr[1] = ctx.fpr[12] / ctx.fpr[3]; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[0]; ctx.fpr[2] = std::bit_cast<float>(static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[1]))); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[2]))); ctx.fpr[0] = psp_mul(ctx.fpr[3], ctx.fpr[0]); ctx.fpr[12] = ctx.fpr[12] - ctx.fpr[0]; } } ctx.fpr[0] = ctx.fpr[12]; }
// 0x089063A8: reads the 48-byte entry a2 of a0's table at +0x30 and tests its halfword at +0x2E: for a1 == 2 returns 1 when
// bit 2 (0x4) is clear, for a1 == 1 when bit 3 (0x8) is clear, and 1 for any other a1 (leaf, no calls).
void func_089063A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 entry = word(rt, ctx.gpr[4] + 0x30u) + ((ctx.gpr[6] << 6) - (ctx.gpr[6] << 4));
    const u32 kind = ctx.gpr[5];
    if (kind == 2u) {
        ctx.gpr[2] = (load16(entry + 0x2Eu) & 0x4u) == 0u ? 1u : 0u;
    } else if (kind == 1u) {
        ctx.gpr[2] = (load16(entry + 0x2Eu) & 0x8u) == 0u ? 1u : 0u;
    } else {
        ctx.gpr[2] = 1u;
    }
}
// func_089063A8 with other constants:
void func_0889A090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 entry = word(rt, ctx.gpr[4] + 0x30u) + ((ctx.gpr[6] << 6) - (ctx.gpr[6] << 4));
    const u32 kind = ctx.gpr[5];
    if (kind == 2u) {
        ctx.gpr[2] = (load16(entry + 0x2Eu) & 0x4u) == 0u ? 1u : 0u;
    } else if (kind == 1u) {
        ctx.gpr[2] = (load16(entry + 0x2Eu) & 0x8u) == 0u ? 1u : 0u;
    } else {
        ctx.gpr[2] = 1u;
    }
}
// 0x0890B0F4: calls 0x0890B06C with a1 and sets (a2's low byte non-zero) or clears the bit 1 << (result & 31) in the word
// that a0 points at (its pointer is read before the call). v0 is the updated word.
void func_0890B0F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    const u32 table = word(rt, self);
    ctx.gpr[16] = flag;
    ctx.gpr[17] = table;
    const u32 index = call_set(rt, ctx, 0x0890B06Cu, {ctx.gpr[5]});
    const u32 mask = 1u << (index & 31u);
    const u32 updated = flag != 0u ? (word(rt, table) | mask) : (word(rt, table) & ~mask);
    put(rt, table, updated);
    ctx.gpr[2] = updated;
}
// 0x08931CA0: calls 0x089363FC with a0 (the caller's a0) and then 0x089368DC on its result with a1, a2, a3 as they came in;
// if that returns non-zero, stores a2 at +0x10 and a3 at +0x14 of a0 and returns 1, else returns 0.
void func_08931CA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    ctx.gpr[18] = self;
    ctx.gpr[17] = third;
    ctx.gpr[16] = second;
    call_here(rt, ctx, 0x089363FCu);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = first;
    ctx.gpr[6] = second;
    ctx.gpr[7] = third;
    call_here(rt, ctx, 0x089368DCu);
    u32 answer = 0u;
    if (ctx.gpr[2] != 0u) {
        put(rt, self + 0x10u, second);
        answer = 1u;
        put(rt, self + 0x14u, third);
    }
    ctx.gpr[2] = answer;
}
// 0x0893C80C: a float blend over the slot at (a0 + 8) + a2 * 4. Starts from the float at slot + 0x10, calls 0x08955300 with the
// arguments as they came in, and adds the float at (a2 * 4 + the result) to it. Then returns that sum plus the float at slot + 0x34
// times f12. The saved floats f20 and f21 are restored on return.
void func_0893C80C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}, {52u, 0x10u}, {53u, 0x14u}});
    const u32 self = ctx.gpr[4];
    const u32 scaledIndex = ctx.gpr[6] << 2;
    ctx.fpr[21] = ctx.fpr[12];
    ctx.gpr[16] = scaledIndex;
    const u32 slot = word(rt, self + 0x8u) + scaledIndex;
    ctx.gpr[17] = slot;
    ctx.fpr[20] = float_at(rt, slot + 0x10u);
    call_here(rt, ctx, 0x08955300u);
    const u32 offset = scaledIndex + ctx.gpr[2];
    ctx.gpr[16] = offset;
    ctx.fpr[1] = float_at(rt, offset);
    ctx.fpr[0] = float_at(rt, slot + 0x34u);
    ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[1];
    ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[21]);
    ctx.fpr[0] = ctx.fpr[20] + ctx.fpr[0];
}
// 0x089405AC: calls 0x0894052C with its arguments as they came in, then 0x08940328 and 0x08940290 with a0 and a1 (and a2 for the
// first), and tail-jumps to 0x08940218 with a2 = 1.
void func_089405AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; call_here(rt, ctx, 0x0894052Cu); G[6] = G[16]; G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08940328u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08940290u); G[4] = G[17]; G[5] = G[18]; G[6] = 1u; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08940218u); }
// 0x0895DCB8: reads the halfword at +0x2B4 of entry a1 (a1 * 2 past the word at a0 + 0xC). When the float at +8 of the word at
// a0 + 0x14 is 1.0 that halfword is the result. Otherwise the result is trunc(that float * the halfword as a float, a negative
// halfword folded as (h >> 1 | h & 1) doubled, as the asm does).
void func_0895DCB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float scale = float_at(rt, word(rt, self + 0x14u) + 0x8u);
    const u32 entry = (ctx.gpr[5] << 1) + word(rt, self + 0xCu);
    const u32 half = load16(entry + 0x2B4u);
    u32 result = half;
    if (scale != 1.0f) {
        float value = static_cast<float>(static_cast<s32>(half));
        if (static_cast<s32>(half) < 0) {
            const u32 halved = (half >> 1) | (half & 1u);
            value = static_cast<float>(static_cast<s32>(halved));
            value = value + value;
        }
        result = static_cast<u32>(trunc_w_s(psp_mul(scale, value)));
    }
    ctx.gpr[2] = result;
}
// 0x0895DD1C: reads the halfword at +0x2A6 of entry a1 (a1 * 2 past the word at a0 + 0xC). When the float at +8 of the word at
// a0 + 0x14 is 1.0 that halfword is the result. Otherwise the result is trunc(that float * the halfword as a float, a negative
// halfword folded as (h >> 1 | h & 1) doubled, as the asm does).
void func_0895DD1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float scale = float_at(rt, word(rt, self + 0x14u) + 0x8u);
    const u32 entry = (ctx.gpr[5] << 1) + word(rt, self + 0xCu);
    const u32 half = load16(entry + 0x2A6u);
    u32 result = half;
    if (scale != 1.0f) {
        float value = static_cast<float>(static_cast<s32>(half));
        if (static_cast<s32>(half) < 0) {
            const u32 halved = (half >> 1) | (half & 1u);
            value = static_cast<float>(static_cast<s32>(halved));
            value = value + value;
        }
        result = static_cast<u32>(trunc_w_s(psp_mul(scale, value)));
    }
    ctx.gpr[2] = result;
}
// 0x08961310: walks the circular list at a0 (head = the word at +0): calls the vtable entry +0x10 of the object at each node's
// +8, with that object as a0 and a1 as it came in, until the list comes back to a0. Then calls 0x08BBC0A0 on a0 and makes the
// list empty (head and tail back to a0).
void func_08961310(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4]); G[17] = G[4]; if (G[2] != G[4]) { G[16] = G[2]; do { G[4] = word(rt, G[2] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x10u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); G[2] = G[16]; } while (G[16] != G[17]); } G[4] = G[17]; call_here(rt, ctx, 0x08BBC0A0u); put(rt, G[17] + 4u, G[17]); put(rt, G[17], G[17]); } G[16] = s0; G[17] = s1; }
// 0x08974E9C: sets a0's vtable (0x08CCCF88) and the word at +0x38 (0x08CCD174), calls 0x08BE5BC0 with the word at +0xA8 and +0xAC
// and a2 = the frame's base, then calls 0x08B35254 on the word at +0xA8 when it is not zero, and finally 0x089D8D30 on a0.
// v0 is the last callee's result (or the zero word when the first is skipped).
void func_08974E9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CCCF88u; G[16] = G[4]; G[6] = frame.at(0u); G[4] = word(rt, G[4] + 0xA8u); G[5] = word(rt, G[16] + 0xACu); put(rt, G[16], G[2]); G[2] = 0x08CCD174u; put(rt, G[16] + 0x38u, G[2]); call_here(rt, ctx, 0x08BE5BC0u); G[2] = word(rt, G[16] + 0xA8u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[4] = G[16]; call_here(rt, ctx, 0x089D8D30u); } G[16] = s0; }
// 0x0898E2F4: when a2 > 0, calls 0x0898E170 with a0 = the frame's word at sp + 0 as its out-pointer, reads that word (s0).
// If s0 is zero it calls 0x08A5BB7C on 0x08CA3CB8 first; then calls 0x0898E268 on (s0, a3) and 0x08A5B9EC on the frame's word.
void func_0898E2F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
        const u32 third = ctx.gpr[7];
        ctx.gpr[17] = third;
        if (static_cast<s32>(ctx.gpr[6]) > 0) {
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x0898E170u);
            const u32 found = word(rt, frame.at(0u));
            ctx.gpr[16] = found;
            ctx.gpr[4] = 0x08CA3CB8u;
            if (found == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[4] = found;
            ctx.gpr[5] = third;
            call_here(rt, ctx, 0x0898E268u);
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
// 0x0898E41C: calls 0x0898E170 with a0 = the frame's word at sp + 0 as out-pointer, reads that word (s0). If s0 is zero it calls
// 0x08A5BB7C on 0x08CA3CB8. If a0 is not s0 + 0x12C it calls 0x08A5BAD8 on (a0, the word at s0 + 0x12C). Then calls 0x08A5B9EC
// on the frame's word.
void func_0898E41C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[4] = 0x08CA3CB8u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = G[16] + 0x12Cu; G[4] = G[17]; if (G[17] != G[2]) { G[5] = word(rt, G[16] + 0x12Cu); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// 0x0899315C: sets a0's vtable (0x08CCC098) and the word at +0x38 (0x08CCC2F0), calls 0x08A5B930 on the word at +0x130 and,
// separately, on the word at +0x12C when those are not zero, then tail-jumps to 0x08A0DD40 with a0 = self (a1 stays 0x08CCC2F0).
void func_0899315C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = 0x08CCC098u; G[5] = 0x08CCC2F0u; G[16] = G[4]; G[2] = word(rt, G[4] + 0x130u); put(rt, G[16], G[3]); G[4] = G[2]; put(rt, G[16] + 0x38u, G[5]); if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[2] = word(rt, G[16] + 0x12Cu); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A0DD40u); }
// 0x089A4284: calls 0x08BF63A8 on a0 + 0x16C with a1 = a2, and takes its result as a record (s0 = a0 + 0x170). Returns 0 when that
// record is s0; otherwise 1, and when a1 is not the record's +0x14 it also calls 0x08A5BAD8 on (a1, the word at the record +0x14).
void func_089A4284(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 answer = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const u32 self = ctx.gpr[4];
        const u32 second = ctx.gpr[5];
        const u32 third = ctx.gpr[6];
        ctx.gpr[17] = second;
        ctx.gpr[16] = self + 0x170u;
        ctx.gpr[4] = self + 0x16Cu;
        ctx.gpr[5] = third;
        call_here(rt, ctx, 0x08BF63A8u);
        const u32 found = ctx.gpr[2];
        const u32 record = found + 0x14u;
        ctx.gpr[5] = record;
        if (self + 0x170u != found) {
            answer = 1u;
            if (second != record) {
                ctx.gpr[4] = second;
                ctx.gpr[5] = word(rt, found + 0x14u);
                call_here(rt, ctx, 0x08A5BAD8u);
            }
        }
    }
    ctx.gpr[2] = answer;
}
void func_089B49AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], record = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 local = frame.at(0u);
    const u32 target = self + 0x22Cu;
    ctx.gpr[16] = target;
    if (word(rt, record) == 0u) call_set(rt, ctx, 0x08A39198u, {local, 0x08CF6ED8u});
    else call_set(rt, ctx, 0x08A391F0u, {local, record});
    if (target != local) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, local)});
    call_set(rt, ctx, 0x08A5B9ECu, {local});
}
void func_089BEA14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], value = ctx.gpr[5];
    const u32 base = self + 0x2B0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        ctx.gpr[18] = base;
        ctx.gpr[17] = self;
        ctx.gpr[16] = value;
        call_set(rt, ctx, 0x08B344E0u, {base});
        const u32 object = word(rt, self + 0x264u);
        if (object != 0u) call_indirect(rt, ctx, word(rt, word(rt, object) + 0x7Cu), {object, value});
    }
    tail_call(ctx, 0x08B3457Cu, {base});
}
void func_089BF39C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5] & 0xFFu;
    const u32 base = self + 0x2B0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        ctx.gpr[18] = base;
        ctx.gpr[17] = self;
        ctx.gpr[16] = value;
        call_set(rt, ctx, 0x08B344E0u, {base});
        const u32 object = word(rt, self + 0x264u);
        if (object != 0u) call_indirect(rt, ctx, word(rt, word(rt, object) + 0x60u), {object, value});
    }
    tail_call(ctx, 0x08B3457Cu, {base});
}
void func_089BF5D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float argument = ctx.fpr[12];
    const u32 base = self + 0x2B0u;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}, {52u, 0x10u}});
        ctx.gpr[17] = base;
        ctx.gpr[16] = self;
        ctx.fpr[20] = argument;
        call_set(rt, ctx, 0x08B344E0u, {base});
        const u32 object = word(rt, self + 0x264u);
        if (object != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, object) + 0x70u), {object}, {argument});
        }
    }
    tail_call(ctx, 0x08B3457Cu, {base});
}
void func_089E8340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    ctx.gpr[17] = self;
    const u32 index = call_set(rt, ctx, 0x089E4DE0u, {self, ctx.gpr[5], ctx.gpr[6]});
    ctx.gpr[16] = index;
    if (static_cast<s32>(index) < 0) {
        ctx.fpr[0] = float_at(rt, self + 0x164u);
        return;
    }
    const u32 count = call_set(rt, ctx, 0x089E6B00u, {self});
    if (static_cast<s32>(index) >= static_cast<s32>(count)) {
        ctx.fpr[0] = float_at(rt, self + 0x164u);
        return;
    }
    const u32 entry = call_set(rt, ctx, 0x089E5A1Cu, {self, index});
    ctx.fpr[0] = float_at(rt, entry + 0x1Cu);
}
void func_089E83A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    ctx.gpr[17] = self;
    const u32 index = call_set(rt, ctx, 0x089E4DE0u, {self, ctx.gpr[5], ctx.gpr[6]});
    ctx.gpr[16] = index;
    if (static_cast<s32>(index) < 0) {
        ctx.fpr[0] = float_at(rt, self + 0x160u);
        return;
    }
    const u32 count = call_set(rt, ctx, 0x089E6B00u, {self});
    if (static_cast<s32>(index) >= static_cast<s32>(count)) {
        ctx.fpr[0] = float_at(rt, self + 0x160u);
        return;
    }
    const u32 entry = call_set(rt, ctx, 0x089E5A1Cu, {self, index});
    ctx.fpr[0] = float_at(rt, entry + 0x18u);
}
// 0x089B49AC (a0 = an owner, a1 = a record): a temporary is built at sp from the record (0x08A39198 with 0x08CF6ED8 when the
// record's first word is null, else 0x08A391F0), kept in step with the owner's +0x22C field (0x08A5BAD8) when they differ, and
// destroyed (0x08A5B9EC).
// 0x089BEA14 (a0 = an object, a1 = a value): 0x08B344E0(object + 0x2B0), then the virtual at +0x7C of the object held at
// word(object + 0x264) (when there is one) with a0 = that object and a1 = the value; tail-calls 0x08B3457C(object + 0x2B0).
// 0x089BF39C: the same as 0x089BEA14 with the byte of a1 and the virtual at +0x60.
// 0x089BF5D0 (a0 = an object, f12 = a float): 0x08B344E0(object + 0x2B0), then the virtual at +0x70 of the object held at
// word(object + 0x264) with a0 = that object and f12 = the float; tail-calls 0x08B3457C(object + 0x2B0).
// 0x089E8340 (a0 = a state): 0x089E4DE0(state) gives an index; when it is not negative and below 0x089E6B00(state)'s count,
// the entry 0x089E5A1C(state, index) is the result and its +0x1C float is returned; otherwise state's +0x164 float.
// 0x089E83A4: the same as 0x089E8340 with the entry's +0x18 float and state's +0x160 as the fallback.
// 0x089EC7BC (a0 = an object, a1 = a value): the object at +0x10 is checked (0x08A5BB7C with 0x08CA7CD0 when null) and handed
// to 0x08A71AB8 with the value, then the counter at +0x28 is incremented.
void func_089EC7BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[16] = G[4]; G[17] = word(rt, G[4] + 0x10u); G[4] = 0x08CA7CD0u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08A71AB8u); G[2] = word(rt, G[16] + 0x28u) + 1u; put(rt, G[16] + 0x28u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x089F9D1C: 0x08C0DC90 fills the temporary at sp from 0x08CF5B20's two words, then the table there is released with
// 0x08A5BC54(table, word(+8) - table words, 4) when it is not empty.
void func_089F9D1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 table = 0x08CF5B20u;
    call_set(rt, ctx, 0x08C0DC90u, {word(rt, table), word(rt, table + 4u), frame.at(0u)});
    const u32 begin = word(rt, table);
    const u32 bytes = sra(word(rt, table + 8u) - begin, 2u) << 2;
    if (begin != 0u) call_set(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
}
// 0x08A00BF4 (a0 = an owner, a1 = a limit): 0x08A00B0C(owner) gives a first entry; while it is not null and fewer than the
// limit have been walked, 0x08968A98(entry) gives the next. v0 is the last result, or the first one when the limit is zero.
void func_08A00BF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 limit = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    ctx.gpr[17] = limit;
    u32 entry = call_set(rt, ctx, 0x08A00B0Cu, {ctx.gpr[4]});
    if (entry != 0u && limit != 0u) {
        u32 walked = 0u;
        do {
            entry = call_set(rt, ctx, 0x08968A98u, {entry});
            ++walked;
        } while (entry != 0u && walked != limit);
    }
}
// 0x08A1256C (a0 = a holder): the virtual at +0x20 of a0's vtable gives an object; when it exists the holder's +0x20 word is
// cleared, the object released (0x08AF75A0) and, if the holder's byte +0x24 was set, freed (0x08B35254) and that byte cleared.
void func_08A1256C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    ctx.gpr[17] = self;
    const u32 object = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x20u), {self});
    ctx.gpr[16] = object;
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, self + 0x20u, 0u);
    call_set(rt, ctx, 0x08AF75A0u, {object});
    if (load8(self + 0x24u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, 0x08B35254u, {object});
    store8(self + 0x24u, 0u);
}
// 0x08A23F00 (a0 = an object): sets its vtable to 0x08CD06F8 and runs 0x08A23A2C, then releases the owned object at +0x14
// through its vtable's first entry with a1 = that word (clearing +0x18 and +0x14); tail-calls 0x08A780B0(object).
void func_08A23F00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD06F8u; G[17] = G[4] + 0x14u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08A23A2Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x14u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A780B0u); }
// 0x08A35978 (a0 = an owner): 0x08A354EC fills the temporary at sp with an object; when it is null 0x08A5BB7C reports
// 0x08CACF04, then the owner is moved onto the object's +0x14 (0x08A5BAD8) when they differ and the temporary destroyed.
void func_08A35978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A354ECu); G[4] = 0x08CACF04u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = G[16] + 0x14u; G[4] = G[17]; if (G[17] != G[2]) { G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// 0x08A3713C (a0 = a holder, a1 = an owner, a2/a3 = two records): 0x08B488BC(owner + 0x14, word(a2), word(a3)) gives an
// entry; 0x08B85EB8(holder, entry, sp + 1) is run, or with word(a3) and sp when there is no entry. v0 is the holder.
void func_08A3713C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], owner = ctx.gpr[5];
    const u32 left = ctx.gpr[6], right = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    ctx.gpr[16] = self;
    ctx.gpr[17] = right;
    const u32 entry = call_set(rt, ctx, 0x08B488BCu, {owner + 0x14u, word(rt, left), word(rt, right)});
    if (entry != 0u) call_set(rt, ctx, 0x08B85EB8u, {self, entry, frame.at(1u)});
    else call_set(rt, ctx, 0x08B85EB8u, {self, word(rt, right), frame.at(0u)});
    ctx.gpr[2] = self;
}
// 0x08A37DD0 (a0 = a byte): non-zero clears 0x08CF6750; zero builds the 0x9DC-byte object there once (0x08A5BC20(0x9DC, 4)
// then 0x08A37D94(object)). v0 is the global's word afterwards.
void func_08A37DD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const bool reset = (ctx.gpr[4] & 0xFFu) != 0u;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    if (reset) {
        put(rt, 0x08CF6750u, 0u);
    } else if (word(rt, 0x08CF6750u) == 0u) {
        const u32 object = call_set(rt, ctx, 0x08A5BC20u, {0x9DCu, 4u});
        ctx.gpr[16] = object;
        call_set(rt, ctx, 0x08A37D94u, {object});
        put(rt, 0x08CF6750u, object);
    }
    ctx.gpr[2] = word(rt, 0x08CF6750u);
}
// 0x08A413B0 (a0 = an owner, a1 = a value): with the list cursor at owner + 0x18 already at its end, tail-calls
// 0x08C1ABE0(list, cursor, value); otherwise releases the cursor's object (0x08A40C24) and advances the cursor by 4.
void func_08A413B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool full = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 list = G[4] + 0x14u;
        const u32 value = G[5];
        G[16] = list;
        G[4] = list;
        const u32 next = word(rt, list + 4u);
        G[2] = word(rt, list + 8u);
        G[6] = value;
        if (next == G[2]) {
            G[5] = next;
            G[3] = next;
            full = true;
        } else {
            G[4] = next;
            if (next != 0u) call_here(rt, ctx, 0x08A40C24u);
            const u32 advanced = word(rt, list + 4u) + 4u;
            put(rt, list + 4u, advanced);
            G[3] = advanced;
        }
    }
    if (full) jump(ctx, 0x08C1ABE0u);
}
// 0x08A4A2EC (a0 = unused, a1 = a count, a2 = a holder): with a positive count, the object at word(a2) is checked (0x08A5BB7C
// with 0x08CAED38 when null) and its virtual +0x3C's result goes to 0x08B49858(0x08D69524, result). Otherwise v0 is unchanged.
void func_08A4A2EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    u32 argument = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (static_cast<s32>(ctx.gpr[5]) > 0) {
            const u32 object = word(rt, ctx.gpr[6]);
            ctx.gpr[16] = object;
            if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAED38u});
            argument = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
            tail = true;
        }
    }
    if (tail) tail_call(ctx, 0x08B49858u, {0x08D69524u, argument});
}
// 0x08A4D37C: when 0x08CF68E8 holds an object, it is told to shut down (0x08A4DD4C), cleared, flushed (0x08A4D308) and
// released (0x08B64654); with nothing there v0 is 0.
void func_08A4D37C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = high_half(0x08CF68E8u); G[2] = word(rt, 0x08CF68E8u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08A4DD4Cu); G[16] = word(rt, 0x08CF68E8u); put(rt, 0x08CF68E8u, 0u); G[4] = G[16]; call_here(rt, ctx, 0x08A4D308u); G[4] = G[16]; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B64654u); }
// 0x08A566A8 (a0 = an object, a1 = a value): the object at +0x14 is checked (0x08A5BB7C with 0x08CAF798 when null) and its
// virtual at +0x13C is called with a1 = the object itself and a2 = the value.
void func_08A566A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = word(rt, self + 0x14u);
    ctx.gpr[18] = argument;
    ctx.gpr[17] = self;
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x13Cu), {object, self, argument});
}
// 0x08A5EBCC (a0 = a container, a1 = an owner): decrements the 64-bit counter at +0x18 with its borrow, runs
// 0x08A5DEE8(sp, borrow, low, high), then moves the owner onto the temporary's object (0x08A5BAD8) and destroys it.
void func_08A5EBCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 container = ctx.gpr[4], argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 local = frame.at(0u);
    ctx.gpr[16] = argument;
    const u32 low = word(rt, container + 0x18u), high = word(rt, container + 0x1Cu);
    const u32 next_low = low - 1u;
    const u32 borrow = next_low < low ? 1u : 0u;
    const u32 next_high = borrow + (high - 1u);
    put(rt, container + 0x18u, next_low);
    put(rt, container + 0x1Cu, next_high);
    call_set(rt, ctx, 0x08A5DEE8u, {local, borrow, next_low, next_high});
    if (argument != local) call_set(rt, ctx, 0x08A5BAD8u, {argument, word(rt, local)});
    call_set(rt, ctx, 0x08A5B9ECu, {local});
}
// 0x08A83D70: the same as 0x08A5EBCC with 0x08A83160 in place of 0x08A5DEE8.
void func_08A83D70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 container = ctx.gpr[4], argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 local = frame.at(0u);
    ctx.gpr[16] = argument;
    const u32 low = word(rt, container + 0x18u), high = word(rt, container + 0x1Cu);
    const u32 next_low = low - 1u;
    const u32 borrow = next_low < low ? 1u : 0u;
    const u32 next_high = borrow + (high - 1u);
    put(rt, container + 0x18u, next_low);
    put(rt, container + 0x1Cu, next_high);
    call_set(rt, ctx, 0x08A83160u, {local, borrow, next_low, next_high});
    if (argument != local) call_set(rt, ctx, 0x08A5BAD8u, {argument, word(rt, local)});
    call_set(rt, ctx, 0x08A5B9ECu, {local});
}
void func_08A5EC90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 object = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 slot = frame.at(0u);
    const u32 old_low = word(rt, object + 0x18u);
    const u32 old_high = word(rt, object + 0x1Cu);
    const u32 new_low = old_low - 1u;
    const u32 borrow = new_low < old_low ? 1u : 0u;
    const u32 new_high = old_high - 1u + borrow;
    put(rt, object + 0x18u, new_low);
    put(rt, object + 0x1Cu, new_high);
    ctx.gpr[16] = owner;
    ctx.gpr[4] = slot;
    ctx.gpr[5] = borrow;
    ctx.gpr[6] = old_low;
    ctx.gpr[7] = old_high;
    call_here(rt, ctx, 0x08A5DEE8u);
    ctx.gpr[4] = owner;
    if (owner != slot) {
        ctx.gpr[5] = word(rt, slot);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08A61444(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 target = ctx.gpr[4] + 0x18u;
    const u32 owner = ctx.gpr[5];
    ctx.gpr[18] = target;
    ctx.gpr[16] = owner;
    ctx.gpr[4] = 0xCu;
    ctx.gpr[5] = 0x4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 block = ctx.gpr[2];
    ctx.gpr[17] = block;
    const u32 end = block + 0x8u;
    ctx.gpr[2] = end;
    ctx.gpr[5] = owner;
    ctx.gpr[4] = end;
    if (end != 0u) call_here(rt, ctx, 0x08A61BD0u);
    ctx.gpr[4] = block;
    ctx.gpr[5] = target;
    jump(ctx, 0x08B5C078u);
}
// 0x08A5EC90: decrements the 64-bit count at a0+0x18 (the borrow carries into the high word), calls 0x08A5DEE8 with a result
// slot on the stack and the old count, then 0x08A5BAD8 on the slot's word when a1 is not that slot, then 0x08A5B9EC on the slot.
// 0x08A61444: allocates 12 bytes (0x08A5BC20, align 4); when the block's end (block + 8) is not null, calls 0x08A61BD0 with
// it and a1 = a1 of the caller; then tail-jumps to 0x08B5C078 with a0 = the block and a1 = a0 + 0x18.
// 0x08A6538C: sets the object at a0 to the vtable 0x08CD29A8 with its flag byte at +4 set to 7; calls 0x08A6972C on a0 + 8,
// then 0x08A75D04 on a0 + 0xC with a1 = a1 of the caller; tail-jumps to 0x08A5D438 with a0 = a0 + 0x18.
void func_08A6538C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 7u; G[17] = G[6]; G[16] = G[4]; store8(G[4] + 4u, G[2]); G[2] = 0x08CD29A8u; G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[3] &= 0xFFu; put(rt, G[4] + 4u, G[3]); G[4] += 8u; call_here(rt, ctx, 0x08A6972Cu); G[4] = G[16] + 0xCu; G[5] = G[17]; call_here(rt, ctx, 0x08A75D04u); G[4] = G[16] + 0x18u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5D438u); }

// 0x08A78B20: loads the owner from *a1 (a null owner calls 0x08A5BB7C with 0x08CB0E38), calls 0x08A85B1C on owner + 4 with a
// result slot on the stack, copies the slot's word into a0 through 0x08A5BAD8 when a0 is not the slot, then 0x08A5B9EC.
void func_08A78B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 out = ctx.gpr[4];
    const u32 owner = word(rt, ctx.gpr[5]);
    ctx.gpr[17] = out;
    ctx.gpr[16] = owner;
    if (owner == 0u) {
        ctx.gpr[4] = 0x08CB0E38u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[5] = word(rt, owner + 0x4u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = out;
    if (out != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}

// 0x08A78B84: as 0x08A78B20, with the word at owner + 8 passed to 0x08A85B1C.
void func_08A78B84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 out = ctx.gpr[4];
    const u32 owner = word(rt, ctx.gpr[5]);
    ctx.gpr[17] = out;
    ctx.gpr[16] = owner;
    if (owner == 0u) {
        ctx.gpr[4] = 0x08CB0E38u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[5] = word(rt, owner + 0x8u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = out;
    if (out != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}

// 0x08A78D20: as 0x08A78B20, with 0x08A77444 called on a result slot and the owner (a1 = owner).
void func_08A78D20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[16] = word(rt, G[5]); G[4] = 0x08CB0E38u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08A77444u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }

// 0x08A80608: calls 0x08A76ACC on a0, sets the vtable 0x08CCFA70 at a0, calls 0x08A76ABC on a0 + 0x14 with a1, then 0x08A802BC
// on a0 + 0x18 with a1 = a result slot holding a2.
void func_08A80608(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 object = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    ctx.gpr[18] = arg2;
    ctx.gpr[17] = arg1;
    ctx.gpr[16] = object;
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, object, 0x08CCFA70u);
    ctx.gpr[5] = arg1;
    ctx.gpr[4] = object + 0x14u;
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[4] = object + 0x18u;
    ctx.gpr[5] = frame.at(0u);
    put(rt, frame.at(0u), arg2);
    call_here(rt, ctx, 0x08A802BCu);
}

// 0x08A83E34: decrements the 64-bit count at a0+0x18 (as 0x08A5EC90), calls 0x08A83160 with the slot and the old count,
// then 0x08A5BAD8 on the slot's word when a1 is not that slot, then 0x08A5B9EC on the slot.
void func_08A83E34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 object = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 slot = frame.at(0u);
    const u32 old_low = word(rt, object + 0x18u);
    const u32 old_high = word(rt, object + 0x1Cu);
    const u32 new_low = old_low - 1u;
    const u32 borrow = new_low < old_low ? 1u : 0u;
    const u32 new_high = old_high - 1u + borrow;
    put(rt, object + 0x18u, new_low);
    put(rt, object + 0x1Cu, new_high);
    ctx.gpr[16] = owner;
    ctx.gpr[4] = slot;
    ctx.gpr[5] = borrow;
    ctx.gpr[6] = old_low;
    ctx.gpr[7] = old_high;
    call_here(rt, ctx, 0x08A83160u);
    ctx.gpr[4] = owner;
    if (owner != slot) {
        ctx.gpr[5] = word(rt, slot);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}

// 0x08A870C8: calls 0x08A76AA0 on a result slot; the object at a0+0x14 (a null one calls 0x08A5BB7C with 0x08CB190C) gets its
// vtable entry +0x38 called with a1 = the slot and a2 = a3 = 0; then 0x08A5B9EC on the slot.
void func_08A870C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 holder = ctx.gpr[4];
    ctx.gpr[16] = holder;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A76AA0u);
    ctx.gpr[4] = 0x08CB190Cu;
    const u32 object = word(rt, holder + 0x14u);
    ctx.gpr[16] = object;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = object;
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    call_here(rt, ctx, word(rt, word(rt, object) + 0x38u));
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}

// 0x08A8A278: calls 0x08A5CFB8 on a0 with a1 = 0x08CF6FDC, sets the vtable 0x08CD3438 at a0, calls 0x08A76ABC on a0 + 0x18
// with a1 = the caller's a1; then tail-jumps to 0x08A76ABC on a0 + 0x1C with a1 = the caller's a2.
void func_08A8A278(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 last = ctx.gpr[6];
    ctx.gpr[17] = value;
    ctx.gpr[18] = last;
    ctx.gpr[16] = object;
    ctx.gpr[5] = 0x08CF6FDCu;
    call_here(rt, ctx, 0x08A5CFB8u);
    put(rt, object, 0x08CD3438u);
    ctx.gpr[5] = value;
    ctx.gpr[4] = object + 0x18u;
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[4] = object + 0x1Cu;
    ctx.gpr[5] = last;
    jump(ctx, 0x08A76ABCu);
}
// func_08A8A278 with other constants:
void func_08A8A214(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 last = ctx.gpr[6];
    ctx.gpr[17] = value;
    ctx.gpr[18] = last;
    ctx.gpr[16] = object;
    ctx.gpr[5] = 0x08CF6FDCu;
    call_here(rt, ctx, 0x08A5CFB8u);
    put(rt, object, 0x08CD3438u);
    ctx.gpr[5] = value;
    ctx.gpr[4] = object + 0x18u;
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[4] = object + 0x1Cu;
    ctx.gpr[5] = last;
    jump(ctx, 0x08A76ABCu);
}

// 0x08A94FEC: stores a1 in a result slot, calls 0x08A76AAC on the slot (a0 = slot, a1 = its address), then 0x08AA8168 with
// a0 = the caller's a0, a1 = the caller's a2 and a2 = the slot; then 0x08A5B9EC on the slot. Returns the caller's a0.
void func_08A94FEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = frame.at(4u); G[18] = G[4]; G[4] = G[16]; G[17] = G[6]; put(rt, frame.at(0u), G[5]); G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; G[5] = G[17]; G[6] = G[16]; call_here(rt, ctx, 0x08AA8168u); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }

// 0x08A984F8: as 0x08A94FEC, with 0x08AA7464 in place of 0x08AA8168.
void func_08A984F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 object = ctx.gpr[4];
    const u32 slot = frame.at(0x4u);
    const u32 last = ctx.gpr[6];
    ctx.gpr[18] = object;
    ctx.gpr[16] = slot;
    ctx.gpr[17] = last;
    put(rt, frame.at(0u), ctx.gpr[5]);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A76AACu);
    ctx.gpr[4] = object;
    ctx.gpr[5] = last;
    ctx.gpr[6] = slot;
    call_here(rt, ctx, 0x08AA7464u);
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = object;
}

// 0x08A9DCB0: a0 & 0xFF nonzero: clears the word at 0x08CFF6EC and returns it. Otherwise returns that word, allocating 0x80
// bytes (0x08A5BC20) and running 0x08A9DBE0 on the block and storing it there when the word was still null.
void func_08A9DCB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 flag = ctx.gpr[4] & 0xFFu;
    ctx.gpr[17] = high_half(0x08CFF6ECu);
    if (flag != 0u) {
        put(rt, 0x08CFF6ECu, 0u);
    } else if (word(rt, 0x08CFF6ECu) == 0u) {
        ctx.gpr[5] = 0x4u;
        ctx.gpr[4] = 0x80u;
        call_here(rt, ctx, 0x08A5BC20u);
        const u32 block = ctx.gpr[2];
        ctx.gpr[16] = block;
        ctx.gpr[4] = block;
        call_here(rt, ctx, 0x08A9DBE0u);
        put(rt, 0x08CFF6ECu, block);
    }
    ctx.gpr[2] = word(rt, 0x08CFF6ECu);
}

// 0x08AA1A28: calls the vtable entry 0x110 of the object at a0 with a 2-byte buffer on the stack (a2 = 2); then stores at a1
// a half-word that is zero and then the buffer's two bytes read as a big-endian value, with the sign of the high byte
// propagated into the high part (sign extended 8-bit shift); returns that value.
void func_08AA1A28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 destination = ctx.gpr[5];
    ctx.gpr[16] = destination;
    const u32 vtable = word(rt, ctx.gpr[4]);
    ctx.gpr[6] = 0x2u;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, word(rt, vtable + 0x110u));
    store16(destination, 0u);
    u32 value = 0u;
    for (u32 cursor = frame.at(0u), end = frame.at(2u); cursor != end; ++cursor) {
        const u32 byte = load8(cursor);
        value = (sext(value & 0xFFu, 8u) << 8) | byte;
        ctx.gpr[3] = byte;
    }
    store16(destination, value);
    ctx.gpr[2] = value;
}

// 0x08AA1AD8: as 0x08AA1A28 without the sign extension: the high byte is shifted in unsigned, masked to 16 bits.
void func_08AA1AD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 destination = ctx.gpr[5];
    ctx.gpr[16] = destination;
    const u32 vtable = word(rt, ctx.gpr[4]);
    ctx.gpr[6] = 0x2u;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, word(rt, vtable + 0x110u));
    store16(destination, 0u);
    u32 value = 0u;
    for (u32 cursor = frame.at(0u), end = frame.at(2u); cursor != end; ++cursor) {
        const u32 byte = load8(cursor);
        value = ((value << 8) & 0xFFFFu) | byte;
        ctx.gpr[3] = byte;
    }
    store16(destination, value);
    ctx.gpr[2] = value;
}

// 0x08AA5D2C: a tail call. The object at *a0 (a null one calls 0x08A5BB7C with 0x08CB2EB8) has its vtable entry +0x10C
// jumped to with a0 = object, a1 = the caller's a1 and a2 = the caller's a2.
void func_08AA5D2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5]; G[16] = word(rt, G[4]); G[4] = 0x08CB2EB8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[5] = G[17]; G[2] = word(rt, G[3] + 0x10Cu); G[6] = G[18]; G[25] = G[2]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, G[25]); }

// 0x08AB3560: calls 0x08A9E820 on a0, then sets the vtable 0x08CD5768 at a0 and stores a1, a2, a3 at +0x20, +0x24, +0x28 and
// zero at +0x2C.
void func_08AB3560(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 object = G[4];
    const u32 arg1 = G[5];
    const u32 arg2 = G[6];
    const u32 arg3 = G[7];
    G[16] = object;
    G[17] = arg1;
    G[18] = arg2;
    G[19] = arg3;
    call_here(rt, ctx, 0x08A9E820u);
    G[2] = 0x08CD5768u;
    put(rt, object, G[2]);
    put(rt, object + 0x20u, arg1);
    put(rt, object + 0x24u, arg2);
    put(rt, object + 0x28u, arg3);
    put(rt, object + 0x2Cu, 0u);
}

// 0x08AB83CC: a string scanner (a leaf). The cursor at *(a0+4) is advanced past blanks: returns 0x3B at the end (NUL), 0x20
// at ';', 9 at a space, 0xA at a tab, 0xD at a line feed (the cursor is not advanced there), and 0xD at a carriage return
// (advanced). A null cursor returns with v0 unchanged. Each advance stores the cursor back at +4.
void func_08AB83CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[5] = word(rt, ctx.gpr[4] + 0x4u);
    if (ctx.gpr[5] == 0u) return;
    u32 ch = sext(load8(ctx.gpr[5]), 8u);
    ctx.gpr[3] = ch;
    for (;;) {
        if (ch == 0u) {
            ctx.gpr[2] = 0x3Bu;
            return;
        }
        if (ch == 0x3Bu) {
            ctx.gpr[2] = 0x20u;
            return;
        }
        if (ch == 0x20u) {
            ctx.gpr[2] = 0x9u;
            return;
        }
        if (ch == 0x9u) {
            ctx.gpr[2] = 0xAu;
            return;
        }
        if (ch == 0xAu) {
            ctx.gpr[2] = 0xDu;
            return;
        }
        ctx.gpr[2] = 0xDu;
        ctx.gpr[5] += 1u;
        if (ch == 0xDu) return;
        put(rt, ctx.gpr[4] + 0x4u, ctx.gpr[5]);
        ch = sext(load8(ctx.gpr[5]), 8u);
        ctx.gpr[3] = ch;
    }
}

// 0x08ABF770: a leaf that links the node a2 into the list of the object at a0. a1 is the node before it (zero: the list
// head at +4); the successor's link goes to +0x1C of the node at a1 or to +8 (the tail). Node records are 8 bytes each,
// indexed by the word at +0xC. Leaves v0 = the address of a2's record and v1 = the old successor.
void func_08ABF770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 list = ctx.gpr[4];
    const u32 before = ctx.gpr[5];
    const u32 node = ctx.gpr[6];
    u32 successor;
    if (before == 0u) {
        successor = word(rt, list + 0x4u);
        put(rt, list + 0x4u, node);
    } else {
        const u32 record = (word(rt, list + 0xCu) << 3) + before;
        successor = word(rt, record + 0x1Cu);
        put(rt, record + 0x1Cu, node);
    }
    put(rt, ((word(rt, list + 0xCu) << 3) + node) + 0x18u, before);
    if (successor == 0u) {
        put(rt, list + 0x8u, node);
    } else {
        put(rt, ((word(rt, list + 0xCu) << 3) + successor) + 0x18u, node);
    }
    ctx.gpr[2] = (word(rt, list + 0xCu) << 3) + node;
    ctx.gpr[3] = successor;
    put(rt, ctx.gpr[2] + 0x1Cu, successor);
}

// 0x08ACAD3C: a0 = a1. A null a1 or a failed 0x08ACA4BC gives 0x80001000; otherwise 0x08B3412C runs on a0 and the result
// is xor'ed with the word at a1+4 and turned into 0x80001005 (or 0 when equal).
void func_08ACAD3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 handle = ctx.gpr[5];
    ctx.gpr[16] = handle;
    ctx.gpr[4] = handle;
    bool fail = handle == 0u;
    if (!fail) {
        call_here(rt, ctx, 0x08ACA4BCu);
        fail = ctx.gpr[2] == 0u;
    }
    if (fail) {
        ctx.gpr[2] = 0x80001000u;
        return;
    }
    call_here(rt, ctx, 0x08B3412Cu);
    ctx.gpr[3] = word(rt, handle + 0x4u);
    ctx.gpr[4] = 0x80001005u;
    ctx.gpr[2] ^= ctx.gpr[3];
    if (ctx.gpr[2] == 0u) ctx.gpr[4] = 0u;
    ctx.gpr[2] = ctx.gpr[4];
}
// Returns 1 when 0x08C7AF90(holder, a1, a2) answers 0 and then 0x08C7AFB0(holder, a2, a scratch slot) answers 0; else 0.
// holder = a0 + 0x2C8. The second call runs only when the first answers 0.
void func_08ACCE9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x2C8u; G[4] = G[18]; G[16] = G[6]; call_here(rt, ctx, 0x08C7AF90u); G[4] = G[18]; G[5] = G[16]; G[6] = frame.at(0u); G[3] = 0u; if (G[2] == 0u) { call_here(rt, ctx, 0x08C7AFB0u); G[3] = G[2] == 0u ? 1u : 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Copies the vector at a2 (x, y, z, 0) to the stack, calls 0x08B4A774(result, a0, vector) and stores the result's x, y, z at a1
// (+0, +4, +8). f2, f0, f1 end as the result's x, y, z (the registers the asm reloads last).
void func_08AD15FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {31u, 0x24u}});
    const u32 out = G[5];
    const u32 source = G[6];
    G[16] = out;
    G[5] = G[4];
    ctx.fpr[0] = float_at(rt, source);
    ctx.fpr[1] = float_at(rt, source + 4u);
    ctx.fpr[2] = float_at(rt, source + 8u);
    G[4] = frame.at(0x10u);
    G[6] = frame.at(0u);
    put_float(rt, frame.at(0u), ctx.fpr[0]);
    put_float(rt, frame.at(4u), ctx.fpr[1]);
    put_float(rt, frame.at(8u), ctx.fpr[2]);
    put(rt, frame.at(0xCu), 0u);
    call_here(rt, ctx, 0x08B4A774u);
    ctx.fpr[1] = float_at(rt, frame.at(0x18u));
    ctx.fpr[2] = float_at(rt, frame.at(0x10u));
    ctx.fpr[0] = float_at(rt, frame.at(0x14u));
    put_float(rt, out + 8u, ctx.fpr[1]);
    put_float(rt, out + 4u, ctx.fpr[0]);
    put_float(rt, out, ctx.fpr[2]);
}
// Does nothing when a1 is 0. Otherwise r = 0x08C3E24C(a0, a1), 0x08B2A934(a0 + 0x1C, r, 0), then tail-calls 0x08B2B800(a0, a1).
void func_08AD6334(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const u32 object = G[4];
        const u32 arg = G[5];
        G[16] = object;
        G[17] = arg;
        if (arg != 0u) {
            call_here(rt, ctx, 0x08C3E24Cu);
            G[5] = G[2];
            G[4] = object + 0x1Cu;
            G[6] = 0u;
            call_here(rt, ctx, 0x08B2A934u);
            G[4] = object;
            G[5] = arg;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B2B800u);
}
// Initialises the object at a0: vtable 0x08CD6F28, scale 1.0 at +0x30, every other field zero. v0 = the vtable.
void func_08AD6D28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    G[2] = 0x08CD6F28u;
    G[1] = 0x3F800000u;
    ctx.fpr[0] = std::bit_cast<float>(G[1]);
    put(rt, object, G[2]);
    put_float(rt, object + 0x30u, ctx.fpr[0]);
    store16(object + 0x34u, 0u);
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 0x4u) put(rt, object + offset, 0u);
    for (u32 offset = 0x1Cu; offset <= 0x23u; offset += 0x1u) store8(object + offset, 0u);
    put(rt, object + 0x24u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
}
// func_08AD6D28 with other constants:
void func_08AD6CC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    G[2] = 0x08CD6F28u;
    G[1] = 0x3F800000u;
    ctx.fpr[0] = std::bit_cast<float>(G[1]);
    put(rt, object, G[2]);
    put_float(rt, object + 0x30u, ctx.fpr[0]);
    store16(object + 0x34u, 0u);
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 0x4u) put(rt, object + offset, 0u);
    for (u32 offset = 0x1Cu; offset <= 0x23u; offset += 0x1u) store8(object + offset, 0u);
    put(rt, object + 0x24u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
}
// Looks up the object 0x08ADB278(a0, 0x08C90E80); returns the word at index a1 of its table (+0x50, count +0x54, slot +8),
// or 0 when there is no object, the index is negative or past the count.
void func_08ADC094(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 index = G[5];
    G[16] = index;
    G[5] = 0x08C90E80u;
    call_here(rt, ctx, 0x08ADB278u);
    const u32 object = G[2];
    G[5] = 0u;
    if (object != 0u) {
        const u32 table = word(rt, object + 0x50u);
        G[4] = table;
        if (table != 0u) {
            G[3] = index << 2;
            if (static_cast<s32>(index) >= 0) {
                G[3] += table;
                if (static_cast<s32>(word(rt, object + 0x54u) - 1u) >= static_cast<s32>(index)) G[5] = word(rt, G[3] + 8u);
            }
        }
    }
    G[2] = G[5];
}
// For each of the a1 words at a0 (from the last): 0x08ADF670(word, a2, f12 = f12 at entry); f12 is kept for every call.
void func_08ADF794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {52u, 0x10u}, {31u, 0xCu}});
    const u32 list = G[4];
    const s32 count = static_cast<s32>(G[5]);
    const u32 extra = G[6];
    G[18] = extra;
    ctx.fpr[20] = ctx.fpr[12];
    if (count > 0) {
        G[17] = list;
        G[16] = static_cast<u32>(count);
        do {
            G[4] = word(rt, G[17]);
            G[5] = extra;
            ctx.fpr[12] = ctx.fpr[20];
            G[16] -= 1u;
            call_here(rt, ctx, 0x08ADF670u);
            G[17] += 4u;
        } while (G[16] != 0u);
    }
}
// Calls the object's method at +0x34 twice (on a0, then on a0 again) and then 0x08AE85E8(lh(a0 + 0x1A), record, ...) with the
// record {0xD, a1, 5, second answer}; v0 is that call's answer.
void func_08AE5BFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x50u); G[17] = G[5]; G[2] = word(rt, G[4] + 0x34u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[2] = word(rt, G[16] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = sext(load16(G[16] + 0x1Au), 16u); G[3] = 0xDu; put(rt, frame.at(0u), G[3]); G[5] = frame.at(0u); G[3] = 5u; put(rt, frame.at(4u), G[17]); put(rt, frame.at(8u), G[3]); put(rt, frame.at(0xCu), G[2]); call_here(rt, ctx, 0x08AE85E8u); } G[16] = s0; G[17] = s1; }
// Polls the word at a0 up to ten times, calling 0x08C7A988(100000) between polls; v0 is the word when it turns non-zero,
// else the last wait's answer.
void func_08AEE6E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 pointer = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    ctx.gpr[17] = pointer;
    for (u32 tries = 1u;; ++tries) {
        ctx.gpr[16] = tries;
        const u32 value = word(rt, pointer);
        if (value != 0u) {
            ctx.gpr[2] = value;
            return;
        }
        call_set(rt, ctx, 0x08C7A988u, {100000u});
        if (tries >= 10u) return;
    }
}
void func_08B08DEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[7] = 1u; G[6] = G[2] + 0x1A8u; G[8] = word(rt, G[6]); G[2] = G[7]; if (G[8] == 0u) { put(rt, G[6], G[2]); G[2] = 1u; } if (G[8] != 0u) return; G[2] = word(rt, G[4]); store8(G[2] + 0x39u, G[5]); G[3] = word(rt, G[4]) + 0x1A8u; G[2] = word(rt, G[3]); G[2] ^= 1u; G[2] = G[2] != 0u ? 1u : 0u; if (G[2] != 0u) return; put(rt, G[3], G[2]); G[2] = 1u; }
// func_08B08DEC with other constants:
void func_08B08E50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[7] = 1u; G[6] = G[2] + 0x1A8u; G[8] = word(rt, G[6]); G[2] = G[7]; if (G[8] == 0u) { put(rt, G[6], G[2]); G[2] = 1u; } if (G[8] != 0u) return; G[2] = word(rt, G[4]); store8(G[2] + 0x3Au, G[5]); G[3] = word(rt, G[4]) + 0x1A8u; G[2] = word(rt, G[3]); G[2] ^= 1u; G[2] = G[2] != 0u ? 1u : 0u; if (G[2] != 0u) return; put(rt, G[3], G[2]); G[2] = 1u; }
void func_08B08F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[7] = 1u; G[6] = G[2] + 0x1A8u; G[8] = word(rt, G[6]); G[2] = G[7]; if (G[8] == 0u) { put(rt, G[6], G[2]); G[2] = 1u; } if (G[8] != 0u) return; G[2] = word(rt, G[4]); put(rt, G[2] + 4u, G[5]); G[3] = word(rt, G[4]) + 0x1A8u; G[2] = word(rt, G[3]); G[2] ^= 1u; G[2] = G[2] != 0u ? 1u : 0u; if (G[2] != 0u) return; put(rt, G[3], G[2]); G[2] = 1u; }
// func_08B08F1C with other constants:
void func_08B08F80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[7] = 1u; G[6] = G[2] + 0x1A8u; G[8] = word(rt, G[6]); G[2] = G[7]; if (G[8] == 0u) { put(rt, G[6], G[2]); G[2] = 1u; } if (G[8] != 0u) return; G[2] = word(rt, G[4]); put(rt, G[2] + 0u, G[5]); G[3] = word(rt, G[4]) + 0x1A8u; G[2] = word(rt, G[3]); G[2] ^= 1u; G[2] = G[2] != 0u ? 1u : 0u; if (G[2] != 0u) return; put(rt, G[3], G[2]); G[2] = 1u; }
void func_08B09178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[7] = 1u; G[6] = G[2] + 0x1A8u; G[8] = word(rt, G[6]); G[2] = G[7]; if (G[8] == 0u) { put(rt, G[6], G[2]); G[2] = 1u; } if (G[8] != 0u) return; G[2] = word(rt, G[4]); put(rt, G[2] + 12u, G[5]); G[3] = word(rt, G[4]) + 0x1A8u; G[2] = word(rt, G[3]); G[2] ^= 1u; G[2] = G[2] != 0u ? 1u : 0u; if (G[2] != 0u) return; put(rt, G[3], G[2]); G[2] = 1u; }
// Calls 0x08B344E0(0x08D47420), then the method at +8 of every object in the list from 0x08D47418 (the list's next is at +8),
// then tail-calls 0x08B3457C(0x08D47420).
void func_08B093D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    ctx.gpr[17] = 0x08D40000u;
    call_set(rt, ctx, 0x08B344E0u, {0x08D47420u});
    for (u32 node = word(rt, 0x08D47418u); node != 0u; node = word(rt, node + 8u)) {
        ctx.gpr[16] = node;
        const u32 object = word(rt, node);
        const u32 vtable = word(rt, object);
        call_indirect(rt, ctx, word(rt, vtable + 8u), {object});
    }
    ctx.gpr[4] = 0x08D47420u;
    tail_call(ctx, 0x08B3457Cu, {0x08D47420u});
}
// Calls 0x08B09DE4(a0, a2). When the flag at 0x08D47348 is set, fills a record in the frame {5, a1, 0, -1, -1, 0, 0, 0} and calls
// 0x08B09538(record). v0 is the flag, or the record call's answer when it ran.
void func_08B0A340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {31u, 0x24u}});
    ctx.gpr[16] = value;
    call_set(rt, ctx, 0x08B09DE4u, {self, ctx.gpr[6]});
    ctx.gpr[4] = frame.at(0u);
    const u32 flag = word(rt, 0x08D47348u);
    ctx.gpr[2] = flag;
    if (flag != 0u) {
        const u32 record = frame.at(0u);
        put(rt, record, 5u);
        put(rt, record + 4u, value);
        put(rt, record + 8u, 0u);
        put(rt, record + 0xCu, 0xFFFFFFFFu);
        put(rt, record + 0x10u, 0xFFFFFFFFu);
        put(rt, record + 0x14u, 0u);
        put(rt, record + 0x18u, 0u);
        put(rt, record + 0x1Cu, 0u);
        call_here(rt, ctx, 0x08B09538u);
    }
}
// Allocates a 0x10-byte block with 0x08B2B4D8(0x10, a2) into +0xC, then 0x08B79A88(block, a1, a2); sets the byte +8 to 1 and
// the word +0x10 to a2. v0 is the last call's answer.
void func_08B0B154(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    ctx.gpr[16] = self;
    ctx.gpr[17] = a2;
    ctx.gpr[18] = a1;
    const u32 block = call_set(rt, ctx, 0x08B2B4D8u, {0x10u, a2});
    put(rt, self + 0xCu, block);
    call_set(rt, ctx, 0x08B79A88u, {block, a1, a2});
    store8(self + 8u, 1u);
    put(rt, self + 0x10u, a2);
}
// 0x08B0CC04(sp); then 0x08B0BB3C(a0, a1, sp): when that answers non-zero, 0x08B0C778(sp) and the result is 1, else 0.
// 0x08B0C808(sp) runs last; v0 is the result.
void func_08B0C174(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x130u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x120u}, {17u, 0x124u}, {31u, 0x128u}});
    ctx.gpr[16] = self;
    ctx.gpr[17] = target;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B0CC04u);
    const u32 found = call_set(rt, ctx, 0x08B0BB3Cu, {self, target, frame.at(0u)});
    u32 answer = 0u;
    ctx.gpr[4] = frame.at(0u);
    if (found != 0u) {
        answer = 1u;
        ctx.gpr[16] = answer;
        call_here(rt, ctx, 0x08B0C778u);
    }
    ctx.gpr[16] = answer;
    call_set(rt, ctx, 0x08B0C808u, {frame.at(0u)});
    ctx.gpr[2] = answer;
}
// Returns -1 when 0x08B0C43C(a0) finds nothing; otherwise tail-calls the method at +0x90 of that object with (object, a0, a1).
void func_08B0C508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = self;
        ctx.gpr[17] = value;
        object = call_set(rt, ctx, 0x08B0C43Cu, {self});
        if (object == 0u) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            return;
        }
    }
    tail_call(ctx, word(rt, word(rt, object) + 0x90u), {object, self, value});
}
// For each node of the list at 0x08D47460 (object = word(node), its method at +0x34 is called with (object, node) after the next
// node is read): a non-zero answer is kept at 0x08D47498. Then the byte at 0x08D47495 is cleared.
void func_08B106F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[5] = word(rt, 0x08D47460u); while (G[5] != 0u) { G[4] = word(rt, G[5]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x34u); G[16] = word(rt, G[5] + 8u); call_here(rt, ctx, G[2]); G[3] = word(rt, 0x08D47498u); G[5] = G[16]; if (G[2] != 0u) G[3] = G[2]; put(rt, 0x08D47498u, G[3]); } G[2] = 0x08D40000u; store8(0x08D47495u, 0u); } G[16] = s0; G[17] = s1; }
// Sets the vtable of the object at a0 (0x08CD7D60) and of its +0xA0 part (0x08CD7E40), calls 0x08B2B910(a0 + 0x280),
// 0x08B28DC4(a0 + 0x1E0), 0x08B28DC4(a0 + 0x1B8), 0x08B0CEB4(a0 + 0xA0) and 0x08B11918(a0), then tail-calls 0x08B64654(a0).
void func_08B11DD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        ctx.gpr[16] = self;
        put(rt, self, 0x08CD7D60u);
        put(rt, self + 0xA0u, 0x08CD7E40u);
        call_set(rt, ctx, 0x08B2B910u, {self + 0x280u});
        call_set(rt, ctx, 0x08B28DC4u, {self + 0x1E0u});
        call_set(rt, ctx, 0x08B28DC4u, {self + 0x1B8u});
        call_set(rt, ctx, 0x08B0CEB4u, {self + 0xA0u});
        call_set(rt, ctx, 0x08B11918u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_08B20C48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    first_accepting(rt, ctx);
}
// Double answer: v0 = 0x08B214D8(a0, 2 * a1), v1 = 0x08B214D8(a0, 2 * a1 + 1).
void func_08B2152C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index2 = ctx.gpr[5] << 1u;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    ctx.gpr[16] = self;
    ctx.gpr[18] = index2;
    const u32 low = call_set(rt, ctx, 0x08B214D8u, {self, index2});
    ctx.gpr[16] = low;
    const u32 high = call_set(rt, ctx, 0x08B214D8u, {self, index2 + 1u});
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}
// Mode 1 with arg 0xFFFF: 0x08B21CA4(0), then tail-calls 0x08B21928(0x08D68B74). Mode 0 with arg 0xFFFF: tail-calls
// 0x08B219D0(0x08D68B74). Otherwise nothing. v0 is 0xFFFF for modes 0 and 1, 1 for the rest.
void func_08B21B10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    if (mode == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        ctx.gpr[4] = 0u;
        if (arg != 0xFFFFu) return;
        call_set(rt, ctx, 0x08B21CA4u, {0u});
        tail_call(ctx, 0x08B21928u, {0x08D68B74u});
        return;
    }
    if (mode != 0u) {
        ctx.gpr[2] = 1u;
        ctx.gpr[4] = 0x08D70000u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    ctx.gpr[4] = 0x08D68B74u;
    if (arg == 0xFFFFu) tail_call(ctx, 0x08B219D0u, {0x08D68B74u});
}
// Walks `a1 - 1` records from a0 (16 bytes apart): calls 0x08B26C84(record, index) and stores index + 1 as a halfword at +6 of
// each; then tail-calls 0x08B26C84(record after the last, a1 - 1).
void func_08B26CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 last = G[5] - 1u;
        G[16] = G[4];
        G[18] = last;
        if (static_cast<s32>(last) > 0) {
            u32 index = 0u;
            do {
                G[4] = G[16];
                G[5] = index;
                G[17] = index;
                call_here(rt, ctx, 0x08B26C84u);
                index += 1u;
                G[2] = index;
                store16(G[16] + 6u, index);
                G[16] += 0x10u;
            } while (last != index);
            G[17] = index;
        }
        G[4] = G[16];
        G[5] = last;
    }
    jump(ctx, 0x08B26C84u);
}
// Writes the 25-byte record at a1 from the value word a2: bytes 4..7 hold a2's bytes, byte 8 is the kind of the tag word
// at a0+4 (0 -> 4, 9 -> 2, anything else -> 3), and bytes 0..3 and 9 are fixed. Leaves v0 = 0xFFFFFF8B and v1 = 8.
void func_08B28704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    const u32 tag = word(rt, ctx.gpr[4] + 4u);
    u32 kind = 4u;
    if (tag != 0u) kind = (tag == 9u) ? 2u : 3u;
    store8(record + 9u, 0xFFu);
    store8(record, 0x1Fu);
    store8(record + 1u, 0x8Bu);
    store8(record + 2u, 8u);
    store8(record + 3u, 0u);
    store8(record + 4u, value);
    store8(record + 5u, (value >> 8) & 0xFFu);
    store8(record + 6u, (value >> 16) & 0xFFu);
    store8(record + 7u, value >> 24);
    store8(record + 8u, kind);
    ctx.gpr[2] = 0xFFFFFF8Bu;
    ctx.gpr[3] = 8u;
}
// Table-driven 64-bit checksum of the `a1` bytes at a0: the state (lo, hi) starts at 0, and each byte xors in the 8-byte
// entry of the table at 0x08CD9688 indexed by (byte ^ lo) & 0xFF, after shifting the state right by 8 bits.
// Returns v0 = lo and v1 = hi.
void func_08B29D9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kTable = 0x08CD9688u;
    const u32 begin = ctx.gpr[4];
    const u32 end = begin + ctx.gpr[5];
    u32 lo = 0u;
    u32 hi = 0u;
    if (ctx.gpr[5] != 0u) {
        u32 p = begin;
        do {
            const u32 index = ((load8(p) ^ lo) % 0x100u) << 3;
            const u32 entry = kTable + index;
            const u32 next_lo = word(rt, entry) ^ ((lo >> 8) | (hi << 24));
            const u32 next_hi = word(rt, entry + 4u) ^ (hi >> 8);
            lo = next_lo;
            hi = next_hi;
            p += 1u;
        } while (p != end);
    }
    ctx.gpr[2] = lo;
    ctx.gpr[3] = hi;
}
void func_08B33624(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    notify_listeners(rt, ctx);
}
// Initialises the record at a0: a1 and a2 as 16-bit fields at +8 and +0xA, the three vtable pointers, zeroed links, and the
// node a3 (its count at +4 goes up by one when it is set). Leaves v0 = the node's new count (or the vtable it was on) and
// v1 = 0x08CDA8E8.
void func_08B39548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const u32 vtable_a = 0x08CDA928u;
    const u32 vtable_b = 0x08CDA8F8u;
    const u32 vtable_c = 0x08CDA8E8u;
    const u32 vtable_d = 0x08CDA908u;
    put(rt, record, vtable_a);
    store16(record + 8u, ctx.gpr[5]);
    store16(record + 0xAu, ctx.gpr[6]);
    put(rt, record + 4u, 0u);
    put(rt, record + 0x10u, 0u);
    const u32 node = word(rt, ctx.gpr[7] + 4u);
    put(rt, record + 0x14u, vtable_b);
    put(rt, record + 0xCu, vtable_c);
    put(rt, record + 0x18u, node);
    u32 v0 = vtable_b;
    if (node != 0u) {
        v0 = word(rt, node + 4u) + 1u;
        put(rt, node + 4u, v0);
    }
    put(rt, record + 0x1Cu, vtable_d);
    put(rt, record + 0x14u, vtable_d);
    put(rt, record + 0x20u, 0u);
    ctx.gpr[2] = v0;
    ctx.gpr[3] = vtable_c;
}
// func_08B39548 with other constants:
void func_08B394E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const u32 vtable_a = 0x08CDA928u;
    const u32 vtable_b = 0x08CDA8F8u;
    const u32 vtable_c = 0x08CDA8E8u;
    const u32 vtable_d = 0x08CDA908u;
    put(rt, record, vtable_a);
    store16(record + 8u, ctx.gpr[5]);
    store16(record + 0xAu, ctx.gpr[6]);
    put(rt, record + 4u, 0u);
    put(rt, record + 0x10u, 0u);
    const u32 node = word(rt, ctx.gpr[7] + 4u);
    put(rt, record + 0x14u, vtable_b);
    put(rt, record + 0xCu, vtable_c);
    put(rt, record + 0x18u, node);
    u32 v0 = vtable_b;
    if (node != 0u) {
        v0 = word(rt, node + 4u) + 1u;
        put(rt, node + 4u, v0);
    }
    put(rt, record + 0x1Cu, vtable_d);
    put(rt, record + 0x14u, vtable_d);
    put(rt, record + 0x20u, 0u);
    ctx.gpr[2] = v0;
    ctx.gpr[3] = vtable_c;
}
void func_08B3A6AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[6] = 1u; G[7] = 0u; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08B3DF80u); G[2] = 0x08D70000u; G[25] = word(rt, 0x08D694ECu); G[4] = G[16]; G[5] = G[17]; G[6] = 0u; } G[16] = s0; G[17] = s1; if (G[25] != 0u) jump(ctx, G[25]); }
// If a1 is non-zero: calls 08B3F910 on a0 for a result word in a scratch slot at sp+4; when it is non-zero, calls 08B3FA98 on
// the scratch and 08B3F964 on a0 and the scratch and returns the last v0; otherwise stores 0 at sp+0 and returns 0.
// With a1 zero it returns 0.
void func_08B3FAC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    const u32 object = ctx.gpr[4];
    const u32 scratch = frame.at(4u);
    ctx.gpr[16] = object;
    ctx.gpr[2] = 0u;
    if (ctx.gpr[5] != 0u) {
        ctx.gpr[17] = scratch;
        call_here(rt, ctx, 0x08B3F910u);
        ctx.gpr[4] = scratch;
        if (ctx.gpr[2] != 0u) {
            call_here(rt, ctx, 0x08B3FA98u);
            ctx.gpr[4] = object;
            ctx.gpr[5] = scratch;
            call_here(rt, ctx, 0x08B3F964u);
        } else {
            put(rt, frame.at(0u), 0u);
            ctx.gpr[2] = 0u;
        }
    }
}
void func_08B46A3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDAAB8u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08B46880u); G[3] = G[16] + 0x489Cu; G[2] = G[16] + 0x494Cu; if (G[3] != 0u) { if (G[3] != G[2]) G[2] = 0xFFFFFFFFu; else G[2] = 8u; } G[4] = G[16] + 0x48u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[16]; call_here(rt, ctx, 0x08B486A8u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B64654u); }
void func_08B51508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = load16(G[5]); if (G[3] == 0x3C00u) { G[2] = 3u; return; } if (G[3] < 0x3C01u) { G[2] = G[3] == 0x3Cu ? 2u : 1u; return; } if (G[3] == 0xFEFFu) G[2] = 2u; else if (G[3] == 0xFFFEu) G[2] = 3u; else G[2] = 1u; }
// Sets the record at a0 up from the object at a0 and the source a1: stores the result of 08B53210 on the object's first
// word, then calls 08C53CDC on the source and the record's +4, then 08B53258 on the record with zero arguments, and zeroes
// its word at +0x10. v0 and v1 are the last callee's results.
void func_08B53528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x08B53210u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = G[16] + 4u; call_here(rt, ctx, 0x08C53CDCu); G[4] = G[16]; G[5] = 0u; G[6] = 0u; G[7] = 0u; G[8] = 0u; G[9] = 0u; call_here(rt, ctx, 0x08B53258u); put(rt, G[16] + 0x10u, 0u); } G[16] = s0; G[17] = s1; }
void func_08B5A270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08B5A018u); G[16] = G[2]; G[7] = G[2]; G[2] = 0xFFu; G[4] = G[17]; G[5] = G[17] + 0x202u; G[6] = 2u; G[3] = 0u; if (G[16] != 0xFFu) { call_here(rt, ctx, 0x08B59B38u); G[2] = (G[16] << 4) + G[17]; G[3] = word(rt, G[2] + 8u); } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
// Walks the list at a0 (its head is the word at a0, each node's next is at +0x10, nodes are 0x30 bytes past their header)
// and calls 08B733F0 on each node's payload; then tail-calls 08B35254 on the original a0. Nothing when a0 is 0.
void func_08B61FC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        const u32 object = ctx.gpr[4];
        ctx.gpr[17] = object;
        if (object != 0u) {
            u32 node = word(rt, object);
            while (node != 0u) {
                const u32 next = word(rt, node + 0x10u);
                ctx.gpr[16] = next;
                ctx.gpr[4] = node + 0x30u;
                call_here(rt, ctx, 0x08B733F0u);
                ctx.gpr[4] = next;
                node = next;
            }
            ctx.gpr[4] = object;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B35254u);
}
// 0x08B627A0: compares the words at +4 of a0 and a1 — equal returns 1; different returns 0 unless a3 is below 4, in
// which case a1's vtable entry at +0x14 is called (a0 = a1, a1 = the original a0) and its result returned.
void func_08B627A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 left = ctx.gpr[4], right = ctx.gpr[5];
    const bool small = ctx.gpr[7] < 4u;
    if (word(rt, left + 0x4u) == word(rt, right + 0x4u)) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (!small) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, word(rt, word(rt, right) + 0x14u), {right, left});
}
void func_08B66684(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = bits_of(ctx.fpr[12]); G[6] = G[4]; ctx.fpr[0] = ctx.fpr[12]; G[2] = (G[4] >> 23) % 0x100u; G[5] = G[2] - 0x7Fu; G[3] = static_cast<std::int32_t>(G[5]) < 0x17 ? 1u : 0u; G[6] = G[6] >> 31 << 31; if (G[3] != 0u) { G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(0x7FFFFFu) >> (G[5] % 32u)); G[2] = ~G[2]; G[2] = G[4] & G[2]; G[2] = G[2] | G[6]; ctx.fpr[0] = std::bit_cast<float>(G[2]); if (static_cast<std::int32_t>(G[5]) < 0) ctx.fpr[0] = std::bit_cast<float>(G[6]); return; } G[2] = 0xFFu; if (G[5] == G[2]) ctx.fpr[0] = ctx.fpr[12] + ctx.fpr[12]; }
// Copies the string at a1 into a0 with room for a2 bytes, stopping after the terminator. When the room runs out first, the rest of the
// string is only counted. v0 = the number of bytes after the first copied one (the count of the rest).
void func_08B7E820(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dest = G[4];
    u32 src = G[5];
    const u32 limit = G[6];
    u32 counted = 0u;
    u32 byte = signed_byte(rt, src);
    bool countRest = true;
    if (limit != 0u) {
        store8(dest, byte);
        countRest = false;
        if (byte != 0u) {
            u32 out = dest + 1u;
            src += 1u;
            for (;;) {
                counted += 1u;
                byte = signed_byte(rt, src);
                if (counted == limit) {
                    countRest = true;
                    break;
                }
                src += 1u;
                store8(out, byte);
                out += 1u;
                if (byte == 0u) break;
            }
        }
    }
    if (countRest) {
        while (byte != 0u) {
            src += 1u;
            byte = signed_byte(rt, src);
            counted += 1u;
        }
    }
    G[7] = counted;
    G[2] = counted;
}
// Compares two records: the counts at +0x10 first (v0 = their difference when they differ). Equal counts compare the
// entries from +0x14 on, from the last back to the first (4 bytes each): v0 = 0 when all are equal, else 1 or -1 at the
// first difference (-1 when a's entry is the smaller).
void func_08B81B0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 left = ctx.gpr[4];
    const u32 right = ctx.gpr[5];
    const u32 left_count = word(rt, left + 0x10u);
    const u32 right_count = word(rt, right + 0x10u);
    u32 result = left_count - right_count;
    if (result == 0u) {
        const u32 left_base = left + 0x14u;
        u32 left_cursor = left_base + (right_count << 2) - 4u;
        u32 right_cursor = right + 0x14u + (right_count << 2);
        bool more = true;
        do {
            right_cursor -= 4u;
            const u32 left_value = word(rt, left_cursor);
            const u32 right_value = word(rt, right_cursor);
            if (left_value != right_value) {
                result = left_value < right_value ? 0xFFFFFFFFu : 1u;
                break;
            }
            more = left_base < left_cursor;
            left_cursor -= 4u;
        } while (more);
    }
    ctx.gpr[2] = result;
}
void func_08B85A90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x08A76ABCu, 4u);
}
// Sets up the object at a0: its word at +0 is the 0x08CC1488 vtable while the callee 08B9A574 builds the part at +0x50 with
// a2 = a stack slot; then 08B35254 frees a non-null +0x50, and the object takes the 0x08CC1238 vtable and 08B64654 finishes it.
void func_08BA5748(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    ctx.gpr[16] = object;
    ctx.gpr[2] = 0x08CC1488u;
    ctx.gpr[6] = frame.at(0u);
    ctx.gpr[4] = word(rt, object + 0x50u);
    ctx.gpr[5] = word(rt, object + 0x54u);
    put(rt, object, ctx.gpr[2]);
    call_here(rt, ctx, 0x08B9A574u);
    const u32 inner = word(rt, object + 0x50u);
    ctx.gpr[2] = inner;
    ctx.gpr[4] = inner;
    if (inner != 0u) call_here(rt, ctx, 0x08B35254u);
    ctx.gpr[2] = 0x08CC1238u;
    put(rt, object, ctx.gpr[2]);
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08B64654u);
}
// Allocates 0x1C bytes (08AF1060); when that succeeds, the block gets the 0x08CC1710 vtable and the a0 object's pointers
// (+0x40 and +0x44 are copied into it). v0 is the block (or 0 if the allocation failed).
void func_08BA6614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 owner = ctx.gpr[4];
    ctx.gpr[16] = owner;
    ctx.gpr[4] = 0x1Cu;
    call_here(rt, ctx, 0x08AF1060u);
    const u32 object = ctx.gpr[2];
    ctx.gpr[6] = object + 0xCu;
    if (object != 0u) {
        const u32 source = word(rt, owner);
        ctx.gpr[4] = source;
        const u32 inner = object + 0xCu;
        ctx.gpr[3] = 0x08CC1710u;
        put(rt, object, ctx.gpr[3]);
        put(rt, object + 4u, source);
        put(rt, object + 8u, source);
        put(rt, object + 0xCu, source);
        put(rt, inner + 4u, word(rt, source + 0x40u));
        ctx.gpr[3] = 1u;
        const u32 tail_value = word(rt, source + 0x44u);
        put(rt, inner + 0xCu, 1u);
        put(rt, inner + 8u, tail_value);
    }
}
// Drops one reference on the holder at a1 (its count at +4): when the count was 1 it reaches -1, and the object it holds
// (its first word) gets its release through the vtable at +4 and then 08B64654 on the holder. Otherwise returns the new
// count in v0 with v1 = -1.
void func_08BC11DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[16] = holder;
        ctx.gpr[3] = 0xFFFFFFFFu;
        const u32 count = word(rt, holder + 4u) - 1u;
        put(rt, holder + 4u, count);
        ctx.gpr[2] = count;
        if (count == ctx.gpr[3]) {
            const u32 object = word(rt, holder);
            ctx.gpr[2] = object;
            ctx.gpr[4] = object;
            if (object != 0u) {
                ctx.gpr[2] = word(rt, object);
                ctx.gpr[3] = word(rt, ctx.gpr[2] + 4u);
                call_here(rt, ctx, ctx.gpr[3]);
            }
            ctx.gpr[4] = holder;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B64654u);
}
void func_08BC4CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    build_holder(rt, ctx, 0x08D77498u, 0x08BC4C54u);
}
void func_08BC4E30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    build_holder(rt, ctx, 0x08D75298u, 0x08BC4DDCu);
}
// Copies the 0x28-byte record at a2 into each 0x28-byte slot from a0 up to a1 (the source is not advanced, as the asm
// does not advance it). Floats go through f0-f4; the last values are left in f0 and f1.
void func_08BE5EA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = G[5];
    const u32 source = G[6];
    u32 cursor = G[4];
    if (end != cursor) {
        do {
            const u32 record = cursor;
            ctx.fpr[0] = float_at(rt, source + 0xCu);
            ctx.fpr[1] = float_at(rt, source + 0x10u);
            G[2] = word(rt, source + 4u);
            G[3] = word(rt, source + 8u);
            ctx.fpr[2] = float_at(rt, source + 0x14u);
            ctx.fpr[3] = float_at(rt, source + 0x18u);
            ctx.fpr[4] = float_at(rt, source + 0x1Cu);
            put(rt, record + 4u, G[2]);
            put(rt, record + 8u, G[3]);
            put_float(rt, record + 0xCu, ctx.fpr[0]);
            put_float(rt, record + 0x10u, ctx.fpr[1]);
            put_float(rt, record + 0x14u, ctx.fpr[2]);
            put_float(rt, record + 0x18u, ctx.fpr[3]);
            put_float(rt, record + 0x1Cu, ctx.fpr[4]);
            ctx.fpr[0] = float_at(rt, source + 0x20u);
            ctx.fpr[1] = float_at(rt, source + 0x24u);
            put_float(rt, record + 0x20u, ctx.fpr[0]);
            put_float(rt, record + 0x24u, ctx.fpr[1]);
            cursor = record + 0x28u;
        } while (end != cursor);
    }
    G[4] = cursor;
    G[7] = cursor;
}
// Copies the list of 0x24-byte records from a0 up to a1 into the slots from a2 (a slot of 0 is skipped but still advanced):
// the first 32 bytes of each record as eight floats, then its last float at +0x20. v0 is the next free slot and a0 = a1.
void func_08BF0E8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6]; if (G[4] != G[5]) { G[8] = G[4]; for (;;) { if (G[2] != 0u) { G[6] = G[2]; G[3] = G[4]; G[7] = 4u; do { ctx.fpr[0] = float_at(rt, G[3]); G[7] -= 1u; put_float(rt, G[6], ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[3] + 4u); G[3] += 8u; put_float(rt, G[6] + 4u, ctx.fpr[1]); G[6] += 8u; } while (G[7] != 0u); ctx.fpr[0] = float_at(rt, G[4] + 0x20u); put_float(rt, G[2] + 0x20u, ctx.fpr[0]); } G[8] += 0x24u; G[2] += 0x24u; if (G[5] == G[8]) break; G[4] = G[8]; } } }
// Copies the list of 0x24-byte records from a0 up to a1 into the slots from a2 (a slot of 0 is skipped but still advanced):
// the first 32 bytes of each record as eight floats, then its last float at +0x20. v0 is the next free slot and a0 = a1.
void func_08BF100C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6]; if (G[4] != G[5]) { G[8] = G[4]; for (;;) { if (G[2] != 0u) { G[6] = G[2]; G[3] = G[4]; G[7] = 4u; do { ctx.fpr[0] = float_at(rt, G[3]); G[7] -= 1u; put_float(rt, G[6], ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[3] + 4u); G[3] += 8u; put_float(rt, G[6] + 4u, ctx.fpr[1]); G[6] += 8u; } while (G[7] != 0u); ctx.fpr[0] = float_at(rt, G[4] + 0x20u); put_float(rt, G[2] + 0x20u, ctx.fpr[0]); } G[8] += 0x24u; G[2] += 0x24u; if (G[5] == G[8]) break; G[4] = G[8]; } } }
void func_08C027C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x08A1A718u, 4u);
}
void func_08C0672C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x0896418Cu, 0x10u);
}
void func_08C0685C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x0896418Cu, 0x10u);
}
// For each 0x10-byte slot from a0 up to a1 (the element), calls 089FA280 with the destination (a2, advancing by 0x10 per
// element) when the destination is non-zero. v0 is the advanced destination. s0/s1/s2 are the cursor, the destination and the end.
void func_08C121C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[6]; if (G[4] != G[5]) { G[16] = G[4]; do { G[5] = G[4]; G[16] += 0x10u; G[4] = G[17]; if (G[17] != 0u) call_here(rt, ctx, 0x089FA280u); G[4] = G[16]; G[17] += 0x10u; } while (G[16] != G[18]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C12458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x089FA280u, 0x10u);
}
void func_08C2516C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x08A6972Cu, 4u);
}
// As 08C121C8 with 4-byte slots: for each slot from a0 up to a1 (the element), calls 08A76ABC with the destination (a2,
// advancing by 4) when it is non-zero. v0 is the advanced destination. s0/s1/s2 are the cursor, the destination and the end.
void func_08C2DC4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[6]; if (G[4] != G[5]) { G[16] = G[4]; do { G[5] = G[4]; G[16] += 0x4u; G[4] = G[17]; if (G[17] != 0u) call_here(rt, ctx, 0x08A76ABCu); G[4] = G[16]; G[17] += 0x4u; } while (G[16] != G[18]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Divides the signed word at a0 by a1 in steps of 4*a1, 2*a1 and a1 (signed compares, as the asm): the quotient
// (0-11) is returned in v0 and the remainder is stored back at a0.
void func_08C303C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 cell = ctx.gpr[4];
    const u32 divisor = ctx.gpr[5];
    const u32 four = divisor << 2, two = divisor << 1;
    u32 remainder = word(rt, cell);
    u32 quotient = 0u;
    if (static_cast<s32>(remainder) >= static_cast<s32>(four)) {
        remainder -= four;
        quotient = 4u;
        if (static_cast<s32>(remainder) >= static_cast<s32>(four)) {
            remainder -= four;
            quotient = 8u;
        }
    }
    if (static_cast<s32>(remainder) >= static_cast<s32>(two)) {
        remainder -= two;
        quotient += 2u;
    }
    if (static_cast<s32>(remainder) >= static_cast<s32>(divisor)) {
        remainder -= divisor;
        quotient += 1u;
    }
    put(rt, cell, remainder);
    ctx.gpr[2] = quotient;
}
void func_08C30E74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x08B88F44u, 4u);
}
// Moves the cursor at +4 of the object in a0 back by the length of [a1, a2), rounded down to 4 bytes. First calls
// 0x08B79BAC(a1, a2, cursor - a2) with the cursor as it stood; the cursor is re-read after that call. v0 is a1.
void func_08C3D0C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[17] = G[5]; G[16] = G[6]; G[2] = word(rt, G[4] + 4u); G[4] = G[5]; G[5] = G[16]; G[6] = G[2] - G[6]; call_here(rt, ctx, 0x08B79BACu); G[3] = word(rt, G[18] + 4u); G[16] = (G[16] - G[17]) >> 2 << 2; G[3] -= G[16]; put(rt, G[18] + 4u, G[3]); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// The object in a0 (vtable 0x08CD70F8) first has its word at +4 passed with its word at +8 and a scratch word to
// 0x08B8E4D0; the handle then left at +4, when set, goes to 0x08B35254. The vtable becomes 0x08CD7118 and
// 0x08B64654(object) returns its result in v0.
void func_08C3F524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 scratch = frame.at(0u);
    ctx.gpr[4] = word(rt, object + 0x4u);
    ctx.gpr[5] = word(rt, object + 0x8u);
    ctx.gpr[6] = scratch;
    put(rt, object, 0x08CD70F8u);
    call_here(rt, ctx, 0x08B8E4D0u);
    const u32 handle = word(rt, object + 0x4u);
    if (handle != 0u) {
        ctx.gpr[4] = handle;
        call_here(rt, ctx, 0x08B35254u);
    }
    put(rt, object, 0x08CD7118u);
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08B64654u);
}
// Fills `count` records of 0x70 bytes from the start at a0: each record whose address is not 0 becomes a copy of the
// 0x70-byte template at a2, copied 16 bytes at a time (the four words of a chunk are read before they are written).
// v0 is the last template word read, or unchanged when nothing was copied.
void func_08C4AE48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[5];
    if (count == 0u) return;
    u32 record = ctx.gpr[4];
    const u32 template_begin = ctx.gpr[6];
    const u32 template_end = template_begin + 0x70u;
    u32 last = ctx.gpr[2];
    for (u32 index = 0u; index != count; ++index, record += 0x70u) {
        if (record == 0u) continue;
        u32 source = template_begin;
        u32 destination = record;
        do {
            const u32 w0 = word(rt, source);
            const u32 w1 = word(rt, source + 0x4u);
            const u32 w2 = word(rt, source + 0x8u);
            const u32 w3 = word(rt, source + 0xCu);
            last = w0;
            put(rt, destination, w0);
            put(rt, destination + 0x4u, w1);
            put(rt, destination + 0x8u, w2);
            put(rt, destination + 0xCu, w3);
            source += 0x10u;
            destination += 0x10u;
        } while (source != template_end);
    }
    ctx.gpr[2] = last;
}
// The object in a0 (vtable 0x08CD93D8) first has its word at +8 passed with its word at +0xC to 0x08C4F124;
// the handle then left at +8, when set, goes to 0x08B35254. The vtable becomes 0x08CD9428 and
// 0x08B64654(object) returns its result in v0.
void func_08C4F1B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 scratch = frame.at(0u);
    ctx.gpr[4] = word(rt, object + 0x8u);
    ctx.gpr[5] = word(rt, object + 0xCu);
    ctx.gpr[6] = scratch;
    put(rt, object, 0x08CD93D8u);
    call_here(rt, ctx, 0x08C4F124u);
    const u32 handle = word(rt, object + 0x8u);
    if (handle != 0u) {
        ctx.gpr[4] = handle;
        call_here(rt, ctx, 0x08B35254u);
    }
    put(rt, object, 0x08CD9428u);
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08B64654u);
}
// The object in a0 (vtable 0x08CD93D8) first has its word at +8 passed with its word at +0xC to 0x08C4F124;
// the handle then left at +8, when set, goes to 0x08B35254. The vtable becomes 0x08CD9428 and
// 0x08B64654(object) returns its result in v0.
void func_08C50E40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 scratch = frame.at(0u);
    ctx.gpr[4] = word(rt, object + 0x8u);
    ctx.gpr[5] = word(rt, object + 0xCu);
    ctx.gpr[6] = scratch;
    put(rt, object, 0x08CD93D8u);
    call_here(rt, ctx, 0x08C4F124u);
    const u32 handle = word(rt, object + 0x8u);
    if (handle != 0u) {
        ctx.gpr[4] = handle;
        call_here(rt, ctx, 0x08B35254u);
    }
    put(rt, object, 0x08CD9428u);
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08B64654u);
}
// Walks the circular list whose head is the word at a0 (next at +0 of each node; the payload at +0x14 goes to
// 0x08B61FC0 when set; the node itself goes to 0x08B35254). An empty list leaves v0 unchanged; otherwise v0 is the
// result of the last call to 0x08B35254.
void func_08C52288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[4]); G[18] = G[4]; if (G[16] != G[4]) { do { G[2] = word(rt, G[16] + 0x14u); G[17] = word(rt, G[16]); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[4] = G[16]; G[16] = G[17]; call_here(rt, ctx, 0x08B35254u); } while (G[17] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Initialises the object in a0: vtable 0x08CDB088 and zeroed fields at +0x70..+0x84 (a byte at +0x74 and +0x75),
// after 0x08B65660 has run with the entry arguments; then 0x08C54A7C(object, a1) returns its result in v0.
void func_08C54AFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    call_here(rt, ctx, 0x08B65660u);
    put(rt, object, 0x08CDB088u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = argument;
    put(rt, object + 0x70u, 0u);
    store8(object + 0x74u, 0u);
    store8(object + 0x75u, 0u);
    put(rt, object + 0x78u, 0u);
    put(rt, object + 0x7Cu, 0u);
    put(rt, object + 0x80u, 0u);
    put(rt, object + 0x84u, 0u);
    call_here(rt, ctx, 0x08C54A7Cu);
}
// Initialises the object in a0: vtable 0x08CDB088 and zeroed fields at +0x70..+0x84 (a byte at +0x74 and +0x75),
// after 0x08B65660 has run with the entry arguments; then 0x08C54A7C(object, a1) returns its result in v0.
void func_08C54B74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    call_here(rt, ctx, 0x08B65660u);
    put(rt, object, 0x08CDB088u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = argument;
    put(rt, object + 0x70u, 0u);
    store8(object + 0x74u, 0u);
    store8(object + 0x75u, 0u);
    put(rt, object + 0x78u, 0u);
    put(rt, object + 0x7Cu, 0u);
    put(rt, object + 0x80u, 0u);
    put(rt, object + 0x84u, 0u);
    call_here(rt, ctx, 0x08C54A7Cu);
}
// Calls 0x08B35F60(a1, -1) when a1 is not 0 (size = a1 + its v0; otherwise size = -1), then 0x08C7488C(a1, size,
// a2, a1) and stores its result in the word that a0 points to. v0 is that result.
void func_08C74A04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 result_slot = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 limit = ctx.gpr[6];
    u32 size = 0xFFFFFFFFu;
    if (object != 0u) {
        ctx.gpr[4] = object;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B35F60u);
        size = object + ctx.gpr[2];
    }
    ctx.gpr[4] = object;
    ctx.gpr[5] = size;
    ctx.gpr[6] = limit;
    ctx.gpr[7] = object;
    call_here(rt, ctx, 0x08C7488Cu);
    put(rt, result_slot, ctx.gpr[2]);
}
// Calls 0x08B35F60(a1, -1) when a1 is not 0 (size = a1 + its v0; otherwise size = -1), then 0x08C7488C(a1, size,
// a2, a1) and stores its result in the word that a0 points to. v0 is that result.
void func_08C74A68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 result_slot = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 limit = ctx.gpr[6];
    u32 size = 0xFFFFFFFFu;
    if (object != 0u) {
        ctx.gpr[4] = object;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B35F60u);
        size = object + ctx.gpr[2];
    }
    ctx.gpr[4] = object;
    ctx.gpr[5] = size;
    ctx.gpr[6] = limit;
    ctx.gpr[7] = object;
    call_here(rt, ctx, 0x08C7488Cu);
    put(rt, result_slot, ctx.gpr[2]);
}
// Tail-calls 0x08C75FF8(a0, a1', a2 - a1, a3) with a1' = a1 - word(a0), taken before 0x08B35F60(a3, a1) runs, and
// t0 = that call's v0. The frame is closed before the jump.
void func_08C76340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6] - G[5]; G[18] = G[7]; G[17] = G[4]; G[2] = word(rt, G[4]); G[4] = G[7]; G[16] = G[5] - G[2]; call_here(rt, ctx, 0x08B35F60u); G[8] = G[2]; G[4] = G[17]; G[5] = G[16]; G[6] = G[19]; G[7] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08C75FF8u); }
void func_08C78574(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        stream_open(rt, ctx, 4u, 0x10u);
    }
}
void func_08C785D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        stream_open(rt, ctx, 8u, 0x8u);
    }
}
// Copies the two-part object at a1 into a0. Part one: its vtable goes to a0, and its field at +0xC goes to
// a0 + (vtable - 0xC); then 0x08C786B4(a0 + 4, that field) runs. Part two (a1 + 4 and a1 + 8) is stored the same way
// at a0. v0 is part two's vtable.
void func_08C79E44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[5]); G[5] = word(rt, G[5] + 0xCu); G[3] = word(rt, G[2] - 0xCu); put(rt, G[4], G[2]); G[4] += 4u; G[3] = G[16] + G[3]; put(rt, G[3], G[5]); call_here(rt, ctx, 0x08C786B4u); G[2] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); G[3] = word(rt, G[2] - 0xCu); put(rt, G[16], G[2]); G[3] = G[16] + G[3]; put(rt, G[3], G[4]); } G[16] = s0; G[17] = s1; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_190
} // namespace gt::game

#define HOT190(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_190::name, gt::ReturnKind::kind)
// HOT190(0x08805B1Cu, func_08805B1C, Word);  // no comparable synthetic case yet
// HOT190(0x08805C0Cu, func_08805C0C, Word);  // no comparable synthetic case yet
// HOT190(0x0881B950u, func_0881B950, Word);  // no comparable synthetic case yet
HOT190(0x088298E8u, func_088298E8, Word);
HOT190(0x0882C1D0u, func_0882C1D0, Word);
HOT190(0x08835550u, func_08835550, Word);
HOT190(0x088374A8u, func_088374A8, Word);
HOT190(0x0884C590u, func_0884C590, Word);
// HOT190(0x0884D550u, func_0884D550, Word);  // no comparable synthetic case yet
HOT190(0x0885BCC0u, func_0885BCC0, Word);
HOT190(0x0885D868u, func_0885D868, Word);
HOT190(0x0885DA18u, func_0885DA18, Word);
// HOT190(0x08860AD8u, func_08860AD8, Word);  // no comparable synthetic case yet
HOT190(0x08884B1Cu, func_08884B1C, Word);
// HOT190(0x08885EB0u, func_08885EB0, Word);  // no comparable synthetic case yet
HOT190(0x08890004u, func_08890004, Word);
HOT190(0x08890288u, func_08890288, Word);
HOT190(0x088963F0u, func_088963F0, Word);
HOT190(0x088996D8u, func_088996D8, Word);
HOT190(0x088AB1F0u, func_088AB1F0, Word);
// HOT190(0x088B0754u, func_088B0754, Word);  // no comparable synthetic case yet
HOT190(0x088B1A24u, func_088B1A24, Word);
HOT190(0x088B6600u, func_088B6600, Word);
HOT190(0x088CF9C4u, func_088CF9C4, Word);
HOT190(0x088DB2E4u, func_088DB2E4, Word);
HOT190(0x088ED6F4u, func_088ED6F4, Word);
HOT190(0x088FBE28u, func_088FBE28, Word);
// HOT190(0x088FD9F0u, func_088FD9F0, Word);  // no comparable synthetic case yet
HOT190(0x08900058u, func_08900058, Word);
HOT190(0x0890103Cu, func_0890103C, Float);
HOT190(0x089063A8u, func_089063A8, Word);
HOT190(0x0889A090u, func_0889A090, Word);
HOT190(0x0890B0F4u, func_0890B0F4, Word);
HOT190(0x08931CA0u, func_08931CA0, Word);
HOT190(0x0893C80Cu, func_0893C80C, Float);
// HOT190(0x089405ACu, func_089405AC, Word);  // no comparable synthetic case yet
HOT190(0x0895DCB8u, func_0895DCB8, Word);
HOT190(0x0895DD1Cu, func_0895DD1C, Word);
// HOT190(0x08961310u, func_08961310, Word);  // no comparable synthetic case yet
// HOT190(0x08974E9Cu, func_08974E9C, Word);  // no comparable synthetic case yet
HOT190(0x0898E2F4u, func_0898E2F4, Word);
// HOT190(0x0898E41Cu, func_0898E41C, Word);  // no comparable synthetic case yet
// HOT190(0x0899315Cu, func_0899315C, Word);  // no comparable synthetic case yet
HOT190(0x089A4284u, func_089A4284, Word);
HOT190(0x089B49ACu, func_089B49AC, Word);
HOT190(0x089BEA14u, func_089BEA14, Word);
HOT190(0x089BF39Cu, func_089BF39C, Word);
HOT190(0x089BF5D0u, func_089BF5D0, Word);
HOT190(0x089E8340u, func_089E8340, Float);
HOT190(0x089E83A4u, func_089E83A4, Float);
HOT190(0x089EC7BCu, func_089EC7BC, Word);
HOT190(0x089F9D1Cu, func_089F9D1C, Word);
HOT190(0x08A00BF4u, func_08A00BF4, Word);
HOT190(0x08A1256Cu, func_08A1256C, Word);
// HOT190(0x08A23F00u, func_08A23F00, Word);  // no comparable synthetic case yet
// HOT190(0x08A35978u, func_08A35978, Word);  // no comparable synthetic case yet
HOT190(0x08A3713Cu, func_08A3713C, Word);
HOT190(0x08A37DD0u, func_08A37DD0, Word);
HOT190(0x08A413B0u, func_08A413B0, Word);
HOT190(0x08A4A2ECu, func_08A4A2EC, Word);
// HOT190(0x08A4D37Cu, func_08A4D37C, Word);  // no comparable synthetic case yet
HOT190(0x08A566A8u, func_08A566A8, Word);
HOT190(0x08A5EBCCu, func_08A5EBCC, Word);
HOT190(0x08A83D70u, func_08A83D70, Word);
HOT190(0x08A5EC90u, func_08A5EC90, Word);
HOT190(0x08A61444u, func_08A61444, Word);
// HOT190(0x08A6538Cu, func_08A6538C, Word);  // no comparable synthetic case yet
HOT190(0x08A78B20u, func_08A78B20, Word);
HOT190(0x08A78B84u, func_08A78B84, Word);
// HOT190(0x08A78D20u, func_08A78D20, Word);  // no comparable synthetic case yet
HOT190(0x08A80608u, func_08A80608, Word);
HOT190(0x08A83E34u, func_08A83E34, Word);
HOT190(0x08A870C8u, func_08A870C8, Word);
HOT190(0x08A8A278u, func_08A8A278, Word);
HOT190(0x08A8A214u, func_08A8A214, Word);
HOT190(0x08A94FECu, func_08A94FEC, Word);
HOT190(0x08A984F8u, func_08A984F8, Word);
HOT190(0x08A9DCB0u, func_08A9DCB0, Word);
HOT190(0x08AA1A28u, func_08AA1A28, Word);
HOT190(0x08AA1AD8u, func_08AA1AD8, Word);
// HOT190(0x08AA5D2Cu, func_08AA5D2C, Word);  // no comparable synthetic case yet
HOT190(0x08AB3560u, func_08AB3560, Word);
HOT190(0x08AB83CCu, func_08AB83CC, Word);
HOT190(0x08ABF770u, func_08ABF770, Word);
HOT190(0x08ACAD3Cu, func_08ACAD3C, Word);
// HOT190(0x08ACCE9Cu, func_08ACCE9C, Word);  // no comparable synthetic case yet
HOT190(0x08AD15FCu, func_08AD15FC, Word);
HOT190(0x08AD6334u, func_08AD6334, Word);
HOT190(0x08AD6D28u, func_08AD6D28, Word);
HOT190(0x08AD6CC4u, func_08AD6CC4, Word);
HOT190(0x08ADC094u, func_08ADC094, Word);
HOT190(0x08ADF794u, func_08ADF794, Word);
HOT190(0x08AE5BFCu, func_08AE5BFC, Word);
HOT190(0x08AEE6E0u, func_08AEE6E0, Word);
HOT190(0x08B08DECu, func_08B08DEC, Word);
HOT190(0x08B08E50u, func_08B08E50, Word);
HOT190(0x08B08F1Cu, func_08B08F1C, Word);
HOT190(0x08B08F80u, func_08B08F80, Word);
HOT190(0x08B09178u, func_08B09178, Word);
HOT190(0x08B093D4u, func_08B093D4, Word);
HOT190(0x08B0A340u, func_08B0A340, Word);
HOT190(0x08B0B154u, func_08B0B154, Word);
HOT190(0x08B0C174u, func_08B0C174, Word);
HOT190(0x08B0C508u, func_08B0C508, Word);
HOT190(0x08B106F0u, func_08B106F0, Word);
HOT190(0x08B11DD8u, func_08B11DD8, Word);
HOT190(0x08B20C48u, func_08B20C48, Word);
HOT190(0x08B2152Cu, func_08B2152C, DoubleWord);
HOT190(0x08B21B10u, func_08B21B10, Word);
HOT190(0x08B26CA8u, func_08B26CA8, Word);
HOT190(0x08B28704u, func_08B28704, Word);
HOT190(0x08B29D9Cu, func_08B29D9C, DoubleWord);
HOT190(0x08B33624u, func_08B33624, Word);
HOT190(0x08B39548u, func_08B39548, Word);
HOT190(0x08B394E4u, func_08B394E4, Word);
HOT190(0x08B3A6ACu, func_08B3A6AC, Word);
HOT190(0x08B3FAC4u, func_08B3FAC4, Word);
HOT190(0x08B46A3Cu, func_08B46A3C, Word);
HOT190(0x08B51508u, func_08B51508, Word);
HOT190(0x08B53528u, func_08B53528, Word);
// HOT190(0x08B5A270u, func_08B5A270, Word);  // no comparable synthetic case yet
HOT190(0x08B61FC8u, func_08B61FC8, Word);
HOT190(0x08B627A0u, func_08B627A0, Word);
HOT190(0x08B66684u, func_08B66684, Float);
HOT190(0x08B7E820u, func_08B7E820, Word);
HOT190(0x08B81B0Cu, func_08B81B0C, Word);
HOT190(0x08B85A90u, func_08B85A90, Word);
HOT190(0x08BA5748u, func_08BA5748, Word);
HOT190(0x08BA6614u, func_08BA6614, Word);
HOT190(0x08BC11DCu, func_08BC11DC, Word);
HOT190(0x08BC4CA8u, func_08BC4CA8, Word);
HOT190(0x08BC4E30u, func_08BC4E30, Word);
HOT190(0x08BE5EA0u, func_08BE5EA0, Word);
// HOT190(0x08BF0E8Cu, func_08BF0E8C, Word);  // no comparable synthetic case yet
// HOT190(0x08BF100Cu, func_08BF100C, Word);  // no comparable synthetic case yet
HOT190(0x08C027C8u, func_08C027C8, Word);
HOT190(0x08C0672Cu, func_08C0672C, Word);
HOT190(0x08C0685Cu, func_08C0685C, Word);
// HOT190(0x08C121C8u, func_08C121C8, Word);  // no comparable synthetic case yet
HOT190(0x08C12458u, func_08C12458, Word);
HOT190(0x08C2516Cu, func_08C2516C, Word);
// HOT190(0x08C2DC4Cu, func_08C2DC4C, Word);  // no comparable synthetic case yet
HOT190(0x08C303C4u, func_08C303C4, Word);
HOT190(0x08C30E74u, func_08C30E74, Word);
// HOT190(0x08C3D0C8u, func_08C3D0C8, Word);  // no comparable synthetic case yet
HOT190(0x08C3F524u, func_08C3F524, Word);
HOT190(0x08C4AE48u, func_08C4AE48, Word);
HOT190(0x08C4F1B4u, func_08C4F1B4, Word);
HOT190(0x08C50E40u, func_08C50E40, Word);
// HOT190(0x08C52288u, func_08C52288, Word);  // no comparable synthetic case yet
HOT190(0x08C54AFCu, func_08C54AFC, Word);
HOT190(0x08C54B74u, func_08C54B74, Word);
HOT190(0x08C74A04u, func_08C74A04, Word);
HOT190(0x08C74A68u, func_08C74A68, Word);
// HOT190(0x08C76340u, func_08C76340, Word);  // no comparable synthetic case yet
HOT190(0x08C78574u, func_08C78574, Word);
HOT190(0x08C785D8u, func_08C785D8, Word);
// HOT190(0x08C79E44u, func_08C79E44, Word);  // no comparable synthetic case yet
