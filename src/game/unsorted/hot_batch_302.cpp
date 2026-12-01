// Hot batch 302: seventy-eight to eighty-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bridges with string temporaries, lazy setup, slot resets, a heap adjust,
// member-pointer calls, struct copies and a recursive binary search by name).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_302 {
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

void func_08A3676C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x30u), G[31]); G[19] = frame.at(0xCu); G[4] = G[19]; G[16] = G[6]; G[18] = G[5]; G[17] = G[7]; call_here(rt, ctx, 0x08A354ECu); if (static_cast<std::int32_t>(G[16]) > 0) { G[16] = word(rt, G[17]); if (G[16] == 0u) { G[4] = 0x08CACEB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[4] = frame.at(0x10u); G[2] = word(rt, G[3] + 0xCu); G[17] = frame.at(8u); call_here(rt, ctx, G[2]); G[5] = G[18]; G[4] = G[17]; call_here(rt, ctx, 0x08A354ECu); G[16] = word(rt, frame.at(8u)); G[5] = word(rt, frame.at(0x10u)); if (G[16] == 0u) { G[4] = 0x08CACF04u; call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, frame.at(0x10u)); } G[4] = G[16]; call_here(rt, ctx, 0x08A35160u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(0x10u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } } else { G[17] = frame.at(4u); G[5] = G[18]; G[4] = G[17]; call_here(rt, ctx, 0x08A354ECu); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CACF04u; call_here(rt, ctx, 0x08A5BB7Cu); } G[5] = 0x08CAD024u; G[4] = G[16]; call_here(rt, ctx, 0x08A35160u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x2Cu)); G[16] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); }  } }
void func_08A8A034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[2] = 0x08D70000u; G[18] = 0x08D74FD0u; G[3] = G[18] + 0xCu; G[2] = 1u; G[20] = frame.at(8u); G[19] = G[5]; put(rt, frame.at(8u), G[3]); if (G[6] == G[2]) { G[17] = word(rt, G[7]); if (G[17] == 0u) { G[4] = 0x08CB1AD4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[2] = word(rt, G[17]); G[16] = frame.at(4u); G[4] = G[16]; G[3] = word(rt, G[2] + 0xCu); G[5] = G[17]; G[20] = frame.at(8u); call_here(rt, ctx, G[3]); G[5] = G[16]; G[4] = G[20]; call_here(rt, ctx, 0x08B855E0u); G[4] = word(rt, frame.at(4u)); G[16] = G[4] - 0xCu; if (G[16] != G[18]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); } } } G[17] = frame.at(0xCu); G[5] = G[19]; G[4] = G[17]; call_here(rt, ctx, 0x08A89AA0u); G[16] = word(rt, frame.at(0xCu)); if (G[16] == 0u) { G[4] = 0x08CB1B60u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08A89F54u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(8u)); G[16] = G[4] - 0xCu; if (G[18] != G[16]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } G[18] = word(rt, frame.at(0x18u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x08A98CDC: binary search of the table at object+0x14 between indices lo (a2) and hi (a3). The middle entry's virtual +0xC writes
// frame+4, then func_08B35FD8(key, entry) decides: 0 is the match, above 0 searches (mid+1, hi), below 0 searches (lo, mid). On a match
// or a search interval the entry's count is read with func_08B60804 and it is released with func_08B8542C unless it is the empty header
// 0x08D74FD0. Returns the index found, or -1 when lo == hi.
void func_08A98CDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 lo = ctx.gpr[6];
    const u32 hi = ctx.gpr[7];
    u32 found = 0xFFFFFFFFu;
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x28u}});
    if (lo != hi) {
        const s32 span = static_cast<s32>(hi - lo);
        const u32 mid = lo + static_cast<u32>((span + (span < 0 ? 1 : 0)) >> 1);
        found = mid;
        u32 entry = word(rt, word(rt, object + 0x14u) + mid * 4u);
        if (entry == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2328u});
        call_set(rt, ctx, word(rt, word(rt, entry) + 0xCu), {frame.at(0x4u), entry});
        entry = word(rt, frame.at(0x4u));
        const s32 cmp = static_cast<s32>(call_set(rt, ctx, 0x08B35FD8u, {key, entry}));
        if (cmp > 0) found = call_set(rt, ctx, 0x08A98CDCu, {object, key, mid + 1u, hi});
        else if (cmp < 0) found = call_set(rt, ctx, 0x08A98CDCu, {object, key, lo, mid});
        const u32 header = entry - 0xCu;
        if (header != 0x08D74FD0u) {
            const u32 count = call_set(rt, ctx, 0x08B60804u, {entry - 0x4u, 0xFFFFFFFFu});
            if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    }
    ctx.gpr[2] = found;
}
// 0x0883EB00: does nothing unless the count (a1) is positive. The first list entry (at a2) goes to func_08A6BF34's result, then
// func_08A76F20(entry, result). When that is 0 the entry's virtual +0x50 runs, then func_0892FFE0, func_08B85EB8, func_08A6D2D4 and
// func_08A5B9EC on the frame's pieces; the frame's header is released with func_08B60804 and func_08B8542C unless it is the empty header
// 0x08D74FD0. Otherwise, when a2 is not the object, func_08A5BAD8(object, *a2) runs.
void func_0883EB00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 list = ctx.gpr[6];
    GuestFrame frame(ctx, 0xB0u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x98u}, {16u, 0x90u}, {31u, 0xA0u}, {19u, 0x9Cu}, {17u, 0x94u}});
    if (count > 0) {
        const u32 first = word(rt, list);
        if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
        call_here(rt, ctx, 0x08A6BF34u);
        const u32 prev = ctx.gpr[2];
        ctx.gpr[5] = prev;
        const u32 r = call_set(rt, ctx, 0x08A76F20u, {first, prev});
        if (r == 0u) {
            const u32 element = word(rt, list);
            if (element == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
            const u32 vtable = word(rt, element);
            const u32 out = call_set(rt, ctx, word(rt, vtable + 0x50u), {element});
            call_set(rt, ctx, 0x0892FFE0u, {out, vtable, frame.at(0xCu), 0x80u});
            call_set(rt, ctx, 0x08B85EB8u, {frame.at(0x4u), frame.at(0xCu), frame.at(0x1u)});
            call_set(rt, ctx, 0x08A6D2D4u, {frame.at(0x8u), frame.at(0x4u)});
            const u32 extra = word(rt, frame.at(0x8u));
            ctx.gpr[5] = extra;
            if (object != frame.at(0x8u)) call_set(rt, ctx, 0x08A5BAD8u, {object, extra});
            call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
            const u32 data = word(rt, frame.at(0x4u));
            const u32 header = data - 0xCu;
            if (header != 0x08D74FD0u) {
                const u32 c = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
                if (static_cast<s32>(c) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
            }
        } else if (list != object) {
            call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, list)});
        }
    }
}
// 0x088DC1F0: returns 1 when the object's slot at +0x640 is already set. Otherwise the slot is refilled from +0x63C after the calls
// func_088E412C, func_08B344E0, func_08B3457C and func_088E4160, and if it is then set, func_088E58DC decides between a release
// (virtual +0x70 of +0x148, then func_088E49D0, the slot cleared) and a finish (func_088E4B08, func_088E4B34, the same virtual, func_088E49C8,
// func_088E5148, func_088E4718). Returns 1 for the finish, 0 otherwise.
void func_088DC1F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 pending = object + 0xC8u;
    u32 result = 1u;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    if (word(rt, object + 0x640u) == 0u) {
        store8(object + 0x5BCu, 1u);
        put(rt, object + 0x5B0u, 0u);
        call_set(rt, ctx, 0x088E412Cu, {1u});
        call_set(rt, ctx, 0x08B344E0u, {pending});
        put(rt, object + 0x640u, word(rt, object + 0x63Cu));
        call_set(rt, ctx, 0x08B3457Cu, {pending});
        call_here(rt, ctx, 0x088E4160u);
        const u32 slot = word(rt, object + 0x640u);
        result = 0u;
        if (slot != 0u) {
            const u32 decided = call_set(rt, ctx, 0x088E58DCu, {slot});
            ctx.gpr[5] = 0x088DE6F8u;
            ctx.gpr[6] = 0x088DB990u;
            ctx.gpr[7] = 0x088E15BCu;
            ctx.gpr[8] = object;
            if (decided == 0u) {
                const u32 owner = word(rt, object + 0x148u);
                const u32 fn = word(rt, word(rt, owner) + 0x70u);
                const u32 kept = word(rt, object + 0x640u);
                const u32 value = call_set(rt, ctx, fn, {owner});
                call_set(rt, ctx, 0x088E49D0u, {kept, value});
                put(rt, object + 0x640u, 0u);
            } else {
                ctx.gpr[9] = word(rt, object + 0x124u);
                call_set(rt, ctx, 0x088E4B08u, {word(rt, object + 0x640u), 0x088DE6F8u, 0x088DB990u, 0x088E15BCu, object, ctx.gpr[9]});
                call_set(rt, ctx, 0x088E4B34u, {word(rt, object + 0x640u), 0x088DC128u, object});
                const u32 owner = word(rt, object + 0x148u);
                const u32 fn = word(rt, word(rt, owner) + 0x70u);
                const u32 kept = word(rt, object + 0x640u);
                const u32 value = call_set(rt, ctx, fn, {owner});
                call_set(rt, ctx, 0x088E49C8u, {kept, value});
                call_set(rt, ctx, 0x088E5148u, {word(rt, object + 0x640u), 0u, 0u});
                call_set(rt, ctx, 0x088E4718u, {word(rt, object + 0x640u), 0x088DCBD4u, object});
                result = 1u;
            }
        }
    }
    ctx.gpr[2] = result;
}
// 0x088E5C88: clears two records of the object's sub-objects (halfword -1 at +0x128 and +0x178, words zero) and runs four entries of
// 0x90 bytes from *object+0x210 through func_08B36018 (zeroed), with a -1 halfword and the flags cleared. Then func_088E511C(object):
// when that returns 0 and a1's low byte is set, the first sub-object's virtual +0x14 is tail-called with the sub-object (the result is
// its v0). Otherwise the result is func_088E511C's.
void func_088E5C88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    bool tail = false;
    u32 result = 0u;
    u32 tail_target = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        SavedRegisters saved(rt, ctx, frame, {{23u, 0x1Cu}, {22u, 0x18u}, {21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x20u}});
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = 0u;
        const u32 record = word(rt, object) + 0x128u;
        put(rt, record + 0x8u, 0u);
        put(rt, record + 0xCu, 0u);
        store16(record + 0x2u, 0u);
        put(rt, record + 0x4u, 0u);
        store16(record, 0xFFFFFFFFu);
        const u32 second = word(rt, object) + 0x178u;
        store16(second, 0xFFFFFFFFu);
        put(rt, second + 0x8u, 0u);
        put(rt, second + 0xCu, 0u);
        store16(second + 0x2u, 0u);
        put(rt, second + 0x4u, 0u);
        for (u32 index = 0; index < 4; ++index) {
            const u32 base = word(rt, object) + 0x210u + index * 0x90u;
            const u32 entry = base + 0x8u;
            call_set(rt, ctx, 0x08B36018u, {entry, 0u, 0x80u});
            store16(base + 0x8u, 0xFFFFFFFFu);
            put(rt, entry + 0x84u, 0u);
            store8(entry + 0x88u, 0u);
            store8(entry + 0x89u, 0u);
            put(rt, entry + 0x80u, 0u);
        }
        const u32 r = call_set(rt, ctx, 0x088E511Cu, {object});
        result = r;
        if (r == 0u && flag != 0u) {
            const u32 inner = word(rt, object);
            const u32 vtable = word(rt, inner);
            result = vtable;
            ctx.gpr[4] = inner;
            tail_target = word(rt, vtable + 0x14u);
            tail = true;
        }
        ctx.gpr[2] = result;
    }
    if (tail) jump(ctx, tail_target);
}
// 0x088EE010: a countdown at object+0x518. After the decrement, while the value is below 4, func_088ECF3C and func_088ECFB0 run on it
// modulo 4 (signed). At zero the callbacks run and the countdown is reloaded with 0x3C: func_08B344E0 on +0x1C8; the virtual +0x64
// (argument +0x120) when +0x548 is not -1, equals +0x54C and +0x124 is set; the byte flag +0x528 (virtual +0x74, argument -1); the byte
// flag +0x529 (function at +0x1F0 with +0x178 and +0x1F4); then func_08B3457C. An odd countdown tail-calls func_088EDEB4.
void func_088EE010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const auto mod4 = [](u32 value) {
        const u32 adjust = static_cast<s32>(value) < 0 ? 3u : 0u;
        return ((value + adjust) & 3u) - adjust;
    };
    bool tail = false;
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x8u}, {17u, 0x4u}});
        const u32 counter = word(rt, object + 0x518u);
        if (counter != 0u) {
            const u32 left = counter - 1u;
            put(rt, object + 0x518u, left);
            if (static_cast<s32>(left) < 4) {
                call_set(rt, ctx, 0x088ECF3Cu, {object, mod4(left)});
                call_set(rt, ctx, 0x088ECFB0u, {object, mod4(word(rt, object + 0x518u))});
            }
            result = word(rt, object + 0x518u) & 1u;
            if (result != 0u) tail = true;
        } else {
            const u32 link = object + 0x1C8u;
            const u32 pending = word(rt, object + 0x548u);
            if (pending != 0xFFFFFFFFu && pending == word(rt, object + 0x54Cu)) {
                const u32 argument = word(rt, object + 0x124u);
                ctx.gpr[6] = argument;
                if (argument != 0u) call_set(rt, ctx, word(rt, word(rt, object) + 0x64u), {object, word(rt, object + 0x120u)});
            }
            call_set(rt, ctx, 0x08B344E0u, {link});
            if (load8(object + 0x528u) != 0u) {
                call_set(rt, ctx, word(rt, word(rt, object) + 0x74u), {object, 0xFFFFFFFFu});
                store8(object + 0x528u, 0u);
            }
            if (load8(object + 0x529u) != 0u) {
                const u32 handler = word(rt, object + 0x1F0u);
                if (handler != 0u) call_set(rt, ctx, handler, {signed_half(rt, object + 0x178u), word(rt, object + 0x1F4u)});
                store8(object + 0x529u, 0u);
            }
            call_set(rt, ctx, 0x08B3457Cu, {link});
            put(rt, object + 0x518u, 0x3Cu);
            result = 0x3Cu;
        }
        ctx.gpr[2] = result;
    }
    if (tail) jump(ctx, 0x088EDEB4u);
}
// 0x089BCE20: a tree walk of the node at a1 (child at +0x4C). Writes the empty header (+0xC) into *a0; unless the child is 0 or a2, it
// recurses on the child with frame+4, then func_08B88F44(frame+8, frame+4), func_08B35F60(a3), func_08BEED1C(frame+8, a3, that)
// and func_08B855E0(a0, frame+8) run, and frame+8 and frame+4 are released as in the other batches. Then func_08A7BDB0(a1), func_08B35F60
// and func_08BEED1C(a0, ...) run, and the function returns a0.
void func_089BCE20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[2] = 0x08D70000u; G[20] = 0x08D74FD0u; G[2] = G[20] + 0xCu; G[21] = G[5]; G[19] = G[7]; put(rt, G[4], G[2]); G[2] = word(rt, G[5] + 0x4Cu); G[18] = G[4]; if (G[2] != 0u) { G[17] = frame.at(4u); G[5] = G[2]; G[16] = frame.at(8u); G[4] = G[17]; if (G[6] != G[2]) { call_here(rt, ctx, 0x089BCE20u); G[5] = G[17]; G[4] = G[16]; call_here(rt, ctx, 0x08B88F44u); G[4] = G[19]; call_here(rt, ctx, 0x08B35F60u); G[6] = G[2]; G[4] = G[16]; G[5] = G[19]; call_here(rt, ctx, 0x08BEED1Cu); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08B855E0u); G[3] = word(rt, frame.at(8u)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[20]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, frame.at(4u)); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[20] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } } G[4] = G[21]; call_here(rt, ctx, 0x08A7BDB0u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08B35F60u); G[6] = G[2]; G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08BEED1Cu); G[2] = G[18]; G[20] = word(rt, frame.at(0x20u)); G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x08A1F7C0: does nothing unless the count (a1) is positive. With two or more, the virtual +0x3C of the second list entry gives a
// value (a3); the first entry's virtual +0x40 gives a result that goes with a3 to func_08ABE3A4. Then func_08B85EB8, func_08A6D2D4,
// func_08A5BAD8 (object, *frame+8) and func_08A5B9EC run on the frame's pieces, and the header is released with func_08B60804 and
// func_08B8542C unless it is the empty header 0x08D74FD0. Null entries are reported through 0x08CAA480.
void func_08A1F7C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 list = ctx.gpr[6];
    GuestFrame frame(ctx, 0xB0u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0xA0u}, {17u, 0x94u}, {31u, 0xA4u}, {19u, 0x9Cu}, {18u, 0x98u}, {16u, 0x90u}});
    if (count > 0) {
        u32 middle = 0u;
        if (count >= 2) {
            const u32 second = word(rt, list + 0x4u);
            if (second == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
            middle = call_set(rt, ctx, word(rt, word(rt, second) + 0x3Cu), {second});
        }
        const u32 first = word(rt, list);
        if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
        const u32 vtable = word(rt, first);
        const u32 res = call_set(rt, ctx, word(rt, vtable + 0x40u), {first});
        call_set(rt, ctx, 0x08ABE3A4u, {res, vtable, 3u, middle, frame.at(0xCu), 0x80u});
        call_set(rt, ctx, 0x08B85EB8u, {frame.at(0x4u), frame.at(0xCu), frame.at(0x1u)});
        call_set(rt, ctx, 0x08A6D2D4u, {frame.at(0x8u), frame.at(0x4u)});
        const u32 extra = word(rt, frame.at(0x8u));
        ctx.gpr[5] = extra;
        if (object != frame.at(0x8u)) call_set(rt, ctx, 0x08A5BAD8u, {object, extra});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
        const u32 data = word(rt, frame.at(0x4u));
        const u32 header = data - 0xCu;
        if (header != 0x08D74FD0u) {
            const u32 c = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
            if (static_cast<s32>(c) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    }
}
// 0x08A2E128: with a2 >= 4 (signed), calls the virtual +0x3C of each of the four entries of the list at a3 (entry 3 is a tail call)
// and passes the result with the global at 0x08CF6648 and the index to func_08B0997C; entry 3 is passed the global read after
// entry 2 and index 3, as a tail call. A null entry goes through 0x08CAC378.
void func_08A2E128(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 pointer = ctx.gpr[7];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}});
        if (count >= 4) {
            const u32 global = word(rt, 0x08CF6648u);
            for (u32 index = 0; index < 3; ++index) {
                const u32 entry = word(rt, pointer + 4u * index);
                if (entry == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAC378u});
                const u32 res = call_set(rt, ctx, word(rt, word(rt, entry) + 0x3Cu), {entry});
                call_set(rt, ctx, 0x08B0997Cu, {global, index, res});
            }
            const u32 last = word(rt, pointer + 0xCu);
            const u32 global2 = word(rt, 0x08CF6648u);
            if (last == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAC378u});
            const u32 res3 = call_set(rt, ctx, word(rt, word(rt, last) + 0x3Cu), {last});
            ctx.gpr[4] = global2;
            ctx.gpr[5] = 3u;
            ctx.gpr[6] = res3;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B0997Cu);
}
// 0x08A36104: with two or more entries in the list at a3: the virtual +0xC of entry 0 writes frame+8, that of entry 1 writes frame+0xC;
// func_08A354EC(frame+4, a1) fills frame+4 and func_08A351B4(*frame+4, frame+8, frame+0xC) takes it (null pointers go through 0x08CACF04).
// Then func_08A5B9EC releases frame+4, and the two pieces at frame+0xC and frame+8 are released with func_08B60804 and func_08B8542C
// unless they are the empty header 0x08D74FD0.
void func_08A36104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 arg1 = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x1Cu}, {16u, 0x10u}});
    if (count >= 2) {
        const u32 first = word(rt, list);
        if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACEB8u});
        call_set(rt, ctx, word(rt, word(rt, first) + 0xCu), {frame.at(0x8u), first});
        const u32 second = word(rt, list + 0x4u);
        if (second == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACEB8u});
        call_set(rt, ctx, word(rt, word(rt, second) + 0xCu), {frame.at(0xCu), second});
        call_set(rt, ctx, 0x08A354ECu, {frame.at(0x4u), arg1});
        const u32 pointer = word(rt, frame.at(0x4u));
        if (pointer == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACF04u});
        call_set(rt, ctx, 0x08A351B4u, {pointer, word(rt, frame.at(0x8u)), word(rt, frame.at(0xCu))});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
        const u32 data1 = word(rt, frame.at(0xCu));
        const u32 header1 = data1 - 0xCu;
        if (header1 != 0x08D74FD0u) {
            const u32 c1 = call_set(rt, ctx, 0x08B60804u, {data1 - 0x4u, 0xFFFFFFFFu});
            if (static_cast<s32>(c1) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header1, frame.at(0x1u)});
        }
        const u32 data2 = word(rt, frame.at(0x8u));
        const u32 header2 = data2 - 0xCu;
        if (header2 != 0x08D74FD0u) {
            const u32 c2 = call_set(rt, ctx, 0x08B60804u, {data2 - 0x4u, 0xFFFFFFFFu});
            if (static_cast<s32>(c2) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header2, frame.at(0x0u)});
        }
    }
}
// 0x08A80D88 (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08CB1574, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08A76A94() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then 0x08B878E8(object, 0x08CB1584, 0x08A80BEC, 0x08A80BEC) registers a handler, and the 8-byte pairs at 0x08C8F1B8 (frame +0x10)
// and 0x08C8F1B0 (frame +8) are registered by 0x08C28510(object, 0x08CF6FC0, +0x10) and 0x08C28510(object, 0x08CF6F9C, +8).
void func_08A80D88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}, {17u, 0x24u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CB1574u, frame.at(0x1u)});
    call_set(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call_set(rt, ctx, 0x08A76A94u, {});
    ctx.gpr[16] = handle;
    if (handle != 0u) call_set(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CB1584u, 0x08A80BECu, 0x08A80BECu});
    auto copy_pair = [&](u32 source, u32 slot) {
        put(rt, frame.at(slot), word(rt, source));
        put(rt, frame.at(slot + 0x4u), word(rt, source + 0x4u));
    };
    copy_pair(0x08C8F1B8u, 0x10u);
    copy_pair(0x08C8F1B0u, 0x8u);
    call_set(rt, ctx, 0x08C28510u, {object, 0x08CF6FC0u, frame.at(0x10u)});
    call_set(rt, ctx, 0x08C28510u, {object, 0x08CF6F9Cu, frame.at(0x8u)});
}
void func_08C2E3D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); G[19] = frame.at(0xCu); G[18] = G[5]; G[5] = G[8]; G[17] = G[4]; G[4] = G[19]; G[16] = G[6]; call_here(rt, ctx, 0x08AA27A4u); G[4] = word(rt, G[17] + 0x18u); G[3] = word(rt, G[16]); G[2] = G[4] & 1u; G[5] = word(rt, G[17] + 0x14u); if (G[2] == 0u) { G[2] = sra(G[4], 1); G[4] = G[3] + G[2]; G[2] = G[5]; } else { G[2] = sra(G[4], 1); G[4] = G[3] + G[2]; G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[5] = word(rt, G[17] + 0x20u); G[6] = G[2]; G[2] = G[5] & 1u; G[3] = word(rt, G[17] + 0x1Cu); if (G[2] != 0u) { G[2] = sra(G[5], 1); G[2] += G[6]; G[3] = word(rt, G[2]); G[4] = word(rt, G[17] + 0x1Cu); G[3] += G[4]; G[3] = word(rt, G[3]); } G[17] = frame.at(4u); G[5] = sra(G[5], 1); G[5] = G[6] + G[5]; G[4] = G[17]; G[16] = frame.at(8u); G[6] = G[19]; call_here(rt, ctx, G[3]); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08C2DC0Cu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(0xCu)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } }  G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_08C36358(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x40u), G[31]); put(rt, frame.at(0x3Cu), G[23]); put(rt, frame.at(0x38u), G[22]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x24u), G[17]); G[2] = 0xAAAAAAABu; G[16] = G[5] - G[4]; G[3] = sra(G[16], 2); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[3] = ctx.lo; G[18] = G[4]; G[3] = static_cast<std::int32_t>(G[3]) < 2 ? 1u : 0u; if (G[3] == 0u) { G[17] = G[5] - 0xCu; G[20] = G[16] - 0xCu; G[23] = frame.at(4u); G[21] = frame.at(0x10u); G[19] = G[17]; G[22] = G[4] + 4u; do { G[2] = word(rt, G[17]); G[16] = G[19] + 4u; G[4] = G[21]; G[5] = G[16]; put(rt, frame.at(0xCu), G[2]); call_here(rt, ctx, 0x08AAE214u); G[19] -= 0xCu; G[2] = load8(G[17] + 8u); G[3] = word(rt, G[18]); G[4] = G[16]; store8(frame.at(0x14u), G[2]); put(rt, G[17], G[3]); if (G[16] != G[22]) { G[5] = word(rt, G[18] + 4u); call_here(rt, ctx, 0x08A5BAD8u); } G[2] = 0xAAAAAAABu; G[16] = sra(G[20], 2); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[16])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[16] = ctx.lo; G[3] = load8(G[18] + 8u); G[2] = word(rt, frame.at(0xCu)); G[4] = G[23]; store8(G[17] + 8u, G[3]); G[5] = G[21]; put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08AAE214u); G[6] = G[16]; G[2] = load8(frame.at(0x14u)); G[8] = G[16]; G[5] = 0u; G[7] = frame.at(0u); G[4] = G[18]; store8(frame.at(8u), G[2]); call_here(rt, ctx, 0x08C36114u); G[4] = G[23]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = static_cast<std::int32_t>(G[16]) < 2 ? 1u : 0u; G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); G[17] -= 0xCu; G[20] -= 0xCu; } while (G[16] == 0u); } G[16] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x28u)); G[23] = word(rt, frame.at(0x3Cu)); G[22] = word(rt, frame.at(0x38u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[17] = word(rt, frame.at(0x24u)); }  } }
void func_08836FD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x10u), G[16]); G[18] = G[4]; G[17] = G[8]; if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); if (G[16] == 0u) { G[4] = 0x08C9B798u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(0xCu); call_here(rt, ctx, G[2]); G[5] = word(rt, frame.at(0xCu)); G[4] = 0x08CE2BCCu; G[6] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B20A54u); G[4] = word(rt, frame.at(0xCu)); put(rt, G[17], G[2]); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); } } } else { G[5] = word(rt, G[8]); G[4] = 0x08CE2BCCu; call_here(rt, ctx, 0x08B20968u); G[16] = frame.at(4u); G[5] = G[2]; G[4] = G[16]; G[17] = frame.at(8u); G[6] = frame.at(2u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = word(rt, frame.at(8u)); if (G[18] != G[17]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_0885D5E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[23]); put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[2] = 0x08CA0000u; G[3] = 0x08C9F588u; G[23] = 0xFFFFFFFFu; G[22] = 2u; G[21] = 0u; G[16] = G[4]; G[4] += 0x50u; G[5] = load8(0x08C9F588u) | (load8(0x08C9F588u + 1u) << 8) | (load8(0x08C9F588u + 2u) << 16) | (load8(0x08C9F588u + 3u) << 24); G[20] = G[16]; G[19] = G[16]; G[18] = G[16] + 0x128u; G[17] = G[16] + 0x58u; store8(G[16], G[5]); store8(G[16] + 1u, G[5] >> 8); store8(G[16] + 2u, G[5] >> 16); store8(G[16] + 3u, G[5] >> 24); call_here(rt, ctx, 0x088A719Cu); G[4] = G[16] + 0x120u; call_here(rt, ctx, 0x088A719Cu); G[3] = 0xFFFFFFFFu; G[2] = 1u; store8(G[16] + 0x15u, G[2]); G[4] = G[16] + 4u; G[5] = 0u; put(rt, G[16] + 0x30u, G[3]); G[6] = 0x11u; store8(G[16] + 0x16u, 0u); store8(G[16] + 0x17u, 0u); put(rt, G[16] + 0x1Cu, G[3]); put(rt, G[16] + 0x20u, G[3]); put(rt, G[16] + 0x24u, G[3]); put(rt, G[16] + 0x28u, 0u); put(rt, G[16] + 0x4Cu, 0u); put(rt, G[16] + 0x2Cu, G[3]); put(rt, G[16] + 0x18u, 0u); call_here(rt, ctx, 0x08B36018u); do { G[4] = G[17]; call_here(rt, ctx, 0x0889793Cu); G[21] += 1u; G[4] = G[18]; call_here(rt, ctx, 0x0889793Cu); G[17] += 0x30u; store8(G[20] + 0x40u, 0u); G[18] += 0x30u; G[20] += 1u; put(rt, G[19] + 0x44u, G[23]); G[19] += 4u; } while (G[21] != G[22]); G[17] = G[16]; G[18] = 0u; G[20] = 0xFFFFFFFFu; G[19] = 2u; G[16] += 0xB8u; do { G[4] = G[16]; G[18] += 1u; call_here(rt, ctx, 0x0889793Cu); G[16] += 0x30u; put(rt, G[17] + 0x118u, G[20]); G[17] += 4u; } while (G[18] != G[19]); G[23] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }
void func_088666F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[6] = 0x11u; G[19] = G[5]; G[21] = G[19] + 0x2Cu; G[18] = G[4]; G[20] = G[18] + 0x20u; G[17] = G[4] + 0x22u; G[16] = G[5] + 0x18u; G[2] = word(rt, G[5]); put(rt, G[4], G[2]); G[4] = G[17]; G[2] = word(rt, G[5] + 4u); G[5] = 0u; put(rt, G[18] + 4u, G[2]); G[2] = sext(load8(G[19] + 8u), 8); store8(G[18] + 8u, G[2]); G[3] = sext(load8(G[19] + 9u), 8); store8(G[18] + 9u, G[3]); G[2] = sext(load8(G[19] + 0xAu), 8); store8(G[18] + 0xAu, G[2]); G[7] = sext(load8(G[19] + 0xBu), 8); store8(G[18] + 0xBu, G[7]); G[3] = word(rt, G[19] + 0x10u); G[2] = word(rt, G[19] + 0xCu); put(rt, G[18] + 0x14u, G[3]); put(rt, G[18] + 0x10u, G[2]); G[7] = word(rt, G[19] + 0x14u); put(rt, G[18] + 0x18u, G[7]); call_here(rt, ctx, 0x08B36018u); G[3] = G[18] + 0x1Cu; G[2] = load8(G[16]) | (load8(G[16] + 1u) << 8) | (load8(G[16] + 2u) << 16) | (load8(G[16] + 3u) << 24); G[7] = load8((G[16] + 4u)) | (load8((G[16] + 4u) + 1u) << 8) | (load8((G[16] + 4u) + 2u) << 16) | (load8((G[16] + 4u) + 3u) << 24); G[8] = load8((G[16] + 8u)) | (load8((G[16] + 8u) + 1u) << 8) | (load8((G[16] + 8u) + 2u) << 16) | (load8((G[16] + 8u) + 3u) << 24); G[9] = load8((G[16] + 0xCu)) | (load8((G[16] + 0xCu) + 1u) << 8) | (load8((G[16] + 0xCu) + 2u) << 16) | (load8((G[16] + 0xCu) + 3u) << 24); G[10] = G[19] + 0x28u; G[4] = G[20]; G[5] = 0xFFFFFFFFu; G[6] = 2u; store8(G[17], G[2]); store8(G[17] + 1u, G[2] >> 8); store8(G[17] + 2u, G[2] >> 16); store8(G[17] + 3u, G[2] >> 24); store8((G[17] + 4u), G[7]); store8((G[17] + 4u) + 1u, G[7] >> 8); store8((G[17] + 4u) + 2u, G[7] >> 16); store8((G[17] + 4u) + 3u, G[7] >> 24); store8((G[17] + 8u), G[8]); store8((G[17] + 8u) + 1u, G[8] >> 8); store8((G[17] + 8u) + 2u, G[8] >> 16); store8((G[17] + 8u) + 3u, G[8] >> 24); store8((G[17] + 0xCu), G[9]); store8((G[17] + 0xCu) + 1u, G[9] >> 8); store8((G[17] + 0xCu) + 2u, G[9] >> 16); store8((G[17] + 0xCu) + 3u, G[9] >> 24); store8(G[18] + 0x1Cu, 0u); store8(G[3] + 1u, 0u); store8(G[3] + 2u, 0u); store8(G[3] + 3u, 0u); G[2] = load8(G[10]) | (load8(G[10] + 1u) << 8) | (load8(G[10] + 2u) << 16) | (load8(G[10] + 3u) << 24); store8(G[3], G[2]); store8(G[3] + 1u, G[2] >> 8); store8(G[3] + 2u, G[2] >> 16); store8(G[3] + 3u, G[2] >> 24); call_here(rt, ctx, 0x08B36018u); G[2] = G[19] + 0x30u; G[3] = load8(G[19] + 0x2Cu); store8(G[18] + 0x20u, G[3]); G[4] = load8(G[21] + 1u); store8(G[20] + 1u, G[4]); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_302
} // namespace gt::game

