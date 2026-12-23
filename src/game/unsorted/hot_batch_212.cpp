// Hot batch 212: forty-seven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_212 {
namespace {
// The values the original holds in s0, s1, ... while it calls (in that order), given back at the end of the block. A callee that saves those
// registers leaves them on the stack, and some routine later reads that memory as a structure it never cleared.
class HeldValues {
public:
    HeldValues(psprecomp::AllegrexContext &ctx, std::initializer_list<std::uint32_t> values) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        unsigned reg = 16u;
        for (const std::uint32_t value : values) ctx.gpr[reg++] = value;
    }
    ~HeldValues() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    HeldValues(const HeldValues &) = delete;
    HeldValues &operator=(const HeldValues &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t saved_[8];
};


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

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;
// Where a stream reader keeps its pieces in the 0x30-byte frame: the value the stream writes, the descriptor that carries
// the type tag, and the temporary string (pointer, then -1, then the value's address).
struct StreamSlots {
    u32 value;
    u32 descriptor;
    u32 text;
};
constexpr StreamSlots kByteSlots{1u, 4u, 8u};
constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
// A `std::string` representation shared by every empty string: 0x08B60804 drops a reference at data - 4, 0x08B8542C frees
// the representation at zero or below.
void release_text(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 data, u32 empty = kEmptyRepresentation,
                  u32 free_function = 0x08B8542Cu) {
    const u32 representation = data - 0xCu;
    if (representation != empty) {
        const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_set(rt, ctx, free_function, {representation, frame.at(0u)});
    }
}
// Reads one value from the stream object a1 into `slots.value` of `frame`: its virtual +8 gets the descriptor (tag `tag`),
// then the temporary string is released and the descriptor reset to the plain-text tag 0x08CCD990.
void read_stream(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, const StreamSlots &slots, u32 tag) {
    const u32 stream = ctx.gpr[5];
    const u32 descriptor = frame.at(slots.descriptor);
    const u32 vtable = word(rt, stream);
    put(rt, frame.at(slots.text), kEmptyRepresentation + 0xCu);
    put(rt, frame.at(slots.text + 4u), 0xFFFFFFFFu);
    put(rt, frame.at(slots.text + 8u), frame.at(slots.value));
    put(rt, descriptor, tag);
    ctx.gpr[2] = word(rt, vtable + 8u);
    call_set(rt, ctx, ctx.gpr[2], {stream, descriptor, vtable});
    const u32 data = word(rt, frame.at(slots.text));
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, descriptor, 0x08CCD990u);
    release_text(rt, ctx, frame, data);
}
// A flag setter: reads a byte from the stream a1 and replaces bit `bit` of the word at self + offset by its lowest bit.
void set_flag_from_stream(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, unsigned bit) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kByteSlots, 0x08CCD9C0u);
    const u32 flags = word(rt, self + offset);
    const u32 value = rt.memory().load8(frame.at(1u));
    ctx.gpr[3] = value;
    ctx.gpr[2] = (flags & ~(1u << bit)) | ((value & 1u) << bit);
    put(rt, self + offset, ctx.gpr[2]);
}

// A byte setter: the stream's byte goes to self + `offset`, and the byte at self + 0xC4 becomes 1.
void store_byte_from_stream(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kByteSlots, 0x08CCD9C0u);
    ctx.gpr[3] = rt.memory().load8(frame.at(1u));
    ctx.gpr[2] = 1u;
    rt.memory().store8(self + 0xC4u, 1u);
    rt.memory().store8(self + offset, static_cast<std::uint8_t>(ctx.gpr[3]));
}
// `std::string::copy`-like tail call: when `position` is inside the string (size() is the virtual +0xD8) the count is clamped
// as the original does, then 0x08B79A88 (memcpy) continues with the text at self + `text_offset` + position as destination.
void copy_out(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 text_offset) {
    const u32 self = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 count = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x20u);
        const auto size = [&]() {
            const u32 vtable = word(rt, self);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable + 0xD8u);
            return call_set(rt, ctx, ctx.gpr[2], {self});
        };
        const u32 length = size();
        ctx.gpr[2] = position < length ? 1u : 0u;
        if (position >= length) return;
        const u32 remaining = size() - position;
        ctx.gpr[2] = count < remaining ? 1u : 0u;
        if (count < remaining) count = size() - position;
        ctx.gpr[4] = self + text_offset + position;
        ctx.gpr[5] = source;
        ctx.gpr[6] = count;
    }
    jump(ctx, 0x08B79A88u);
}
// Builds two string temporaries from the same range through `build`, looks each one up with `text_of` and combines the two
// results. Nothing happens for a count of zero or less.
void convert_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 build, u32 message, u32 text_of, u32 combine) {
    GuestFrame frame(ctx, 0x30u);
    const u32 second_argument = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 third_argument = ctx.gpr[7];
    const u32 first_temporary = frame.at(4u);
    const u32 second_temporary = frame.at(0u);
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, build, {first_temporary, second_argument, count, third_argument});
    u32 object = word(rt, first_temporary);
    ctx.gpr[4] = message;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 first = call_set(rt, ctx, text_of, {object});
    call_set(rt, ctx, 0x08A5B9ECu, {first_temporary});
    call_set(rt, ctx, build, {second_temporary, third_argument, count, third_argument});
    object = word(rt, second_temporary);
    ctx.gpr[4] = message;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 second = call_set(rt, ctx, text_of, {object});
    call_set(rt, ctx, 0x08A5B9ECu, {second_temporary});
    call_set(rt, ctx, combine, {first, second});
}
// Reads a string temporary through the 0x08AB85F0 / 0x08AB856C / 0x08B77BFC chain and, when the object at frame + 0xC holds
// more than nothing, applies `apply` (via 0x088756F0) to a0; the temporary's shared representation is released afterwards.
void apply_text(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 apply) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 text = frame.at(4u);
    call_set(rt, ctx, 0x08AB85F0u, {text});
    const u32 first = call_set(rt, ctx, 0x08AB856Cu, {text});
    const u32 converted = call_set(rt, ctx, 0x08B77BFCu, {first});
    const u32 length = call_set(rt, ctx, 0x08AB856Cu, {text});
    ctx.gpr[2] = word(rt, frame.at(0xCu));
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = length;
    if (static_cast<s32>(ctx.gpr[2]) > 0) {
        const u32 value = call_set(rt, ctx, 0x088756F0u, {self, 0u, length});
        call_set(rt, ctx, apply, {self, value, converted});
    }
    const u32 data = word(rt, text);
    ctx.gpr[2] = 0x08D75298u;
    release_text(rt, ctx, frame, data, 0x08D75298u, 0x08B93554u);
}

// Pair copy of 0x0892A1F4 / 0x0892A2C0 (they differ only in the two range helpers they call): the range at a1 is split
// first, by `split_low` when its value is below the half of the span from word(a0) to word(a0+4), else by `split_high`;
// then `count` byte pairs are copied from word(a1+4) to word(a0), the count being read again after every pair.
void copy_pairs(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 split_low, u32 split_high) {
    const u32 self = ctx.gpr[4];
    const u32 range = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 begin = word(rt, self);
    const u32 end = word(rt, self + 4u);
    const u32 value = word(rt, range);
    const u32 half = sra(end - begin, 1);
    rt.memory().store16(frame.at(0u), static_cast<std::uint16_t>(0u));
    ctx.gpr[7] = end;
    if (value < half) {
        ctx.gpr[5] = begin + (value << 1);
        ctx.gpr[6] = end;
        call_here(rt, ctx, split_low);
    } else {
        ctx.gpr[5] = end;
        ctx.gpr[6] = value - half;
        ctx.gpr[7] = frame.at(0u);
        call_here(rt, ctx, split_high);
    }
    if (word(rt, range) != 0u) {
        u32 offset = 0u;
        u32 copied = 0u;
        u32 last_high = 0u;
        do {
            const u32 source = word(rt, range + 4u) + offset;
            const u32 destination = word(rt, self) + offset;
            const u32 low = rt.memory().load8(source);
            rt.memory().store8(destination, static_cast<std::uint8_t>(low));
            last_high = rt.memory().load8(source + 1u);
            rt.memory().store8(destination + 1u, static_cast<std::uint8_t>(last_high));
            copied += 1u;
            offset += 2u;
        } while (copied < word(rt, range));
        ctx.gpr[3] = last_high;
    }
    ctx.gpr[2] = 0u;
}
// Object setup of 0x08C5D020 / 0x08C5D104: a0 gets the flag (a2 != 0) at +4, the vtable 0x08CDB798, a zero at +8, then
// 0x08B60DB8(a0, 0) runs and the vtable becomes 0x08CDB930. When 0x08B35FD8(a1, 0x08CB57E4) and then (a1, 0x08CB57E8)
// both return non-zero, 0x08B61B90(slot, a1, 0), 0x08B60DB8(a0, word(slot)) and 0x08B61BC8(slot) run. v0 is the last call's.
void open_entry(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    ctx.gpr[6] = ctx.gpr[6] != 0u ? 1u : 0u;
    put(rt, self + 4u, ctx.gpr[6]);
    put(rt, self, 0x08CDB798u);
    put(rt, self + 8u, 0u);
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08B60DB8u);
    put(rt, self, 0x08CDB930u);
    ctx.gpr[4] = name;
    ctx.gpr[5] = 0x08CB57E4u;
    call_here(rt, ctx, 0x08B35FD8u);
    if (ctx.gpr[2] == 0u) return;
    ctx.gpr[4] = name;
    ctx.gpr[5] = 0x08CB57E8u;
    call_here(rt, ctx, 0x08B35FD8u);
    if (ctx.gpr[2] == 0u) return;
    ctx.gpr[5] = name;
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[6] = 0u;
    call_here(rt, ctx, 0x08B61B90u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = word(rt, frame.at(0u));
    call_here(rt, ctx, 0x08B60DB8u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B61BC8u);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08844828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_pair(rt, ctx, 0x088447E8u, 0x08C9C948u, 0x08844634u, 0x08893C40u); }
