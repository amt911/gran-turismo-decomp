// Hot batch 211: forty-six-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_211 {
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
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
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
constexpr StreamSlots kWordSlots{4u, 8u, 0xCu};
constexpr StreamSlots kByteSlots{1u, 4u, 8u};
constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
// A `std::string` representation shared by every empty string: 0x08B60804 drops a reference at data - 4, 0x08B8542C frees
// the representation at zero or below.
void release_text(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 data) {
    const u32 representation = data - 0xCu;
    if (representation != kEmptyRepresentation) {
        const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_set(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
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
// A function-local static singleton: `guard` is its guard byte, the object sits at guard + 8. The object is built by the
// guard-acquire pair (0x08B6441C / 0x08B64494) the first time, with `static_vtable` as its table.
void make_static(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 guard, u32 static_vtable) {
    const u32 object = guard + 8u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard_byte = sext(rt.memory().load8(guard), 8u);
    ctx.gpr[5] = guard_byte;
    if (guard_byte == 0u) {
        call_set(rt, ctx, 0x08B6441Cu, {guard, guard_byte});
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[2] = static_vtable;
            put(rt, object, static_vtable);
            call_set(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
}
// An object of a family that holds one heap member (`member_size` bytes, built by `member_constructor(member, a1)`) and a
// pointer to a function-local static; a0 is the object and a1 the member's argument.
void construct_with_singleton(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 member_size,
                              u32 member_constructor, u32 guard, u32 static_vtable) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    call_set(rt, ctx, 0x08A76ACCu, {self, argument});
    ctx.gpr[2] = vtable;
    put(rt, self, vtable);
    const u32 member = call_set(rt, ctx, 0x08B62344u, {member_size});
    call_set(rt, ctx, member_constructor, {member, argument});
    put(rt, self + 0x14u, member);
    make_static(rt, ctx, guard, static_vtable);
    put(rt, self + 0x18u, guard + 8u);
}
// `std::string(begin, end)` for a narrow range: the representation (length, capacity, refcount, then the text) comes from
// `allocate(length, 0)`; the empty range shares `empty_representation`. Returns the text pointer.
void construct_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 empty_representation, u32 null_message,
                      u32 allocate, u32 terminator_address) {
    GuestFrame frame(ctx, 0x20u);
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 text;
    if (begin == end) {
        ctx.gpr[2] = empty_representation;
        text = empty_representation + 0xCu;
    } else {
        const u32 length = end - begin;
        if (begin == 0u && end != 0u) call_set(rt, ctx, 0x08B5AADCu, {null_message});
        const u32 representation = call_set(rt, ctx, allocate, {length, 0u});
        text = representation + 0xCu;
        ctx.gpr[2] = 1u;
        if (length == 1u) {
            ctx.gpr[2] = rt.memory().load8(begin);
            rt.memory().store8(representation + 0xCu, static_cast<std::uint8_t>(ctx.gpr[2]));
        } else {
            call_set(rt, ctx, 0x08B79A88u, {text, begin, length});
        }
        const u32 terminator = rt.memory().load8(terminator_address);
        ctx.gpr[2] = text + length;
        put(rt, representation, length);
        put(rt, representation + 8u, 0u);
        rt.memory().store8(text + length, static_cast<std::uint8_t>(terminator));
    }
    ctx.gpr[2] = text;
}

// Drops one reference on each object of the pointer table [begin, end) (pairs of 8 bytes, the object at +4): at the last strong
// reference (+4) the object's virtual +8 runs, then the same for the weak count (+8) with the virtual +0xC.
void release_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    u32 node = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    if (node == end) return;
    do {
        const u32 object = word(rt, node + 4u);
        node += 8u;
        if (object == 0u) continue;
        u32 count = word(rt, object + 4u);
        put(rt, object + 4u, count - 1u);
        ctx.gpr[2] = 1u;
        if (count != 1u) continue;
        u32 vtable = word(rt, object);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = word(rt, vtable + 8u);
        call_set(rt, ctx, ctx.gpr[2], {object});
        count = word(rt, object + 8u);
        put(rt, object + 8u, count - 1u);
        ctx.gpr[2] = 1u;
        if (count != 1u) continue;
        vtable = word(rt, object);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = word(rt, vtable + 0xCu);
        call_set(rt, ctx, ctx.gpr[2], {object});
    } while (node != end);
}
// A lazily created singleton: a0 (low byte) non-zero destroys it, zero creates it when it does not exist yet. `slot` holds the
// pointer, `size` is the allocation, `constructor` builds it; returns the pointer.
void manage_singleton(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 size, u32 constructor, u32 message, u32 self_address) {
    GuestFrame frame(ctx, 0x20u);
    const u32 destroy = ctx.gpr[4] & 0xFFu;
    const u32 existing = word(rt, slot);
    if (destroy != 0u) {
        ctx.gpr[2] = existing;
        if (existing != 0u) call_set(rt, ctx, 0x08A5B970u, {existing});
        put(rt, slot, 0u);
    } else if (existing == 0u) {
        ctx.gpr[5] = 4u;
        const u32 object = call_set(rt, ctx, 0x08A5BC20u, {size, 4u});
        call_set(rt, ctx, constructor, {object});
        put(rt, slot, object);
        call_set(rt, ctx, 0x08A5BA28u, {object});
        call_set(rt, ctx, 0x08A9DD14u, {frame.at(0u)});
        const u32 target = word(rt, frame.at(0u));
        ctx.gpr[4] = message;
        if (target == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
        call_set(rt, ctx, 0x08A9BACCu, {target, self_address});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
    ctx.gpr[2] = word(rt, slot);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08844478(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_with_singleton(rt, ctx, 0x08CBD898u, 0x88u, 0x088D4508u, 0x08D75190u, 0x08CBEC08u);
}
void func_088881C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[4] + 0x4Cu; G[4] = G[16]; G[5] = word(rt, G[5] + 0x10u); call_here(rt, ctx, 0x08B1BF1Cu); G[3] = word(rt, G[16] + 8u); G[2] = G[3] << 4; if (static_cast<std::int32_t>(G[3]) >= 0) { G[3] <<= 2; G[2] -= G[3]; G[2] += 0x20u; G[2] = G[17] + G[2]; G[17] = G[2] + 8u; G[3] = word(rt, G[2] + 8u); G[6] = word(rt, G[17] + 4u); G[16] = 0u; for (;;) { G[2] = G[16] << 3; G[4] = G[2] + G[3]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6] - G[3]) >> 3); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[5] = G[18]; G[16] += 1u; if (G[2] == 0u) break; G[2] = word(rt, G[4]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x20u); call_here(rt, ctx, G[3]); G[6] = word(rt, G[17] + 4u); G[3] = word(rt, G[17]); } } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08B10170 with a0 = a 0x40-byte block at frame+0x40, a1..a3 as entered and t0 = 1. Then copies frame+0x40..0x6F to
// frame+0 and frame+0x70..0x7B to frame+0x30, stores a2 and a3 at self+4 and self+8, and calls 0x08937B0C with self, the word
// at frame+0x74 and frame+0x30. Returns the entry a3 when that call's v0 is non-zero, else -1.
void func_08937CA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0xA0u); G[16] = frame.at(0x40u); G[8] = 1u; G[17] = G[4]; G[4] = G[16]; G[19] = G[6]; G[18] = G[7]; call_here(rt, ctx, 0x08B10170u); G[6] = frame.at(0u); G[7] = frame.at(0x70u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[3] = word(rt, G[16]); G[2] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 4u); G[4] = G[17]; put(rt, G[6], G[3]); put(rt, G[6] + 8u, G[2]); put(rt, G[6] + 4u, G[5]); put(rt, G[17] + 4u, G[19]); put(rt, G[17] + 8u, G[18]); call_here(rt, ctx, 0x08937B0Cu); G[3] = 0xFFFFFFFFu; if (G[2] != 0u) G[3] = G[18]; G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08970E44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kWordSlots, 0x08CCD978u);
    const u32 value = word(rt, frame.at(4u));
    call_set(rt, ctx, 0x08965ED4u, {self, value});
}
void func_08971948(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kByteSlots, 0x08CCD9C0u);
    const u32 value = load8(frame.at(1u));
    call_set(rt, ctx, 0x08966074u, {self, value});
}
void func_08978B04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { G[2] = 0x08CBB740u; GuestFrame frame(ctx, 0x10u); G[3] = G[4] + 0x19Cu; G[17] = G[4]; put(rt, G[4], G[2]); if (G[3] != 0u) { G[16] = G[4] + 0x1ACu; G[18] = 4u; if (G[3] != G[16]) { G[16] -= 4u; do { G[18] -= 1u; G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[16] -= 4u; } while (G[18] != 0u); } } G[4] = G[17] + 0x18Cu; call_here(rt, ctx, 0x08BEDDC4u); G[4] = G[17] + 0x184u; call_here(rt, ctx, 0x08BEDDC4u); G[2] = word(rt, G[17] + 0x74u); G[3] = G[17] + 0x74u; if (G[2] != 0u) { G[5] = word(rt, G[3] + 0x10u); G[4] = G[2]; G[6] = 4u; G[5] = (G[5] - G[2]) & 0xFFFFFFFCu; call_here(rt, ctx, 0x08A5BC54u); } G[4] = G[17] + 0x48u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[17] + 0x20u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08BEDD64u); G[4] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A780B0u); }
// Reads a float from the stream a1 (tag 0x08CCD9F0) and calls 0x089A0AB4 with self in a0 and that float in f12.
void func_089A2234(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD9F0u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0x8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } ctx.fpr[12] = float_at(rt, frame.at(4u)); G[4] = G[18]; call_here(rt, ctx, 0x089A0AB4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A2AB38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(8u); G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08ACC220u); G[4] = G[18]; call_here(rt, ctx, 0x08ACC070u); G[17] = frame.at(4u); G[4] = G[18]; G[5] = 0u; if (G[2] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { call_here(rt, ctx, 0x08A2AA84u); G[4] = frame.at(0u); G[5] = 1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[4] = G[18]; call_here(rt, ctx, 0x08ACC0F4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// `std::string(begin, end)` for a narrow range with allocator 0x08B8543C and the terminator byte at 0x08CB7430 (same shape as
// 0x08B93C20, which has its own allocator).
void func_08B8D8B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_string(rt, ctx, 0x08D74FD0u, 0x08C9C3A0u, 0x08B8543Cu, 0x08CB7430u);
}
void func_08B9C078(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[4] = 0x400u; G[17] = G[5]; G[16] = G[6]; call_here(rt, ctx, 0x08B62344u); G[8] = G[2]; G[2] = 0x08CBFF58u; put(rt, G[8], G[2]); G[6] = G[8] + 4u; G[7] = G[16] + 0x3F0u; do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[4] = word(rt, G[16] + 4u); G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16]); put(rt, G[6] + 4u, G[4]); put(rt, G[6] + 8u, G[2]); put(rt, G[6], G[3]); G[4] = word(rt, G[17]); put(rt, G[17], G[8]); if (G[4] != 0u) { G[2] = word(rt, G[4]); G[25] = word(rt, G[2] + 4u); tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, G[25]); }
void func_08BA76B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = G[4]; if (G[4] != G[5]) { G[19] = 1u; do { G[16] = word(rt, G[17] + 4u); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) { G[17] += 8u; continue; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) { G[17] += 8u; continue; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } G[17] += 8u; } while (G[18] != G[17]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BA7C74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { release_range(rt, ctx); }
// Calls through the pointer-to-member pair at a1+0x14 (adjustment at +0x18) on a2 + adjustment, then through the pair at a1+0x1C
// (adjustment at +0x20) on the first result, passes that result and self to 0x0896418C, and copies the second result's +0x10
// word to self+0x10. Low bit of an adjustment set = virtual (the pointer is a vtable offset). Returns self.
void func_08BF0570(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) G[2] = word(rt, word(rt, G[4]) + G[5]); else G[2] = G[5]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, word(rt, G[4]) + G[3]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); G[16] = G[2]; G[4] = G[17]; G[5] = G[2]; call_here(rt, ctx, 0x0896418Cu); G[3] = word(rt, G[16] + 0x10u); G[2] = G[17]; put(rt, G[17] + 0x10u, G[3]); } G[16] = s0; G[17] = s1; }
void func_08C01CE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    manage_singleton(rt, ctx, 0x08D76DA4u, 0x80u, 0x089C99DCu, 0x08CA6398u, 0x08C01CE4u);
}
void func_08C25A3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = G[8]; G[16] = G[6]; call_here(rt, ctx, 0x08AA2920u); G[18] = G[2]; G[5] = word(rt, G[17] + 0x18u); G[16] = word(rt, G[16]); G[6] = word(rt, G[17] + 0x14u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = G[5] & 1u; G[7] = G[6]; G[4] = G[16] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]) + G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[17] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x1Cu); G[2] = word(rt, G[4]) + G[3]; G[25] = word(rt, G[2]); } else { G[25] = word(rt, G[17] + 0x1Cu); G[4] = G[3] + G[5]; } G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, G[25]); }
void func_08846374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_with_singleton(rt, ctx, 0x08CBD678u, 0x8u, 0x08894574u, 0x08D751B0u, 0x08CBED68u);
}
void func_08848D00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_with_singleton(rt, ctx, 0x08CBD568u, 0x8u, 0x088D671Cu, 0x08D751C0u, 0x08CBED98u);
}
void func_0884F5BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_with_singleton(rt, ctx, 0x08CBD018u, 0x30u, 0x08897D9Cu, 0x08D751D0u, 0x08CBEDC8u);
}
void func_08A2DC28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_with_singleton(rt, ctx, 0x08CBE6A0u, 0x28u, 0x08B0A0CCu, 0x08D77148u, 0x08CD1E00u);
}
// Calls 0x08B10170 with a0 = a 0x40-byte block at frame+0x40, a1..a3 as entered and t0 = 1. Then copies frame+0x40..0x6F to
// frame+0 and frame+0x70..0x7B to frame+0x30, stores a2 and a3 at self+4 and self+8, and calls 0x08937DCC with self, the word
// at frame+0x74 and frame+0x30. Returns the entry a3 when that call's v0 is non-zero, else -1.
void func_08937F60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0xA0u); G[16] = frame.at(0x40u); G[8] = 1u; G[17] = G[4]; G[4] = G[16]; G[19] = G[6]; G[18] = G[7]; call_here(rt, ctx, 0x08B10170u); G[6] = frame.at(0u); G[7] = frame.at(0x70u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[3] = word(rt, G[16]); G[2] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 4u); G[4] = G[17]; put(rt, G[6], G[3]); put(rt, G[6] + 8u, G[2]); put(rt, G[6] + 4u, G[5]); put(rt, G[17] + 4u, G[19]); put(rt, G[17] + 8u, G[18]); call_here(rt, ctx, 0x08937DCCu); G[3] = 0xFFFFFFFFu; if (G[2] != 0u) G[3] = G[18]; G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_089711DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kWordSlots, 0x08CCD978u);
    const u32 value = word(rt, frame.at(4u));
    call_set(rt, ctx, 0x08966610u, {self, value});
}
// Reads a word from the stream a1 (tag 0x08CCD978u) and calls 0x089664D4u with self in a0 and that word in a1.
void func_08971294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD978u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0x8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[5] = word(rt, frame.at(4u)); G[4] = G[18]; call_here(rt, ctx, 0x089664D4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Reads a word from the stream a1 (tag 0x08CCD978u) and calls 0x08A0D024u with self in a0 and that word in a1.
void func_08A0E284(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD978u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0x8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[5] = word(rt, frame.at(4u)); G[4] = G[18]; call_here(rt, ctx, 0x08A0D024u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Reads a word from the stream a1 (tag 0x08CCD978u) and calls 0x08A0D4F8u with self in a0 and that word in a1.
void func_08A0E33C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD978u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0x8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[5] = word(rt, frame.at(4u)); G[4] = G[18]; call_here(rt, ctx, 0x08A0D4F8u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Reads a word from the stream a1 (tag 0x08CCD978u) and calls 0x08A0D4D4u with self in a0 and that word in a1.
void func_08A0E3F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kWordSlots, 0x08CCD978u);
    const u32 value = word(rt, frame.at(4u));
    call_set(rt, ctx, 0x08A0D4D4u, {self, value});
}
void func_08A0E4AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kWordSlots, 0x08CCD978u);
    const u32 value = word(rt, frame.at(4u));
    call_set(rt, ctx, 0x08A0D4B0u, {self, value});
}
void func_08972420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kByteSlots, 0x08CCD9C0u);
    const u32 value = load8(frame.at(1u));
    call_set(rt, ctx, 0x0896A824u, {self, value});
}
// Reads a byte from the stream a1 (tag 0x08CCD9C0u) and calls 0x08966050u with self in a0 and that byte in a1.
void func_08972650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kByteSlots, 0x08CCD9C0u);
    const u32 value = load8(frame.at(1u));
    call_set(rt, ctx, 0x08966050u, {self, value});
}
// Reads a byte from the stream a1 (tag 0x08CCD9C0u) and calls 0x0899D5C0u with self in a0 and that byte in a1.
void func_089A04A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[5] = load8(frame.at(1u)); G[4] = G[18]; call_here(rt, ctx, 0x0899D5C0u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089A0558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kByteSlots, 0x08CCD9C0u);
    const u32 value = load8(frame.at(1u));
    call_set(rt, ctx, 0x0899D050u, {self, value});
}
void func_08978BBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { G[2] = 0x08CBB740u; GuestFrame frame(ctx, 0x10u); G[3] = G[4] + 0x19Cu; G[17] = G[4]; put(rt, G[4], G[2]); if (G[3] != 0u) { G[16] = G[4] + 0x1ACu; G[18] = 4u; if (G[3] != G[16]) { G[16] -= 4u; do { G[18] -= 1u; G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[16] -= 4u; } while (G[18] != 0u); } } G[4] = G[17] + 0x18Cu; call_here(rt, ctx, 0x08BEDDC4u); G[4] = G[17] + 0x184u; call_here(rt, ctx, 0x08BEDDC4u); G[2] = word(rt, G[17] + 0x74u); G[3] = G[17] + 0x74u; if (G[2] != 0u) { G[5] = word(rt, G[3] + 0x10u); G[4] = G[2]; G[6] = 4u; G[5] = (G[5] - G[2]) & 0xFFFFFFFCu; call_here(rt, ctx, 0x08A5BC54u); } G[4] = G[17] + 0x48u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[17] + 0x20u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08BEDD64u); G[4] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A780B0u); }
// Reads a float from the stream a1 (tag 0x08CCD9F0) and calls 0x089A0A40 with self in a0 and that float in f12.
void func_089A22EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD9F0u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0x8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } ctx.fpr[12] = float_at(rt, frame.at(4u)); G[4] = G[18]; call_here(rt, ctx, 0x089A0A40u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A2ABF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(8u); G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08ACC220u); G[4] = G[18]; call_here(rt, ctx, 0x08ACBFF0u); G[17] = frame.at(4u); G[4] = G[18]; G[5] = 0u; if (G[2] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { call_here(rt, ctx, 0x08A2AA84u); G[4] = frame.at(0u); G[5] = 1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[4] = G[18]; call_here(rt, ctx, 0x08ACC0F4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Opens a temporary at the frame's +8 with 0x08ACC220 and 0x08ACBF70, picks the pointer pair at +4 or +0 by the result of
// 0x08ACBF70 (0 takes the +4 path through 0x08A97A6C, non-zero calls 0x08A2AA84 first), then closes both through
// 0x08A5BAD8 / 0x08A5B9EC and finishes the object with 0x08ACC0F4.
void func_08A2ACA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(8u); G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08ACC220u); G[4] = G[18]; call_here(rt, ctx, 0x08ACBF70u); G[17] = frame.at(4u); G[4] = G[18]; G[5] = 0u; if (G[2] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { call_here(rt, ctx, 0x08A2AA84u); G[4] = frame.at(0u); G[5] = 1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[4] = G[18]; call_here(rt, ctx, 0x08ACC0F4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B93C20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_string(rt, ctx, 0x08D75298u, 0x08C9F688u, 0x08B93B20u, 0x08CBF760u);
}
void func_08B946E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_string(rt, ctx, 0x08D75298u, 0x08C9F688u, 0x08B93B20u, 0x08CBF760u);
}
// Makes a 0x4B0-byte object (0x08B62344 allocates it): vtable 0x08CC43E8 at +0, a copy of the 0x4A0-byte table at a2 from
// +4, then 12 bytes copied from the table's end to the copy's end. The object replaces the pointer at *a1; an old object
// there is released by a tail call to its vtable +4.
void func_08BBC804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[4] = 0x4B0u; G[17] = G[5]; G[16] = G[6]; call_here(rt, ctx, 0x08B62344u); G[8] = G[2]; G[2] = 0x08CC43E8u; put(rt, G[8], G[2]); G[6] = G[8] + 4u; G[7] = G[16] + 0x4A0u; do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[4] = word(rt, G[16] + 4u); G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16]); put(rt, G[6] + 4u, G[4]); put(rt, G[6] + 8u, G[2]); put(rt, G[6], G[3]); G[4] = word(rt, G[17]); put(rt, G[17], G[8]); if (G[4] != 0u) { G[2] = word(rt, G[4]); G[25] = word(rt, G[2] + 4u); tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, G[25]); }
// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
void func_08BA8D90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = G[4]; if (G[4] != G[5]) { G[19] = 1u; do { G[16] = word(rt, G[17] + 4u); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) { G[17] += 8u; continue; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) { G[17] += 8u; continue; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } G[17] += 8u; } while (G[18] != G[17]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
void func_08BC0750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = G[4]; if (G[4] != G[5]) { G[19] = 1u; do { G[16] = word(rt, G[17] + 4u); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) { G[17] += 8u; continue; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) { G[17] += 8u; continue; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } G[17] += 8u; } while (G[18] != G[17]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
void func_08BA8FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = G[4]; if (G[4] != G[5]) { G[19] = 1u; do { G[16] = word(rt, G[17] + 4u); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) { G[17] += 8u; G[4] = G[17]; continue; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) { G[17] += 8u; G[4] = G[17]; continue; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } G[17] += 8u; G[4] = G[17]; } while (G[18] != G[17]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
void func_08BC08E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = G[4]; if (G[4] != G[5]) { G[19] = 1u; do { G[16] = word(rt, G[17] + 4u); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) { G[17] += 8u; G[4] = G[17]; continue; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) { G[17] += 8u; G[4] = G[17]; continue; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } G[17] += 8u; G[4] = G[17]; } while (G[18] != G[17]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
void func_08BDC0D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = G[4]; if (G[4] != G[5]) { G[19] = 1u; do { G[16] = word(rt, G[17] + 4u); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) { G[17] += 8u; G[4] = G[17]; continue; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) { G[17] += 8u; G[4] = G[17]; continue; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } G[17] += 8u; G[4] = G[17]; } while (G[18] != G[17]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Two member-pointer calls chained: the first runs on base + (subject+0x18 >> 1), directly through subject+0x14 or through
// the vtable slot subject+0x14 by the low bit of subject+0x18; the second runs on the first result + (subject+0x20 >> 1),
// through subject+0x1C the same way. The second result goes to 0x0896418C with self, then its +0x10 is copied into
// self+0x10 and self is returned.
void func_08C08E1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) G[2] = word(rt, word(rt, G[4]) + G[5]); else G[2] = G[5]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, word(rt, G[4]) + G[3]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); G[16] = G[2]; G[4] = G[17]; G[5] = G[2]; call_here(rt, ctx, 0x0896418Cu); G[3] = word(rt, G[16] + 0x10u); G[2] = G[17]; put(rt, G[17] + 0x10u, G[3]); } G[16] = s0; G[17] = s1; }
// Two member-pointer calls chained: the first runs on base + (subject+0x18 >> 1), directly through subject+0x14 or through
// the vtable slot subject+0x14 by the low bit of subject+0x18; the second runs on the first result + (subject+0x20 >> 1),
// through subject+0x1C the same way. The second result goes to 0x0896418C with self, then its +0x10 is copied into
// self+0x10 and self is returned.
void func_08C13230(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) G[2] = word(rt, word(rt, G[4]) + G[5]); else G[2] = G[5]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, word(rt, G[4]) + G[3]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); G[16] = G[2]; G[4] = G[17]; G[5] = G[2]; call_here(rt, ctx, 0x0896418Cu); G[3] = word(rt, G[16] + 0x10u); G[2] = G[17]; put(rt, G[17] + 0x10u, G[3]); } G[16] = s0; G[17] = s1; }
void func_08C1AA80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    manage_singleton(rt, ctx, 0x08D77158u, 0x14u, 0x08A31D30u, 0x08CACB38u, 0x08C1AA80u);
}
void func_08C1B2BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    manage_singleton(rt, ctx, 0x08D7715Cu, 0x28u, 0x08A35594u, 0x08CACEFCu, 0x08C1B2BCu);
}
// Calls 0x08AA2920 on t0 and keeps its result. Then a member call on word(base) + (self+0x18 >> 1), through self+0x14 (the
// vtable slot when bit 0 of +0x18 is set), with flags, slot and target as its a1-a3; its result plus (self+0x20 >> 1) is the
// this of a second member call, through self+0x1C (vtable slot when bit 0 of +0x20 is set). That call is a tail call with
// a0 = this, a1 = the 0x08AA2920 result, a2 = slot, a3 = first target.
void func_08C2CDC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = G[8]; G[16] = G[6]; call_here(rt, ctx, 0x08AA2920u); G[18] = G[2]; G[5] = word(rt, G[17] + 0x18u); G[16] = word(rt, G[16]); G[6] = word(rt, G[17] + 0x14u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = G[5] & 1u; G[7] = G[6]; G[4] = G[16] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]) + G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[17] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x1Cu); G[2] = word(rt, G[4]) + G[3]; G[25] = word(rt, G[2]); } else { G[25] = word(rt, G[17] + 0x1Cu); G[4] = G[3] + G[5]; } G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, G[25]); }
// Calls 0x08AA2AFC on t0 and keeps its result. Then a member call on word(base) + (self+0x18 >> 1), through self+0x14 (the
// vtable slot when bit 0 of +0x18 is set), with flags, slot and target as its a1-a3; its result plus (self+0x20 >> 1) is the
// this of a second member call, through self+0x1C (vtable slot when bit 0 of +0x20 is set). That call is a tail call with
// a0 = this, a1 = the 0x08AA2AFC result, a2 = slot, a3 = first target.
void func_08C37E8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = G[8]; G[16] = G[6]; call_here(rt, ctx, 0x08AA2AFCu); G[18] = G[2]; G[5] = word(rt, G[17] + 0x18u); G[16] = word(rt, G[16]); G[6] = word(rt, G[17] + 0x14u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = G[5] & 1u; G[7] = G[6]; G[4] = G[16] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]) + G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[17] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x1Cu); G[2] = word(rt, G[4]) + G[3]; G[25] = word(rt, G[2]); } else { G[25] = word(rt, G[17] + 0x1Cu); G[4] = G[3] + G[5]; } G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, G[25]); }
// Calls 0x08B1BF1C on self+0x40 with arg+0x10, then, when the count at self+0x40+8 is not negative, calls the vtable slot
// +0x34 on each non-null item of the table described at self + 12*count + 0x1C (begin at +0, end at +4) with a1 = arg.
void func_088898DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 object = self + 0x40u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = object;
        ctx.gpr[5] = word(rt, arg + 0x10u);
        call_here(rt, ctx, 0x08B1BF1Cu);
        const s32 count = static_cast<s32>(word(rt, object + 8u));
        ctx.gpr[2] = static_cast<u32>(count) << 4;
        if (count >= 0) {
            const u32 descriptor = self + static_cast<u32>(count) * 12u + 0x1Cu;
            u32 begin = word(rt, descriptor);
            u32 end = word(rt, descriptor + 4u);
            for (u32 index = 0u; static_cast<s32>(index) < (static_cast<s32>(end - begin) >> 3); ++index) {
                const u32 item = word(rt, begin + index * 8u);
                if (item != 0u) {
                    ctx.gpr[4] = item;
                    ctx.gpr[5] = arg;
                    call_here(rt, ctx, word(rt, word(rt, item) + 0x34u));
                    begin = word(rt, descriptor);
                    end = word(rt, descriptor + 4u);
                }
            }
            ctx.gpr[2] = 0u;
        }
    }
}
// Sets self's vtable to 0x08CBD238, makes an 8-byte object of 0x08B62344 with 0x088A79AC (arg byte) and stores it at self+0x14.
// Then a function-local static (guard 0x08D751E0, object 0x08D751E8 with vtable 0x08CBF2D8) is built on first use and
// stored at self+0x18.
void func_08857BEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        call_set(rt, ctx, 0x08A76ACCu, {self});
        put(rt, self, 0x08CBD238u);
        const u32 part = call_set(rt, ctx, 0x08B62344u, {8u});
        call_set(rt, ctx, 0x088A79ACu, {part, arg});
        put(rt, self + 0x14u, part);
        ctx.gpr[2] = 0x08D70000u;
        const u32 guard = 0x08D751E0u;
        const u32 object = 0x08D751E8u;
        if (sext(load8(guard), 8u) == 0u) {
            const u32 acquired = call_set(rt, ctx, 0x08B6441Cu, {guard, 0u});
            if (acquired != 0u) {
                put(rt, object, 0x08CBF2D8u);
                call_set(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
            }
        }
        put(rt, self + 0x18u, object);
    }
}
// Calls 0x08896CD8 on self+0x5BC with (a3, a1, t0 = t1's low byte) and gets an object. When it is non-null: its +4 gets a2,
// 0x088F9480 runs on it with self+0x5B4 and the object, 0x0889717C runs on a3 and, when that returns non-zero, 0x088F8924
// runs on the object. The object's +0x50 byte then gets t1's low byte.
void func_0885DF24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x20u); G[22] = G[9] & 0xFFu; G[17] = G[5]; G[5] = G[7]; G[16] = G[8]; G[8] = G[22]; G[21] = G[6]; G[6] = G[17]; G[20] = G[7]; G[7] = G[16]; G[19] = G[4]; G[4] += 0x5BCu; call_here(rt, ctx, 0x08896CD8u); G[18] = G[2]; G[6] = G[17]; G[7] = G[16]; G[5] = G[2]; if (G[2] != 0u) { put(rt, G[2] + 4u, G[21]); G[4] = word(rt, G[19] + 0x5B4u); call_here(rt, ctx, 0x088F9480u); G[4] = G[20]; call_here(rt, ctx, 0x0889717Cu); G[4] = G[18]; if (G[2] != 0u) call_here(rt, ctx, 0x088F8924u); store8(G[18] + 0x50u, G[22]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
// Scales the three float arguments by 0x3C8EFA35 (pi / 180): f13 into 0x08B4F174 on the object at self+0xC (its +0x30..+0x3C
// floats are kept first), then f14 into 0x08B4F47C and f12 into 0x08B4F2E4 on the same object. The kept floats are then written
// back to the object's +0x30..+0x3C.
void func_0887051C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; const float f22 = ctx.fpr[22]; { GuestFrame frame(ctx, 0x30u); G[16] = G[4]; ctx.fpr[22] = ctx.fpr[12]; ctx.fpr[21] = ctx.fpr[14]; G[1] = 0x3C8EFA35u; ctx.fpr[20] = std::bit_cast<float>(G[1]); ctx.fpr[12] = psp_mul(ctx.fpr[13], ctx.fpr[20]); G[2] = word(rt, G[4] + 0xCu); ctx.fpr[0] = float_at(rt, G[2] + 0x30u); G[4] = G[2]; put_float(rt, frame.at(0u), ctx.fpr[0]); ctx.fpr[0] = float_at(rt, G[2] + 0x34u); put_float(rt, frame.at(4u), ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[2] + 0x38u); put_float(rt, frame.at(8u), ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[2] + 0x3Cu); put_float(rt, frame.at(0xCu), ctx.fpr[0]); call_here(rt, ctx, 0x08B4F174u); ctx.fpr[12] = psp_mul(ctx.fpr[21], ctx.fpr[20]); G[4] = word(rt, G[16] + 0xCu); call_here(rt, ctx, 0x08B4F47Cu); ctx.fpr[12] = psp_mul(ctx.fpr[22], ctx.fpr[20]); G[4] = word(rt, G[16] + 0xCu); call_here(rt, ctx, 0x08B4F2E4u); ctx.fpr[0] = float_at(rt, frame.at(0u)); G[2] = word(rt, G[16] + 0xCu); put_float(rt, G[2] + 0x30u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, frame.at(4u)); put_float(rt, G[2] + 0x34u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, frame.at(8u)); put_float(rt, G[2] + 0x38u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, frame.at(0xCu)); put_float(rt, G[2] + 0x3Cu, ctx.fpr[1]); } G[16] = s0; ctx.fpr[20] = f20; ctx.fpr[21] = f21; ctx.fpr[22] = f22; }
// Sets self's vtable to 0x08CC11C8 and its +0x70 vtable to 0x08CC1204, runs 0x0886AA0C on self for the selectors 5, 2, 4, 6
// and 3. A non-null object at self+0x78 is destroyed through its vtable slot 0 (a1 = the word at self+0x74) and both words are
// cleared. Then +0x70 becomes 0x08CC1180 and 0x0886A858 runs on self; finally 0x08B64654 is tail-called on self.
void func_0887F704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { G[2] = 0x08CC11C8u; GuestFrame frame(ctx, 0x10u); G[5] = 5u; G[17] = G[4] + 0x74u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CC1204u; put(rt, G[4] + 0x70u, G[2]); call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 2u; call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 4u; call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 6u; call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 3u; call_here(rt, ctx, 0x0886AA0Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x74u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x74u, 0u); } G[2] = 0x08CC1180u; G[4] = G[16]; put(rt, G[16] + 0x70u, G[2]); call_here(rt, ctx, 0x0886A858u); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
// Adds the float argument t to self's +0x15C, passes that sum and the +0x160 rate to 0x08B6728C and stores the result back at
// +0x15C; scales it by 1 / rate, stores t at +0x168 and the scaled value at +0x164, and adds trunc(t * 1000) to the int at +0x16C.
// A non-null object at +0x44 gets that same int-add, then is tail-called to 0x08AF8214 with a0 = its first word, a1 = the object,
// a2 = self.
void func_08884C80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float t = ctx.fpr[12];
    const float sum = float_at(rt, self + 0x15Cu) + t;
    const float rate = float_at(rt, self + 0x160u);
    bool tail = false;
    u32 tail_target = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        put_float(rt, self + 0x15Cu, sum);
        ctx.fpr[12] = sum;
        ctx.fpr[13] = rate;
        call_here(rt, ctx, 0x08B6728Cu);
        const float result = ctx.fpr[0];
        const float scale = 1.0f / rate;
        const u32 truncated = static_cast<u32>(trunc_w_s(psp_mul(t, 1000.0f)));
        put_float(rt, self + 0x15Cu, result);
        put_float(rt, self + 0x168u, t);
        put_float(rt, self + 0x164u, psp_mul(result, scale));
        const u32 object = word(rt, self + 0x44u);
        ctx.gpr[4] = object;
        ctx.gpr[5] = object;
        ctx.gpr[6] = self;
        ctx.fpr[0] = psp_mul(result, scale);
        ctx.fpr[1] = std::bit_cast<float>(truncated);
        ctx.fpr[2] = scale;
        if (object != 0u) {
            ctx.gpr[2] = word(rt, self + 0x16Cu) + truncated;
            put(rt, self + 0x16Cu, ctx.gpr[2]);
            ctx.gpr[4] = word(rt, object);
            tail_target = 0x08AF8214u;
            tail = true;
        }
    }
    if (tail) jump(ctx, tail_target);
}
// Calls 0x088DA588 on word(self+4), then 0x088DA788 on the same word with arg. When the flag byte at +8 of the first result is set,
// 0x088DC858 runs on the word with arg; if it returns 0, 0x088DB2C8 runs, and when that returns non-zero and the word at +0x54 of
// the second result is 5, 0x088936A4 gets a frame record (0x23, arg) and self+0x18. Then 0x088DA588 runs again and the vtable
// slot +0x1C of its result is called with a0 = that result and a1 = 0.
void func_0888B748(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0xB0u); G[18] = G[5]; G[17] = G[4]; G[4] = word(rt, G[4] + 4u); call_here(rt, ctx, 0x088DA588u); G[4] = word(rt, G[17] + 4u); G[16] = G[2]; G[5] = G[18]; call_here(rt, ctx, 0x088DA788u); G[3] = load8(G[16] + 8u); G[5] = G[18]; G[16] = word(rt, G[2] + 0x54u); if (G[3] != 0u) { G[4] = word(rt, G[17] + 4u); call_here(rt, ctx, 0x088DC858u); G[5] = G[18]; if (G[2] == 0u) { G[4] = word(rt, G[17] + 4u); call_here(rt, ctx, 0x088DB2C8u); const bool ok = G[2] != 0u; G[2] = 5u; if (ok) { G[5] = frame.at(0u); if (G[16] == G[2]) { G[4] = word(rt, G[17] + 0x18u); G[2] = 0x23u; put(rt, frame.at(0u), G[2]); put(rt, frame.at(8u), G[18]); call_here(rt, ctx, 0x088936A4u); G[4] = word(rt, G[17] + 4u); G[5] = G[18]; call_here(rt, ctx, 0x088DA588u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x1Cu); G[5] = 0u; call_here(rt, ctx, G[2]); } } } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08890CC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 table = call_set(rt, ctx, 0x0888F548u, {self});
        u32 index = 0u;
        for (;;) {
            const u32 count = __builtin_bswap32(word(rt, table + 0xE8u));
            ctx.gpr[5] = index;
            ctx.gpr[4] = self;
            ctx.gpr[2] = static_cast<s32>(index) < static_cast<s32>(count) ? 1u : 0u;
            if (ctx.gpr[2] == 0u) break;
            const u32 record = call_set(rt, ctx, 0x08890C5Cu, {self, index});
            const u32 entry = call_set(rt, ctx, 0x08890AC0u, {self, index});
            put(rt, entry + 4u, __builtin_bswap32(call_set(rt, ctx, 0x08895098u, {record})));
            put(rt, entry + 0xCu, __builtin_bswap32(call_set(rt, ctx, 0x088950BCu, {record})));
            put(rt, entry + 0x10u, __builtin_bswap32(call_set(rt, ctx, 0x08895074u, {record})));
            ++index;
        }
    }
}
void func_088B5534(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source_slot = ctx.gpr[5];
    ctx.gpr[3] = self + 0x28u;
    ctx.gpr[6] = self + 0x34u;
    ctx.gpr[7] = self + 0x40u;
    ctx.gpr[8] = self + 0x64u;
    auto field = [&](u32 offset) { return float_at(rt, word(rt, source_slot + 4u) + offset); };
    put_float(rt, self + 0x28u, field(0x10u));
    put_float(rt, self + 0x2Cu, field(0x18u));
    put_float(rt, self + 0x30u, -field(0x14u));
    put_float(rt, self + 0x34u, -field(0x28u));
    put_float(rt, self + 0x38u, -field(0x30u));
    put_float(rt, self + 0x3Cu, field(0x2Cu));
    put_float(rt, self + 0x40u, field(0x1Cu));
    put_float(rt, self + 0x44u, field(0x24u));
    put_float(rt, self + 0x48u, -field(0x20u));
    put_float(rt, self + 0x64u, field(0x6CCu));
    put_float(rt, self + 0x68u, field(0x6D4u));
    ctx.fpr[0] = -field(0x6D0u);
    put_float(rt, self + 0x6Cu, ctx.fpr[0]);
    ctx.gpr[2] = word(rt, source_slot + 4u);
}
// 0x088E7A04: fills a 0x40-byte frame through 0x088D414C (with the object's +0x620 word as a1, a2 = a1, a3 = 2), then
// calls 0x088E7894 or 0x088E798C on the object with a double 0.0 in f12/f13, takes the object returned by 0x088F8D58 and
// calls its slots 0x1C and 0x10 with a1 = 1.
// Reads the table 0x0888F548 builds from self. For each index below its big-endian count at +0xE8: 0x08890C5C makes a record and
// 0x08890AC0 an entry; the entry's +4, +0xC and +0x10 get the byte-swapped words that 0x08895098, 0x088950BC and 0x08895074 return
// for the record. Returns with v0 = 0.
// Copies the transform of the object a1 points to (through its pointer at +4) into self's float block: the positions at
// +0x28..+0x48 and +0x64..+0x6C, with the negated rows as the original stores them. A leaf with no frame: v0 is the source pointer
// and f0 the last negated value, as the original leaves them.
void func_088E7A04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x40u); G[6] = G[5]; G[17] = G[4]; G[16] = G[5]; G[7] = 2u; G[2] = word(rt, G[4]); G[4] = frame.at(0u); G[5] = word(rt, G[2] + 0x620u); call_here(rt, ctx, 0x088D414Cu); ctx.fpr[12] = 0.0f; G[2] = load8(frame.at(0x20u)); G[4] = G[17]; ctx.fpr[13] = ctx.fpr[12]; G[5] = G[16]; G[6] = frame.at(0u); G[7] = frame.at(0xCu); if (G[2] != 0u) call_here(rt, ctx, 0x088E7894u); else call_here(rt, ctx, 0x088E798Cu); G[2] = word(rt, G[17]); G[5] = G[16]; G[4] = word(rt, G[2] + 0x14Cu); call_here(rt, ctx, 0x088F8D58u); G[3] = word(rt, G[2]); G[16] = G[2]; G[4] = G[2]; G[2] = word(rt, G[3] + 0x1Cu); G[5] = 1u; call_here(rt, ctx, G[2]); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x10u); G[5] = 1u; call_here(rt, ctx, G[2]); } G[16] = s0; G[17] = s1; }
// 0x088F0AD8: teardown of an object (vtable 0x08CC3A50 on entry, 0x08CC3AA8 at the end). Releases the children at +0xDC
// and +0xD4 through 0x08B61FC0, the item at +0xD0 through its vtable slot 0 (argument: the one at +0xCC), then the base at
// +0xBC through 0x088AFB14.
void func_088F0AD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CC3A50u);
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
    const u32 item = word(rt, self + 0xD0u);
    G[4] = item;
    if (item != 0u) {
        const u32 destroy = word(rt, word(rt, item));
        G[5] = word(rt, self + 0xCCu);
        call_here(rt, ctx, destroy);
        put(rt, self + 0xD0u, 0u);
        put(rt, self + 0xCCu, 0u);
    }
    G[4] = self + 0xBCu;
    call_here(rt, ctx, 0x088AFB14u);
    G[2] = 0x08CC3AA8u;
    put(rt, self, G[2]);
}
void func_08909468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[19] = G[5]; G[2] = word(rt, G[4] + 0x10u); G[17] = G[4]; bool found = false; if (static_cast<std::int32_t>(G[2]) > 0) { ctx.fpr[20] = 0.0f; G[18] = 0u; G[3] = word(rt, G[17] + 0x14u); for (;;) { G[2] = G[18] << 6; G[5] = G[19]; G[16] = G[3] + G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08909348u); G[18] += 1u; if (ctx.fpr[20] <= ctx.fpr[0]) { found = true; break; } G[2] = word(rt, G[17] + 0x10u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) break; G[3] = word(rt, G[17] + 0x14u); } } if (!found) { G[16] = 0u; G[1] = 0xBF800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); } put_float(rt, frame.at(4u), ctx.fpr[0]); G[2] = G[16]; G[3] = word(rt, frame.at(4u)); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; ctx.fpr[20] = f20; }
void func_0890EFC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4] + 8u); if (G[4] != 0u) { put(rt, G[16] + 8u, 0u); call_here(rt, ctx, 0x08ABC584u); G[17] = word(rt, G[16] + 4u); put(rt, G[16], 0u); put(rt, G[16] + 4u, 0u); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[17]); G[4] = G[17]; G[25] = word(rt, G[2] + 0xCu); tail = true; } } } } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, G[25]); }
// 0x0892F8A4: counts the entries of a table (count from 0x0892F868) for which 0x089363FC and 0x0893656C agree with
// a1 (equal: count up; a1 below the result: stop early). Returns the count.
void func_0892F8A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    const u32 key = G[5];
    u32 count = 0u;
    call_here(rt, ctx, 0x0892F868u);
    const u32 total = G[2];
    if (static_cast<s32>(total) > 0) {
        u32 i = 0u;
        for (;;) {
            G[4] = self;
            G[5] = i;
            call_here(rt, ctx, 0x0892F878u);
            const u32 handle = G[2];
            const u32 aux = G[3];
            call_here(rt, ctx, 0x089363FCu);
            G[4] = G[2];
            G[6] = handle;
            G[7] = aux;
            call_here(rt, ctx, 0x0893656Cu);
            const u32 r = G[2];
            if (r == key) {
                count += 1u;
            } else if (key < r) {
                break;
            }
            i += 1u;
            if (i == total) break;
        }
    }
    G[2] = count;
}
// 0x089AFE84: re-points the slot at +0x50 for a1. With a1 non-zero and word(word(+0x40) + 4) non-zero, the new value comes
// from 0x089A95D0 (after 0x089BD4DC and 0x089AAC8C, which must agree) and the old one is released with 0x08A5B930; the new
// one is taken with 0x08A5BA08. Otherwise the slot is released and cleared.
void func_089AFE84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    bool set = false;
    if (arg != 0u) {
        const u32 link = word(rt, self + 0x40u);
        if (link != 0u) set = word(rt, link + 4u) != 0u;
    }
    if (!set) {
        G[4] = word(rt, self + 0x50u);
        if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u);
        put(rt, self + 0x50u, 0u);
        return;
    }
    G[4] = arg;
    call_here(rt, ctx, 0x089BD4DCu);
    const u32 first = G[2];
    G[4] = self;
    call_here(rt, ctx, 0x089AAC8Cu);
    if (G[2] != first) return;
    G[4] = arg;
    call_here(rt, ctx, 0x089A95D0u);
    const u32 found = G[2];
    if (found != 0u) {
        G[4] = found;
        call_here(rt, ctx, 0x08A5BA08u);
    }
    G[4] = word(rt, self + 0x50u);
    if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, self + 0x50u, found);
}
// 0x089B05F8: swaps the object in the slot at +0x44 for a1. The record there (when its +4 word is set) is released through
// 0x08968E00, a non-zero a1 is taken through 0x08968E00 and 0x08A5BA08, the old slot value is released through 0x08A5B930,
// then the slot takes a1. The whole thing starts with a call to 0x08B344E0 and ends as a tail call to 0x08B3457C.
void func_089B05F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 incoming = G[5];
        G[4] = 0x08CF4ACCu;
        call_here(rt, ctx, 0x08B344E0u);
        const u32 record = word(rt, self + 0x44u);
        if (record != 0u && word(rt, record + 4u) != 0u) {
            G[4] = record;
            G[5] = 0u;
            call_here(rt, ctx, 0x08968E00u);
        }
        G[4] = incoming;
        if (incoming != 0u) {
            G[5] = 1u;
            call_here(rt, ctx, 0x08968E00u);
            G[4] = incoming;
            call_here(rt, ctx, 0x08A5BA08u);
        }
        G[4] = word(rt, self + 0x44u);
        if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u);
        put(rt, self + 0x44u, incoming);
        G[4] = 0x08CF4ACCu;
    }
    jump(ctx, 0x08B3457Cu);
}
// 0x089BA420: two guarded virtual calls on the object (vtable slots 0x178, 0x16C), each followed by a call on the
// argument's object (slots 0x17C, 0x170). The last one is a tail call to the slot read from the argument's object.
void func_089BA420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x178u); G[17] = G[4]; call_here(rt, ctx, G[2]); G[4] = G[17]; if (G[2] != 0u) { G[3] = word(rt, G[17]); G[5] = word(rt, G[18]); G[2] = word(rt, G[3] + 0x178u); G[16] = word(rt, G[5] + 0x17Cu); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, G[16]); } G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x16Cu); G[4] = G[17]; call_here(rt, ctx, G[2]); G[4] = G[17]; if (G[2] != 0u) { G[3] = word(rt, G[17]); G[5] = word(rt, G[18]); G[2] = word(rt, G[3] + 0x16Cu); G[17] = word(rt, G[5] + 0x170u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; G[25] = G[17]; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, G[25]); }
void func_089D4968(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD9F0u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0x8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } ctx.fpr[0] = float_at(rt, frame.at(4u)); put_float(rt, G[18] + 0x138u, ctx.fpr[0]); put_float(rt, G[18] + 0x13Cu, ctx.fpr[0]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x089DB14C: 0x08B344E0 on the 0x08CF5400 record, then the low byte of a1 / a2 / a3 each OR a flag (0x400, 0x800,
// 0x1000) into the word at +0x140 of the object; when any flag is set, +0x1BC becomes 1. Tail-calls 0x08B3457C.
void func_089DB14C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        const bool set400 = (G[5] & 0xFFu) != 0u;
        const bool set800 = (G[6] & 0xFFu) != 0u;
        const bool set1000 = (G[7] & 0xFFu) != 0u;
        G[4] = 0x08CF5400u;
        call_here(rt, ctx, 0x08B344E0u);
        if (set400) put(rt, self + 0x140u, word(rt, self + 0x140u) | 0x400u);
        if (set800) put(rt, self + 0x140u, word(rt, self + 0x140u) | 0x800u);
        if (set1000) put(rt, self + 0x140u, word(rt, self + 0x140u) | 0x1000u);
        G[4] = 0x08CF5400u;
        if (set400 || set800 || set1000) {
            G[2] = 1u;
            put(rt, self + 0x1BCu, G[2]);
        }
    }
    jump(ctx, 0x08B3457Cu);
}
// 0x089DEE70: when a2 == 2, runs 0x089DB3B4 into a frame slot, then 0x089DEBD4, 0x089DE324 and 0x089DB14C on the object
// stored there (each preceded by a check against 0x08CA752C), and finishes with 0x08A5B9EC on the slot.
void func_089DEE70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    const u32 arg = G[7];
    G[2] = 2u;
    G[4] = slot;
    if (G[6] == G[2]) {
        call_here(rt, ctx, 0x089DB3B4u);
        u32 obj = word(rt, slot);
        G[4] = 0x08CA752Cu;
        if (obj == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[4] = obj;
        G[5] = arg;
        call_here(rt, ctx, 0x089DEBD4u);
        obj = word(rt, slot);
        G[4] = 0x08CA752Cu;
        if (obj == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[4] = obj;
        G[5] = arg + 4u;
        call_here(rt, ctx, 0x089DE324u);
        obj = word(rt, slot);
        G[4] = 0x08CA752Cu;
        if (obj == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[4] = obj;
        G[5] = 1u;
        G[6] = 1u;
        G[7] = 0u;
        call_here(rt, ctx, 0x089DB14Cu);
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
void func_08A25A9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = word(rt, G[6]); G[4] = 0x08CAAFBCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = 0x08D70000u; G[2] = word(rt, 0x08D6950Cu); G[1] = 0x3E8E38E4u; ctx.fpr[12] = std::bit_cast<float>(G[1]); ctx.fpr[12] = psp_mul(ctx.fpr[0], ctx.fpr[12]); G[4] = 0x08D6950Cu; ctx.fpr[1] = ctx.fpr[0]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B48EACu); ctx.fpr[1] = ctx.fpr[0]; } G[1] = 0x3F000000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[1] + ctx.fpr[0]; G[4] = frame.at(0u); { const std::uint32_t t = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(t); G[5] = t; } call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
// 0x08A2E410: for a count > 0 (a2), calls slot 0x3C of the object at *a3 (0x08B092E4 on its result); when the count is 2,
// slot 0x3C of the object at a3+4 is called as well and its result is tail-called to 0x08B092FC.
void func_08A2E410(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 count = ctx.gpr[6];
        const u32 table = ctx.gpr[7];
        if (static_cast<s32>(count) > 0) {
            const u32 first = word(rt, table);
            G[4] = 0x08CAC378u;
            if (first == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            G[3] = word(rt, first);
            G[2] = word(rt, G[3] + 0x3Cu);
            G[4] = first;
            call_here(rt, ctx, G[2]);
            G[4] = G[2];
            call_here(rt, ctx, 0x08B092E4u);
            G[2] = 2u;
            if (count == 2u) {
                const u32 second = word(rt, table + 4u);
                G[4] = 0x08CAC378u;
                if (second == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
                G[3] = word(rt, second);
                G[2] = word(rt, G[3] + 0x3Cu);
                G[4] = second;
                call_here(rt, ctx, G[2]);
                G[4] = G[2];
                tail = true;
            }
        }
    }
    if (tail) jump(ctx, 0x08B092FCu);
}
// 0x08A33C70: calls 0x08B2DEE4, then 0x08B1B740 on its two results (a1 = the second one). Both words are stored in a
// 0x30-byte frame twice, 0x08A337A8 is called on the frame, then the object it returns gets the two words at +0x14/+0x18;
// 0x08A5BAD8 is called when the frame is not the argument, and 0x08A5B9EC releases the frame.
void func_08A33C70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[4]; call_here(rt, ctx, 0x08B2DEE4u); G[4] = G[2]; G[5] = G[3]; call_here(rt, ctx, 0x08B1B740u); G[5] = G[2]; G[6] = G[3]; G[4] = G[2] & 0xFFFFu; G[7] = G[3] & 0xFFFFu; G[2] >>= 16; G[3] >>= 16; G[4] = frame.at(0u); put(rt, frame.at(4u), G[5]); put(rt, frame.at(8u), G[6]); put(rt, frame.at(0x10u), G[5]); put(rt, frame.at(0x14u), G[6]); call_here(rt, ctx, 0x08A337A8u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CACCECu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, frame.at(8u)); G[2] = word(rt, frame.at(4u)); G[4] = G[17]; put(rt, G[16] + 0x18u, G[3]); put(rt, G[16] + 0x14u, G[2]); if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_08A3523C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x30u); G[21] = G[8] & 0xFFu; G[20] = G[7]; G[19] = G[6]; G[18] = G[4]; G[16] = G[5]; ctx.fpr[20] = ctx.fpr[12]; G[17] = word(rt, G[4] + 0x18u); G[4] = 0x08CACEC8u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; G[5] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x08A3A73Cu); G[16] = word(rt, G[18] + 0x18u); G[4] = 0x08CACEC8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; G[5] = G[19]; G[6] = G[20]; G[7] = G[21]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; ctx.fpr[20] = f20; jump(ctx, 0x08A3A5BCu); }
// 0x08A947F0: sets +0x18 to a1. With a1 non-zero, +0x14 is re-made by 0x08B35840 and its old value is used by 0x08B79A88
// and released by 0x08B35254 when it was set. With a1 zero, +0x14 is released (0x08B35254) and both fields are cleared.
// Finally +0x1C takes the new +0x18 when that is smaller (unsigned).
void func_08A947F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    u32 end = 0u;
    if (value == 0u) {
        G[4] = word(rt, self + 0x14u);
        if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x18u, 0u);
    } else {
        end = word(rt, self + 0x18u);
        if (value != end) {
            G[4] = word(rt, self + 0x20u);
            const u32 old = word(rt, self + 0x14u);
            put(rt, self + 0x18u, value);
            call_here(rt, ctx, 0x08B35840u);
            G[4] = G[2];
            put(rt, self + 0x14u, G[2]);
            if (old != 0u) {
                const u32 limit = word(rt, self + 0x1Cu);
                const u32 n = word(rt, self + 0x18u);
                G[6] = (n < limit) ? n : limit;
                G[5] = old;
                call_here(rt, ctx, 0x08B79A88u);
                G[4] = old;
                call_here(rt, ctx, 0x08B35254u);
            }
            end = word(rt, self + 0x18u);
        }
    }
    G[2] = word(rt, self + 0x1Cu);
    G[2] = end < G[2] ? 1u : 0u;
    if (G[2] != 0u) put(rt, self + 0x1Cu, end);
}
// 0x08AB5620: reads the object in the slot a1 (a null object just returns). Calls its slot 0xDC with a2 = word(self),
// then the slot's object's slot 0xD8, and tail-calls the function at word(word(self) + 0x108) with a0 = self,
// a1 = the first result, a2 = the second.
void func_08AB5620(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[16] = G[5]; G[5] = 0u; G[3] = word(rt, G[16]); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[6] = word(rt, G[18]); G[2] = word(rt, G[3] + 0xDCu); G[19] = word(rt, G[6] + 0x108u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); G[4] = 0x08CB3EC4u; G[17] = G[2]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[18]; G[5] = G[17]; G[25] = G[19]; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, G[25]); }
// 0x08ABD034: the object's life cycle: 0x08B2E750 on self, then slots 0x2C, 0x08 (and while slot 0x08 is non-zero:
// 0x34, 0x38, 0x08 again and slot 0x3C), then slot 0x30; the word at +0x10 ends as -1. Each slot is called through the
// object's vtable with self as a0.
void func_08ABD034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B2E750u); G[3] = word(rt, G[16]); put(rt, G[16] + 0x10u, G[2]); G[2] = word(rt, G[3] + 0x2Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x8u); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] != 0u) { for (;;) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[16]; if (G[2] == 0u) break; G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x3Cu); call_here(rt, ctx, G[3]); } } G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x10u, G[2]); } G[16] = s0; }
// 0x08AC187C: looks for an entry of the table at +0x30 whose slot (from the +0x34 array, relative to the table)
// reports a non-zero 0x08AC1788 result; calls 0x08B7B8C4 on that result with a1 = wanted and stops when it fails.
// Returns the entry index, or -1 when none matches (or the table is empty or a1 is zero).
void func_08AC187C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = G[4];
    const u32 wanted = G[5];
    u32 table = word(rt, self + 0x30u);
    u32 index = 0xFFFFFFFFu;
    if (table != 0u && wanted != 0u) {
        if (static_cast<s32>(load16(table + 0x10u)) > 0) {
            index = 0u;
            for (;;) {
                const u32 slots = word(rt, self + 0x34u);
                G[4] = self;
                G[5] = table + word(rt, slots + (index << 2));
                call_here(rt, ctx, 0x08AC1788u);
                G[4] = G[2];
                G[5] = wanted;
                if (G[2] != 0u) {
                    call_here(rt, ctx, 0x08B7B8C4u);
                    if (G[2] == 0u) break;
                }
                table = word(rt, self + 0x30u);
                index += 1u;
                if (!(static_cast<s32>(index) < static_cast<s32>(load16(table + 0x10u)))) {
                    index = 0xFFFFFFFFu;
                    break;
                }
            }
        }
    }
    G[2] = index;
}
void func_08AE1280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t fp = G[30]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[30] = G[29]; G[17] = G[5]; G[16] = G[4]; ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08AEB808u); G[3] = 0x08D40000u; G[2] = word(rt, 0x08D4069Cu); G[5] = G[16]; G[6] = 0u; G[2] = ((G[2] << 2) + 0xFu) & 0xFFFFFFF0u; G[29] -= G[2]; G[4] = G[29]; call_here(rt, ctx, 0x08ADE3A8u); G[18] = G[2]; call_here(rt, ctx, 0x08AEB82Cu); G[2] = 0x80u; G[3] = static_cast<std::int32_t>(G[17]) < -0x80 ? 1u : 0u; G[4] = static_cast<std::int32_t>(G[17]) < 0x80 ? G[17] : 0x80u; G[16] = G[29]; if (G[3] != 0u) G[4] = 0xFFFFFF80u; call_here(rt, ctx, 0x08ADFC5Cu); G[6] = G[2]; G[4] = G[16]; G[5] = G[18]; ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08AE0F64u); G[29] = G[30]; } G[16] = s0; G[17] = s1; G[18] = s2; G[30] = fp; ctx.fpr[20] = f20; }
void func_08AF1378(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x50u); G[2] = load8(G[4] + 0x310u); G[16] = G[4]; if (G[2] == 0u) { G[3] = word(rt, G[16] + 0x2B0u); G[2] = 1u; G[17] = G[4] + 0x2C0u; G[6] = 0u; G[4] = frame.at(0u); G[7] = 1u; G[5] = G[3]; store8(G[16] + 0x310u, G[2]); if (G[3] != 0u) { G[2] = word(rt, G[3]); G[3] = word(rt, G[2] + 0xCu); call_here(rt, ctx, G[3]); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B4E734u); G[4] = G[17]; call_here(rt, ctx, 0x08B507B8u); } else { G[17] = G[16] + 0x2C0u; G[4] = 6u; G[5] = G[17]; call_here(rt, ctx, 0x08B56790u); } ctx.fpr[0] = float_at(rt, G[17] + 0x20u); ctx.fpr[0] = -ctx.fpr[0]; put_float(rt, G[16] + 0x300u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[17] + 0x24u); ctx.fpr[1] = -ctx.fpr[1]; put_float(rt, G[16] + 0x304u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[17] + 0x28u); put(rt, G[16] + 0x30Cu, 0u); ctx.fpr[0] = -ctx.fpr[0]; put_float(rt, G[16] + 0x308u, ctx.fpr[0]); } } G[16] = s0; G[17] = s1; }
void func_08AF80BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[19] = G[6]; G[18] = G[4]; G[16] = G[5]; if (G[6] != 0u) { G[2] = word(rt, G[4] + 0x64u); G[5] = G[6]; G[4] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08AF80A8u); G[6] = load16(G[18] + 0x10u); if (G[6] != 0u) { G[20] = G[16] << 2; G[17] = 0u; G[16] = 0u; G[2] = word(rt, G[18] + 0x30u); for (;;) { G[17] += 1u; G[4] = frame.at(0u); G[2] += G[16]; G[2] = G[20] + G[2]; G[3] = word(rt, G[2] + 0x20u); G[16] += 0x30u; G[5] = G[3]; if (static_cast<std::int32_t>(G[3]) >= 0) { G[6] = word(rt, G[19] + 4u); call_here(rt, ctx, 0x08AF6474u); G[6] = load16(G[18] + 0x10u); } G[2] = G[6] & 0xFFFFu; G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) break; G[2] = word(rt, G[18] + 0x30u); } } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Walks the list at 0x08D47460 under the lock 0x08D47468 (0x08B34888 takes it, 0x08B34B24 releases it). Each entry's
// object gets its vtable slot 0x1C called with (obj, self); the first one that returns non-zero also has its slot 0x2C
// called with (obj, self, a1), and that result is returned. Returns 0 when no entry takes the call.
void func_08B112FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    call_set(rt, ctx, 0x08B34888u, {0x08D47468u});
    u32 result = 0u;
    u32 entry = word(rt, 0x08D47460u);
    while (entry != 0u) {
        const u32 obj = word(rt, entry);
        if (call_set(rt, ctx, word(rt, word(rt, obj) + 0x1Cu), {obj, self}) != 0u) {
            result = call_set(rt, ctx, word(rt, word(rt, obj) + 0x2Cu), {obj, self, arg});
            break;
        }
        entry = word(rt, entry + 8u);
    }
    call_set(rt, ctx, 0x08B34B24u, {0x08D47468u});
    ctx.gpr[2] = result;
}
void func_08B2A034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[3] = G[4]; G[8] = G[4] >> 16; G[10] = G[4] & 1u; G[3] &= 0xFFu; G[4] >>= 8; G[2] = G[3] >> 1; G[9] = G[4] & 0xFFu; G[12] = G[8] & 1u; G[11] = G[4] & 1u; G[10] |= G[2]; G[8] &= 0xFFu; G[2] = G[9] >> 1; G[11] |= G[2]; G[2] = G[8] >> 1; G[4] = G[5]; G[12] |= G[2]; G[5] = G[6]; ctx.fpr[12] = static_cast<float>(static_cast<std::int32_t>(G[3])); G[6] = G[7]; G[1] = 0x437F0000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[12] = ctx.fpr[12] / ctx.fpr[0]; ctx.fpr[13] = static_cast<float>(static_cast<std::int32_t>(G[9])); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(G[8])); G[1] = 0x437F0000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[13] = ctx.fpr[13] / ctx.fpr[0]; G[1] = 0x437F0000u; ctx.fpr[14] = std::bit_cast<float>(G[1]); ctx.fpr[14] = ctx.fpr[1] / ctx.fpr[14]; jump(ctx, 0x08B29ECCu); }
// Sets up the record at a0 for a block of a1 bytes (rounded up to 16) and a rest of a2 - a1 (rounded down to 16): +4 the
// block size, +8 the block end, +0xC the size; the 16-word table at +0x10 is cleared; +0x50 is the size and +0x54 is -1.
// 0x08B2C4A4 (with the record) returns an index, and that table slot gets the block. The block's first word is cleared,
// and the links at +4 / +8 of the old head are cleared. Returns the record's old +4 (the head) in v0.
void func_08B2C8A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = (G[5] + 0xFu) & 0xFFFFFFF0u; G[5] = G[17] - G[5]; G[5] = G[6] - G[5]; G[5] &= 0xFFFFFFF0u; G[2] = G[17] + G[5]; G[16] = G[4]; G[3] = 0u; G[18] = word(rt, G[16] + 4u); put(rt, G[4] + 8u, G[2]); G[2] = G[4]; put(rt, G[4] + 0xCu, G[17]); G[4] = 0x10u; put(rt, G[16] + 4u, G[17]); do { G[3] += 1u; put(rt, G[2] + 0x10u, 0u); G[2] += 4u; } while (G[3] != G[4]); G[2] = 0xFFFFFFFFu; G[4] = G[16]; put(rt, G[16] + 0x50u, G[17]); put(rt, G[16] + 0x54u, G[2]); call_here(rt, ctx, 0x08B2C4A4u); G[2] = (G[2] << 2) + G[16]; put(rt, G[2] + 0x10u, G[17]); G[2] = G[18]; put(rt, G[17], 0u); G[3] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 4u); put(rt, G[5] + 4u, G[3]); G[4] = word(rt, G[16] + 4u); put(rt, G[4] + 8u, 0u); G[3] = word(rt, G[16] + 4u); put(rt, G[3] + 0xCu, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B301C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[19] = G[4] + 0x8FCu; call_here(rt, ctx, 0x08B30110u); G[2] = load8(G[18] + 4u); if (G[2] != 0u) { call_here(rt, ctx, 0x08B2E0B0u); G[17] = G[2]; call_here(rt, ctx, 0x08B35214u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08B344E0u); call_here(rt, ctx, 0x08C7AE88u); G[5] = 1u; G[4] = 0x1800u; call_here(rt, ctx, 0x08B2F17Cu); G[4] = G[16]; G[3] = 0x08D70000u; put(rt, 0x08D69164u, G[2]); call_here(rt, ctx, 0x08B3457Cu); G[4] = G[17]; call_here(rt, ctx, 0x08B2E0A4u); } G[4] = G[19]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[18]; call_here(rt, ctx, 0x08B2F548u); G[2] = 0xFFFFFFFFu; put(rt, G[18] + 0x12A8u, G[2]); G[4] = G[19]; store8(G[18] + 4u, 0u); put(rt, G[18] + 0x14u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
// Copies a 0x12-byte record a1 -> a0 (halfwords at 0 and 2 and 0x10, bytes at 4 and 5, words at 8 and 0xC), calls 0x08B3F7CC
// on the records past their first 0x12 bytes (a2 and a3 are the two bytes), then copies a1's words at 0x28..0x4C to a0.
// Returns v0 / v1 = a1's words at 0x48 / 0x4C.
void func_08B3E7FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 dst = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    const u32 head0 = load16(src);
    const u32 head2 = load16(src + 2u);
    const u32 byte4 = load8(src + 4u);
    const u32 byte5 = load8(src + 5u);
    const u32 word8 = word(rt, src + 8u);
    const u32 wordC = word(rt, src + 0xCu);
    const u32 half10 = load16(src + 0x10u);
    store16(dst, head0);
    store16(dst + 2u, head2);
    store8(dst + 4u, byte4);
    store8(dst + 5u, byte5);
    put(rt, dst + 8u, word8);
    put(rt, dst + 0xCu, wordC);
    store16(dst + 0x10u, half10);
    call_set(rt, ctx, 0x08B3F7CCu, {dst + 0x12u, src + 0x12u, byte4, byte5});
    const u32 word48 = word(rt, src + 0x48u);
    const u32 word4C = word(rt, src + 0x4Cu);
    const u32 word30 = word(rt, src + 0x30u);
    const u32 word34 = word(rt, src + 0x34u);
    const u32 word38 = word(rt, src + 0x38u);
    const u32 word3C = word(rt, src + 0x3Cu);
    const u32 word40 = word(rt, src + 0x40u);
    const u32 word44 = word(rt, src + 0x44u);
    const u32 word28 = word(rt, src + 0x28u);
    put(rt, dst + 0x48u, word48);
    put(rt, dst + 0x4Cu, word4C);
    put(rt, dst + 0x28u, word28);
    put(rt, dst + 0x30u, word30);
    put(rt, dst + 0x34u, word34);
    put(rt, dst + 0x38u, word38);
    put(rt, dst + 0x3Cu, word3C);
    put(rt, dst + 0x40u, word40);
    put(rt, dst + 0x44u, word44);
    ctx.gpr[2] = word48;
    ctx.gpr[3] = word4C;
}
void func_08B62260(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bool tail = false; { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B62178u); G[4] = word(rt, G[2]); G[5] = G[2]; if (G[4] != 0u) { G[3] = word(rt, G[4] + 0x30u); G[2] = 0x432B2B00u; bool native = false; if (G[3] == G[2]) { G[3] = word(rt, G[4] + 0x34u); G[2] = 0x474E5543u; native = G[3] == G[2]; } if (!native) { put(rt, G[5], 0u); G[4] += 0x30u; tail = true; } else { G[2] = word(rt, G[4] + 0x14u); G[3] = G[2] - 1u; if (static_cast<std::int32_t>(G[2]) >= 0) { if (G[3] == 0u) { G[2] = word(rt, G[4] + 0x10u); G[4] += 0x30u; put(rt, G[5], G[2]); tail = true; } else if (static_cast<std::int32_t>(G[3]) >= 0) put(rt, G[4] + 0x14u, G[3]); else { call_here(rt, ctx, 0x08B6459Cu); G[3] = G[2] + 1u; if (G[3] != 0u) put(rt, G[4] + 0x14u, G[3]); else { G[2] = word(rt, G[4] + 0x10u); put(rt, G[4] + 0x14u, G[3]); put(rt, G[5], G[2]); } } } else { G[3] = G[2] + 1u; if (G[3] != 0u) put(rt, G[4] + 0x14u, G[3]); else { G[2] = word(rt, G[4] + 0x10u); put(rt, G[4] + 0x14u, G[3]); put(rt, G[5], G[2]); } } } } } if (tail) jump(ctx, 0x08B733F0u); }
// Pops the head of bucket a1 from the table at self+0x4C. A missing table is allocated by 0x08B35E30 (a1 = 4, a2 = 0x10)
// and stored there. An empty bucket takes a new node from 0x08B35E30 (a1 = 1, a2 = (1 << a1) * 4 + 0x14), which gets a1 at
// +4 and the bit at +8. The node's +0xC and +0x10 are cleared. Returns the node, or 0 when an allocation fails.
void func_08B82260(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    u32 node = 0u;
    bool ok = true;
    u32 table = word(rt, self + 0x4Cu);
    if (table == 0u) {
        table = call_set(rt, ctx, 0x08B35E30u, {self, 4u, 0x10u});
        put(rt, self + 0x4Cu, table);
        ok = table != 0u;
    }
    if (ok) {
        const u32 bit = 1u << (index & 31u);
        const u32 slot = table + (index << 2);
        const u32 head = word(rt, slot);
        if (head != 0u) {
            put(rt, slot, word(rt, head));
            node = head;
        } else {
            node = call_set(rt, ctx, 0x08B35E30u, {self, 1u, (bit << 2) + 0x14u});
            ok = node != 0u;
            if (ok) {
                put(rt, node + 4u, index);
                put(rt, node + 8u, bit);
            }
        }
        if (ok) {
            put(rt, node + 0x10u, 0u);
            put(rt, node + 0xCu, 0u);
        }
    }
    ctx.gpr[2] = ok ? node : 0u;
}
// Allocates a 0x78-byte record (0x08B62344) and initialises it: 0x08BA3678 on the record, then eleven sub-initialisers
// (0x08BA35D8 ... 0x08BA2D18) on its blocks at +0x10, +0x20 ... +0x70 (+0x64, +0x68, +0x6C among them), and clears +0x74.
// The caller's block a0 then gets zero at +0 and +4 and +8, 0x08B9D7E0 is called with (a0, record, 0), and its flag byte
// at +8 becomes 1. Returns a0.
void func_08BA39FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 block = ctx.gpr[4];
    const u32 record = call_set(rt, ctx, 0x08B62344u, {0x78u});
    call_set(rt, ctx, 0x08BA3678u, {record});
    call_set(rt, ctx, 0x08BA35D8u, {record + 0x10u});
    call_set(rt, ctx, 0x08BA34D4u, {record + 0x20u});
    call_set(rt, ctx, 0x08BA33D0u, {record + 0x30u});
    call_set(rt, ctx, 0x08BA32CCu, {record + 0x40u});
    call_set(rt, ctx, 0x08BA31C8u, {record + 0x50u});
    call_set(rt, ctx, 0x08BA30D8u, {record + 0x60u});
    call_set(rt, ctx, 0x08BA2FE8u, {record + 0x64u});
    call_set(rt, ctx, 0x08BA2EF8u, {record + 0x68u});
    call_set(rt, ctx, 0x08BA2E08u, {record + 0x6Cu});
    call_set(rt, ctx, 0x08BA2D18u, {record + 0x70u});
    put(rt, record + 0x74u, 0u);
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    store8(block + 8u, 0u);
    call_set(rt, ctx, 0x08B9D7E0u, {block, record, 0u});
    store8(block + 8u, 1u);
    ctx.gpr[2] = block;
}
void func_08BDA9C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { G[6] = G[5] - G[4]; GuestFrame frame(ctx, 0x30u); G[2] = static_cast<std::int32_t>(G[6]) < 0x10 ? 1u : 0u; G[20] = G[4]; if (G[2] == 0u) { G[2] = G[4] - G[5]; G[2] = G[6] + G[2]; G[17] = G[5]; G[19] = G[6] + G[2]; G[16] = G[5] - 4u; G[18] = G[6] - 8u; G[2] = word(rt, G[20]); for (;;) { G[3] = word(rt, G[20] + 4u); G[10] = word(rt, G[16] - 4u); G[9] = word(rt, G[16]); G[17] -= 8u; put(rt, G[17], G[2]); G[6] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[18]) >> 3); G[8] = G[16]; put(rt, G[17] + 4u, G[3]); G[19] -= 8u; G[4] = G[20]; G[5] = 0u; G[7] = frame.at(0u); put(rt, frame.at(4u), G[9]); G[16] -= 8u; G[18] -= 8u; put(rt, frame.at(0u), G[10]); call_here(rt, ctx, 0x08BDA87Cu); G[2] = static_cast<std::int32_t>(G[19]) < 0x10 ? 1u : 0u; if (G[2] != 0u) break; G[2] = word(rt, G[20]); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08BFA07C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[2] = G[5] - G[4]; G[19] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); G[2] = G[19] << 3; G[17] = G[6]; G[6] = 7u; G[21] = G[5]; G[20] = G[2] + G[17]; G[18] = G[4]; call_here(rt, ctx, 0x08BF8FC0u); G[2] = static_cast<std::int32_t>(G[19]) < 8 ? 1u : 0u; if (G[2] == 0u) { G[16] = 7u; G[7] = G[16]; do { G[8] = G[16]; G[4] = G[18]; G[5] = G[21]; G[6] = G[17]; call_here(rt, ctx, 0x08BF94D8u); G[7] = G[16] << 1; G[16] <<= 2; G[4] = G[17]; G[5] = G[20]; G[6] = G[18]; G[8] = G[16]; call_here(rt, ctx, 0x08BF9FACu); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; G[7] = G[16]; } while (G[2] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C491E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[11] = word(rt, G[7] + 4u); G[3] = word(rt, G[7]); G[6] = sext(G[6], 16); G[7] = word(rt, G[11]); G[2] = G[6] << 8; G[6] <<= 4; G[10] = G[2] - G[6]; G[8] = G[4]; G[6] = G[3] << 2; for (;;) { for (;;) { G[9] = sext(load16(G[8]), 16); G[3] = G[10] + G[7] + G[6]; G[4] = G[9] << 4; G[2] = G[9] << 8; G[2] -= G[4]; G[2] = G[7] + G[2] + G[6]; ctx.fpr[0] = float_at(rt, G[2] + 0x98u); ctx.fpr[1] = float_at(rt, G[3] + 0x98u); if (!(ctx.fpr[0] < ctx.fpr[1])) break; G[8] += 2u; } G[5] -= 2u; for (;;) { G[4] = load16(G[5]); G[2] = sext(G[4], 16); G[3] = G[2] << 8; G[2] <<= 4; G[3] -= G[2]; G[3] = G[7] + G[3] + G[6]; ctx.fpr[0] = float_at(rt, G[3] + 0x98u); if (!(ctx.fpr[1] < ctx.fpr[0])) break; G[5] -= 2u; } G[2] = G[8] < G[5] ? 1u : 0u; if (G[2] == 0u) break; store16(G[8], G[4]); G[8] += 2u; store16(G[5], G[9]); G[7] = word(rt, G[11]); } G[2] = G[8]; }
void func_08C56A90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[18] = G[6]; G[6] = 1u; G[17] = G[5]; G[5] = G[16]; put(rt, G[4] + 4u, 0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); if (G[2] != 0u) { G[3] = word(rt, G[16]); G[5] = G[17]; G[2] = word(rt, G[3] - 0xCu); G[2] = G[16] + G[2]; G[4] = word(rt, G[2] + 0x78u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x20u); G[6] = G[18]; call_here(rt, ctx, G[2]); put(rt, G[16] + 4u, G[2]); if (G[18] != G[2]) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u); G[5] |= 6u; call_here(rt, ctx, 0x08C54CFCu); } } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C72CF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x50u); G[16] = G[4]; G[4] = frame.at(0x20u); G[3] = word(rt, G[5]); G[2] = word(rt, G[6]); G[8] = word(rt, G[6] + 4u); G[9] = word(rt, G[6] + 8u); G[10] = word(rt, G[6] + 0xCu); G[15] = word(rt, G[6] + 0x1Cu); G[11] = word(rt, G[6] + 0x10u); G[12] = word(rt, G[6] + 0x14u); G[13] = word(rt, G[6] + 0x18u); G[14] = word(rt, G[3] + 0x14u); put(rt, frame.at(0u), G[2]); G[6] = frame.at(0u); put(rt, frame.at(4u), G[8]); put(rt, frame.at(8u), G[9]); put(rt, frame.at(0xCu), G[10]); put(rt, frame.at(0x10u), G[11]); put(rt, frame.at(0x14u), G[12]); put(rt, frame.at(0x18u), G[13]); put(rt, frame.at(0x1Cu), G[15]); call_here(rt, ctx, G[14]); G[2] = G[16]; G[4] = word(rt, frame.at(0x24u)); G[5] = word(rt, frame.at(0x28u)); G[6] = word(rt, frame.at(0x2Cu)); G[7] = word(rt, frame.at(0x30u)); G[8] = word(rt, frame.at(0x34u)); G[9] = word(rt, frame.at(0x38u)); G[10] = word(rt, frame.at(0x3Cu)); G[3] = word(rt, frame.at(0x20u)); put(rt, G[16] + 4u, G[4]); put(rt, G[16], G[3]); put(rt, G[16] + 8u, G[5]); put(rt, G[16] + 0xCu, G[6]); put(rt, G[16] + 0x10u, G[7]); put(rt, G[16] + 0x14u, G[8]); put(rt, G[16] + 0x18u, G[9]); put(rt, G[16] + 0x1Cu, G[10]); } G[16] = s0; }
void func_08C74398(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { G[2] = 0x3FFF0000u; G[6] = 0x3FFFFFFCu; GuestFrame frame(ctx, 0x10u); G[3] = G[6] < G[4] ? 1u : 0u; G[16] = G[4]; if (G[3] != 0u) { G[4] = 0x08CB585Cu; call_here(rt, ctx, 0x08B5ADDCu); } else { G[2] = G[5] < G[4] ? 1u : 0u; G[3] = G[5] << 1; bool grow; if (G[2] != 0u) { G[2] = G[4] < G[3] ? 1u : 0u; if (G[2] != 0u) G[16] = G[3]; G[3] = G[16] + 0x1Du; G[2] = G[3] < 0x1001u ? 1u : 0u; G[4] = G[16] + 0xDu; grow = G[2] == 0u; } else { G[3] = G[16] + 0x1Du; G[2] = G[3] < 0x1001u ? 1u : 0u; G[4] = G[16] + 0xDu; grow = G[2] == 0u; } if (grow) { G[2] = G[5] < G[16] ? 1u : 0u; const bool page = G[2] != 0u; G[2] = G[3] & 0xFFFu; if (page) { G[3] = 0x1000u - G[2]; G[16] += G[3]; G[2] = G[6] < G[16] ? 1u : 0u; G[4] = G[16] + 0xDu; if (G[2] != 0u) { G[2] = 0x40000000u; G[16] = G[6]; G[4] = 0x40000009u; } } } call_here(rt, ctx, 0x08B62344u); put(rt, G[2] + 4u, G[16]); } } G[16] = s0; }
void func_08C793C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4] + 0xACu; G[19] = 0x08CE0000u; G[17] = G[4]; G[4] = G[16]; G[18] = G[17] + 8u; call_here(rt, ctx, 0x08B65660u); G[5] = 0x08CDC2F8u; G[3] = word(rt, G[5] + 4u); store8(G[16] + 0x74u, 0u); G[2] = word(rt, G[3] - 0xCu); G[4] = word(rt, G[5] + 8u); put(rt, G[16] + 0x70u, 0u); G[2] = G[17] + G[2]; put(rt, G[2], G[4]); G[2] = 0x08CDC314u; put(rt, G[17], G[2]); G[2] = 0x08CDC328u; put(rt, G[17] + 0xACu, G[2]); G[4] = G[18]; store8(G[16] + 0x75u, 0u); put(rt, G[16] + 0x78u, 0u); put(rt, G[16] + 0x7Cu, 0u); put(rt, G[16] + 0x80u, 0u); put(rt, G[16] + 0x84u, 0u); put(rt, G[17] + 4u, 0u); call_here(rt, ctx, 0x08C771D4u); G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x08C54A7Cu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_211
} // namespace gt::game

