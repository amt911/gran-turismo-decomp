// Hot batch 248: sixty-four- and sixty-five-instruction functions no route reaches, written by hand from `tools.disasm` and
// verified by synthetic cases (variable-length reads, stream reads, destructors and handle-guarded calls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_248 {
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

// 0x08AE5C60 (a0 = the stream object): reads a tag byte, then a length in 7-bit groups through the object's read function (+0x34),
// and up to 256 bytes into the frame. Tag 0x2F sets the object's byte at +0x55 and returns 1; tag 0x51 packs the first three frame bytes
// and stores their quotient by the signed half at +0x3E as a float at +0x50, returning the packed value; any other tag returns the first byte.
void func_08AE5C60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x120u); put(rt, frame.at(0x110u), G[20]); put(rt, frame.at(0x108u), G[18]); G[18] = G[4]; put(rt, frame.at(0x100u), G[16]); put(rt, frame.at(0x114u), G[31]); put(rt, frame.at(0x10Cu), G[19]); put(rt, frame.at(0x104u), G[17]); G[2] = word(rt, G[4] + 0x34u); G[16] = 0u; call_here(rt, ctx, G[2]); G[20] = G[2]; do { G[2] = word(rt, G[18] + 0x34u); G[4] = G[18]; call_here(rt, ctx, G[2]); G[4] = G[2] & 0x80u; G[3] = G[16] << 7; G[2] &= 0x7Fu; G[16] = G[3] | G[2]; } while (G[4] != 0u); G[19] = G[16]; G[3] = G[16] < 0x101u ? 1u : 0u; G[2] = 0x100u; if (G[3] == 0u) G[19] = G[2]; G[17] = 0u; if (static_cast<std::int32_t>(G[19]) > 0) { do { G[2] = word(rt, G[18] + 0x34u); G[16] = frame.at(0u) + G[17]; G[4] = G[18]; G[17] += 1u; call_here(rt, ctx, G[2]); G[3] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; store8(G[16], G[2]); } while (G[3] != 0u); } G[2] = 0x2Fu; if (G[20] == G[2]) { G[2] = 0x51u; G[2] = 1u; store8(G[18] + 0x55u, G[2]); goto done; } G[2] = 0x51u; { const bool rate = G[20] == G[2]; G[2] = load8(frame.at(0u)); if (rate) { G[3] = load8(frame.at(1u)); G[4] = load8(frame.at(2u)); G[2] <<= 16; G[3] <<= 8; G[5] = sext(load16(G[18] + 0x3Eu), 16); G[2] |= G[3]; G[2] |= G[4]; ctx.fpr[3] = std::bit_cast<float>(G[5]); ctx.fpr[1] = std::bit_cast<float>(G[2]); ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(G[5])); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[2])); ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[2]; put_float(rt, G[18] + 0x50u, ctx.fpr[0]); } } done: G[20] = word(rt, frame.at(0x110u)); G[19] = word(rt, frame.at(0x10Cu)); G[18] = word(rt, frame.at(0x108u)); G[17] = word(rt, frame.at(0x104u)); G[16] = word(rt, frame.at(0x100u)); } } }

