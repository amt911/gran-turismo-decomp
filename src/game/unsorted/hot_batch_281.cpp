// Hot batch 281: seventy-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (a guarded read through a cache, a vector insert, a bounding box of four rotated corners).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_281 {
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

// 0x08938984 (a0 = the owner, a1 = an index, a2 = a text; v0 = the owner's word +4's writer handle): with the index below the count at the owner's word +4's
// +8, the entry's word +0x10 (8 bytes each; -1 when the index is negative or past the count) is taken, and under the lock at owner + 0x3C (0x08B344E0)
// 0x0893A61C(owner + 0x28, entry, index, text) is tried first; a zero answer writes the text: with bit 0 of the table's halfword +4 set
// 0x08938940(owner, owner's word +0x24 + the entry's word +0x14, text), else 0x08B79A88(text, that address, the table's word +0xC) copies it. Either way
// 0x0893A4AC(owner + 0x28, entry, index, text) commits and 0x08B3457C releases the lock.
void func_08938984(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{22u, 0x18u}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x1Cu}, {21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}});
    const u32 owner = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 text = ctx.gpr[6];
    ctx.gpr[17] = owner;
    ctx.gpr[16] = index;
    ctx.gpr[18] = text;
    ctx.gpr[22] = 0u;
    const u32 table = word(rt, owner + 4u);
    const u32 count = word(rt, table + 8u);
    if (index >= count) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = table;
        return;
    }
    const u32 writer = word(rt, table + 0xCu);
    ctx.gpr[22] = writer;
    u32 record = 0xFFFFFFFFu;
    if (static_cast<s32>(index) >= 0 && static_cast<s32>(index) < static_cast<s32>(count)) {
        record = word(rt, table + (index << 3u) + 0x10u);
    }
    const u32 lock = owner + 0x3Cu;
    const u32 slot = owner + 0x28u;
    ctx.gpr[4] = lock;
    call_here(rt, ctx, 0x08B344E0u);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = record;
    ctx.gpr[6] = index;
    ctx.gpr[7] = text;
    call_here(rt, ctx, 0x0893A61Cu);
    if (ctx.gpr[2] == 0u) {
        const u32 table_now = word(rt, owner + 4u);
        const u32 entry = table_now + (index << 3u);
        const u32 base = word(rt, owner + 0x24u);
        const u32 target = base + word(rt, entry + 0x14u);
        if ((load16(table_now + 4u) & 1u) != 0u) {
            ctx.gpr[4] = owner;
            ctx.gpr[5] = target;
            ctx.gpr[6] = text;
            call_here(rt, ctx, 0x08938940u);
        } else {
            ctx.gpr[4] = text;
            ctx.gpr[5] = target;
            ctx.gpr[6] = writer;
            call_here(rt, ctx, 0x08B79A88u);
        }
        ctx.gpr[4] = slot;
        ctx.gpr[5] = record;
        ctx.gpr[6] = index;
        ctx.gpr[7] = text;
        call_here(rt, ctx, 0x0893A4ACu);
    }
    ctx.gpr[4] = lock;
    call_here(rt, ctx, 0x08B3457Cu);
    ctx.gpr[2] = writer;
}
// 0x089A2074 (a0 = a holder, a1 = an index): when the index is below the count that the vtable's slot 0x1C8 returns (a0 = holder),
// the list entry at the holder's +0xA8 list + index * 0x28 goes to 0x08BF5450 (a0 = list, a1 = entry + 0x28, a2 = entry).
// Otherwise a new entry is built on the frame by 0x089D76A8; it is copied to the list's current slot (or 0x08BF5120 is called
// when the list is full, and the slot is left as it is) and 0x089D6684 takes the frame.
void func_089A2074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x34u}, {16u, 0x30u}, {31u, 0x38u}});
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    ctx.gpr[17] = self;
    ctx.gpr[16] = index;
    bool in_range = false;
    if (static_cast<s32>(index) >= 0) {
        call_here(rt, ctx, word(rt, word(rt, self) + 0x1C8u));
        in_range = static_cast<s32>(index) < static_cast<s32>(ctx.gpr[2]);
    }
    if (in_range) {
        const u32 base = word(rt, self + 0xA8u);
        const u32 entry = base + (index << 5u) + (index << 3u);
        ctx.gpr[4] = self + 0xA8u;
        ctx.gpr[5] = entry + 0x28u;
        ctx.gpr[6] = entry;
        call_here(rt, ctx, 0x08BF5450u);
        return;
    }
    const u32 list = self + 0xA8u;
    ctx.gpr[16] = list;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x089D76A8u);
    const u32 cursor = word(rt, list + 4u);
    const u32 end = word(rt, list + 8u);
    put(rt, frame.at(0u), 0x08CCE6E0u);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x24u), 0u);
    if (cursor == end) {
        ctx.gpr[4] = list;
        ctx.gpr[5] = cursor;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, 0x08BF5120u);
    } else {
        if (cursor != 0u) {
            for (u32 offset = 0u; offset <= 0x24u; offset += 4u) put(rt, cursor + offset, word(rt, frame.at(offset)));
        }
        put(rt, list + 4u, cursor + 0x28u);
    }
    ctx.gpr[4] = frame.at(0u);
    put(rt, frame.at(0u), 0x08CCE6E0u);
    call_here(rt, ctx, 0x089D6684u);
}
// 0x089A91D4 (a0 = a mode, a1 = an id): mode 1 with id 0xFFFF logs seven fixed strings through 0x08B28DCC and tail-calls
// 0x08A92114 with a fixed argument block; mode 0 with id 0xFFFF logs six through 0x08B28DC4 and tail-calls it with the seventh.
// Any other call returns with v0 = 1, or v0 = 0xFFFF for a mode of 0 or 1 whose id is not 0xFFFF.
void func_089A91D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0u), ctx.gpr[31]);
    const u32 mode = ctx.gpr[4];
    const u32 id = ctx.gpr[5];
    ctx.gpr[2] = 1u;
    if (mode == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        ctx.gpr[4] = 0x08CF4ACCu;
        if (id != 0xFFFFu) return;
        static constexpr u32 kFirst[] = {0x08CF4ACCu, 0x08CF4AA4u, 0x08CF4A7Cu, 0x08CF4A54u, 0x08CF4A2Cu, 0x08CF4A04u, 0x08CF49DCu};
        for (const u32 text : kFirst) {
            ctx.gpr[4] = text;
            call_here(rt, ctx, 0x08B28DCCu);
        }
        tail_call(ctx, 0x08A92114u, {0x08CF49C0u, 0x08CA5070u, 0x180u, 0x089A88C4u, 0x089B2E88u, 0x089A88E8u});
    } else if (mode == 0u) {
        ctx.gpr[2] = 0xFFFFu;
        ctx.gpr[4] = 0x08CF49DCu;
        if (id != 0xFFFFu) return;
        static constexpr u32 kSecond[] = {0x08CF49DCu, 0x08CF4A04u, 0x08CF4A2Cu, 0x08CF4A54u, 0x08CF4A7Cu, 0x08CF4AA4u};
        for (const u32 text : kSecond) {
            ctx.gpr[4] = text;
            call_here(rt, ctx, 0x08B28DC4u);
        }
        ctx.gpr[4] = 0x08CF4ACCu;
        tail_call(ctx, 0x08B28DC4u, {});
    }
}
// 0x08A153C4 (a0 = a holder, a1 = min x, a2 = min y, a3 = max x, t0 = max y; v0 = sp + 0x20): rotates the four corners of the box (min x, min y) /
// (max x, max y) and grows the box around them. With the holder's word +0 clear its float +4 is the cosine and the negated float at +8 the sine, else 1.0 and
// 0.0. The corners' midpoints ((min + max) * 0.5) sit on the frame at +0 and +0x10, the ends at +8 / +0xC and +0x14 / +0x18 / +0x1C; the output pointers start
// at +999999 (the minima) and -999999 (the maxima) and each of the four pairs (x at +0 / +0x10, y at +4 / +0x14 alternate) is rotated (x' = cos x - sin y,
// y' = sin x + cos y) and folded into the box.
void func_08A153C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4], min_x = ctx.gpr[5], min_y = ctx.gpr[6], max_x = ctx.gpr[7], max_y = ctx.gpr[8];
    GuestFrame frame(ctx, 0x20u);
    float cosine = 1.0f;
    float sine = 0.0f;
    if (word(rt, holder) == 0u) {
        cosine = float_at(rt, holder + 0x4u);
        sine = -float_at(rt, holder + 0x8u);
    }
    const float x0 = float_at(rt, min_x);
    const float x1 = float_at(rt, max_x);
    const float y0 = float_at(rt, min_y);
    const float y1 = float_at(rt, max_y);
    const float mid_x = psp_mul(x0 + x1, 0.5f);
    const float mid_y = psp_mul(y0 + y1, 0.5f);
    put_float(rt, min_x, 999999.0f);
    put_float(rt, max_x, -999999.0f);
    put_float(rt, frame.at(0x8u), x1);
    put_float(rt, min_y, 999999.0f);
    put_float(rt, frame.at(0x10u), mid_x);
    put_float(rt, frame.at(0x14u), y1);
    put_float(rt, frame.at(0x18u), x0);
    put_float(rt, frame.at(0x1Cu), mid_y);
    put_float(rt, frame.at(0x0u), mid_x);
    put_float(rt, max_y, -999999.0f);
    put_float(rt, frame.at(0x4u), y0);
    put_float(rt, frame.at(0xCu), mid_y);
    const u32 end = frame.at(0x20u);
    u32 cursor = frame.at(0x0u);
    do {
        const float point_x = float_at(rt, cursor);
        const float point_y = float_at(rt, cursor + 0x4u);
        const float current_min_x = float_at(rt, min_x);
        float rotated_x = psp_mul(cosine, point_x);
        const float sine_y = psp_mul(sine, point_y);
        float rotated_y = psp_mul(sine, point_x);
        const float cosine_y = psp_mul(cosine, point_y);
        rotated_x = rotated_x - sine_y;
        const bool below = rotated_x < current_min_x;
        rotated_y = rotated_y + cosine_y;
        if (below) put_float(rt, min_x, rotated_x);
        if (float_at(rt, max_x) < rotated_x) put_float(rt, max_x, rotated_x);
        if (rotated_y < float_at(rt, min_y)) put_float(rt, min_y, rotated_y);
        if (float_at(rt, max_y) < rotated_y) put_float(rt, max_y, rotated_y);
        cursor += 0x8u;
    } while (cursor != end);
    ctx.gpr[2] = end;
}
// 0x08A5B2D0 (a0 = a holder, a1 = a record; v0 = 0 on return): when the holder's count at +0x3C is not zero, for each of its entries
// (the list at +0x38) the entry's vtable slot 0x120 gives a value; the running index times it, plus the record's +0x1C word
// (or its +0x18 object's +0xC when that word is zero), is the offset that 0x08A57B54 uses with the list and the record's +0x18 stamp.
// Then 0x08A56974 and 0x08A5B9EC follow, and the loop runs while the index is below the count.
void func_08A5B2D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x20u}, {18u, 0x18u}, {31u, 0x34u}, {30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u},
                                          {21u, 0x24u}, {19u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    ctx.gpr[20] = record;
    ctx.gpr[18] = self;
    if (word(rt, self + 0x3Cu) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 list = self + 0x38u;
    const u32 stamp = record + 0x18u;
    ctx.gpr[22] = list;
    ctx.gpr[21] = stamp;
    ctx.gpr[30] = 0x08CB0000u;
    ctx.gpr[23] = 0x08CB0000u;
    u32 index = 0u;
    do {
        const u32 entry = word(rt, self + 0x38u);
        ctx.gpr[4] = 0x08CAFB04u;
        if (entry == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 vtable = word(rt, entry);
        ctx.gpr[4] = entry;
        call_here(rt, ctx, word(rt, vtable + 0x120u));
        const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(index)) * static_cast<s32>(ctx.gpr[2]);
        const u32 low = static_cast<u32>(product);
        ctx.lo = low;
        ctx.hi = static_cast<u32>(product >> 32);
        ++index;
        const u32 key = word(rt, record + 0x1Cu);
        u32 offset = key + low;
        if (key == 0u) {
            const u32 owner = word(rt, record + 0x18u);
            if (owner == 0u) {
                ctx.gpr[4] = 0x08CAFB0Cu;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            offset = word(rt, owner + 0xCu) + low;
        }
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = list;
        ctx.gpr[6] = stamp;
        ctx.gpr[7] = offset;
        call_here(rt, ctx, 0x08A57B54u);
        const u32 result = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CAFBB4u;
        if (result == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = result;
        call_here(rt, ctx, 0x08A56974u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    } while (index < word(rt, self + 0x3Cu));
    ctx.gpr[2] = 0u;
}
// 0x08A75DB8 (a0 = a vector: begin at +0, end at +4): with two or more elements, 0x08B89054 is called for each element except the
// last (a0 = the frame's slot, a1 = element + 4), with 0x08BEED1C between the calls. Then 0x08A69654, 0x08A6A23C and 0x08A69D68 work
// on the frame; the slot's value minus 0xC is compared with 0x08D74FD0 and, when different, 0x08B60804 runs and, if its result is not
// positive, 0x08B8542C. With fewer than two elements it returns v0 = 0x08D70000 and v1 = 1.
void func_08A75DB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {31u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[17] = self;
    const u32 begin = word(rt, self);
    const u32 end = word(rt, self + 4u);
    const u32 count = sra(end - begin, 2);
    ctx.gpr[2] = 0x08D70000u;
    if (static_cast<s32>(count) < 2) {
        ctx.gpr[3] = 1u;
        return;
    }
    const u32 sentinel = 0x08D74FD0u;
    ctx.gpr[21] = sentinel;
    put(rt, frame.at(8u), sentinel + 0xCu);
    const u32 cell = frame.at(8u);
    ctx.gpr[20] = cell;
    ctx.gpr[18] = 0x08CB0000u;
    const u32 last = count - 1u;
    u32 index = 0u;
    for (;;) {
        const u32 element = word(rt, word(rt, self) + (index << 2u));
        ctx.gpr[4] = cell;
        ctx.gpr[5] = element + 4u;
        ++index;
        call_here(rt, ctx, 0x08B89054u);
        ctx.gpr[4] = cell;
        ctx.gpr[5] = 0x08CB0DD0u;
        ctx.gpr[6] = 2u;
        if (index == last) break;
        call_here(rt, ctx, 0x08BEED1Cu);
    }
    const u32 list_end = word(rt, self + 4u);
    ctx.gpr[18] = list_end;
    ctx.gpr[16] = frame.at(4u);
    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = cell;
    call_here(rt, ctx, 0x08A69654u);
    ctx.gpr[5] = frame.at(4u);
    ctx.gpr[4] = list_end - 4u;
    call_here(rt, ctx, 0x08A6A23Cu);
    ctx.gpr[4] = frame.at(4u);
    call_here(rt, ctx, 0x08A69D68u);
    const u32 slot = word(rt, frame.at(8u));
    const u32 new_end = slot - 0xCu;
    if (new_end != sentinel) {
        ctx.gpr[4] = slot - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = new_end;
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
}
// 0x08A7CD30 (a0 = the holder's first argument, a2 = a mode, a3 = a handle): 0x08A7C3A4 fills a frame slot first (a0 = the slot). Mode 1
// reads the slot's pointer (a null one is reported with 0x08A5BB7C) and goes through 0x08A92548, 0x08A7CCB8 and 0x08A5B9EC. Mode 2 reads
// the handle's object (null ones are reported with 0x08A5BB7C), calls its vtable slot 0x5C, then 0x08A92548, 0x08A7CB20, 0x08A5B9EC
// and 0x08A69D68. Both finish with 0x08A5B9EC on the slot. Other modes only do the first call and the last one.
void func_08A7CD30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x20u}, {18u, 0x18u}, {16u, 0x10u}, {31u, 0x24u}, {19u, 0x1Cu}, {17u, 0x14u}});
    const u32 mode = ctx.gpr[6];
    const u32 handle = ctx.gpr[7];
    const u32 slot = frame.at(0xCu);
    ctx.gpr[20] = slot;
    ctx.gpr[18] = handle;
    ctx.gpr[16] = mode;
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A7C3A4u);
    if (mode == 1u) {
        const u32 pointer = word(rt, frame.at(0xCu));
        const u32 cursor = frame.at(8u);
        ctx.gpr[16] = cursor;
        if (pointer == 0u) {
            ctx.gpr[4] = 0x08CB1360u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = cursor;
        ctx.gpr[5] = handle;
        call_here(rt, ctx, 0x08A92548u);
        ctx.gpr[4] = pointer;
        ctx.gpr[5] = cursor;
        call_here(rt, ctx, 0x08A7CCB8u);
        ctx.gpr[4] = cursor;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else if (mode == 2u) {
        const u32 flags = word(rt, frame.at(0xCu));
        if (flags == 0u) {
            ctx.gpr[4] = 0x08CB1360u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 object = word(rt, handle);
        if (object == 0u) {
            ctx.gpr[4] = 0x08CB1350u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 cursor = frame.at(4u);
        ctx.gpr[16] = cursor;
        ctx.gpr[5] = object;
        ctx.gpr[4] = cursor;
        call_here(rt, ctx, word(rt, word(rt, object) + 0x5Cu));
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = handle + 4u;
        call_here(rt, ctx, 0x08A92548u);
        ctx.gpr[4] = flags;
        ctx.gpr[5] = cursor;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, 0x08A7CB20u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = cursor;
        call_here(rt, ctx, 0x08A69D68u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08A87558 (a0 = self): 0x08B85EB8 fills a frame slot (a0 = the slot, a1 = 0x08CB194C, a2 = the slot's byte 1), then self's
// vtable slot 0x108 runs on self with the slot as a1. The word the slot now holds minus 0xC is compared with 0x08D74FD0; when
// different, 0x08B60804 runs and, if its result is not positive, 0x08B8542C. 0x08A76A94 returns a handle, kept in self + 0x38 (after
// 0x08A5BA08 and 0x08A5B930 for the old one); then 0x08C2A53C runs twice on self with the tables at 0x08C8F4F4 and 0x08C8F4EC.
// v0 is the second call's result.
void func_08A87558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}, {17u, 0x24u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[18] = self;
    ctx.gpr[16] = frame.at(4u);
    const u32 method = word(rt, word(rt, self) + 0x108u);
    ctx.gpr[17] = method;
    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = 0x08CB194Cu;
    ctx.gpr[6] = frame.at(1u);
    call_here(rt, ctx, 0x08B85EB8u);
    ctx.gpr[5] = frame.at(4u);
    ctx.gpr[4] = self;
    call_here(rt, ctx, method);
    const u32 made = word(rt, frame.at(4u));
    const u32 result_slot = made - 0xCu;
    const u32 sentinel = 0x08D74FD0u;
    ctx.gpr[16] = result_slot;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = made - 4u;
    if (result_slot != sentinel) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = result_slot;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    call_here(rt, ctx, 0x08A76A94u);
    const u32 handle = ctx.gpr[2];
    ctx.gpr[16] = handle;
    ctx.gpr[4] = handle;
    if (handle != 0u) call_here(rt, ctx, 0x08A5BA08u);
    const u32 previous = word(rt, self + 0x38u);
    ctx.gpr[4] = previous;
    if (previous != 0u) call_here(rt, ctx, 0x08A5B930u);
    const u32 table_a3 = word(rt, 0x08C8F4F4u);
    const u32 table_t0 = word(rt, 0x08C8F4F4u + 4u);
    put(rt, self + 0x38u, handle);
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0x08CF6FC0u;
    ctx.gpr[6] = frame.at(0x10u);
    ctx.gpr[7] = table_a3;
    ctx.gpr[8] = table_t0;
    put(rt, frame.at(0x10u), table_a3);
    put(rt, frame.at(0x14u), table_t0);
    call_here(rt, ctx, 0x08C2A53Cu);
    const u32 second_a3 = word(rt, 0x08C8F4ECu);
    const u32 second_t0 = word(rt, 0x08C8F4ECu + 4u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0x08CF6F9Cu;
    ctx.gpr[6] = frame.at(8u);
    ctx.gpr[7] = second_a3;
    ctx.gpr[8] = second_t0;
    put(rt, frame.at(8u), second_a3);
    put(rt, frame.at(0xCu), second_t0);
    call_here(rt, ctx, 0x08C2A53Cu);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_281
} // namespace gt::game

#define HOT281(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_281::name, gt::ReturnKind::kind)
HOT281(0x08938984u, func_08938984, Word);
HOT281(0x089A2074u, func_089A2074, Word);
HOT281(0x089A91D4u, func_089A91D4, Word);
HOT281(0x08A153C4u, func_08A153C4, Word);
HOT281(0x08A5B2D0u, func_08A5B2D0, Word);
HOT281(0x08A75DB8u, func_08A75DB8, Word);
HOT281(0x08A7CD30u, func_08A7CD30, Word);
HOT281(0x08A87558u, func_08A87558, Word);