void func_08879354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_text(rt, ctx, 0x088753A0u); }
// Copies the byte pairs of a range (see copy_pairs); the callees are 0x08BDDAD8 / 0x08BDDD68.
void func_0892A1F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_pairs(rt, ctx, 0x08BDDAD8u, 0x08BDDD68u); }
void func_08984A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_byte_from_stream(rt, ctx, 0x34u); }
void func_08999370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x12Cu, 0u); }
void func_089A62D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x138u, 5u); }
void func_089BE400(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x60u, 3u); }
void func_089D3FAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x14Cu, 4u); }
void func_089D41E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x14Cu, 1u); }
// func_089D41E0 with other constants:
void func_08999214(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x12Cu, 1u); }
// Reads a byte from the stream a1 into bit 2 of the word at self + 0x140 (the flag setter family).
void func_089DF454(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    set_flag_from_stream(rt, ctx, 0x140u, 2u);
}
void func_08A5DAB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_out(rt, ctx, 0x18u); }
// Opens the object at a0 with the flag a2 and the names of a1 (see open_entry).
void func_08C5D020(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { G[2] = 0x08CE0000u; GuestFrame frame(ctx, 0x20u); G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB798u; G[17] = G[5]; G[5] = 0u; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); put(rt, G[4] + 8u, 0u); call_here(rt, ctx, 0x08B60DB8u); G[2] = 0x08CDB930u; G[5] = 0x08CB0000u; put(rt, G[16], G[2]); G[5] = 0x08CB57E4u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[5] = G[17]; G[4] = frame.at(0u); G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); G[4] = G[16]; G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08B60DB8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B61BC8u); } } } G[16] = s0; G[17] = s1; }
void func_08845910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_pair(rt, ctx, 0x088458D0u, 0x08C9CA90u, 0x08845798u, 0x08894098u); }
// Two string temporaries from a0 and a3 are each read, looked up and released, and 0x088D4824 combines the results (only when a2 > 0).
void func_08847088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second_arg = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x08847008u);
        u32 object = word(rt, first);
        ctx.gpr[4] = 0x08C9CBBCu;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08846E50u);
        const u32 first_result = ctx.gpr[2];
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = second_arg;
        call_here(rt, ctx, 0x08847008u);
        object = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08C9CBBCu;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08846E50u);
        const u32 second_result = ctx.gpr[2];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = first_result;
        ctx.gpr[5] = second_result;
        call_here(rt, ctx, 0x088D4824u);
    }
}
void func_0884DA48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_pair(rt, ctx, 0x0884D660u, 0x08C9D198u, 0x0884D3D8u, 0x08897470u); }
void func_08A2D378(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_pair(rt, ctx, 0x08A2D338u, 0x08CAC2A8u, 0x08A2D1B8u, 0x08B09298u); }
// Reads a string temporary, sums its lengths and applies 0x088758FC to self (the apply_text family).
void func_088795B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    apply_text(rt, ctx, 0x088758FCu);
}
// Same pair copy as 0x0892A1F4, with the callees 0x08BDDBA0 / 0x08BDE864.
void func_0892A2C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[16] = G[5]; G[7] = word(rt, G[4] + 4u); G[6] = word(rt, G[4]); G[5] = word(rt, G[5]); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7] - G[6]) >> 1); G[3] = G[5] < G[2] ? 1u : 0u; store16(frame.at(0u), 0u); if (G[3] != 0u) { G[5] = G[6] + (G[5] << 1); G[6] = G[7]; call_here(rt, ctx, 0x08BDDBA0u); } else { G[6] = G[5] - G[2]; G[5] = G[7]; G[7] = frame.at(0u); call_here(rt, ctx, 0x08BDE864u); } G[2] = word(rt, G[16]); if (G[2] != 0u) { G[7] = 0u; G[6] = 0u; do { G[2] = word(rt, G[16] + 4u); G[4] = word(rt, G[17]); G[7] += 1u; G[2] = G[6] + G[2]; G[5] = load8(G[2]); G[4] = G[6] + G[4]; store8(G[4], G[5]); G[3] = load8(G[2] + 1u); store8(G[4] + 1u, G[3]); G[2] = word(rt, G[16]); G[2] = G[7] < G[2] ? 1u : 0u; G[6] += 2u; } while (G[2] != 0u); } } G[16] = s0; G[17] = s1; }
void func_08984BBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_byte_from_stream(rt, ctx, 0xA8u); }
// Reads a byte from the stream a1: it goes to self + 0x37, and the byte at self + 0xC4 becomes 1.
void func_08984DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_byte_from_stream(rt, ctx, 0x37u); }
// Reads a byte from the stream a1 into bit 0 of the word at self + 0x140.
void func_089DF5CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    set_flag_from_stream(rt, ctx, 0x140u, 0u);
}
// Reads a byte from the stream a1 into bit 5 of the word at self + 0x14C.
void func_089D3EF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x14Cu, 5u); }
void func_089E40F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x1B0u, 5u); }
void func_089E4908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x1B0u, 5u); }
void func_089D44EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x14Cu, 3u); }
void func_089DF928(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x140u, 3u); }
// Reads a byte from the stream a1 into bit 3 of the word at self + 0x110.
void func_08A034A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    set_flag_from_stream(rt, ctx, 0x110u, 3u);
}
// Reads a byte from the stream a1 into bit 4 of the word at self + 0x1B0.
void func_089E403C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    set_flag_from_stream(rt, ctx, 0x1B0u, 4u);
}
// Reads a byte from the stream a1 into bit 4 of the word at self + 0x1B0.
void func_089E41B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    set_flag_from_stream(rt, ctx, 0x1B0u, 4u);
}
// Reads a byte from the stream a1 into bit 1 of the word at self + 0x140.
void func_089DF510(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x140u, 1u); }
void func_08A031D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x110u, 1u); }
// Reads a byte from the stream a1 into bit 2 of the word at self + 0x110.
void func_08A0311C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x110u, 2u); }
// Copies from a string at a1 (copy_out, text offset 0x14), tail-calling memcpy 0x08B79A88.
void func_08A5F674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_out(rt, ctx, 0x14u);
}
// Copies from a string at a1 (copy_out, text offset 0x14), tail-calling memcpy 0x08B79A88.
void func_08A72F34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_out(rt, ctx, 0x14u);
}
// Copies from a string at a1 (copy_out, text offset 0x18), tail-calling memcpy 0x08B79A88.
void func_08A82D30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_out(rt, ctx, 0x18u);
}
void func_08A85704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_out(rt, ctx, 0x14u); }
void func_08A87A38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_out(rt, ctx, 0x14u); }
// Copies from a string at a1 (copy_out, text offset 0x18), tail-calling memcpy 0x08B79A88.
void func_08A8ABD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_out(rt, ctx, 0x18u);
}
void func_08A95CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_out(rt, ctx, 0x14u); }
void func_08A975C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_out(rt, ctx, 0x14u); }
void func_08AAFE14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_out(rt, ctx, 0x14u); }
// Copies from a string at a1 (copy_out, text offset 0x14), tail-calling memcpy 0x08B79A88.
void func_08AB1598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_out(rt, ctx, 0x14u);
}
// Opens the object at a0 with the flag a2 and the names of a1 (see open_entry).
void func_08C5D104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { G[2] = 0x08CE0000u; GuestFrame frame(ctx, 0x20u); G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB798u; G[17] = G[5]; G[5] = 0u; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); put(rt, G[4] + 8u, 0u); call_here(rt, ctx, 0x08B60DB8u); G[2] = 0x08CDB930u; G[5] = 0x08CB0000u; put(rt, G[16], G[2]); G[5] = 0x08CB57E4u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[5] = G[17]; G[4] = frame.at(0u); G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); G[4] = G[16]; G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08B60DB8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B61BC8u); } } } G[16] = s0; G[17] = s1; }
// Table search over eight 0x18-byte entries at a0 + 0x3E90 for the key pair (a2, a3). An entry holding the pair is taken
// as it is; otherwise the entry with the largest signed u16 at +0xA becomes the target, or, failing that, the last
// entry not below the smallest value seen. The target gets the pair, a zero at +0xA, and zeros at +0xC, +0x10, +0x12
// when it was chosen by value. Returns the target in v0 and leaves a0 at the table base.
void func_0885DDD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = G[4] + 0x3E90u;
    const u32 key0 = G[6];
    const u32 key1 = G[7];
    u32 target = 0u;
    u32 fallback = 0u;
    s32 best_value = 0;
    s32 low_value = 0;
    bool chosen = false;
    bool exact = false;
    u32 offset = 0u;
    do {
        const u32 entry = table + offset;
        if (word(rt, entry) == key0 && word(rt, entry + 4u) == key1) {
            target = entry;
            chosen = false;
            exact = true;
            break;
        }
        const s32 value = static_cast<s32>(sext(load16(entry + 0xAu), 16));
        if (best_value < value) {
            target = entry;
            best_value = value;
            chosen = true;
        } else if (!(value < low_value)) {
            fallback = entry;
            low_value = value;
        }
        offset += 0x18u;
    } while (offset != 0xC0u);
    if (!exact && target == 0u) {
        target = fallback;
        chosen = true;
    }
    put(rt, target, key0);
    put(rt, target + 4u, key1);
    store16(target + 0xAu, 0u);
    if (chosen) {
        store16(target + 0x10u, 0u);
        store16(target + 0x12u, 0u);
        put(rt, target + 0xCu, 0u);
    }
    G[2] = target;
    G[4] = table;
}
// Builds a record in the frame through 0x08AB85F0 and 0x088755E4 (a0, the frame's record, the frame's word at +4 and flag 1).
// When the word at +0x10 is positive, looks up two strings (0x08CA0070 and 0x08CA0074) through 0x088756F0 and
// 0x088757B0 and, when both return something, stores the float at +4 of the frame into the result's +0x44. Then the
// record at +8 - 0xC is released through 0x08B60804 and 0x08B93554 unless it is the shared empty representation.
void func_08876E04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = G[4];
    const u32 record = frame.at(8u);
    G[4] = record;
    call_here(rt, ctx, 0x08AB85F0u);
    G[4] = self;
    G[6] = record;
    G[5] = frame.at(4u);
    G[7] = 1u;
    call_here(rt, ctx, 0x088755E4u);
    if (static_cast<s32>(word(rt, frame.at(0x10u))) > 0) {
        G[5] = 0x08CA0070u;
        G[4] = self;
        G[6] = 0x08CA0074u;
        call_here(rt, ctx, 0x088756F0u);
        if (G[2] != 0u) {
            G[5] = 0x08CA0074u;
            G[4] = self;
            call_here(rt, ctx, 0x088757B0u);
            ctx.fpr[0] = float_at(rt, frame.at(4u));
            if (G[2] != 0u) put_float(rt, G[2] + 0x44u, ctx.fpr[0]);
        }
    }
    G[4] = word(rt, frame.at(8u));
    G[2] = 0x08D75298u;
    const u32 block = G[4] - 0xCu;
    if (block != G[2]) {
        G[4] = G[4] - 4u;
        G[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(G[2]) <= 0) {
            G[4] = block;
            G[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B93554u);
        }
    }
}
// Copies the 0x38-byte table at 0x08C89898 into the frame, then asks 0x08B7B8C4 whether a0 matches each of its first 14
// words in turn (the word is the second argument). v0 is the index of the first match, or -1 when none matches.
void func_088818A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 self = G[4];
    const u32 table = 0x08C89898u;
    for (u32 offset = 0u; offset < 0x38u; offset += 4u) put(rt, frame.at(offset), word(rt, table + offset));
    for (u32 index = 0u;; ++index) {
        G[4] = self;
        G[5] = word(rt, frame.at(index * 4u));
        call_here(rt, ctx, 0x08B7B8C4u);
        if (G[2] == 0u) {
            G[2] = index;
            break;
        }
        if (index + 1u == 14u) {
            G[2] = 0xFFFFFFFFu;
            break;
        }
    }
}
// Sets up the record at a0 for owner a1 and count a2: its owner, count and zeroed fields; the buffer at +0x1C gets 0x0892B440
// at its start and at +0x20; the owner's first word goes to 0x08894B60, and the record it returns gets the `MNPL` tag, a
// big-endian 100 and zeros, with two pointers back into this record at +0x28. Returns that record in v0.
void func_08895AC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = G[4];
    const u32 owner = G[5];
    const u32 count = G[6];
    const u32 block = owner + 0x20u;
    const u32 buffer = word(rt, self + 0x1Cu);
    put(rt, self, owner);
    put(rt, self + 4u, count);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    G[4] = buffer;
    call_here(rt, ctx, 0x0892B440u);
    G[4] = buffer + 0x20u;
    call_here(rt, ctx, 0x0892B440u);
    put(rt, buffer + 0x40u, 0u);
    G[4] = word(rt, self);
    put(rt, self + 0x24u, 0u);
    store8(self + 0x18u, 0u);
    call_here(rt, ctx, 0x08894B60u);
    const u32 record = G[2];
    const u32 zero = 0u;
    const u32 length = __builtin_bswap32(0x64u);
    G[4] = zero;
    G[5] = length;
    G[6] = self + 0x28u;
    put(rt, record + 0x1Cu, zero);
    put(rt, record, __builtin_bswap32(0x4D4E504Cu));
    put(rt, record + 4u, length);
    put(rt, record + 8u, zero);
    put(rt, record + 0xCu, zero);
    put(rt, record + 0x10u, zero);
    put(rt, record + 0x18u, zero);
    put(rt, self + 0x28u, block);
    put(rt, self + 0x2Cu, block);
    put(rt, self + 0x34u, zero);
    store8(self + 0x30u, zero);
}
// Copies a record: the record is the word at a0; its first word, byte-swapped, goes to a1, and its +4 word to a1 + 4 is not
// copied. The byte at +8 (signed) picks the block: base = record + (b * 512 - b * 128 + 0x30). Then 0x180 bytes from
// base + 8 go to a1 + 4 in 16-byte blocks; with either address unaligned, each word is stored byte by byte (little endian).
void func_088A748C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 record = word(rt, holder);
    const u32 destination = out + 4u;
    const u32 selector = sext(load8(record + 8u), 8);
    const u32 base = record + ((selector << 9) - (selector << 7) + 0x30u);
    const u32 source = base + 8u;
    const u32 end = base + 0x188u;
    put(rt, out, __builtin_bswap32(word(rt, record + 4u)));
    const bool unaligned = ((source | destination) & 3u) != 0u;
    const auto store_word = [&rt](u32 address, u32 value) {
        for (unsigned i = 0; i < 4u; ++i) store8(address + i, static_cast<std::uint8_t>(value >> (8u * i)));
    };
    u32 w0 = 0u, w1 = 0u, w2 = 0u, w3 = 0u;
    u32 block = source;
    u32 target = destination;
    do {
        w0 = word(rt, block);
        w1 = word(rt, block + 4u);
        w2 = word(rt, block + 8u);
        w3 = word(rt, block + 0xCu);
        store_word(target, w0);
        store_word(target + 4u, w1);
        store_word(target + 8u, w2);
        store_word(target + 0xCu, w3);
        block += 0x10u;
        target += 0x10u;
    } while (block != end);
    ctx.gpr[2] = w0;
    ctx.gpr[3] = w1;
    ctx.gpr[4] = w2;
    ctx.gpr[5] = w3;
    ctx.gpr[6] = unaligned ? end : base;
    ctx.gpr[7] = target;
    ctx.gpr[8] = block;
    ctx.gpr[9] = end;
}
// Bit lookup for a pair of records: a0 is self and a1 the owner (or 0). For a1 == 0, self's byte +0x43A selects the
// table at 0x08C89D08 with bit word +0x3E8, else +0x43B selects 0x08C89CF8 with +0x3DC. For a1 != 0, self's +0x439 with
// owner == self's +0x3D4 selects 0x08C89CF8 with self's +0x3CC; else the owner's +0x439 with self == owner's +0x3D4
// selects 0x08C89D08 with the owner's +0x3D0. A miss returns 0; otherwise the word at table + a2 * 4 is tested at the bit
// named by the selected word, and v0 is 1 when that bit is set.
void func_088AB4A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 owner = G[5];
    const u32 index = G[6];
    bool hit = true;
    u32 table = 0u;
    u32 bit = 0u;
    if (owner == 0u) {
        if (load8(self + 0x43Au) != 0u) {
            bit = word(rt, self + 0x3E8u);
            table = 0x08C89D08u;
        } else if (load8(self + 0x43Bu) != 0u) {
            bit = word(rt, self + 0x3DCu);
            table = 0x08C89CF8u;
        } else {
            hit = false;
        }
    } else if (load8(self + 0x439u) != 0u && owner == word(rt, self + 0x3D4u)) {
        bit = word(rt, self + 0x3CCu);
        table = 0x08C89CF8u;
    } else if (load8(owner + 0x439u) != 0u && word(rt, owner + 0x3D4u) == self) {
        bit = word(rt, owner + 0x3D0u);
        table = 0x08C89D08u;
    } else {
        hit = false;
    }
    if (!hit) {
        G[2] = 0u;
        return;
    }
    const u32 flags = word(rt, table + (index << 2u));
    G[2] = (flags & (1u << (bit & 31u))) != 0u ? 1u : 0u;
}
// Resets the two buffer records at a0 (the first with its count at +0x4 and pointer at +0, the second at a0 + 8 with its
// count at +0xC) and the flags at +0x10..+0x13, then allocates each buffer for the count a1 through 0x08B6461C: the first
// with a1 bytes, the second with (a1 + 31) / 32 * 4. A non-null old pointer is freed through 0x08B61FC0 first.
void func_088B3FC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = G[4];
    const u32 count = G[5];
    const u32 second = self + 8u;
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, second + 4u, 0u);
    G[2] = word(rt, self);
    put(rt, second, 0u);
    G[4] = G[2];
    store16(self + 0x10u, 0u);
    store8(self + 0x12u, 0u);
    store8(self + 0x13u, 0u);
    if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u);
    G[4] = count;
    put(rt, self + 4u, 0u);
    put(rt, self, 0u);
    if (count != 0u) {
        put(rt, self + 4u, count);
        call_here(rt, ctx, 0x08B6461Cu);
        put(rt, self, G[2]);
    }
    G[2] = word(rt, second);
    G[4] = G[2];
    if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u);
    G[4] = ((count + 0x1Fu) >> 5) << 2;
    put(rt, second + 4u, 0u);
    put(rt, second, 0u);
    if (count != 0u) {
        put(rt, second + 4u, count);
        call_here(rt, ctx, 0x08B6461Cu);
        put(rt, second, G[2]);
    }
}
// Clamps the float at self's sub-record P (word at self + 0x24) toward the input f12 and stores the result at P + 0x24: the
// step is the float at Q + 0x4F4 times the float at R + 0x34 (Q = word at self + 8, R = word at self + 0x18), added to P + 0x24
// and clamped to f12 from above (when the input is above it) or from below (when the sum falls short of it). Then P + 0x34
// gets f12, P + 4 gets the damped value (value - (value - P + 4) squared times 0x3A83126F, sign by the difference), and f0 is
// that value plus the original P + 0x24.
void func_088BC000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 sub = word(rt, self + 0x24u);
    const u32 q = word(rt, self + 8u);
    const u32 r = word(rt, self + 0x18u);
    const float target = ctx.fpr[12];
    const float original = float_at(rt, sub + 0x24u);
    const float step = psp_mul(float_at(rt, q + 0x4F4u), float_at(rt, r + 0x34u));
    put_float(rt, sub + 0x34u, target);
    float value = original;
    if (original < target) {
        value = original + step;
        const bool over = target < value;
        put_float(rt, sub + 0x24u, value);
        if (over) {
            value = target;
            put_float(rt, sub + 0x24u, target);
        }
        value = value - original;
    } else if (!(target < value)) {
        value = value - original;
    } else {
        value = value - step;
        const bool under = value < target;
        put_float(rt, sub + 0x24u, value);
        if (under) {
            value = target;
            put_float(rt, sub + 0x24u, target);
        }
        value = value - original;
    }
    const float previous = float_at(rt, sub + 4u);
    const float difference = value - previous;
    const bool positive = 0.0f < difference;
    const float squared = psp_mul(difference, difference);
    const float epsilon = std::bit_cast<float>(0x3A83126Fu);
    const float damped = psp_mul(squared, epsilon);
    const float next = positive ? value - damped : value + damped;
    const float result = next + original;
    put_float(rt, sub + 4u, next);
    put_float(rt, sub + 0x24u, result);
    ctx.gpr[1] = 0x3A83126Fu;
    ctx.gpr[2] = q;
    ctx.gpr[3] = r;
    ctx.gpr[5] = sub;
    ctx.fpr[0] = result;
    ctx.fpr[1] = next;
    ctx.fpr[2] = value;
    ctx.fpr[3] = original;
}
// Passes a float vector (f12, f14, -f13) and the pair at a1 (two words) through the frame to the method at vtable + 8 of the
// object a0, after 0x089545BC on the frame. The byte the method leaves at frame + 0x2C goes to the word at a2. When it is zero
// the pair is written back to a1 (the words the frame holds at +0x30 / +0x34) and f0 is the frame float at +0xC; otherwise f0 is 0.
void func_088C5834(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pair_out = ctx.gpr[5];
    const u32 flag_out = ctx.gpr[6];
    const float x = ctx.fpr[12];
    const float z = ctx.fpr[14];
    const float y = -ctx.fpr[13];
    GuestFrame frame(ctx, 0x60u);
    const u32 vector = frame.at(0u);
    ctx.gpr[4] = vector;
    call_here(rt, ctx, 0x089545BCu);
    const u32 pair0 = word(rt, pair_out);
    const u32 pair1 = word(rt, pair_out + 4u);
    const u32 vtable = word(rt, self);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(4u), z);
    put_float(rt, frame.at(8u), y);
    put(rt, frame.at(0x30u), pair0);
    put(rt, frame.at(0x34u), pair1);
    ctx.gpr[6] = vtable;
    ctx.gpr[4] = self;
    ctx.gpr[5] = vector;
    const u32 method = word(rt, vtable + 8u);
    ctx.gpr[2] = method;
    call_here(rt, ctx, method);
    const u32 flag = load8(frame.at(0x2Cu));
    ctx.gpr[3] = flag;
    ctx.fpr[0] = 0.0f;
    put(rt, flag_out, flag);
    if (flag == 0u) {
        ctx.gpr[2] = word(rt, frame.at(0x30u));
        ctx.gpr[3] = word(rt, frame.at(0x34u));
        ctx.fpr[0] = float_at(rt, frame.at(0xCu));
        put(rt, pair_out, ctx.gpr[2]);
        put(rt, pair_out + 4u, ctx.gpr[3]);
    }
}
// Normalises the vector at a1 (four floats, copied to the frame at +0x10) and scales it: its length is the square root of the
// value 0x08B4A744 returns, the vector is scaled by 1 / length through 0x08B4A6A0, then a copy of it is scaled by 0.3 the same
// way and passed with a2 (the output) to 0x08B4A890 as a0, a1 and a2 (a2 = the frame copy).
void func_088CC058(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 source = ctx.gpr[5];
    const u32 output = ctx.gpr[6];
    const u32 vector = frame.at(0x10u);
    const float x = float_at(rt, source);
    const float y = float_at(rt, source + 4u);
    const float z = float_at(rt, source + 8u);
    const float w = float_at(rt, source + 0xCu);
    put_float(rt, frame.at(0x10u), x);
    put_float(rt, frame.at(0x14u), y);
    put_float(rt, frame.at(0x18u), z);
    put_float(rt, frame.at(0x1Cu), w);
    ctx.gpr[4] = vector;
    ctx.gpr[5] = vector;
    call_here(rt, ctx, 0x08B4A8D4u);
    ctx.gpr[4] = vector;
    call_here(rt, ctx, 0x08B4A744u);
    ctx.fpr[0] = std::sqrt(ctx.fpr[0]);
    ctx.fpr[12] = 1.0f;
    ctx.gpr[4] = vector;
    ctx.fpr[12] = ctx.fpr[12] / ctx.fpr[0];
    call_here(rt, ctx, 0x08B4A6A0u);
    ctx.fpr[0] = float_at(rt, frame.at(0x10u));
    ctx.fpr[1] = float_at(rt, frame.at(0x14u));
    ctx.gpr[4] = frame.at(0u);
    put_float(rt, frame.at(0u), ctx.fpr[0]);
    ctx.fpr[12] = 0.3f;
    ctx.fpr[0] = float_at(rt, frame.at(0x18u));
    put_float(rt, frame.at(4u), ctx.fpr[1]);
    ctx.fpr[1] = float_at(rt, frame.at(0x1Cu));
    put_float(rt, frame.at(8u), ctx.fpr[0]);
    put_float(rt, frame.at(0xCu), ctx.fpr[1]);
    call_here(rt, ctx, 0x08B4A6A0u);
    ctx.gpr[4] = output;
    ctx.gpr[5] = output;
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B4A890u);
}
// Tears down the object at a0: its vtable becomes 0x08CC3A50 while the pointers at +0xDC and +0xD4 are freed through
// 0x08B61FC0 when set (and zeroed); the object at +0xD0 gets the call through its vtable slot 0 with +0xCC as argument
// (then both fields are zeroed); 0x088AFB14 finishes the member at +0xBC; the vtable becomes 0x08CC3AA8, and the object
// goes on to 0x08B64654 as a tail call.
void func_088EF93C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        G[2] = 0x08CC3A50u;
        put(rt, self, G[2]);
        const u32 first = word(rt, self + 0xDCu);
        G[4] = first;
        if (first != 0u) call_here(rt, ctx, 0x08B61FC0u);
        put(rt, self + 0xE0u, 0u);
        const u32 second = word(rt, self + 0xD4u);
        put(rt, self + 0xDCu, 0u);
        G[4] = second;
        if (second != 0u) call_here(rt, ctx, 0x08B61FC0u);
        put(rt, self + 0xD8u, 0u);
        put(rt, self + 0xD4u, 0u);
        const u32 member = word(rt, self + 0xD0u);
        G[4] = member;
        if (member != 0u) {
            const u32 vtable = word(rt, member);
            const u32 method = word(rt, vtable);
            G[5] = word(rt, self + 0xCCu);
            call_here(rt, ctx, method);
            put(rt, self + 0xD0u, 0u);
            put(rt, self + 0xCCu, 0u);
        }
        G[4] = self + 0xBCu;
        call_here(rt, ctx, 0x088AFB14u);
        G[2] = 0x08CC3AA8u;
        put(rt, self, G[2]);
        G[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// Looks up a record: R = word(a0 + 4) + (word(a1 + 0xC) << 6), and the sub-record S = a0 + (b * 56) with b the byte at R + 3.
// It scales a value from R's floats and S + 0x4C by the descriptor's float at a1 + 8 (the ratio of self's float at +0x1BC),
// clamped to 1 when the byte at self + 0x38 is set (then mixed with self's floats at +0x1B8 / +0x1B4), or times 255 otherwise,
// then times self's float at +0x19C and truncated. The result is the word at R + 4 OR'ed with the truncated value in the top
// byte (0xFF000000 when it is 256 or more).
void func_088F3084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 descriptor = ctx.gpr[5];
    const u32 base = word(rt, self + 4u);
    const u32 record = base + (word(rt, descriptor + 0xCu) << 6);
    const u32 index = load8(record + 3u);
    const u32 sub = self + ((index << 6) - (index << 3));
    const float distance = float_at(rt, descriptor + 8u);
    const float product = psp_mul(float_at(rt, record + 0xCu), float_at(rt, record + 0x10u));
    const float negative = -distance;
    const float ratio = float_at(rt, self + 0x1BCu) / negative;
    const float scaled = psp_mul(product, float_at(rt, sub + 0x4Cu));
    float f1 = 0.0f;
    float f2 = ratio;
    const u32 flag = load8(self + 0x38u);
    ctx.gpr[1] = 0x3F800000u;
    if (flag != 0u) {
        if (!(f2 < 1.0f)) f2 = 1.0f;
        const float mixed = psp_mul(f2, float_at(rt, self + 0x1B8u)) + float_at(rt, self + 0x1B4u);
        f1 = psp_mul(scaled, mixed);
    } else {
        ctx.gpr[1] = 0x437F0000u;
        f1 = psp_mul(scaled, std::bit_cast<float>(0x437F0000u));
    }
    const float value = psp_mul(f1, float_at(rt, self + 0x19Cu));
    const s32 truncated = trunc_w_s(value);
    const u32 shifted = static_cast<u32>(truncated) << 24;
    const bool small = truncated < 0x100;
    const u32 word_c = word(rt, record + 4u);
    ctx.gpr[2] = word_c | (small ? shifted : 0xFF000000u);
    ctx.gpr[3] = small ? 1u : 0u;
    ctx.gpr[4] = shifted;
    ctx.gpr[5] = word_c;
    ctx.gpr[6] = self;
    ctx.fpr[0] = std::bit_cast<float>(static_cast<u32>(truncated));
    ctx.fpr[1] = f1;
    ctx.fpr[2] = f2;
    ctx.fpr[3] = scaled;
    ctx.fpr[4] = 1.0f;
}
// Calls 0x089261BC on a0 with a1 and a3 (a2 = a3). When it returns nonzero, the string at a1 + 0x5C8 is released through
// 0x08918298 and the rest is a tail call to 0x089281E4 with the word at a0 + 0x1E0. Otherwise the 0x1D0 bytes after the
// first 0x10 of the table the object's +0x1FB4 word points to are copied to a0 + 0x10, and the byte at +0x1FC5 of that
// object goes to 0 when it was 1.
void func_08920470(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[6] = ctx.gpr[7];
        call_here(rt, ctx, 0x089261BCu);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = word(rt, argument + 0x5C8u);
            ctx.gpr[5] = 0u;
            ctx.gpr[6] = 0u;
            ctx.gpr[7] = 0u;
            call_here(rt, ctx, 0x08918298u);
            ctx.gpr[4] = word(rt, self + 0x1E0u);
            ctx.gpr[5] = 0u;
            tail = true;
        } else {
            const u32 record = word(rt, self + 0x1E0u);
            const u32 table = word(rt, record + 0x1FB4u);
            const u32 end = table + 0x1E0u;
            u32 from = table + 0x10u;
            u32 to = self + 0x10u;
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
            const u32 flag = load8(record + 0x1FC5u);
            if (flag == 1u) store8(record + 0x1FC5u, 0u);
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = flag;
            ctx.gpr[4] = record;
            ctx.gpr[5] = w3;
            ctx.gpr[6] = from;
            ctx.gpr[7] = to;
            ctx.gpr[8] = end;
        }
    }
    if (tail) jump(ctx, 0x089281E4u);
}
// Searches the nine words of the pointer table at 0x08CDDE0C: for each entry e (index i), 0x08B35FD8 is called with
// 0x08CA1F38 and e (a zero result makes i the candidate), then with a1 and e; the first i whose second call returns zero
// is stored at a0 + 8. When none matches, a0 + 8 gets the last candidate, or 0 when there was none. v0 is -1 on that
// last path.
void func_08936944(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = G[4];
    const u32 key = G[5];
    const u32 table = 0x08CDDE0Cu;
    u32 candidate = 0xFFFFFFFFu;
    for (u32 index = 0u;; ++index) {
        const u32 entry = word(rt, table + index * 4u);
        G[4] = 0x08CA1F38u;
        G[5] = entry;
        call_here(rt, ctx, 0x08B35FD8u);
        if (G[2] == 0u) candidate = index;
        G[4] = key;
        G[5] = entry;
        call_here(rt, ctx, 0x08B35FD8u);
        if (G[2] == 0u) {
            put(rt, self + 8u, index);
            break;
        }
        if (index + 1u == 9u) {
            G[2] = 0xFFFFFFFFu;
            put(rt, self + 8u, candidate == 0xFFFFFFFFu ? 0u : candidate);
            break;
        }
    }
}
// Returns the clamped ratio of the record at word(a0 + 8): f12 + 0.13 (0x3E0E38E4) against the record's float at +0x6C4
// (negated when its byte at +0x5F8 is zero). The other terms are the floats at +0x57C and +0x580, the table entry at
// word(a0 + 0xC) + (byte << 2) + 0x2F0, and the float at +0x6AC. When the sum of the first two is not above zero the result
// is 1.0; otherwise the quotient (+0x6AC + f3 * entry) / (sum * entry) plus the ratio is clamped to [0, 1]. f12 becomes the ratio
// minus the input value f12.
void func_0894F514(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = word(rt, self + 8u);
    const u32 base = word(rt, self + 0xCu);
    const u32 flag = load8(record + 0x5F8u);
    const float zero = 0.0f;
    const float one = 1.0f;
    const u32 index = (flag << 2) + base;
    float f12 = ctx.fpr[12] + std::bit_cast<float>(0x3E0E38E4u);
    float f2 = float_at(rt, record + 0x6C4u);
    if (flag == 0u) f2 = -f2;
    const float f3 = float_at(rt, record + 0x580u);
    const float f0 = float_at(rt, record + 0x57Cu);
    const float f4 = f0 + f3;
    f12 = f2 - f12;
    float f1 = one;
    if (!(f4 <= zero)) {
        const float entry = float_at(rt, index + 0x2F0u);
        const float g0 = float_at(rt, record + 0x6ACu);
        const float c = std::bit_cast<float>(0xBFB1C71Du);
        const float scaled = psp_mul(f3, entry);
        const float denominator = psp_mul(f4, entry);
        f2 = f12 / c;
        const float quotient = (g0 + scaled) / denominator;
        f1 = quotient + f2;
        if (one < f1) {
            f1 = one;
        } else if (f1 < zero) {
            f1 = zero;
        }
        ctx.gpr[1] = 0xBFB1C71Du;
        ctx.fpr[3] = scaled;
        ctx.fpr[1] = f1;
        ctx.fpr[0] = f1;
        ctx.gpr[2] = index;
    } else {
        ctx.gpr[1] = 0x3F800000u;
        ctx.fpr[3] = f3;
        ctx.fpr[1] = one;
        ctx.fpr[0] = one;
        ctx.gpr[2] = index;
    }
    ctx.gpr[3] = base;
    ctx.gpr[5] = flag;
    ctx.gpr[6] = record;
    ctx.fpr[2] = f2;
    ctx.fpr[4] = f4;
    ctx.fpr[5] = zero;
    ctx.fpr[6] = one;
    ctx.fpr[12] = f12;
}
void func_089724D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0xE0u, 13u); }
void func_089727C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const HeldValues held(ctx, {0x08D74FD0u, 0u, self});
    read_stream(rt, ctx, frame, kByteSlots, 0x08CCD9C0u);
    ctx.gpr[17] = word(rt, frame.at(8u)) - 0xCu;
    const u32 value = load8(frame.at(1u));
    call_set(rt, ctx, 0x0896A7B0u, {self, value ^ 1u});
}
// Releases the string at a1 through its virtual +8 (the byte it writes lands in the frame), then the shared-empty check
// and 0x08B60804 / 0x08B8542C as the other string routines do, and sets bit 18 of the word at self + 0xE0 to that byte's
// lowest bit.
void func_089729F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = G[4];
    const u32 source = G[5];
    const u32 empty = 0x08D74FD0u;
    const u32 flag = frame.at(1u);
    put(rt, frame.at(8u), empty + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), flag);
    put(rt, frame.at(4u), 0x08CCD9C0u);
    G[4] = source;
    G[6] = word(rt, source);
    G[2] = word(rt, G[6] + 8u);
    G[5] = frame.at(4u);
    call_here(rt, ctx, G[2]);
    const u32 slot = word(rt, frame.at(8u));
    const u32 block = slot - 0xCu;
    put(rt, frame.at(4u), 0x08CCD990u);
    G[4] = slot - 4u;
    G[5] = 0xFFFFFFFFu;
    if (block != empty) {
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(G[2]) <= 0) {
            G[4] = block;
            G[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    G[2] = word(rt, self + 0xE0u);
    G[3] = load8(flag);
    G[2] = (G[2] & 0xFFFBFFFFu) | ((G[3] & 1u) << 18);
    put(rt, self + 0xE0u, G[2]);
}
// Releases the string at a1 through its virtual +8 (the byte it writes lands in the frame), then the shared-empty check
// and 0x08B60804 / 0x08B8542C as the other string routines do, and sets bit 19 of the word at self + 0xE0 to that byte's
// lowest bit.
void func_089739EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = G[4];
    const u32 source = G[5];
    const u32 empty = 0x08D74FD0u;
    const u32 flag = frame.at(1u);
    put(rt, frame.at(8u), empty + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), flag);
    put(rt, frame.at(4u), 0x08CCD9C0u);
    G[4] = source;
    G[6] = word(rt, source);
    G[2] = word(rt, G[6] + 8u);
    G[5] = frame.at(4u);
    call_here(rt, ctx, G[2]);
    const u32 slot = word(rt, frame.at(8u));
    const u32 block = slot - 0xCu;
    put(rt, frame.at(4u), 0x08CCD990u);
    G[4] = slot - 4u;
    G[5] = 0xFFFFFFFFu;
    if (block != empty) {
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(G[2]) <= 0) {
            G[4] = block;
            G[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    G[2] = word(rt, self + 0xE0u);
    G[3] = load8(flag);
    G[2] = (G[2] & 0xFFF7FFFFu) | ((G[3] & 1u) << 19);
    put(rt, self + 0xE0u, G[2]);
}
// Clears the flag byte at self + 0x205 and sets the float at self + 0x238 from the mode word at 0x08D69524: 6.0 for mode 10,
// 7.0 for mode 0, 5.0 for modes 11 and 12, 11.25 otherwise (negative modes too). Then the float at self + 0x238 becomes that
// value times half the float at self + 0x200, the word at self + 0x234 is cleared, and the byte at self + 0x206 is 20 when the
// word at self + 0x1EC is 3, else 0.
void func_0897E2E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store8(G[4] + 0x205u, 0u); G[2] = 0x08D70000u; G[3] = 0xAu; G[5] = word(rt, 0x08D69524u); if (G[5] == G[3]) { G[2] = static_cast<std::int32_t>(G[5]) < 0xB ? 1u : 0u; G[1] = 0x40C00000u; } else { G[2] = static_cast<std::int32_t>(G[5]) < 0xB ? 1u : 0u; const bool lo = G[2] != 0u; G[2] = static_cast<std::int32_t>(G[5]) < 0xD ? 1u : 0u; if (lo) G[1] = G[5] == 0u ? 0x40E00000u : 0x41340000u; else G[1] = G[2] != 0u ? 0x40A00000u : 0x41340000u; } ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[4] + 0x238u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[4] + 0x200u); G[1] = 0x3F000000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[2] = float_at(rt, G[4] + 0x238u); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[0]); G[3] = word(rt, G[4] + 0x1ECu); G[2] = 3u; put(rt, G[4] + 0x234u, 0u); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[1]); put_float(rt, G[4] + 0x238u, ctx.fpr[2]); if (G[3] == G[2]) { G[2] = 0x14u; store8(G[4] + 0x206u, G[2]); } else store8(G[4] + 0x206u, 0u); }
// Initialises the sub-record at a0 + 0xF0 (its word at +0xAC cleared, its byte at +0xC4 set to 1). First, when the word at
// a0 + 0x1E0 is null, 0x08A5BB7C runs with 0x08CA39B4; then 0x08B85EB8 fills a temporary in the frame from a1 and the
// flag byte, and 0x089CC2C4 runs on that temporary with the word at +0x1E0 as object. The temporary's string is released
// through 0x08B60804 / 0x08B8542C unless it is the shared empty representation.
void func_0898A0CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = G[4];
    const u32 sub = self + 0xF0u;
    const u32 source = G[5];
    const u32 temp = frame.at(4u);
    put(rt, sub + 0xACu, 0u);
    const u32 owner = word(rt, self + 0x1E0u);
    if (owner == 0u) {
        G[4] = 0x08CA39B4u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    G[5] = source;
    G[6] = frame.at(1u);
    G[4] = temp;
    call_here(rt, ctx, 0x08B85EB8u);
    G[4] = owner;
    G[5] = temp;
    call_here(rt, ctx, 0x089CC2C4u);
    const u32 record = word(rt, temp);
    const u32 block = record - 0xCu;
    G[2] = 0x08D74FD0u;
    G[5] = 0xFFFFFFFFu;
    G[4] = record - 4u;
    if (block != G[2]) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = block;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    G[2] = 1u;
    store8(sub + 0xC4u, G[2]);
}
// Calls the virtual +8 of the string at a1 with the frame's record at +8 (the callee writes a flag byte at frame + 4), then
// releases that record through 0x08B60804 / 0x08B8542C unless it is the shared empty representation, and finally calls
// 0x0899D5C0 on a0 with 1 when the flag is zero, 0 otherwise.
void func_089A0610(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = G[4];
    const u32 source = G[5];
    const u32 empty = 0x08D74FD0u;
    const u32 flag = frame.at(4u);
    put(rt, frame.at(0xCu), empty + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), flag);
    put(rt, frame.at(8u), 0x08CCD978u);
    G[4] = source;
    G[6] = word(rt, source);
    G[2] = word(rt, G[6] + 8u);
    G[5] = frame.at(8u);
    call_here(rt, ctx, G[2]);
    const u32 slot = word(rt, frame.at(0xCu));
    const u32 block = slot - 0xCu;
    put(rt, frame.at(8u), 0x08CCD990u);
    G[4] = slot - 4u;
    G[5] = 0xFFFFFFFFu;
    if (block != empty) {
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(G[2]) <= 0) {
            G[4] = block;
            G[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    G[4] = self;
    G[5] = word(rt, flag) < 1u ? 1u : 0u;
    call_here(rt, ctx, 0x0899D5C0u);
}
void func_089A6160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x138u, 7u); }
// Bit 7 of the word at self + 0x138 takes the low bit of the byte that the stream a1 yields (flag setter of the stream reader).
// Fills the object a2 from self (a0): the list a1 is attached to the object's table at +0x48 and, when a1 is set, two
// helpers run on the object; then the list a3 goes through 0x089B8C6C and the object's virtual +0x190 gets the object.
// Ends in a tail call to 0x08A5B970 with a0 = the object.
void func_089B8DA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = G[6]; G[16] = G[6]; G[19] = G[7]; G[17] = G[5]; call_here(rt, ctx, 0x08A5BA28u); G[6] = G[16]; G[2] = word(rt, G[16] + 0x48u); G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x089B8BB4u); G[4] = G[16]; G[5] = G[18]; if (G[17] != 0u) { call_here(rt, ctx, 0x089BA6CCu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089BAA60u); G[4] = G[16]; G[5] = 0u; call_here(rt, ctx, 0x089BA6CCu); } G[6] = G[19]; G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x089B8C6Cu); G[4] = word(rt, G[18] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x190u); G[5] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08A5B970u); }
// Empties the ring at self + 0x4C: each node's item goes to 0x089F0AFC (an empty item first reports through 0x08A5BB7C)
// and the node is released through 0x08B5F100. The ring head is then reset and 0x08C01C34 runs on the list at self + 0x48.
// Ends in a tail call to 0x08B3457C with a0 = 0x08CF4E98.
void func_089C946C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = 0x08CF0000u; G[16] = G[4]; G[4] = 0x08CF4E98u; G[19] = G[16] + 0x48u; G[18] = G[16] + 0x4Cu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[19] + 0xCu); G[16] = G[4]; if (G[4] != G[18]) { G[20] = 0x08CA0000u; do { G[17] = word(rt, G[4] + 0x14u); G[4] = 0x08CA638Cu; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; call_here(rt, ctx, 0x089F0AFCu); G[4] = G[16]; call_here(rt, ctx, 0x08B5F100u); G[16] = G[2]; G[4] = G[2]; } while (G[18] != G[2]); } G[5] = word(rt, G[19] + 8u); G[4] = G[19]; call_here(rt, ctx, 0x08C01C34u); put(rt, G[19] + 0x10u, G[18]); G[4] = 0x08CF4E98u; put(rt, G[19] + 0x14u, 0u); put(rt, G[19] + 0xCu, G[18]); put(rt, G[19] + 8u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; jump(ctx, 0x08B3457Cu); }
// Walks the list at self + 0xF4 through 0x08968A38. Each node without flag 0x1000 is measured by 0x0896A35C, and the two float
// values a1 and a2 keep the larger of their current value and the measured ones. Returns the number of nodes measured.
void func_08A01014(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 out_a = ctx.gpr[5];
    const u32 out_b = ctx.gpr[6];
    u32 count = 0u;
    u32 node = word(rt, self + 0xF4u);
    while (node != 0u) {
        const u32 flags = word(rt, node + 0xE0u);
        if ((flags & 0x1000u) == 0u) {
            count += 1u;
            ctx.gpr[4] = node;
            ctx.gpr[5] = 0u;
            ctx.gpr[6] = 0u;
            ctx.gpr[7] = frame.at(0u);
            ctx.gpr[8] = frame.at(4u);
            call_here(rt, ctx, 0x0896A35Cu);
            const float current_a = float_at(rt, out_a);
            const float measured_a = float_at(rt, frame.at(0u));
            const float measured_b = float_at(rt, frame.at(4u));
            put_float(rt, out_a, current_a < measured_a ? measured_a : current_a);
            const float current_b = float_at(rt, out_b);
            put_float(rt, out_b, current_b < measured_b ? measured_b : current_b);
        }
        ctx.gpr[4] = node;
        call_here(rt, ctx, 0x08968A38u);
        node = ctx.gpr[2];
    }
    ctx.gpr[2] = count;
}
// Bits 6-7 of the word at self + 0x1A0 take the low two bits of the word that the stream a1 yields (tag 0x08CCD978).
void func_08A0AA60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr StreamSlots kWordSlots{4u, 8u, 0xCu};
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kWordSlots, 0x08CCD978u);
    const u32 value = word(rt, frame.at(4u));
    ctx.gpr[3] = value;
    ctx.gpr[2] = (word(rt, self + 0x1A0u) & 0xFFFFFF3Fu) | ((value & 3u) << 6);
    put(rt, self + 0x1A0u, ctx.gpr[2]);
}
// Bit 16 of the word at self + 0x60 takes the low bit of the byte that the stream a1 yields.
void func_08A10F4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x60u, 16u); }
// Bit 17 of the word at self + 0x60 takes the low bit of the byte that the stream a1 yields.
void func_08A110C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x60u, 17u); }
// Looks up the string table entry selected by the word at 0x08D6950C, runs it through 0x08B85EB8 and 0x08A6D2D4 on the
// temporaries, copies the temporary into self through 0x08A5BAD8 when they differ, then releases the temporary string.
void func_08A26124(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 text = frame.at(4u);
    const u32 other = frame.at(8u);
    ctx.gpr[6] = frame.at(1u);
    const u32 table_index = word(rt, 0x08D6950Cu);
    ctx.gpr[4] = text;
    ctx.gpr[5] = word(rt, 0x08CDEBF8u + (table_index << 2));
    call_here(rt, ctx, 0x08B85EB8u);
    ctx.gpr[4] = other;
    ctx.gpr[5] = text;
    call_here(rt, ctx, 0x08A6D2D4u);
    if (self != other) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = word(rt, other);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = other;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = 0x08D74FD0u;
    release_text(rt, ctx, frame, word(rt, text));
}
// Calls 0x08A5BBD4 with the entry arguments. When it returns nonzero, 0x08A5CD48 runs on the temporary with the arguments
// shifted one register (self, then the entry a1..t0), 0x08B097A4 takes the temporary's string, and the string is released.
void func_08A5CEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];
    const u32 arg4 = ctx.gpr[8];
    call_here(rt, ctx, 0x08A5BBD4u);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = frame.at(4u);
        ctx.gpr[5] = self;
        ctx.gpr[6] = arg1;
        ctx.gpr[7] = arg2;
        ctx.gpr[8] = arg3;
        ctx.gpr[9] = arg4;
        call_here(rt, ctx, 0x08A5CD48u);
        ctx.gpr[4] = word(rt, frame.at(4u));
        ctx.gpr[5] = 1u;
        call_here(rt, ctx, 0x08B097A4u);
        ctx.gpr[2] = 0x08D74FD0u;
        release_text(rt, ctx, frame, word(rt, frame.at(4u)));
    }
}
// Remainder of the word at self + 0x14 divided by the value of the second getter (+0x4C of the objects behind a3): the
// remainder goes to 0x08A5FA8C through a1, the result is stored through the target a1 and the temporary is released.
void func_08A5FF2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB00F8u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB00F8u; G[17] = word(rt, G[18] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] == 0u) { ctx.lo = 0xFFFFFFFFu; ctx.hi = G[17]; } else { ctx.lo = G[17] / G[2]; ctx.hi = G[17] % G[2]; } G[4] = frame.at(0u); G[5] = ctx.hi; call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Initialises the object self: vtable 0x08CCB980, zeroed fields, 0x08A5CB28 for +0x20, the sub-object at +0x24, the tables at
// +0x4C and +0x54, and the byte at +0x58 from 0x08CFF20C. Ends in a tail call to 0x08C22DDC with a0 = self + 0x24 and a1 = 0xA.
void func_08A629FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 sub = self + 0x24u;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08A76ACCu);
        put(rt, self, 0x08CCB980u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x18u, 0u);
        put(rt, self + 0x1Cu, 0u);
        call_here(rt, ctx, 0x08A5CB28u);
        put(rt, self + 0x20u, ctx.gpr[2]);
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = 1u;
        put(rt, sub + 4u, 0u);
        ctx.gpr[4] = 0u;
        put(rt, sub + 8u, 0u);
        put(rt, sub, 0u);
        put(rt, self + 0x30u, 0u);
        put(rt, self + 0x34u, 0u);
        put(rt, self + 0x38u, 0u);
        call_here(rt, ctx, 0x08A72818u);
        put(rt, self + 0x3Cu, ctx.gpr[2]);
        put(rt, self + 0x40u, 0u);
        put(rt, self + 0x44u, 0u);
        put(rt, self + 0x48u, 0u);
        ctx.gpr[4] = self + 0x4Cu;
        call_here(rt, ctx, 0x08A76AA0u);
        put(rt, self + 0x50u, 0u);
        ctx.gpr[4] = self + 0x54u;
        ctx.gpr[5] = 0x08CF6ED8u;
        call_here(rt, ctx, 0x08A5BAB8u);
        ctx.gpr[2] = 0x08D00000u;
        ctx.gpr[3] = load8(0x08CFF20Cu);
        ctx.gpr[4] = sub;
        ctx.gpr[5] = 0xAu;
        store8(self + 0x58u, ctx.gpr[3]);
    }
    jump(ctx, 0x08C22DDCu);
}
// Remainder of the signed halfword at self + 0x14 divided by the value of the second getter (+0x38 of the objects behind
// a3): the remainder goes to 0x08A85B1C, the result is stored through the target a1, and the temporary is released.
void func_08A737EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB0BA8u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB0BA8u; G[17] = sext(load16(G[18] + 0x14u), 16); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); { const std::int32_t dividend = static_cast<std::int32_t>(G[17]); const std::int32_t divisor = static_cast<std::int32_t>(G[2]); if (divisor == 0) { ctx.lo = dividend >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = static_cast<std::uint32_t>(dividend); } else if (dividend == static_cast<std::int32_t>(0x80000000u) && divisor == -1) { ctx.lo = 0x80000000u; ctx.hi = 0u; } else { ctx.lo = static_cast<std::uint32_t>(dividend / divisor); ctx.hi = static_cast<std::uint32_t>(dividend % divisor); } } G[4] = frame.at(0u); G[5] = ctx.hi; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Appends a 0x24-byte record to the list at self + 0x44 (end pointer at +4, capacity at +8): the record's key byte is a1,
// its fields come from the object at self + 0x50. When the list is full it grows through 0x08C2ABE4. self + 0x50 gets the
// record's last value.
void func_08A8E0E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5] & 0xFFu;
    ctx.gpr[4] = 0x24u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 record = ctx.gpr[2];
    const u32 source = word(rt, self + 0x50u);
    const u32 list = self + 0x44u;
    store8(record + 0x20u, key);
    store8(record + 0x21u, 0u);
    put(rt, record + 0x1Cu, word(rt, source + 0x1Cu));
    put(rt, record + 0x10u, record + 4u);
    put(rt, record + 0x18u, word(rt, source + 0x18u));
    put(rt, record + 0x14u, 0u);
    put(rt, record + 4u, 0u);
    put(rt, record + 8u, 0u);
    put(rt, record + 0xCu, record + 4u);
    put(rt, frame.at(0u), record);
    u32 end = word(rt, list + 4u);
    const u32 capacity = word(rt, list + 8u);
    if (end == capacity) {
        ctx.gpr[4] = list;
        ctx.gpr[5] = end;
        ctx.gpr[6] = frame.at(0u);
        ctx.gpr[7] = record + 4u;
        ctx.gpr[8] = record;
        call_here(rt, ctx, 0x08C2ABE4u);
        end = word(rt, list + 4u);
    } else {
        if (end != 0u) put(rt, end, record);
        end += 4u;
        put(rt, list + 4u, end);
    }
    ctx.gpr[2] = word(rt, end - 4u);
    put(rt, self + 0x50u, ctx.gpr[2]);
}
// Appends the value a1 to the vector at object + 0x1C (object = the pointer at self + 0x30, or the one 0x08A5BB7C reports)
// and returns the element count of the object's range (end - begin, divided by 4).
void func_08A907CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    put(rt, frame.at(0u), ctx.gpr[5]);
    u32 object = word(rt, self + 0x30u);
    const u32 probe = object;
    if (object == 0u) {
        ctx.gpr[4] = 0x08CB1E08u;
        call_here(rt, ctx, 0x08A5BB7Cu);
        object = word(rt, self + 0x30u);
    }
    const u32 begin = word(rt, probe + 0x1Cu);
    const u32 range_end = word(rt, probe + 0x20u);
    const u32 count = static_cast<u32>(static_cast<s32>(range_end - begin) >> 2);
    if (object == 0u) {
        ctx.gpr[4] = 0x08CB1E08u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 vec = object + 0x1Cu;
    const u32 storage_end = word(rt, vec + 4u);
    const u32 capacity = word(rt, vec + 8u);
    ctx.gpr[4] = vec;
    ctx.gpr[5] = storage_end;
    ctx.gpr[6] = frame.at(0u);
    if (storage_end == capacity) {
        call_here(rt, ctx, 0x08C2C09Cu);
    } else {
        if (storage_end != 0u) put(rt, storage_end, word(rt, frame.at(0u)));
        put(rt, vec + 4u, storage_end + 4u);
    }
    ctx.gpr[2] = count;
}
// Remainder of the signed byte at self + 0x14 divided by the value of the second getter (+0x34 of the objects behind a3):
// the remainder goes to 0x08A85B1C, the result is stored through the target a1, and the temporary is released.
void func_08A96560(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB21E8u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB21E8u; G[17] = sext(load8(G[18] + 0x14u), 8); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); { const std::int32_t dividend = static_cast<std::int32_t>(G[17]); const std::int32_t divisor = static_cast<std::int32_t>(G[2]); if (divisor == 0) { ctx.lo = dividend >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = static_cast<std::uint32_t>(dividend); } else if (dividend == static_cast<std::int32_t>(0x80000000u) && divisor == -1) { ctx.lo = 0x80000000u; ctx.hi = 0u; } else { ctx.lo = static_cast<std::uint32_t>(dividend / divisor); ctx.hi = static_cast<std::uint32_t>(dividend % divisor); } } G[4] = frame.at(0u); G[5] = ctx.hi; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Resets the ring at self + 0x4C through 0x08B344E0, then pushes a temporary built from the value a1 (0x08A6D2D4) onto the
// node list at self + 0x74 (node = list + 0x14), releasing the temporary. Returns the value of 0x08B3457C on the ring.
void func_08A9C650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 ring = self + 0x4Cu;
    const u32 value = ctx.gpr[5];
    ctx.gpr[4] = ring;
    call_here(rt, ctx, 0x08B344E0u);
    ctx.gpr[4] = 0x08CB25E0u;
    const u32 list = word(rt, self + 0x74u);
    const u32 node = list + 0x14u;
    if (list == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[5] = value;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A6D2D4u);
    const u32 end = word(rt, node + 4u);
    const u32 capacity = word(rt, node + 8u);
    ctx.gpr[4] = node;
    ctx.gpr[5] = end;
    ctx.gpr[6] = frame.at(0u);
    if (end == capacity) {
        call_here(rt, ctx, 0x08B8A03Cu);
    } else {
        ctx.gpr[4] = end;
        ctx.gpr[5] = frame.at(0u);
        u32 next = end;
        if (end != 0u) {
            call_here(rt, ctx, 0x08A76ABCu);
            next = word(rt, node + 4u);
        }
        put(rt, node + 4u, next + 4u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = ring;
    call_here(rt, ctx, 0x08B3457Cu);
}
// Remainder of the halfword (unsigned) at self + 0x14 divided by the second getter's value (+0x48 of the objects behind a3):
// the remainder goes to 0x08A85B1C, the result is stored through the target a1, and the temporary is released.
void func_08AB06CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB3A78u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB3A78u; G[17] = load16(G[18] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] == 0u) { ctx.lo = 0xFFFFFFFFu; ctx.hi = G[17]; } else { ctx.lo = G[17] / G[2]; ctx.hi = G[17] % G[2]; } G[4] = frame.at(0u); G[5] = ctx.hi; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Remainder of the byte (unsigned) at self + 0x14 divided by the second getter's value (+0x44 of the objects behind a3):
// the remainder goes to 0x08A85B1C, the result is stored through the target a1, and the temporary is released.
void func_08AB1E50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB3AF0u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB3AF0u; G[17] = load8(G[18] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] == 0u) { ctx.lo = 0xFFFFFFFFu; ctx.hi = G[17]; } else { ctx.lo = G[17] / G[2]; ctx.hi = G[17] % G[2]; } G[4] = frame.at(0u); G[5] = ctx.hi; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Writes the object a1's fields: when a1 is set, 0x08B344E0 runs on a1 + 8, the byte at +0x25B4 (inverted) goes to a2,
// the word at +0x25E4 converted to float and scaled goes to a3, and a0 = 0 goes to t0. Then a tail call to 0x08B3457C;
// a1 = 0 tail-calls 0x08AB9ED0 with the entry arguments.
void func_08AC4794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; std::uint32_t tail = 0x08AB9ED0u; { GuestFrame frame(ctx, 0x20u); G[20] = G[8]; G[19] = G[7]; G[18] = G[6]; G[17] = G[5] + 8u; G[16] = G[5]; if (G[5] != 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; if (G[18] != 0u) { G[2] = load8(G[16] + 0x25B4u) ^ 1u; store8(G[18], G[2]); } if (G[19] != 0u) { ctx.fpr[0] = float_at(rt, G[16] + 0x25E4u); G[1] = 0x37BE37C6u; ctx.fpr[2] = std::bit_cast<float>(G[1]); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[2]); put_float(rt, G[19], ctx.fpr[1]); } if (G[20] != 0u) put(rt, G[20], 0u); tail = 0x08B3457Cu; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, tail); }
// Looks up the record that 0x08ADDCD4 finds (key 0x08C9121C). When it exists, the record's byte (signed), halfword (signed),
// word, word and byte (unsigned) go to the pointers a1..t1 that are set; returns 1 when found, else 0.
void func_08AE0BAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out_byte = ctx.gpr[5];
    const u32 out_half = ctx.gpr[6];
    const u32 out_word = ctx.gpr[7];
    const u32 out_word2 = ctx.gpr[8];
    const u32 out_byte2 = ctx.gpr[9];
    ctx.gpr[5] = 0x08C9121Cu;
    call_here(rt, ctx, 0x08ADDCD4u);
    const u32 record = ctx.gpr[2];
    ctx.gpr[3] = record;
    ctx.gpr[2] = 0u;
    if (record != 0u) {
        if (out_byte != 0u) put(rt, out_byte, sext(load8(record + 0x10u), 8));
        if (out_half != 0u) put(rt, out_half, sext(load16(record + 0x12u), 16));
        if (out_word != 0u) put(rt, out_word, word(rt, record + 0x14u));
        if (out_word2 != 0u) put(rt, out_word2, word(rt, record + 0x18u));
        if (out_byte2 != 0u) put(rt, out_byte2, load8(record + 0x11u));
        ctx.gpr[2] = 1u;
    }
}
void func_08AFA4B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    const u32 t0 = G[8];
    const u32 object = G[9];
    const u32 t2 = G[10];
    const u32 t3 = G[11];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 stack0 = word(rt, frame.at(0x30u));
        const u32 stack1 = word(rt, frame.at(0x34u));
        G[3] = word(rt, object);
        G[2] = word(rt, G[3] + 0x40u);
        G[4] = object;
        G[5] = 0u;
        G[6] = a2;
        G[7] = a3;
        G[8] = t0;
        G[9] = object;
        G[10] = t2;
        G[11] = t3;
        call_here(rt, ctx, G[2]);
        G[9] = G[2];
        put(rt, frame.at(0x30u), stack0);
        put(rt, frame.at(0x34u), stack1);
        G[4] = self + 0x2Cu;
        G[5] = a1;
        G[6] = a2;
        G[7] = a3;
        G[8] = t0;
        G[10] = t2;
        G[11] = t3;
    }
    jump(ctx, 0x08B52B00u);
}
void func_08B05444(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x70u);
        const bool flagged = (load16(self + 0xE2u) & 4u) != 0u;
        ctx.fpr[12] = flagged ? 0.0f : 1.0f;
        ctx.fpr[13] = flagged ? 1.0f : 0.0f;
        ctx.fpr[14] = 0.0f;
        ctx.fpr[15] = 1.0f;
        call_here(rt, ctx, 0x08B5A838u);
        call_here(rt, ctx, 0x08B569A0u);
        G[4] = self;
        G[5] = self + 0x20u;
        call_here(rt, ctx, 0x08C45F08u);
        const u32 first = G[2];
        const u32 second = G[3];
        G[5] = first;
        G[6] = second;
        G[4] = frame.at(8u);
        put(rt, frame.at(0x50u), first);
        put(rt, frame.at(0x54u), second);
        put(rt, frame.at(0u), first);
        put(rt, frame.at(4u), second);
        call_here(rt, ctx, 0x08C46184u);
        G[4] = frame.at(8u);
        call_here(rt, ctx, 0x08B566BCu);
        G[4] = word(rt, self + 0xD8u);
        call_here(rt, ctx, 0x08B053E8u);
        call_here(rt, ctx, 0x08B56940u);
    }
}
// Virtual call on the object in t1 (vtable +0x40) with a1 = 0; the other argument registers and the caller's two stack
// slots stay as they are. Its result becomes t1, and the function tail-calls 0x08B52B00 with self + 0x2C as a0.
// Builds the float pair from the flag at self + 0xE2 (bit 2 set: (0, 1, 0, 1), clear: (1, 0, 0, 1)) for 0x08B5A838,
// then calls 0x08B569A0, 0x08C45F08 (the pair it returns goes to a 0x08 record), 0x08C46184, 0x08B566BC, 0x08B053E8 on
// self + 0xD8 and 0x08B56940.
// Finds the first node of the list at self + 0x58 whose key range does not come before a1's (the keys are the words at
// +0xF0 and +0xF4), stores 2 at a1 + 0xA4 and calls 0x08B34888, 0x08B1FC10 and 0x08B34B24 on it; tail-calls 0x08B28C74
// with self + 0x64 as a0.
void func_08B10A7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[4]; G[19] = G[4] + 0x58u; G[18] = G[5]; G[17] = word(rt, G[19] + 4u); G[5] = word(rt, G[5] + 0xF0u); G[6] = word(rt, G[18] + 0xF4u); while (G[17] != 0u) { G[3] = word(rt, G[17]); G[4] = word(rt, G[3] + 0xF0u); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[4]) ? 1u : 0u; G[3] = word(rt, G[3] + 0xF4u); if (G[2] != 0u) break; G[2] = static_cast<std::int32_t>(G[4]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; G[3] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; if (G[2] == 0u && G[3] != 0u) break; G[17] = word(rt, G[17] + 8u); } G[16] = G[18] + 4u; G[4] = G[16]; call_here(rt, ctx, 0x08B34888u); G[2] = 2u; put(rt, G[18] + 0xA4u, G[2]); G[5] = G[17]; G[6] = G[18] + 0x3Cu; G[4] = G[19]; call_here(rt, ctx, 0x08B1FC10u); G[4] = G[16]; call_here(rt, ctx, 0x08B34B24u); G[4] = G[20] + 0x64u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08B28C74u); }
// Looks up the slot of the object at self + 0x1E0 (0x08B344E0, 0x08B2DDF4). With 0xB0000 set in the result the record
// at self + 0x258..0x260 is reset to -1; otherwise 0x08B3412C gives the slot, and when it differs from the stored one the
// record is rewritten through 0x08B11E3C and 0x08B144F0. Calls 0x08B3457C and returns the slot.
void func_08B14724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 object = self + 0x1E0u;
    {
        GuestFrame frame(ctx, 0x10u);
        G[4] = object;
        call_here(rt, ctx, 0x08B344E0u);
        u32 slot = 0xFFFFFFFFu;
        G[4] = object;
        call_here(rt, ctx, 0x08B2DDF4u);
        if ((G[2] & 0xB0000u) != 0u) {
            put(rt, self + 0x260u, 0xFFFFFFFFu);
            store8(self + 0x258u, 0u);
            put(rt, self + 0x25Cu, 0xFFFFFFFFu);
        } else {
            G[4] = object;
            call_here(rt, ctx, 0x08B3412Cu);
            slot = G[2];
            if (slot != word(rt, self + 0x25Cu)) {
                put(rt, self + 0x260u, 0xFFFFFFFFu);
                put(rt, self + 0x25Cu, slot);
                store8(self + 0x258u, 0u);
                G[4] = self;
                call_here(rt, ctx, 0x08B11E3Cu);
                if (static_cast<s32>(slot) > 0) {
                    G[4] = self;
                    call_here(rt, ctx, 0x08B144F0u);
                    store8(self + 0x258u, G[2]);
                    if (G[2] != 0u) put(rt, self + 0x260u, slot);
                }
            }
            slot = word(rt, self + 0x260u);
        }
        G[4] = object;
        call_here(rt, ctx, 0x08B3457Cu);
        G[2] = slot;
    }
}
// Allocates a 0x20-byte record (0x08B62344), fills its two words from a1 with a reference count bump on the text
// behind a1 + 4, and hands it to 0x08B1F1C4 (a1 + 0x2C) and 0x08B28C74 (a1). Returns self.
void func_08B1A338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[19] = G[5]; G[18] = G[6]; call_here(rt, ctx, 0x08B1A2ACu); G[4] = G[17]; call_here(rt, ctx, 0x08B1A0B4u); G[4] = 0x20u; call_here(rt, ctx, 0x08B62344u); put(rt, G[2], 0u); G[4] = G[2] + 8u; G[16] = G[2]; put(rt, G[2] + 4u, 0u); call_here(rt, ctx, 0x08B34DA8u); G[2] = word(rt, G[17]); put(rt, G[16] + 0x10u, G[2]); G[2] = word(rt, G[17] + 4u); put(rt, G[16] + 0x14u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[18] + 4u); G[3] = word(rt, G[18]); G[5] = G[16]; put(rt, G[16] + 0x1Cu, G[2]); G[4] = G[19] + 0x2Cu; put(rt, G[16] + 0x18u, G[3]); call_here(rt, ctx, 0x08B1F1C4u); G[4] = G[19]; call_here(rt, ctx, 0x08B28C74u); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Table walk: with a0 = 1 and a1 = -1 it calls 0x08B20D10 on 0x08D68B50 (a1 = 0), then tail-calls it on 0x08D68B60
// (a1 = 1). With a0 = 0 and a1 = -1 it calls the first virtual of the objects at 0x08D68B60 and 0x08D68B50, in that order.
void func_08B212D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; if (G[4] == G[2]) { G[2] = 0xFFFFu; if (G[5] == G[2]) { G[4] = 0x08D68B50u; G[5] = 0u; call_here(rt, ctx, 0x08B20D10u); G[4] = 0x08D68B60u; G[5] = 1u; tail = true; } } else { G[2] = 0xFFFFu; if (G[4] == 0u && G[5] == G[2]) { G[2] = 0x08D68B70u; G[3] = 0x08D70000u; G[16] = G[2]; G[18] = 0x08D68B50u; G[17] = G[2] - 0x10u; G[3] = word(rt, G[17]); for (;;) { G[16] -= 0x10u; G[4] = G[16]; G[2] = word(rt, G[3]); G[17] -= 0x10u; call_here(rt, ctx, G[2]); if (G[16] == G[18]) break; G[3] = word(rt, G[17]); } } } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, 0x08B20D10u); }
// Packs the 6-byte packet at a1 (a word, then bytes at +4 and +5) into a frame record and runs through the self + 0x8F8
// entries with 0x08B2F948. An entry whose link is set and whose word and bytes match the record goes to 0x08B31000
// (a2 = a3 = 0) and the count is re-read.
void func_08B31150(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 source = G[5];
    {
        GuestFrame frame(ctx, 0x20u);
        G[7] = 0u;
        const u32 packed = load8(source) | (load8(source + 1u) << 8) | (load8(source + 2u) << 16) | (load8(source + 3u) << 24);
        const u32 byte4 = load8(source + 4u);
        const u32 byte5 = load8(source + 5u);
        G[2] = packed;
        G[3] = byte4;
        G[4] = byte5;
        u32 count = word(rt, self + 0x8F8u);
        put(rt, frame.at(4u), G[7]);
        put(rt, frame.at(0u), packed);
        store8(frame.at(4u), byte4);
        store8(frame.at(5u), byte5);
        if (static_cast<s32>(count) > 0) {
            u32 index = 0u;
            G[5] = 0u;
            for (;;) {
                G[4] = self;
                call_here(rt, ctx, 0x08B2F948u);
                const u32 record = G[2];
                G[5] = record;
                const u32 link = word(rt, record + 4u);
                index += 1u;
                G[2] = link;
                if (link != 0u) {
                    if (word(rt, record + 8u) == word(rt, frame.at(0u))) {
                        if (word(rt, record + 0xCu) == word(rt, frame.at(4u))) {
                            G[4] = self;
                            G[6] = 0u;
                            G[7] = 0u;
                            G[5] = word(rt, record);
                            call_here(rt, ctx, 0x08B31000u);
                            count = word(rt, self + 0x8F8u);
                        }
                    }
                }
                G[2] = static_cast<s32>(index) < static_cast<s32>(count) ? 1u : 0u;
                if (G[2] == 0u) break;
                G[5] = index;
            }
        }
    }
}
// Reads one character through 0x08B38A14 (-1 at the end). A digit starts a run: the digits go into a 0x40-byte frame
// buffer through 0x08B38938, the buffer is converted by 0x08B77BFC into the word at a1. Then 0x08B388FC runs.
// Returns 1 for any character read, 0 at the end.
void func_08B38A84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 out = G[5];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        call_here(rt, ctx, 0x08B38A14u);
        u32 c = G[2];
        G[4] = 0u;
        if (c != 0xFFFFFFFFu) {
            const u32 buffer = frame.at(0u);
            u32 cursor = buffer;
            if ((c - 0x30u) < 0xAu) {
                for (;;) {
                    store8(cursor, c);
                    G[4] = self;
                    call_here(rt, ctx, 0x08B38938u);
                    c = G[2];
                    cursor += 1u;
                    if (c == 0xFFFFFFFFu || (c - 0x30u) >= 0xAu) break;
                }
                G[4] = buffer;
                store8(cursor, 0u);
                call_here(rt, ctx, 0x08B77BFCu);
                put(rt, out, G[2]);
            }
            G[4] = self;
            call_here(rt, ctx, 0x08B388FCu);
            result = 1u;
        }
    }
    G[2] = result;
}
// Two virtual calls on self around a 0x08B47AB8 / 0x08B47AE8 / 0x08B47ACC trio, with a 0x550-byte frame: the first
// virtual is at vtable +0x3C, the second at +0x64 with the low byte of t1 as a3. Returns the second virtual's result.
void func_08B47D10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    const u32 t0 = G[8];
    const u32 flag = G[9] & 0xFFu;
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x550u);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08B47AB8u);
        G[3] = word(rt, self);
        G[2] = word(rt, G[3] + 0x3Cu);
        G[4] = self;
        call_here(rt, ctx, G[2]);
        G[5] = a2;
        G[6] = a3;
        G[4] = frame.at(0u);
        put(rt, frame.at(8u), G[2]);
        put(rt, frame.at(0xCu), G[3]);
        put(rt, frame.at(0x14u), a1);
        call_here(rt, ctx, 0x08B47AE8u);
        G[6] = t0;
        G[3] = word(rt, self);
        G[7] = flag;
        G[4] = self;
        G[2] = word(rt, G[3] + 0x64u);
        G[5] = frame.at(0u);
        call_here(rt, ctx, G[2]);
        result = G[2];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08B47ACCu);
        G[2] = result;
    }
}
// Looks up a record through 0x08B785BC and, when it is set, through 0x08B784B0; the record gets the sign-extended
// index in its +0xC halfword (with bit 8 when the frame's flag word has bit 3), the a1 halfword at +0xE, and the
// method table words at +0x20..+0x2C. Returns the record, or 0.
void func_08B77F84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    u32 out = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        G[5] = a2;
        G[6] = frame.at(0u);
        G[4] = self;
        call_here(rt, ctx, 0x08B785BCu);
        const u32 index = G[2];
        if (index != 0u) {
            G[4] = self;
            call_here(rt, ctx, 0x08B784B0u);
            const u32 record = G[2];
            if (record != 0u) {
                const u32 flags = sext(index, 16);
                store16(record + 0xCu, flags);
                if ((word(rt, frame.at(0u)) & 8u) != 0u) store16(record + 0xCu, flags | 0x100u);
                put(rt, record + 0x20u, 0x08B7B6F0u);
                put(rt, record + 0x24u, 0x08B7B780u);
                store16(record + 0xEu, a1);
                put(rt, record + 0x28u, 0x08B7B804u);
                put(rt, record + 0x2Cu, 0x08B7B898u);
                put(rt, record + 0x1Cu, record);
            }
            out = record;
        }
    }
    G[2] = out;
}
// Builds a record with 0x08A98220 (from a 0x1C-byte block of 0x08A5BC20), stores the 0x08CB8CE8 method table at its
// head, the a3 and t0 words at +0x14 and +0x18, and passes it through 0x08A69B3C, 0x08A69D68, 0x08A5D414, 0x08A7C5C8
// and 0x08A5B9EC.
void func_08B8782C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 owner = ctx.gpr[4];
    const u32 count = ctx.gpr[7];
    const u32 extra = ctx.gpr[8];
    const u32 scratch = frame.at(8u);
    const u32 slot = frame.at(4u);
    ctx.gpr[4] = scratch;
    call_here(rt, ctx, 0x08A69B3Cu);
    ctx.gpr[4] = 0x1Cu;
    ctx.gpr[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 object = ctx.gpr[2];
    ctx.gpr[4] = object;
    ctx.gpr[5] = scratch;
    call_here(rt, ctx, 0x08A98220u);
    ctx.gpr[2] = 0x08CB8CE8u;
    put(rt, object, ctx.gpr[2]);
    ctx.gpr[4] = scratch;
    put(rt, object + 0x14u, count);
    put(rt, object + 0x18u, extra);
    call_here(rt, ctx, 0x08A69D68u);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = frame.at(0u);
    put(rt, frame.at(0u), object);
    call_here(rt, ctx, 0x08A5D414u);
    ctx.gpr[4] = owner;
    ctx.gpr[5] = slot;
    call_here(rt, ctx, 0x08A7C5C8u);
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Copies `count` (a1) records of 0x40 bytes from the source (a2) to the destination (a0), one per iteration: the word at
// +4, +8 and five floats at +0xC..+0x1C, the vtable word 0x08CCFC90 at +0, then 0x089FA280 on the first and the second
// half (+0x20 and +0x30). A null destination skips the copy and still advances by 0x40.
void func_08BE84CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = G[5];
    const u32 source = G[6];
    {
        GuestFrame frame(ctx, 0x20u);
        if (count != 0u) {
            G[2] = 0x08CD0000u;
            u32 destination = G[4];
            u32 index = 0u;
            do {
                index += 1u;
                G[4] = destination + 0x20u;
                G[5] = source + 0x20u;
                if (destination != 0u) {
                    G[2] = word(rt, source + 4u);
                    G[3] = word(rt, source + 8u);
                    ctx.fpr[0] = float_at(rt, source + 0xCu);
                    ctx.fpr[1] = float_at(rt, source + 0x10u);
                    ctx.fpr[2] = float_at(rt, source + 0x14u);
                    ctx.fpr[3] = float_at(rt, source + 0x18u);
                    ctx.fpr[4] = float_at(rt, source + 0x1Cu);
                    put(rt, destination + 4u, G[2]);
                    put(rt, destination + 8u, G[3]);
                    put_float(rt, destination + 0xCu, ctx.fpr[0]);
                    put_float(rt, destination + 0x10u, ctx.fpr[1]);
                    put_float(rt, destination + 0x14u, ctx.fpr[2]);
                    put_float(rt, destination + 0x18u, ctx.fpr[3]);
                    put_float(rt, destination + 0x1Cu, ctx.fpr[4]);
                    put(rt, destination, 0x08CCFC90u);
                    call_here(rt, ctx, 0x089FA280u);
                    G[4] = destination + 0x30u;
                    G[5] = source + 0x30u;
                    call_here(rt, ctx, 0x089FA280u);
                }
                destination += 0x40u;
            } while (count != index);
        }
    }
}
// Makes the object at a0 take the link state of the object at a1 (0x08C00860, 0x08C27F70, then the +8 and +0xC chains
// are walked). Does nothing when the two are the same object. Returns a0.
void func_08C280A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; if (G[4] != G[5]) { G[5] = word(rt, G[4] + 8u); G[19] = G[4] + 0xCu; G[18] = G[4] + 8u; call_here(rt, ctx, 0x08C00860u); G[6] = G[16] + 4u; put(rt, G[16] + 0xCu, G[6]); G[20] = G[16] + 0x10u; put(rt, G[16] + 8u, 0u); put(rt, G[16] + 0x10u, G[6]); G[5] = word(rt, G[17] + 8u); put(rt, G[16] + 0x14u, 0u); if (G[5] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x08C27F70u); put(rt, G[16] + 8u, G[2]); for (;;) { G[3] = word(rt, G[2] + 8u); if (G[3] == 0u) break; G[2] = G[3]; } put(rt, G[19], G[2]); G[3] = word(rt, G[18]); for (;;) { G[2] = word(rt, G[3] + 0xCu); if (G[2] == 0u) break; G[3] = G[2]; } put(rt, G[20], G[3]); G[2] = word(rt, G[17] + 0x14u); put(rt, G[16] + 0x14u, G[2]); } } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Walks the tree of records from a1 (the child at +0xC is visited first, then the chain at +8): each node's child goes
// through this function again, and the node's pointer at +0x1C is released (0x08B60804, 0x08B8542C when the count is not
// positive) before 0x08A69D68 and 0x08A5BC54 finish it. A node whose pointer is the 0x08D74FD0 empty representation is skipped.
void func_08C2BA70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    u32 node = G[5];
    {
        GuestFrame frame(ctx, 0x30u);
        if (node != 0u) {
            do {
                G[5] = word(rt, node + 0xCu);
                G[4] = self;
                const u32 slot = node + 0x10u;
                call_here(rt, ctx, 0x08C2BA70u);
                const u32 record = word(rt, node + 0x1Cu);
                G[5] = 0xFFFFFFFFu;
                const u32 next = word(rt, node + 8u);
                const u32 representation = record - 0xCu;
                G[4] = record - 4u;
                if (representation != kEmptyRepresentation) {
                    call_here(rt, ctx, 0x08B60804u);
                    G[4] = representation;
                    G[5] = frame.at(0u);
                    if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
                }
                G[4] = slot;
                call_here(rt, ctx, 0x08A69D68u);
                G[4] = node;
                G[5] = 0x24u;
                G[6] = 4u;
                call_here(rt, ctx, 0x08A5BC54u);
                node = next;
            } while (node != 0u);
        }
    }
}
// Calls a pointer-to-member style target: the adjustment word at self + 0x18 (sra 1) offsets the object found through
// a2, and the target is the pointer at self + 0x14 itself, or (low bit set) the vtable entry at that pointer. Returns
// through 0x08A5B9EC with the frame buffer, after 0x08A76ABC has filled the buffer.
void func_08C37F8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[5] = G[8]; G[17] = G[4]; G[4] = frame.at(0u); G[16] = G[6]; call_here(rt, ctx, 0x08A76ABCu); G[5] = word(rt, G[17] + 0x18u); G[16] = word(rt, G[16]); G[6] = word(rt, G[17] + 0x14u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = G[5] & 1u; G[7] = G[6]; G[4] = G[16] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]) + G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[17] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x1Cu); G[2] = word(rt, G[4]) + G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[17] + 0x1Cu); G[4] = G[3] + G[5]; } G[5] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// Fills a 0x24-byte object at self from the descriptor at a1: the words at +0x0C..+0x24 of a1 go to the object's
// fields (each pointer offset by self), then 0x08C771D4 and 0x08C54A7C finish it on the object at self + 0xC.
void func_08C7A064(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5] + 4u; G[16] = G[4]; G[17] = G[16] + 0xCu; G[2] = word(rt, G[5] + 8u); G[12] = word(rt, G[5]); G[6] = word(rt, G[5] + 0x10u); G[7] = word(rt, G[5] + 4u); G[4] = word(rt, G[2] - 0xCu); put(rt, G[16] + 4u, 0u); G[4] = G[16] + G[4]; G[2] = word(rt, G[6] - 0xCu); G[3] = word(rt, G[7] - 0xCu); G[6] = word(rt, G[12] - 0xCu); G[11] = word(rt, G[5] + 0x24u); G[7] = word(rt, G[5] + 0xCu); G[8] = word(rt, G[5] + 0x14u); G[9] = word(rt, G[5] + 0x18u); G[10] = word(rt, G[5] + 0x20u); G[2] += G[16]; G[3] += G[16]; G[6] += G[16]; put(rt, G[4], G[7]); G[4] = G[17]; put(rt, G[2] + 8u, G[8]); put(rt, G[3], G[9]); put(rt, G[16], G[12]); put(rt, G[6], G[10]); put(rt, G[16] + 8u, G[11]); call_here(rt, ctx, 0x08C771D4u); G[2] = word(rt, G[16]); G[5] = G[17]; G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C54A7Cu); } G[16] = s0; G[17] = s1; G[18] = s2; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_212
} // namespace gt::game