void func_08BDD458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC5FC0u; put(rt, frame.at(0x10u), G[20]); G[20] = G[4] + 0x264u; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, G[4], G[2]); if (G[20] != 0u) { G[17] = G[4] + 0x2E8u; G[2] = G[16] + 0x1E0u; if (G[20] == G[17]) goto second; G[18] = G[4] + 0x2BCu; G[19] = 3u; G[2] = word(rt, G[18]); for (;;) { G[17] -= 0x2Cu; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[17]; G[18] -= 0x2Cu; call_here(rt, ctx, G[3]); if (G[19] == 0u) break; G[2] = word(rt, G[18]); } } G[2] = G[16] + 0x1E0u; second: if (G[2] == 0u) goto fill; G[17] = G[20]; if (G[2] != G[20]) { G[18] = G[16] + 0x238u; G[19] = 3u; G[2] = word(rt, G[18]); for (;;) { G[17] -= 0x2Cu; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[17]; G[18] -= 0x2Cu; call_here(rt, ctx, G[3]); if (G[19] == 0u) break; G[2] = word(rt, G[18]); } } fill: G[2] = 0x08CC6130u; put(rt, G[16] + 0x10u, G[2]); G[4] = G[16]; for (const std::uint32_t offset : {0x1A0u, 0x174u, 0x144u, 0x118u, 0xECu, 0xC0u, 0x94u, 0x68u, 0x3Cu}) put(rt, G[16] + offset, G[2]); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08925F98u); } }
// 0x08C5693C (a0 = the object, a1 = a destination, a2 = a limit): calls func_08C55FDC(frame byte, object, 1); when its byte is set, the
// object's source (begin..end bytes, or the virtual at +0x1C when empty) gives a count, and the virtual at +0x20 copies min(limit, count)
// into the destination; a count of -1 sets bit 1 of the block's flags via func_08C54CFC. Returns the object's word at +4.
void func_08C5693C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], destination = ctx.gpr[5], limit = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    ctx.gpr[16] = object;
    ctx.gpr[17] = destination;
    put(rt, frame.at(0x10u), limit);
    put(rt, object + 4u, 0u);
    call_set(rt, ctx, 0x08C55FDCu, {frame.at(0u), object, 1u});
    if (load8(frame.at(0u)) != 0u) {
        const u32 base = object + word(rt, word(rt, object) - 0xCu);
        const u32 source = word(rt, base + 0x78u);
        const u32 count = word(rt, source + 0xCu) - word(rt, source + 0x8u);
        u32 n = count;
        if (count == 0u) n = call_indirect(rt, ctx, word(rt, word(rt, source) + 0x1Cu), {source});
        if (static_cast<s32>(n) > 0) {
            const u32 now = object + word(rt, word(rt, object) - 0xCu);
            const u32 obj = word(rt, now + 0x78u);
            const u32 minimum = static_cast<s32>(limit) < static_cast<s32>(n) ? limit : n;
            const u32 copied = call_indirect(rt, ctx, word(rt, word(rt, obj) + 0x20u), {obj, destination, minimum});
            put(rt, object + 4u, copied);
        } else if (static_cast<s32>(n) == -1) {
            const u32 block = object + word(rt, word(rt, object) - 0xCu);
            call_set(rt, ctx, 0x08C54CFCu, {block, word(rt, block + 0x14u) | 2u});
        }
    }
    ctx.gpr[2] = word(rt, object + 4u);
}