#define HOT211(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_211::name, gt::ReturnKind::kind)
HOT211(0x08844478u, func_08844478, Word);
HOT211(0x088881C8u, func_088881C8, Word);
// HOT211(0x08937CA0u, func_08937CA0, Word);  // no comparable synthetic case yet
HOT211(0x08970E44u, func_08970E44, Word);
HOT211(0x08971948u, func_08971948, Word);
// HOT211(0x08978B04u, func_08978B04, Word);  // no comparable synthetic case yet
HOT211(0x089A2234u, func_089A2234, Word);
// HOT211(0x08A2AB38u, func_08A2AB38, Word);  // no comparable synthetic case yet
HOT211(0x08B8D8B4u, func_08B8D8B4, Word);
HOT211(0x08B9C078u, func_08B9C078, Word);
HOT211(0x08BA76B8u, func_08BA76B8, Word);
HOT211(0x08BA7C74u, func_08BA7C74, Word);
// HOT211(0x08BF0570u, func_08BF0570, Word);  // no comparable synthetic case yet
HOT211(0x08C01CE4u, func_08C01CE4, Word);
// HOT211(0x08C25A3Cu, func_08C25A3C, Word);  // no comparable synthetic case yet
HOT211(0x08846374u, func_08846374, Word);
HOT211(0x08848D00u, func_08848D00, Word);
HOT211(0x0884F5BCu, func_0884F5BC, Word);
HOT211(0x08A2DC28u, func_08A2DC28, Word);
HOT211(0x08937F60u, func_08937F60, Word);
HOT211(0x089711DCu, func_089711DC, Word);
HOT211(0x08971294u, func_08971294, Word);
HOT211(0x08A0E284u, func_08A0E284, Word);
HOT211(0x08A0E33Cu, func_08A0E33C, Word);
HOT211(0x08A0E3F4u, func_08A0E3F4, Word);
HOT211(0x08A0E4ACu, func_08A0E4AC, Word);
HOT211(0x08972420u, func_08972420, Word);
HOT211(0x08972650u, func_08972650, Word);
HOT211(0x089A04A0u, func_089A04A0, Word);
HOT211(0x089A0558u, func_089A0558, Word);
// HOT211(0x08978BBCu, func_08978BBC, Word);  // no comparable synthetic case yet
// HOT211(0x089A22ECu, func_089A22EC, Word);  // no comparable synthetic case yet
// HOT211(0x08A2ABF0u, func_08A2ABF0, Word);  // no comparable synthetic case yet
// HOT211(0x08A2ACA8u, func_08A2ACA8, Word);  // no comparable synthetic case yet
HOT211(0x08B93C20u, func_08B93C20, Word);
HOT211(0x08B946E4u, func_08B946E4, Word);
// HOT211(0x08BBC804u, func_08BBC804, Word);  // no comparable synthetic case yet
HOT211(0x08BA8D90u, func_08BA8D90, Word);
HOT211(0x08BC0750u, func_08BC0750, Word);
// HOT211(0x08BA8FB0u, func_08BA8FB0, Word);  // no comparable synthetic case yet
HOT211(0x08BC08E4u, func_08BC08E4, Word);
HOT211(0x08BDC0D0u, func_08BDC0D0, Word);
// HOT211(0x08C08E1Cu, func_08C08E1C, Word);  // no comparable synthetic case yet
// HOT211(0x08C13230u, func_08C13230, Word);  // no comparable synthetic case yet
HOT211(0x08C1AA80u, func_08C1AA80, Word);
HOT211(0x08C1B2BCu, func_08C1B2BC, Word);
// HOT211(0x08C2CDC4u, func_08C2CDC4, Word);  // no comparable synthetic case yet
// HOT211(0x08C37E8Cu, func_08C37E8C, Word);  // no comparable synthetic case yet
HOT211(0x088898DCu, func_088898DC, Word);
HOT211(0x08857BECu, func_08857BEC, Word);
// HOT211(0x0885DF24u, func_0885DF24, Word);  // no comparable synthetic case yet
HOT211(0x0887051Cu, func_0887051C, Word);
// HOT211(0x0887F704u, func_0887F704, Word);  // no comparable synthetic case yet
HOT211(0x08884C80u, func_08884C80, Word);
// HOT211(0x0888B748u, func_0888B748, Word);  // no comparable synthetic case yet
HOT211(0x08890CC8u, func_08890CC8, Word);
HOT211(0x088B5534u, func_088B5534, Word);
// HOT211(0x088E7A04u, func_088E7A04, Word);  // no comparable synthetic case yet
HOT211(0x088F0AD8u, func_088F0AD8, Word);
HOT211(0x08909468u, func_08909468, DoubleWord);
HOT211(0x0890EFC0u, func_0890EFC0, Word);
HOT211(0x0892F8A4u, func_0892F8A4, Word);
HOT211(0x089AFE84u, func_089AFE84, Word);
HOT211(0x089B05F8u, func_089B05F8, Word);
// HOT211(0x089BA420u, func_089BA420, Word);  // no comparable synthetic case yet
HOT211(0x089D4968u, func_089D4968, Word);
HOT211(0x089DB14Cu, func_089DB14C, Word);
HOT211(0x089DEE70u, func_089DEE70, Word);
HOT211(0x08A25A9Cu, func_08A25A9C, Word);
HOT211(0x08A2E410u, func_08A2E410, Word);
// HOT211(0x08A33C70u, func_08A33C70, Word);  // no comparable synthetic case yet
// HOT211(0x08A3523Cu, func_08A3523C, Word);  // no comparable synthetic case yet
HOT211(0x08A947F0u, func_08A947F0, Word);
// HOT211(0x08AB5620u, func_08AB5620, Word);  // no comparable synthetic case yet
// HOT211(0x08ABD034u, func_08ABD034, Word);  // no comparable synthetic case yet
HOT211(0x08AC187Cu, func_08AC187C, Word);
HOT211(0x08AE1280u, func_08AE1280, Word);
HOT211(0x08AF1378u, func_08AF1378, Word);
HOT211(0x08AF80BCu, func_08AF80BC, Word);
HOT211(0x08B112FCu, func_08B112FC, Word);
HOT211(0x08B2A034u, func_08B2A034, Word);
HOT211(0x08B2C8A0u, func_08B2C8A0, Word);
// HOT211(0x08B301C4u, func_08B301C4, Word);  // no comparable synthetic case yet
HOT211(0x08B3E7FCu, func_08B3E7FC, Word);
// HOT211(0x08B62260u, func_08B62260, Word);  // no comparable synthetic case yet
HOT211(0x08B82260u, func_08B82260, Word);
HOT211(0x08BA39FCu, func_08BA39FC, Word);
HOT211(0x08BDA9C8u, func_08BDA9C8, Word);
HOT211(0x08BFA07Cu, func_08BFA07C, Word);
// HOT211(0x08C491E4u, func_08C491E4, Word);  // no comparable synthetic case yet
// HOT211(0x08C56A90u, func_08C56A90, Word);  // no comparable synthetic case yet
// HOT211(0x08C72CF8u, func_08C72CF8, Word);  // no comparable synthetic case yet
HOT211(0x08C74398u, func_08C74398, Word);
HOT211(0x08C793C0u, func_08C793C0, Word);
