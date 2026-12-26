// Hot batch 189: twenty-four-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_189 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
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
// Destroy the elements of [first, last), `step` bytes apart: `finish(word(e + a), word(e + b), &slot)` then release the word at +a.
void destroy_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 finish, u32 first_offset, u32 second_offset, u32 step, u32 slot) {
    u32 cursor = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    while (cursor != last) {
        call(rt, ctx, finish, {word(rt, cursor + first_offset), word(rt, cursor + second_offset), slot});
        const u32 member = word(rt, cursor + first_offset);
        ctx.gpr[2] = member;
        cursor += step;
        if (member != 0u) call(rt, ctx, 0x08B35254u, {member});
    }
}
// Follow `advance` from the object at word(self + member) while bit 12 of its word +0xE0 is set; v0 is where it stopped.
void follow_flagged(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 member, u32 advance) {
    u32 object = word(rt, ctx.gpr[4] + member);
    if (object != 0u) {
        while ((word(rt, object + 0xE0u) & 0x1000u) != 0u) {
            object = call(rt, ctx, advance, {object});
            if (object == 0u) break;
        }
    }
    ctx.gpr[2] = object;
}
// Release a counted shared string: 0x08B60804(rep - 4, -1) leaving it alive when it returns > 0, else 0x08C74884(rep, &slot).
void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    const u32 characters = word(rt, ctx.gpr[4]);
    const u32 rep = characters - 0xCu;
    ctx.gpr[2] = 0x08D77498u;
    if (rep != 0x08D77498u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08C74884u, {rep, slot});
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