// 0x0882AC68 (a3 = an array of three object pointers, a2 = a count): when a2 >= 3 (signed) it runs func_088297A8 into a frame word,
// takes func_088294D0 of that word as a handle, releases the frame word through func_08A5B9EC, then calls the first object's virtual +0x3C
// and the second and third objects' virtual +0x30 (each asserted non-null), and finally func_0885F6EC(handle, first, second, third).
void func_0882AC68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}});
    const u32 array = ctx.gpr[7];
    ctx.gpr[17] = array;
    ctx.gpr[6] = static_cast<s32>(ctx.gpr[6]) < 3 ? 1u : 0u;
    if (ctx.gpr[6] != 0u) return;
    call_set(rt, ctx, 0x088297A8u, {frame.at(0u)});
    const u32 source = word(rt, frame.at(0u));
    ctx.gpr[16] = source;
    if (source == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 handle = call_set(rt, ctx, 0x088294D0u, {source});
    ctx.gpr[20] = handle;
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    const u32 item0 = word(rt, array);
    ctx.gpr[16] = item0;
    if (item0 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
    const u32 first = call_indirect(rt, ctx, word(rt, word(rt, item0) + 0x3Cu), {item0});
    ctx.gpr[19] = first;
    const u32 item1 = word(rt, array + 4u);
    ctx.gpr[16] = item1;
    if (item1 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
    const u32 second = call_indirect(rt, ctx, word(rt, word(rt, item1) + 0x30u), {item1});
    ctx.gpr[18] = second;
    const u32 item2 = word(rt, array + 8u);
    ctx.gpr[16] = item2;
    if (item2 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
    const u32 third = call_indirect(rt, ctx, word(rt, word(rt, item2) + 0x30u), {item2});
    call_set(rt, ctx, 0x0885F6ECu, {handle, first, second, third});
}

// 0x0882B13C: the same as 0x0882AC68 (the count test, the frame word, the three objects) with the first object's virtual at +0x30
// too, and func_0885E6F8(handle, first, second, third) at the end.
void func_0882B13C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}});
    const u32 array = ctx.gpr[7];
    ctx.gpr[17] = array;
    ctx.gpr[6] = static_cast<s32>(ctx.gpr[6]) < 3 ? 1u : 0u;
    if (ctx.gpr[6] != 0u) return;
    call_set(rt, ctx, 0x088297A8u, {frame.at(0u)});
    const u32 source = word(rt, frame.at(0u));
    ctx.gpr[16] = source;
    if (source == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 handle = call_set(rt, ctx, 0x088294D0u, {source});
    ctx.gpr[20] = handle;
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    const u32 item0 = word(rt, array);
    ctx.gpr[16] = item0;
    if (item0 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
    const u32 first = call_indirect(rt, ctx, word(rt, word(rt, item0) + 0x30u), {item0});
    ctx.gpr[19] = first;
    const u32 item1 = word(rt, array + 4u);
    ctx.gpr[16] = item1;
    if (item1 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
    const u32 second = call_indirect(rt, ctx, word(rt, word(rt, item1) + 0x30u), {item1});
    ctx.gpr[18] = second;
    const u32 item2 = word(rt, array + 8u);
    ctx.gpr[16] = item2;
    if (item2 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
    const u32 third = call_indirect(rt, ctx, word(rt, word(rt, item2) + 0x30u), {item2});
    call_set(rt, ctx, 0x0885E6F8u, {handle, first, second, third});
}

// 0x08842804 (a0 = an output block, a2 = a count, a3 = an array of object pointers): func_088418B4 fills a frame word, which is
// checked and turned into an entry through func_0884177C; two queries (func_08AB9C, func_08AB74) bound a table index, and when the count
// is positive the first array object's virtual +0x3C result replaces that index. The table's halfword there is byte-swapped to a signed
// value, passed to func_08A85B1C, and the result is released into the output block when it is not the frame word.
void func_08842804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); G[17] = frame.at(4u); put(rt, frame.at(0x20u), G[20]); G[20] = G[4]; G[4] = G[17]; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[7]; put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[18] = G[6]; call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[4] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x0888EB74u); G[3] = G[2]; if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[19]); G[4] = 0x08C9C520u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[2]; } G[2] = 0u; G[3] = static_cast<std::int32_t>(G[3]) > 0 ? G[3] : 0u; G[3] <<= 1; G[3] += G[17]; G[5] = load16(G[3] + 0x70u); G[4] = frame.at(0u); G[5] = __builtin_bswap32(G[5]); G[5] = sra(G[5], 16); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[20]; if (G[20] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

// 0x0881F0D8 (a0 = a destination block, a2 = a count, a3 = an array of object pointers): with a positive count, func_0881BD98 fills a
// frame word, func_0881B068 of its object gives a block that receives the virtual +0x50 result of the array's first object (in +0x18 and
// +0x1C). With a count <= 0 the frame-word object's +0x18 / +0x1C pair goes to func_08A5DEE8, then the destination is released.
void func_0881F0D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); G[18] = G[7]; put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08C90000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C98EFCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x18u, G[2]); put(rt, G[17] + 0x1Cu, G[3]); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C90000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[6] = word(rt, G[16] + 0x18u); G[7] = word(rt, G[16] + 0x1Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5DEE8u); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