#define HOT212(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_212::name, gt::ReturnKind::kind)
HOT212(0x08844828u, func_08844828, Word);
HOT212(0x08879354u, func_08879354, Word);
HOT212(0x0892A1F4u, func_0892A1F4, Word);
HOT212(0x08984A40u, func_08984A40, Word);
HOT212(0x08999370u, func_08999370, Word);
HOT212(0x089A62D8u, func_089A62D8, Word);
HOT212(0x089BE400u, func_089BE400, Word);
HOT212(0x089D3FACu, func_089D3FAC, Word);
HOT212(0x089D41E0u, func_089D41E0, Word);
HOT212(0x08999214u, func_08999214, Word);
HOT212(0x089DF454u, func_089DF454, Word);
HOT212(0x08A5DAB8u, func_08A5DAB8, Word);
// HOT212(0x08C5D020u, func_08C5D020, Word);  // no comparable synthetic case yet
HOT212(0x08845910u, func_08845910, Word);
HOT212(0x08847088u, func_08847088, Word);
HOT212(0x0884DA48u, func_0884DA48, Word);
HOT212(0x08A2D378u, func_08A2D378, Word);
HOT212(0x088795B4u, func_088795B4, Word);
// HOT212(0x0892A2C0u, func_0892A2C0, Word);  // no comparable synthetic case yet
HOT212(0x08984BBCu, func_08984BBC, Word);
HOT212(0x08984DE0u, func_08984DE0, Word);
HOT212(0x089DF5CCu, func_089DF5CC, Word);
HOT212(0x089D3EF0u, func_089D3EF0, Word);
HOT212(0x089E40F8u, func_089E40F8, Word);
HOT212(0x089E4908u, func_089E4908, Word);
HOT212(0x089D44ECu, func_089D44EC, Word);
HOT212(0x089DF928u, func_089DF928, Word);
HOT212(0x08A034A0u, func_08A034A0, Word);
HOT212(0x089E403Cu, func_089E403C, Word);
HOT212(0x089E41B4u, func_089E41B4, Word);
HOT212(0x089DF510u, func_089DF510, Word);
HOT212(0x08A031D8u, func_08A031D8, Word);
HOT212(0x08A0311Cu, func_08A0311C, Word);
HOT212(0x08A5F674u, func_08A5F674, Word);
HOT212(0x08A72F34u, func_08A72F34, Word);
HOT212(0x08A82D30u, func_08A82D30, Word);
HOT212(0x08A85704u, func_08A85704, Word);
HOT212(0x08A87A38u, func_08A87A38, Word);
HOT212(0x08A8ABD4u, func_08A8ABD4, Word);
HOT212(0x08A95CA8u, func_08A95CA8, Word);
HOT212(0x08A975C8u, func_08A975C8, Word);
HOT212(0x08AAFE14u, func_08AAFE14, Word);
HOT212(0x08AB1598u, func_08AB1598, Word);
// HOT212(0x08C5D104u, func_08C5D104, Word);  // no comparable synthetic case yet
HOT212(0x0885DDD8u, func_0885DDD8, Word);
HOT212(0x08876E04u, func_08876E04, Word);
HOT212(0x088818A0u, func_088818A0, Word);
HOT212(0x08895AC4u, func_08895AC4, Word);
HOT212(0x088A748Cu, func_088A748C, Word);
HOT212(0x088AB4A4u, func_088AB4A4, Word);
HOT212(0x088B3FC4u, func_088B3FC4, Word);
HOT212(0x088BC000u, func_088BC000, Word);
HOT212(0x088C5834u, func_088C5834, Float);
HOT212(0x088CC058u, func_088CC058, Word);
HOT212(0x088EF93Cu, func_088EF93C, Word);
HOT212(0x088F3084u, func_088F3084, Word);
HOT212(0x08920470u, func_08920470, Word);
HOT212(0x08936944u, func_08936944, Word);
HOT212(0x0894F514u, func_0894F514, Float);
HOT212(0x089724D8u, func_089724D8, Word);
HOT212(0x089727C0u, func_089727C0, Word);
HOT212(0x089729F4u, func_089729F4, Word);
HOT212(0x089739ECu, func_089739EC, Word);
HOT212(0x0897E2E0u, func_0897E2E0, Word);
HOT212(0x0898A0CCu, func_0898A0CC, Word);
HOT212(0x089A0610u, func_089A0610, Word);
HOT212(0x089A6160u, func_089A6160, Word);
// HOT212(0x089B8DA0u, func_089B8DA0, Word);  // no comparable synthetic case yet
// HOT212(0x089C946Cu, func_089C946C, Word);  // no comparable synthetic case yet
HOT212(0x08A01014u, func_08A01014, Word);
HOT212(0x08A0AA60u, func_08A0AA60, Word);
HOT212(0x08A10F4Cu, func_08A10F4C, Word);
HOT212(0x08A110C4u, func_08A110C4, Word);
HOT212(0x08A26124u, func_08A26124, Word);
HOT212(0x08A5CEB8u, func_08A5CEB8, Word);
HOT212(0x08A5FF2Cu, func_08A5FF2C, Word);
HOT212(0x08A629FCu, func_08A629FC, Word);
// HOT212(0x08A737ECu, func_08A737EC, Word);  // no comparable synthetic case yet
HOT212(0x08A8E0E8u, func_08A8E0E8, Word);
HOT212(0x08A907CCu, func_08A907CC, Word);
// HOT212(0x08A96560u, func_08A96560, Word);  // no comparable synthetic case yet
HOT212(0x08A9C650u, func_08A9C650, Word);
// HOT212(0x08AB06CCu, func_08AB06CC, Word);  // no comparable synthetic case yet
// HOT212(0x08AB1E50u, func_08AB1E50, Word);  // no comparable synthetic case yet
HOT212(0x08AC4794u, func_08AC4794, Word);
HOT212(0x08AE0BACu, func_08AE0BAC, Word);
HOT212(0x08AFA4B8u, func_08AFA4B8, Word);
HOT212(0x08B05444u, func_08B05444, Word);
// HOT212(0x08B10A7Cu, func_08B10A7C, Word);  // no comparable synthetic case yet
HOT212(0x08B14724u, func_08B14724, Word);
// HOT212(0x08B1A338u, func_08B1A338, Word);  // no comparable synthetic case yet
HOT212(0x08B212D8u, func_08B212D8, Word);
HOT212(0x08B31150u, func_08B31150, Word);
HOT212(0x08B38A84u, func_08B38A84, Word);
HOT212(0x08B47D10u, func_08B47D10, Word);
HOT212(0x08B77F84u, func_08B77F84, Word);
HOT212(0x08B8782Cu, func_08B8782C, Word);
HOT212(0x08BE84CCu, func_08BE84CC, Word);
HOT212(0x08C280A0u, func_08C280A0, Word);
HOT212(0x08C2BA70u, func_08C2BA70, Word);
HOT212(0x08C37F8Cu, func_08C37F8C, Word);
// HOT212(0x08C7A064u, func_08C7A064, Word);  // no comparable synthetic case yet