#define HOT302(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_302::name, gt::ReturnKind::kind)
// HOT302(0x08A3676Cu, func_08A3676C, Word);  // no comparable synthetic case yet
// HOT302(0x08A8A034u, func_08A8A034, Word);  // no comparable synthetic case yet
HOT302(0x08A98CDCu, func_08A98CDC, Word);
HOT302(0x0883EB00u, func_0883EB00, Word);
HOT302(0x088DC1F0u, func_088DC1F0, Word);
HOT302(0x088E5C88u, func_088E5C88, Word);
HOT302(0x088EE010u, func_088EE010, Word);
HOT302(0x089BCE20u, func_089BCE20, Word);
HOT302(0x08A1F7C0u, func_08A1F7C0, Word);
HOT302(0x08A2E128u, func_08A2E128, Word);
HOT302(0x08A36104u, func_08A36104, Word);
HOT302(0x08A80D88u, func_08A80D88, Word);
// HOT302(0x08C2E3D8u, func_08C2E3D8, Word);  // no comparable synthetic case yet
HOT302(0x08C36358u, func_08C36358, Word);
// HOT302(0x08836FD4u, func_08836FD4, Word);  // no comparable synthetic case yet
HOT302(0x0885D5E0u, func_0885D5E0, Word);
HOT302(0x088666F0u, func_088666F0, Word);