void func_0896E8F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[20]); G[20] = frame.at(8u); put(rt, frame.at(0x2Cu), G[19]); G[19] = G[4]; G[4] = G[20]; put(rt, frame.at(0x28u), G[18]); G[18] = frame.at(0x14u); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x34u), G[31]); G[17] = frame.at(4u); call_here(rt, ctx, 0x08969244u); G[4] = 0x08CA2880u; G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[6] = frame.at(0x10u); G[5] = frame.at(0xCu); call_here(rt, ctx, 0x0896B7ACu); G[5] = 2u; G[4] = G[18]; call_here(rt, ctx, 0x08A98C1Cu); G[2] = word(rt, frame.at(0x14u)); ctx.fpr[12] = float_at(rt, frame.at(0xCu)); G[4] = G[17]; G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A87EECu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, frame.at(0x14u)); ctx.fpr[12] = float_at(rt, frame.at(0x10u)); G[4] = frame.at(0u); G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A87EECu); G[16] += 4u; G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(0x14u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// 0x0897930C (a0 = an output block, a2 = 2 required, a3 = an array of two object pointers): func_08978000 fills a frame word that must be
// non-null; each array object's virtual +0x3C gives a value; func_089771F4(status, first, second) returns a float, which goes to
// func_08A87EEC; the frame word is then released into the output block when it is not that block, and both frame words are released.
// Returns 2 when a2 is not 2.
void func_0897930C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], array = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {17u, 0x14u}, {31u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {16u, 0x10u}});
    ctx.gpr[2] = 2u;
    if (ctx.gpr[6] != 2u) return;
    ctx.gpr[19] = object;
    ctx.gpr[17] = array;
    ctx.gpr[21] = frame.at(4u);
    call_set(rt, ctx, 0x08978000u, {frame.at(4u)});
    const u32 status = word(rt, frame.at(4u));
    ctx.gpr[20] = status;
    if (status == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2F94u});
    const u32 item0 = word(rt, array);
    ctx.gpr[16] = item0;
    if (item0 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2F84u});
    const u32 first = call_indirect(rt, ctx, word(rt, word(rt, item0) + 0x3Cu), {item0});
    ctx.gpr[18] = first;
    const u32 item1 = word(rt, array + 4u);
    ctx.gpr[16] = item1;
    if (item1 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2F84u});
    const u32 second = call_indirect(rt, ctx, word(rt, word(rt, item1) + 0x3Cu), {item1});
    call_set(rt, ctx, 0x089771F4u, {status, first, second});
    ctx.fpr[12] = ctx.fpr[0];
    const GuestResult printed = call_guest(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {ctx.fpr[12]});
    ctx.gpr[2] = printed.v0;
    ctx.gpr[3] = printed.v1;
    ctx.fpr[0] = printed.f0;
    const u32 produced = word(rt, frame.at(0u));
    if (object != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {object, produced});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}
// 0x08979410 (a0 = an output block, a2 = 2 required, a3 = an array of two object pointers): the same as 0x0897930C (func_08978000 into a
// frame word, the two array objects' virtuals +0x3C, the release of the frame words) with func_08977290(status, first, second) in place of
// func_089771F4, and the float result passed to func_08A87EEC. Returns 2 when a2 is not 2.
void func_08979410(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], array = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {17u, 0x14u}, {31u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {16u, 0x10u}});
    ctx.gpr[2] = 2u;
    if (ctx.gpr[6] != 2u) return;
    ctx.gpr[19] = object;
    ctx.gpr[17] = array;
    ctx.gpr[21] = frame.at(4u);
    call_set(rt, ctx, 0x08978000u, {frame.at(4u)});
    const u32 status = word(rt, frame.at(4u));
    ctx.gpr[20] = status;
    if (status == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2F94u});
    const u32 item0 = word(rt, array);
    ctx.gpr[16] = item0;
    if (item0 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2F84u});
    const u32 first = call_indirect(rt, ctx, word(rt, word(rt, item0) + 0x3Cu), {item0});
    ctx.gpr[18] = first;
    const u32 item1 = word(rt, array + 4u);
    ctx.gpr[16] = item1;
    if (item1 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2F84u});
    const u32 second = call_indirect(rt, ctx, word(rt, word(rt, item1) + 0x3Cu), {item1});
    call_set(rt, ctx, 0x08977290u, {status, first, second});
    ctx.fpr[12] = ctx.fpr[0];
    const GuestResult printed = call_guest(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {ctx.fpr[12]});
    ctx.gpr[2] = printed.v0;
    ctx.gpr[3] = printed.v1;
    ctx.fpr[0] = printed.f0;
    const u32 produced = word(rt, frame.at(0u));
    if (object != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {object, produced});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