// Keeps f12 and the three arguments across two calls: 0x08B344E0 with them as given, then 0x08869BB4(f12, word(a1), word(a2), a0 = object + 0x30);
// tail-calls 0x08B3457C with a0 = object.
void func_0880BAD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[18] = G[6]; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08B344E0u); ctx.fpr[12] = ctx.fpr[20]; G[5] = word(rt, G[17]); G[6] = word(rt, G[18]); G[4] = G[16] + 0x30u; call_here(rt, ctx, 0x08869BB4u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; jump(ctx, 0x08B3457Cu); }
// Looks up 0x08C9A2F8 through 0x088297A8 into a slot; when it is empty calls 0x08A5BB7C, then calls 0x088294D0 on the slot's value,
// 0x08A5B9EC(slot), 0x0885EDF8(node) and returns 0x088E0C50(that) (v0).
void func_08829D98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[2]; call_here(rt, ctx, 0x088E0C50u); } G[16] = s0; }
// Same as func_08829D98 with 0x0885EE70 and 0x08891574 as the last two calls.
void func_08829DF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EE70u); G[4] = G[2]; call_here(rt, ctx, 0x08891574u); } G[16] = s0; }
// Same as func_08829D98 with 0x0885E710 and 0x08917E90 as the last two calls.
void func_0882A278(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885E710u); G[4] = G[2]; call_here(rt, ctx, 0x08917E90u); } G[16] = s0; }
// 0x08893DD0 (a0 = a record, a1 = an output word; v0 =): stores word(word(a0) + 4) at a1, calls 0x08B79A88(a1 + 4,
// word(record + 8), word(record + 4) << 5) and returns (a1 + 4) + (word(word(a0) + 4) << 5), the record read again after the call.
// A bit index: a negative one tail-calls 0x08884DA0 with a1 = 1; otherwise calls 0x08884DA0(a0, 0) and tail-calls 0x08884DF4(a0, index, 1).
// Builds the 3-word record {0x15, a1, a2} at sp and calls 0x088936A4(word(a0 + 0x18), record) after 0x088D7744(word(a0 + 4), 1).
// Record r = 0x0888F548(a0, a1); v0 = (a1 << 5) + base, where base = word(a0) + bswap(word(r + 0xDC)) when bswap(word(r + 4)) is 0,
// else bswap(word(r + 0xDC)). v1 is base.
// Same as func_0889095C with the offset 0xEC.
void func_08893DD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] + 4u; G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = G[17]; G[3] = word(rt, G[2] + 4u); put(rt, G[5], G[3]); G[2] = word(rt, G[16]); G[6] = word(rt, G[2] + 4u); G[5] = word(rt, G[2] + 8u); G[6] <<= 5; call_here(rt, ctx, 0x08B79A88u); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 4u) << 5; G[2] = G[17] + G[2]; } G[16] = s0; G[17] = s1; }
// 0x088BBCF8 (a0 = an object, a1 = a pointer to a float or 0; f0 =): f0 is 0.0 unless 0x088BBC40(a0) returns non-zero; then, when a1 is set,
// 0x088BBC70(a0, 1) gives a record whose float at +0x14 is stored to a1, and f0 is the float at word(a0 + 0x24) + 0x1C.
void func_088BBCF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x088BBC40u); ctx.fpr[0] = 0.0f; if (G[2] != 0u) { G[4] = G[16]; G[5] = 1u; if (G[17] != 0u) { call_here(rt, ctx, 0x088BBC70u); ctx.fpr[0] = float_at(rt, G[2] + 0x14u); put_float(rt, G[17], ctx.fpr[0]); } G[2] = word(rt, G[16] + 0x24u); ctx.fpr[0] = float_at(rt, G[2] + 0x1Cu); } } G[16] = s0; G[17] = s1; }
// 0x088BBD58 (a0 = an object, a1 = a pointer to a float or 0; f0 =): f0 is 0.0 unless 0x088BBC40(a0) returns non-zero; then, when a1 is set,
// 0x088BBC70(a0, 1) gives a record whose float at +0x14 is stored to a1, and f0 is the float at word(a0 + 0x24) + 0x18.
void func_088BBD58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x088BBC40u); ctx.fpr[0] = 0.0f; if (G[2] != 0u) { G[4] = G[16]; G[5] = 0u; if (G[17] != 0u) { call_here(rt, ctx, 0x088BBC70u); ctx.fpr[0] = float_at(rt, G[2] + 0x14u); put_float(rt, G[17], ctx.fpr[0]); } G[2] = word(rt, G[16] + 0x24u); ctx.fpr[0] = float_at(rt, G[2] + 0x18u); } } G[16] = s0; G[17] = s1; }
void func_088DE874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x088D9E58u); if (G[2] == 0u) { G[2] = load8(G[16] + 0x20u); G[4] = G[16]; if (G[2] != 0u) { call_here(rt, ctx, 0x088DC48Cu); G[4] = G[16]; call_here(rt, ctx, 0x088D9E58u); } } else { G[2] = load8(G[16] + 0x21u); G[4] = G[16]; if (G[2] != 0u) call_here(rt, ctx, 0x088DE740u); } } G[16] = s0; }
// 0x088E4754 (a0 = a pointer to an object, a1 = an index; v0 =): 0x08B344E0(word(a0) + 0x1C8) first; then the signed byte at
// cell + 0x460 (cell = a1 + word(a0)) is read and zeroed, 0x08B3457C(word(a0) + 0x1C8) is called, and v0 is that byte.
void func_088E4754(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[4] = word(rt, G[4]) + 0x1C8u; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[17]); G[16] += G[2]; G[18] = sext(load8(G[16] + 0x460u), 8u); store8(G[16] + 0x460u, 0u); G[4] = word(rt, G[17]) + 0x1C8u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088F2D38 (a0 = a list header: the signed half at +8 is the first index, word +4 the records (0x40 bytes each); v0 =): walks the
// chain from the first index, following each record's link (word +0 shifted left 19 and arithmetic right 19) while it is not negative.
// v0 is the index whose product of the floats at +0xC and +0x10 is the least below 10000000.0f (0 when none).
void func_088F2D38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = sext(load16(G[4] + 8u), 16u); G[6] = 0u; if (static_cast<std::int32_t>(G[5]) >= 0) { G[4] = word(rt, G[4] + 4u); G[1] = 0x4B189680u; ctx.fpr[2] = std::bit_cast<float>(G[1]); do { G[2] = G[4] + (G[5] << 6); ctx.fpr[1] = float_at(rt, G[2] + 0x10u); ctx.fpr[0] = float_at(rt, G[2] + 0xCu); G[3] = word(rt, G[2]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); G[3] = sra(G[3] << 19, 19u); if (ctx.fpr[0] < ctx.fpr[2]) { ctx.fpr[2] = ctx.fpr[0]; G[6] = G[5]; } G[5] = G[3]; } while (static_cast<std::int32_t>(G[3]) >= 0); } G[2] = G[6]; }
// 0x088FFFF8 (a0 = the object, a1 = a record: words at +4 and +8, halfwords at 0 and 2): the two words go through 0x08BD2A80 and
// 0x08BD2A58 (the second on the object's +0x10); then the record's halfwords are stored at the object's +0x1C and +0x1E.
// 0x08905F54 (a0 = a block of four pointers at +4, +8, +0xC, +0x10 and a fifth at +0x14, a1 = the argument): 0x08905F30 on each
// of the first four with the argument; a tail call to 0x08905F30 on the fifth.
void func_08905F54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4] + 4u); call_here(rt, ctx, 0x08905F30u); G[4] = word(rt, G[16] + 8u); G[5] = G[17]; call_here(rt, ctx, 0x08905F30u); G[4] = word(rt, G[16] + 0xCu); G[5] = G[17]; call_here(rt, ctx, 0x08905F30u); G[4] = word(rt, G[16] + 0x10u); G[5] = G[17]; call_here(rt, ctx, 0x08905F30u); G[4] = word(rt, G[16] + 0x14u); G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08905F30u); }
// 0x08A4CD1C: locks 0x08CF68F0 (0x08B2EEB8), allocates 0x2C bytes (0x08B62344) and builds them (0x08A50A7C), keeps the object at
// self+0x78, finalises it with 0x08A50400 and stores 0x08B6461C(0x1000) at self+0x98.
void func_08A4CD1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x08CF68F0u; call_here(rt, ctx, 0x08B2EEB8u); G[4] = 0x2Cu; call_here(rt, ctx, 0x08B62344u); G[17] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08A50A7Cu); G[4] = G[17]; put(rt, G[16] + 0x78u, G[17]); call_here(rt, ctx, 0x08A50400u); G[4] = 0x1000u; call_here(rt, ctx, 0x08B6461Cu); put(rt, G[16] + 0x98u, G[2]); } G[16] = s0; G[17] = s1; }
// 0x08AA6178: calls 0x08AA5E90(a0, word(word(a1) - 0xC)), then tail-jumps to 0x08AA5D2C with a0 = the original a0, a1 = word(a1)
// and a2 = word(word(a1) - 0xC) when that a2 is non-zero. Otherwise it returns with v0 = 0.
// 0x08A89DA8: allocates a 0x18-byte object filled with 4 (0x08A5BC20), builds it with 0x08A89D64(allocated, second), then hands it to
// 0x08A76AB4(self, &allocated).
void func_08AA6178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[2] = word(rt, G[5]); G[5] = word(rt, G[2] - 0xCu); call_here(rt, ctx, 0x08AA5E90u); G[5] = word(rt, G[16]); G[4] = G[17]; G[2] = word(rt, G[5] - 0xCu); G[6] = G[2]; tail = G[2] != 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08AA5D2Cu); }
// Five functions of this batch share one shape (0x08AB022C, 0x08AB19B0, 0x08AB2F10, 0x08AB5A08, 0x08AB634C): allocate `size` bytes
// (0x08A5BC20(size, 4)), pass the block and `value` to `first`, store its result in the frame's word 0 and call `last` with
// a0 = self and a1 = that word's address. The callee's result is the function's result.
void alloc_then_store_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 self, u32 size, u32 value,
                           u32 first, u32 last) {
    G[4] = size;
    G[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    G[4] = G[2];
    G[5] = value;
    call_here(rt, ctx, first);
    const u32 result = G[2];
    G[4] = self;
    G[5] = frame.at(0u);
    put(rt, frame.at(0u), result);
    call_here(rt, ctx, last);
}

// 0x08AC7428: calls 0x08B344E0(a0, a1), then 0x08C7AB58(word(a0 + 0x2C), a1). A negative result sets the byte at +0x28 to 1 and
// makes the value 0, else it is 1. Calls 0x08B3457C(a0) and returns that value.
void func_08AC7428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17] + 0x2Cu); G[5] = G[16]; G[16] = 1u; call_here(rt, ctx, 0x08C7AB58u); G[4] = G[17]; if (static_cast<std::int32_t>(G[2]) < 0) { G[2] = 1u; store8(G[17] + 0x28u, G[2]); G[16] = 0u; } call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// 0x08AF8A50: releases the object at a0+0x2C+0x30 (func_08B537BC). When a0's flags word has 0x20 set, it also releases the
// words at +0x10 and +0x1C (func_08B5281C). Then the flags are written back with the low 12 bits replaced by flags & 0xFDF.
// 0x08AFBF8C: returns in f0 the single-precision sum of three minors of the vectors p (a0) and q (a1), dotted with r (a2):
// (p2*q0 - q2*p0)*r1 + (p1*q2 - p2*q1)*r0 + (q1*p0 - p1*q0)*r2. No calls, no memory writes.
// 0x08B014BC: copies the halfword at a0+0x6C to a1+0x52. Then it writes a 16-bit index to the record at a0+0x6C (and to +0x6E when
// the record held -1): a1's distance from the first word of *(a0+0x74), >> 2, times 0x3CF3CF3D, or -1 when a1 is null. It
// increments the word at a0+0x70 and returns it.
// 0x08B0A034: fills a local buffer with func_08B09F98(buffer, a1), then calls func_08B09438(a0, buffer); when that is nonzero,
// returns func_08B096DC(a1, buffer), else 0.
// 0x08B0A5F0: calls func_08B344E0 with the global at 0x08D473E8, then returns the object at [[a0]+0x110] when its byte at +0xAC is
// nonzero (else 0), after calling func_08B3457C with the same global.
// 0x08B1205C: size class of a0 (signed): 0x20 below 0x20, else the next power of two above it, 0x1000 from 0x800 on.
// 0x08B165AC: calls func_08B11830 with a0-a3, then makes a0 an object with vtable 0x08CD90B8: a3 at +0x10, a1 at +0xA0,
// a2 at +0xA4.
// 0x08B17178: sets the vtable 0x08CD91A0 at a0, runs func_08B28BE0 on the six sub-objects at +0x18D4..+0x19B0, then tail-calls
// func_08B17FD8 with a0.
// 0x08B18D64: walks the chain of nodes from the first word of a0 (the next link is the word at +0x30), storing the running sum of
// each node's word at +0x14 into a0+4. A zero sum clears a0+8; else a0+8 takes the last node, and a0+0xC..+0x18 take the
// two words at that node's +0xC block.
// 0x08B285C8: with s0 = min(a1, 0x8000) (unsigned), calls func_08B28068(a0, a1) and returns
// ((r*4 + 2) / 3 + 1 + 2*s0) * 2 + s0, where r is that call's result (the division is by multiply).
// 0x08B2C720: calls func_08B2C4A4(a0, next-link distance) and gets an index; the slot at a0 + index*4 takes the link at
// +0xC of a1's node (or its +0x10 when a1's +8 is null), and that link's +8 takes the node. Returns the slot.
void func_08B2DD88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = high_half(0x08CE0C78u); G[2] = word(rt, 0x08CE0C78u); G[17] = high_half(0x08D68D64u); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08C7AF68u); G[3] = 0xFFFFFFFFu; put(rt, 0x08CE0C78u, G[3]); } G[2] = word(rt, 0x08D68D64u); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) > 0) { call_here(rt, ctx, 0x08C7A9C0u); put(rt, 0x08D68D64u, 0u); } } G[16] = s0; G[17] = s1; }
void func_08B343D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B3433Cu); G[4] = 0xFFFFFFFFu; G[5] = 0xFFFFFFFFu; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = word(rt, frame.at(8u)); G[4] = word(rt, frame.at(0xCu)); G[6] = word(rt, frame.at(4u)); std::uint64_t wide = static_cast<std::uint64_t>(G[2]) * G[4]; ctx.lo = static_cast<std::uint32_t>(wide); ctx.hi = static_cast<std::uint32_t>(wide >> 32); G[2] = ctx.lo; G[3] = ctx.hi; wide = static_cast<std::uint64_t>(G[2]) * G[6]; ctx.lo = static_cast<std::uint32_t>(wide); ctx.hi = static_cast<std::uint32_t>(wide >> 32); G[5] = ctx.hi; G[4] = ctx.lo; ctx.lo = G[5]; const std::uint64_t accumulator = (static_cast<std::uint64_t>(ctx.hi) << 32 | ctx.lo) + static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[6])) * static_cast<std::int32_t>(G[3])); ctx.lo = static_cast<std::uint32_t>(accumulator); ctx.hi = static_cast<std::uint32_t>(accumulator >> 32); G[5] = ctx.lo; } G[2] = G[4]; G[3] = G[5]; } }
// Walk the 0x10-byte records from a0 up to a1: 0x08BDD7D8(word(+4), word(+8), &frame[0]) for each, then 0x08B35254(word(+4))
// when that pointer is not null.
void func_08BDDC68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; while (G[16] != G[17]) { G[4] = word(rt, G[16] + 0x4u); G[5] = word(rt, G[16] + 0x8u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BDD7D8u); G[2] = word(rt, G[16] + 0x4u); G[16] += 0x10u; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); } } G[16] = s0; G[17] = s1; }
// For each 0xC-byte element from a0 up to a1: 0x08C0E654(element, a2), except when the element is a2 itself.
void func_08C0E814(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[6]; if (G[4] != G[5]) { G[2] = G[4]; G[16] = G[4]; do { G[4] = G[2]; G[5] = G[17]; if (G[17] != G[2]) call_here(rt, ctx, 0x08C0E654u); G[2] = G[16] + 0xCu; G[16] = G[2]; } while (G[2] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Free every node of the circular list headed at a0: 0x08A5B9EC(node+8) then 0x08A5BC54(node, 0xC, 4), node by node, until
// the walk comes back to the head.
void func_08C1F510(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = word(rt, G[4]); G[18] = G[4]; if (G[17] != G[4]) { G[16] = word(rt, G[17]); for (;;) { G[4] = G[17] + 8u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = 0xCu; G[6] = 4u; G[17] = G[16]; call_here(rt, ctx, 0x08A5BC54u); if (G[18] == G[16]) break; G[16] = word(rt, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Free every node of the circular list headed at a0: 0x08A5B9EC(node+8) then 0x08A5BC54(node, 0xC, 4), node by node, until
// the walk comes back to the head.
void func_08C2AF5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = word(rt, G[4]); G[18] = G[4]; if (G[17] != G[4]) { G[16] = word(rt, G[17]); for (;;) { G[4] = G[17] + 8u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = 0xCu; G[6] = 4u; G[17] = G[16]; call_here(rt, ctx, 0x08A5BC54u); if (G[18] == G[16]) break; G[16] = word(rt, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Free every node of the circular list headed at a0: 0x08A5B9EC(node+8) then 0x08A5BC54(node, 0xC, 4), node by node, until
// the walk comes back to the head.
void func_08C2F9F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = word(rt, G[4]); G[18] = G[4]; if (G[17] != G[4]) { G[16] = word(rt, G[17]); for (;;) { G[4] = G[17] + 8u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = 0xCu; G[6] = 4u; G[17] = G[16]; call_here(rt, ctx, 0x08A5BC54u); if (G[18] == G[16]) break; G[16] = word(rt, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Free every node of the circular list headed at a0: 0x08A5B9EC(node+8) then 0x08A5BC54(node, 0xC, 4), node by node, until
// the walk comes back to the head.
void func_08C35220(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = word(rt, G[4]); G[18] = G[4]; if (G[17] != G[4]) { G[16] = word(rt, G[17]); for (;;) { G[4] = G[17] + 8u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = 0xCu; G[6] = 4u; G[17] = G[16]; call_here(rt, ctx, 0x08A5BC54u); if (G[18] == G[16]) break; G[16] = word(rt, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// For each 4-byte slot from a1 back to a0 (source a0, end a1, destination a2): 0x08B88F44(dest, source) unless the destination
// is null. v0 is the destination after the last slot.
void func_08C30DAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { do { G[5] = G[17]; G[4] = G[16]; G[17] += 0x4u; if (G[16] != 0u) call_here(rt, ctx, 0x08B88F44u); G[16] += 0x4u; } while (G[18] != G[17]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// For each 8-byte slot from a0 up to a1: call the first vtable method of the object in the slot with (object, a2). v0 is a2.
void func_08C3EB78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[6]; G[16] = G[4]; if (G[4] != G[5]) { G[4] = word(rt, G[16]); for (;;) { G[5] = G[17]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[16] += 8u; call_here(rt, ctx, G[2]); if (G[18] == G[16]) break; G[4] = word(rt, G[16]); } } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_189
} // namespace gt::game

#define HOT189(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_189::name, gt::ReturnKind::kind)
// HOT189(0x0880BAD8u, func_0880BAD8, Word);  // no comparable synthetic case yet
// HOT189(0x08829D98u, func_08829D98, Word);  // no comparable synthetic case yet
// HOT189(0x08829DF8u, func_08829DF8, Word);  // no comparable synthetic case yet
// HOT189(0x0882A278u, func_0882A278, Word);  // no comparable synthetic case yet
// HOT189(0x08893DD0u, func_08893DD0, Word);  // no comparable synthetic case yet
// HOT189(0x088BBCF8u, func_088BBCF8, Float);  // no comparable synthetic case yet
// HOT189(0x088BBD58u, func_088BBD58, Float);  // no comparable synthetic case yet
// HOT189(0x088DE874u, func_088DE874, Word);  // a synthetic case mismatched: to fix
// HOT189(0x088E4754u, func_088E4754, Word);  // no comparable synthetic case yet
// HOT189(0x088F2D38u, func_088F2D38, Word);  // no comparable synthetic case yet
// HOT189(0x08905F54u, func_08905F54, Word);  // no comparable synthetic case yet
// HOT189(0x08A4CD1Cu, func_08A4CD1C, Word);  // no comparable synthetic case yet
// HOT189(0x08AA6178u, func_08AA6178, Word);  // no comparable synthetic case yet
// HOT189(0x08AC7428u, func_08AC7428, Word);  // no comparable synthetic case yet
// HOT189(0x08B2DD88u, func_08B2DD88, Word);  // no comparable synthetic case yet
// HOT189(0x08B343D0u, func_08B343D0, DoubleWord);  // no comparable synthetic case yet
// HOT189(0x08BDDC68u, func_08BDDC68, Word);  // no comparable synthetic case yet
// HOT189(0x08C0E814u, func_08C0E814, Word);  // no comparable synthetic case yet
// HOT189(0x08C1F510u, func_08C1F510, Word);  // no comparable synthetic case yet
// HOT189(0x08C2AF5Cu, func_08C2AF5C, Word);  // no comparable synthetic case yet
// HOT189(0x08C2F9F0u, func_08C2F9F0, Word);  // no comparable synthetic case yet
// HOT189(0x08C35220u, func_08C35220, Word);  // no comparable synthetic case yet
// HOT189(0x08C30DACu, func_08C30DAC, Word);  // no comparable synthetic case yet
// HOT189(0x08C3EB78u, func_08C3EB78, Word);  // no comparable synthetic case yet