// 0x0899F4C8 (a0 = the object, a2 = a mode 0 or 1, a3 = a pointer to the object's list): mode 0 reads the bit 3 of the word at +0x13C of the
// first object func_0899DD60 finds and passes it to func_08A85B1C, releasing the output block into the object's block when it is not the
// frame word; mode 1 takes the first object's virtual +0x3C result, sets bit 3 of the word at +0x13C to (result != 0). Any other mode returns 1.
void func_0899F4C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], mode = ctx.gpr[6], array = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {18u, 0x18u}});
    ctx.gpr[17] = object;
    ctx.gpr[16] = array;
    if (mode == 0u) {
        ctx.gpr[18] = frame.at(4u);
        call_set(rt, ctx, 0x0899DD60u, {frame.at(4u)});
        const u32 first = word(rt, frame.at(4u));
        ctx.gpr[16] = first;
        if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA496Cu});
        const u32 bit = (word(rt, first + 0x13Cu) >> 3) & 1u;
        call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), bit});
        if (object != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, frame.at(0u))});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    } else if (mode == 1u) {
        ctx.gpr[18] = frame.at(4u);
        call_set(rt, ctx, 0x0899DD60u, {frame.at(4u)});
        const u32 owner = word(rt, frame.at(4u));
        ctx.gpr[17] = owner;
        if (owner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA496Cu});
        const u32 item = word(rt, array);
        ctx.gpr[16] = item;
        if (item == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA485Cu});
        const u32 result = call_indirect(rt, ctx, word(rt, word(rt, item) + 0x3Cu), {item});
        put(rt, owner + 0x13Cu, ins(word(rt, owner + 0x13Cu), result != 0u ? 1u : 0u, 3u));
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    } else {
        ctx.gpr[2] = 1u;
    }
}

void func_089ADF70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x28u), G[18]); G[18] = frame.at(8u); put(rt, frame.at(0x30u), G[20]); G[20] = G[4]; G[4] = G[18]; put(rt, frame.at(0x2Cu), G[19]); G[19] = frame.at(0x14u); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x34u), G[31]); G[17] = frame.at(4u); call_here(rt, ctx, 0x089AB370u); G[4] = 0x08CA50C4u; G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[6] = frame.at(0x10u); G[4] = G[16]; G[5] = frame.at(0xCu); call_here(rt, ctx, 0x089AA95Cu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = 2u; G[4] = G[19]; call_here(rt, ctx, 0x08A98C1Cu); G[2] = word(rt, frame.at(0x14u)); ctx.fpr[12] = float_at(rt, frame.at(0xCu)); G[4] = G[17]; G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A87EECu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, frame.at(0x14u)); ctx.fpr[12] = float_at(rt, frame.at(0x10u)); G[4] = frame.at(0u); G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A87EECu); G[16] += 4u; G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[20]; if (G[20] != G[19]) { G[5] = word(rt, frame.at(0x14u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
void func_089F8D94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); G[19] = G[6]; put(rt, frame.at(8u), G[18]); G[18] = G[5] << 6; put(rt, frame.at(4u), G[17]); G[17] = G[5]; G[5] = G[6]; put(rt, frame.at(0u), G[16]); G[16] = G[4]; G[20] = G[16] + 0xA8u; put(rt, frame.at(0x14u), G[31]); G[4] = word(rt, G[4] + 0xA8u); G[4] += G[18]; G[4] += 0x20u; call_here(rt, ctx, 0x089FB570u); G[4] = word(rt, G[16] + 0xA8u); G[2] = G[18] + G[4]; G[3] = word(rt, G[2] + 8u); G[5] = G[17] - 1u; if (G[3] == 0u) { G[2] = G[5] << 6; G[4] += G[2]; if (static_cast<std::int32_t>(G[5]) >= 0) { G[3] = word(rt, G[4] + 8u); G[2] = 1u; G[4] += 0x20u; G[5] = G[19]; if (G[3] == G[2]) call_here(rt, ctx, 0x089FB570u); } } G[16] = word(rt, G[20]); G[3] = 1u; G[2] = G[18] + G[16]; G[4] = word(rt, G[2] + 8u); G[5] = G[17] + 1u; if (G[4] != G[3]) goto plain; G[2] = word(rt, G[20] + 4u); G[3] = G[5] << 6; G[2] -= G[16]; G[2] = sra(G[2], 6); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = G[16] + G[3]; if (G[2] == 0u) goto plain; G[2] = word(rt, G[4] + 8u); G[5] = G[19]; G[4] += 0x20u; if (G[2] != 0u) goto plain; G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); goto tail; plain: G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } return; tail: jump(ctx, 0x089FB570u); } }
void func_089F8E98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); G[20] = G[6]; put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); G[18] = G[5]; put(rt, frame.at(4u), G[17]); G[17] = G[5] << 6; G[5] = G[6]; put(rt, frame.at(0u), G[16]); G[16] = G[4]; G[19] = G[16] + 0xA8u; put(rt, frame.at(0x14u), G[31]); G[4] = word(rt, G[4] + 0xA8u); G[4] += G[17]; G[4] += 0x30u; call_here(rt, ctx, 0x089FB570u); G[4] = word(rt, G[16] + 0xA8u); G[2] = G[17] + G[4]; G[3] = word(rt, G[2] + 8u); G[2] = 1u; G[5] = G[18] - 1u; if (G[3] == G[2]) { G[2] = G[5] << 6; G[4] += G[2]; if (static_cast<std::int32_t>(G[5]) >= 0) { G[2] = word(rt, G[4] + 8u); G[5] = G[20]; G[4] += 0x30u; if (G[2] == 0u) call_here(rt, ctx, 0x089FB570u); } } G[16] = word(rt, G[19]); G[2] = G[17] + G[16]; G[3] = word(rt, G[2] + 8u); G[5] = G[18] + 1u; if (G[3] != 0u) goto plain; G[2] = word(rt, G[19] + 4u); G[3] = G[5] << 6; G[2] -= G[16]; G[2] = sra(G[2], 6); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = G[16] + G[3]; if (G[2] == 0u) goto plain; G[3] = word(rt, G[4] + 8u); G[2] = 1u; G[4] += 0x30u; G[5] = G[20]; if (G[3] != G[2]) goto plain; G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); goto tail; plain: G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } return; tail: jump(ctx, 0x089FB570u); } }
void func_08A6DA50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[19]); G[19] = G[5]; put(rt, frame.at(0x28u), G[18]); G[18] = frame.at(8u); put(rt, frame.at(0x24u), G[17]); G[17] = G[4]; G[4] = 0x08CB06B8u; put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x20u), G[16]); G[16] = word(rt, G[7]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(4u); call_here(rt, ctx, G[2]); G[4] = word(rt, G[17] + 0x14u); G[2] = word(rt, frame.at(4u)); G[7] = frame.at(0x10u); G[16] = word(rt, G[4] - 0xCu); G[5] = G[2]; put(rt, frame.at(0xCu), G[16]); G[17] = word(rt, G[2] - 0xCu); G[2] = frame.at(0xCu); G[3] = G[17] < G[16] ? 1u : 0u; if (G[3] == 0u) G[7] = G[2]; put(rt, frame.at(0x10u), G[17]); G[16] -= G[17]; G[6] = word(rt, G[7]); call_here(rt, ctx, 0x08B36170u); if (G[2] != 0u) G[16] = G[2]; G[4] = G[18]; G[5] = static_cast<std::int32_t>(G[16]) > 0 ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
void func_08A6DD60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[19]); G[19] = G[5]; put(rt, frame.at(0x28u), G[18]); G[18] = frame.at(8u); put(rt, frame.at(0x24u), G[17]); G[17] = G[4]; G[4] = 0x08CB06B8u; put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x20u), G[16]); G[16] = word(rt, G[7]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(4u); call_here(rt, ctx, G[2]); G[4] = word(rt, G[17] + 0x14u); G[2] = word(rt, frame.at(4u)); G[7] = frame.at(0x10u); G[16] = word(rt, G[4] - 0xCu); G[5] = G[2]; put(rt, frame.at(0xCu), G[16]); G[17] = word(rt, G[2] - 0xCu); G[2] = frame.at(0xCu); G[3] = G[17] < G[16] ? 1u : 0u; if (G[3] == 0u) G[7] = G[2]; put(rt, frame.at(0x10u), G[17]); G[16] -= G[17]; G[6] = word(rt, G[7]); call_here(rt, ctx, 0x08B36170u); if (G[2] != 0u) G[16] = G[2]; G[4] = G[18]; G[5] = static_cast<std::int32_t>(G[16]) < 1 ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// 0x08A781D4 (a0 = a destination list node, a1 = a source list node): returns the destination when they are the same. Otherwise it releases the
// destination's +0x10 block (func_08A5B8B0 first, then func_08C25BFC / func_08A5BC54 on it), copies the source's +0xC, and rebuilds the
// destination's +0x10 as a new 0x240-byte block (func_08A5BC20) when the source has a +0x10 node, linking the copied nodes' +0x8 and +0xC chains.
// Returns the destination.
void func_08A781D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dst = ctx.gpr[4], src = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {31u, 0xCu}, {16u, 0x0u}});
    ctx.gpr[18] = dst;
    ctx.gpr[17] = src;
    if (dst == src) {
        ctx.gpr[2] = dst;
        return;
    }
    call_set(rt, ctx, 0x08A5B8B0u, {dst});
    put(rt, dst + 0xCu, word(rt, src + 0xCu));
    const u32 old = word(rt, dst + 0x10u);
    ctx.gpr[16] = old;
    if (old != 0u) {
        call_set(rt, ctx, 0x08C25BFCu, {old, word(rt, old + 8u)});
        call_set(rt, ctx, 0x08A5BC54u, {old, 0x240u, 4u});
    }
    const u32 src_next = word(rt, src + 0x10u);
    if (src_next == 0u) {
        put(rt, dst + 0x10u, 0u);
        ctx.gpr[2] = dst;
        return;
    }
    const u32 node = call_set(rt, ctx, 0x08A5BC20u, {0x240u, 4u});
    ctx.gpr[16] = node;
    ctx.gpr[17] = src_next;
    put(rt, node + 8u, 0u);
    const u32 self = node + 4u;
    put(rt, node + 0x14u, 0u);
    put(rt, node + 4u, 0u);
    put(rt, node + 0xCu, self);
    put(rt, node + 0x10u, self);
    const u32 link = word(rt, src_next + 8u);
    if (link == 0u) {
        put(rt, dst + 0x10u, node);
        ctx.gpr[2] = dst;
        return;
    }
    const u32 chain = call_set(rt, ctx, 0x08C2605Cu, {node, link, self});
    put(rt, node + 8u, chain);
    u32 tail = chain;
    while (word(rt, tail + 8u) != 0u) tail = word(rt, tail + 8u);
    put(rt, node + 0xCu, tail);
    u32 last = chain;
    while (word(rt, last + 0xCu) != 0u) last = word(rt, last + 0xCu);
    put(rt, node + 0x10u, last);
    put(rt, node + 0x14u, word(rt, src_next + 0x14u));
    put(rt, dst + 0x10u, node);
    ctx.gpr[2] = dst;
}
// 0x08AC338C (a0 = the object, a1 = a destination, a2 = a flag byte, f12 / f13 = two floats): when the object's word at +4 is set, one
// virtual of the word at +0 runs: with the flag byte at +8 set (cleared first) its +0x30, and the function returns 1; otherwise its +0x34,
// then its +0x38 with the +4 word, and +4 is cleared. After that it stores func_08AB9EF0(0x08CB46F8) at +0 and, when that is set, calls
// its +0x28 virtual with (destination, flag, 0) and stores the result at +4. Returns whether that last result is set.
void func_08AC338C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}, {21u, 0x14u}, {20u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    const float first = ctx.fpr[12];
    const float second = ctx.fpr[13];
    u32 result = 0u;
    bool tail = true;
    const u32 count = word(rt, object + 4u);
    if (count != 0u) {
        ctx.gpr[5] = count;
        ctx.gpr[6] = 0u;
        ctx.fpr[12] = 0.0f;
        if (load8(object + 8u) != 0u) {
            const u32 owner = word(rt, object);
            store8(object + 8u, 0u);
            call_indirect(rt, ctx, word(rt, word(rt, owner) + 0x30u), {owner, count, 0u});
            result = 1u;
            tail = false;
        } else {
            const u32 first_owner = word(rt, object);
            call_indirect(rt, ctx, word(rt, word(rt, first_owner) + 0x34u), {first_owner, count, 0u});
            const u32 owner = word(rt, object);
            const u32 pending = word(rt, object + 4u);
            call_indirect(rt, ctx, word(rt, word(rt, owner) + 0x38u), {owner, pending, 0u});
            put(rt, object + 4u, 0u);
            ctx.gpr[5] = pending;  // a1 as the original leaves it for the call below
        }
    }
    if (tail) {
        ctx.fpr[12] = first;
        ctx.fpr[13] = second;
        const u32 made = call_set(rt, ctx, 0x08AB9EF0u, {0x08CB46F8u});
        put(rt, object, made);
        if (made != 0u) {
            const u32 value = call_indirect(rt, ctx, word(rt, word(rt, made) + 0x28u), {made, destination, flag, 0u});
            put(rt, object + 4u, value);
            result = value != 0u ? 1u : 0u;
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// 0x08B61BD8 (a0 = the object, a1 = a destination, a2 = the control block): when the control block's +0 word does not carry bit 2 the object's
// 0x08B79794 / 0x08B7BBF4 / 0x08B77D40 helpers are set up and 0x08B7DC58(object, frame) is run; the comparison's result decides whether the control
// block's word gets bit 2 or the previous call's float is written to a1. Then 0x08B79794(0, control) and 0x08B35254(control, control) close it.
void func_08B61BD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], destination = ctx.gpr[5], control = ctx.gpr[6];
    const u32 flag = word(rt, control) & 0x4u;
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x20u}, {18u, 0x18u}, {52u, 0x30u}});
    ctx.gpr[19] = destination;
    ctx.gpr[17] = object;
    ctx.gpr[16] = control;
    ctx.gpr[2] = flag;
    if (flag != 0u) return;
    const u32 handle = call_set(rt, ctx, 0x08B79794u, {0u, 0u});
    const u32 list = call_set(rt, ctx, 0x08B7BBF4u, {handle, 0u});
    ctx.gpr[18] = list;
    const u32 node = call_set(rt, ctx, 0x08B79794u, {0u, 0x08CB5B14u});
    const u32 cleared = call_set(rt, ctx, 0x08B77D40u, {0u, 0x08CB5B14u});
    put(rt, cleared, 0u);
    call_set(rt, ctx, 0x08B7DC58u, {object, frame.at(0x0u)});
    const u32 stored = word(rt, frame.at(0x0u));
    const float previous = ctx.fpr[0];
    ctx.fpr[20] = previous;
    bool marked = object == stored;
    if (!marked) {
        const u32 probe = call_set(rt, ctx, 0x08B77D40u, {0u, 0x08CB5B14u});
        marked = word(rt, probe) == 0x22u;
        if (!marked) put_float(rt, destination, previous);
    }
    if (marked) {
        const u32 flags = word(rt, control);
        put(rt, control, flags | 0x4u);
    }
    call_set(rt, ctx, 0x08B79794u, {0u, ctx.gpr[18]});
    ctx.gpr[2] = call_set(rt, ctx, 0x08B35254u, {ctx.gpr[18], ctx.gpr[18]});
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_248
} // namespace gt::game

#define HOT248(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_248::name, gt::ReturnKind::kind)
HOT248(0x08AE5C60u, func_08AE5C60, Word);
// HOT248(0x08BDD458u, func_08BDD458, Word);  // no comparable synthetic case yet
HOT248(0x08C5693Cu, func_08C5693C, Word);
HOT248(0x0882AC68u, func_0882AC68, Word);
HOT248(0x0882B13Cu, func_0882B13C, Word);
// HOT248(0x08842804u, func_08842804, Word);  // no comparable synthetic case yet
// HOT248(0x0881F0D8u, func_0881F0D8, Word);  // no comparable synthetic case yet
// HOT248(0x0896E8F0u, func_0896E8F0, Word);  // no comparable synthetic case yet
HOT248(0x0897930Cu, func_0897930C, Word);
HOT248(0x08979410u, func_08979410, Word);
HOT248(0x0899F4C8u, func_0899F4C8, Word);
// HOT248(0x089ADF70u, func_089ADF70, Word);  // no comparable synthetic case yet
// HOT248(0x089F8D94u, func_089F8D94, Word);  // no comparable synthetic case yet
// HOT248(0x089F8E98u, func_089F8E98, Word);  // no comparable synthetic case yet
// HOT248(0x08A6DA50u, func_08A6DA50, Word);  // no comparable synthetic case yet
// HOT248(0x08A6DD60u, func_08A6DD60, Word);  // no comparable synthetic case yet
HOT248(0x08A781D4u, func_08A781D4, Word);
HOT248(0x08AC338Cu, func_08AC338C, Word);
HOT248(0x08B61BD8u, func_08B61BD8, Word);
