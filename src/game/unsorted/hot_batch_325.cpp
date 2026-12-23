// Hot batch 325: functions no route reaches (arbitrary control flow: several exits, tail calls, loops and FPU arithmetic),
// drafted from `tools.disasm` with a register-level emitter (pipeline/bodyg.py: labels and gotos over the same register-level operations as bodyx), read against the asm and verified
// by synthetic cases.
// No names: none has evidence.
// Two of them (0x08B2A680, 0x08B44528) are rewritten as structured C from the disassembly (structured rewrites, batch 89), the ones the synthetic gate compares;
// the other emitter bodies were never compared by it (registrations commented out or not comparable) and stay as they are.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_325 {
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
// `trunc.w.s` as the recompiled baseline does it: NaN and +inf give 0x7FFFFFFF, -inf 0x80000000, finite values
// truncate toward zero and clamp to the int32 range.
std::uint32_t trunc_to_word(float value) {
    if (std::isnan(value)) return 0x7FFFFFFFu;
    const double t = std::trunc(static_cast<double>(value));
    if (t >= 2147483647.0) return 0x7FFFFFFFu;
    if (t <= -2147483648.0) return 0x80000000u;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(t));
}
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

// The `bne v0, v1; addiu v0, v0, -1` loop the compiler emitted as a delay: it ends with v0 = -2 (and v1 = -1 as it was set up).
void delay_loop(psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = 0xFFFFFFFEu;
    ctx.gpr[3] = 0xFFFFFFFFu;
}


// 0x08A5BB7C: the null-handle report every checked handle load calls with its message in a0.
void report_null(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 message) { call_set(rt, ctx, 0x08A5BB7Cu, {message}); }

// Drops one reference of the string whose characters start at `data` (representation at data - 0xC, count at data - 4): the shared empty
// representation `empty` is left alone, otherwise 0x08B60804 decrements the count and `release` frees the representation (a1 = the stack
// address sp + release_slot) at zero or below. v0 is the shared representation's address until a call replaces it.
void drop_string_reference(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 data, u32 empty, u32 release,
                           unsigned representation_register = 16u, u32 release_slot = 0u) {
    const u32 representation = data - 0xCu;
    ctx.gpr[2] = empty;
    ctx.gpr[4] = data - 4u;
    if (representation == empty) return;
    ctx.gpr[representation_register] = representation;
    const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    ctx.gpr[4] = representation;
    if (remaining <= 0) call_set(rt, ctx, release, {representation, frame.at(release_slot)});
}

// ll / sc decrement of the word at `address` (nothing else runs here, so the store always succeeds and v0 is 1 afterwards): true when it was 1.
bool decrement_reaches_zero(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[2] = 1u;
    return old == 1u;
}

// Drops one use of a shared holder (use count +4, weak count +8): the last use calls the virtual +8, the last weak count the virtual +0xC.
void release_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 holder) {
    if (!decrement_reaches_zero(rt, ctx, holder + 4u)) return;
    call_indirect(rt, ctx, word(rt, word(rt, holder) + 8u), {holder});
    if (!decrement_reaches_zero(rt, ctx, holder + 8u)) return;
    call_indirect(rt, ctx, word(rt, word(rt, holder) + 0xCu), {holder});
}

// 0x0897AD70: for a count a2 > 0, with a0 the destination string and a3 the address of a checked handle (null reports 0x08CA2F84): 0x089C9C34 fills the checked word at
// sp + 0xC (null reports 0x08CA3268), the handle's virtual +0xC fills the temporary string at sp + 8, 0x089C5700(sp + 0x10, word, sp + 8) builds the string at sp + 0x10 and the
// temporary is dropped (empty representation 0x08D74FD0, freed by 0x08B8542C); a non-empty result is copied (0x08B2B5E0 / 0x08B79A88) and made into the string at sp + 4
// (0x08A44D9C), which is moved into a0 (0x08A5BAD8) unless it is that slot, released (0x08A5B9EC); the string at sp + 0x10 is dropped last.
void build_text_from_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 handle_address = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x30u}, {16u, 0x20u}, {31u, 0x34u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}});
    constexpr u32 kEmpty = 0x08D74FD0u;
    ctx.gpr[20] = destination;
    ctx.gpr[16] = handle_address;
    if (count <= 0) return;
    const u32 object_slot = frame.at(0xCu);
    ctx.gpr[19] = object_slot;
    call_set(rt, ctx, 0x089C9C34u, {object_slot});
    const u32 object = word(rt, object_slot);
    ctx.gpr[18] = object;
    if (object == 0u) report_null(rt, ctx, 0x08CA3268u);
    const u32 handle = word(rt, handle_address);
    ctx.gpr[17] = handle;
    if (handle == 0u) report_null(rt, ctx, 0x08CA2F84u);
    const u32 temporary = frame.at(8u);
    ctx.gpr[16] = temporary;
    ctx.gpr[3] = word(rt, handle);
    call_indirect(rt, ctx, word(rt, word(rt, handle) + 0xCu), {temporary, handle});
    call_set(rt, ctx, 0x089C5700u, {frame.at(0x10u), object, temporary});
    ctx.gpr[18] = kEmpty;
    drop_string_reference(rt, ctx, frame, word(rt, temporary), kEmpty, 0x08B8542Cu, 16u, 1u);
    call_set(rt, ctx, 0x08A5B9ECu, {object_slot});
    u32 data = word(rt, frame.at(0x10u));
    u32 representation = data - 0xCu;
    ctx.gpr[16] = representation;
    const u32 length = word(rt, representation);
    ctx.gpr[2] = length;
    if (length != 0u) {
        const u32 copy = call_set(rt, ctx, 0x08B2B5E0u, {length});
        ctx.gpr[16] = copy;
        call_set(rt, ctx, 0x08B79A88u, {copy, word(rt, frame.at(0x10u)), word(rt, word(rt, frame.at(0x10u)) - 0xCu)});
        const u32 slot = frame.at(4u);
        ctx.gpr[17] = slot;
        call_set(rt, ctx, 0x08A44D9Cu, {slot, copy, word(rt, word(rt, frame.at(0x10u)) - 0xCu), 1u});
        if (destination != slot) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, slot)});
        call_set(rt, ctx, 0x08A5B9ECu, {slot});
        data = word(rt, frame.at(0x10u));
        representation = data - 0xCu;
        ctx.gpr[16] = representation;
    }
    const u32 left = ctx.gpr[2];
    drop_string_reference(rt, ctx, frame, data, kEmpty, 0x08B8542Cu, 16u, 0u);
    if (data - 0xCu == kEmpty) ctx.gpr[2] = left;  // 0x0897AE9C compares with s2: v0 is not reloaded
}

// 0x08899BE4: sets the graphics library's state up in the usual order (0x08AFBF3C first, the unit scale 1.0 for 0x08B5A838, the switches 0x08B55AAC for 3, 4, 5, 6, 0 (on) and 8,
// the table 0x08CDD0A0 for 0x08B55AF8, ...) over the 480 x 272 screen and tail-jumps to 0x08AFBEF4.
void set_up_screen_state(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
        call_set(rt, ctx, 0x08AFBF3Cu, {});
        ctx.fpr[12] = 1.0f;
        ctx.fpr[14] = 1.0f;
        ctx.fpr[15] = 1.0f;
        ctx.fpr[13] = 1.0f;
        call_set(rt, ctx, 0x08B5A838u, {});
        for (const u32 state : {3u, 4u, 5u, 6u}) call_set(rt, ctx, 0x08B55AACu, {state, 0u});
        call_set(rt, ctx, 0x08B55AACu, {0u, 1u});
        call_set(rt, ctx, 0x08B55AACu, {8u, 0u});
        call_set(rt, ctx, 0x08B55AF8u, {0u, 0x08CDD0A0u, 3u, 4u});
        call_set(rt, ctx, 0x08B55924u, {0u, 4u, 2u});
        ctx.fpr[12] = 1.0f;
        ctx.fpr[13] = 1.0f;
        call_set(rt, ctx, 0x08B55820u, {});
        ctx.fpr[12] = 0.0f;
        ctx.fpr[13] = 0.0f;
        call_set(rt, ctx, 0x08B557E0u, {});
        call_set(rt, ctx, 0x08B58874u, {0x6Fu});
        ctx.fpr[12] = 0.5f;
        call_set(rt, ctx, 0x08B5877Cu, {6u});
        call_set(rt, ctx, 0x08B58874u, {2u});
        call_set(rt, ctx, 0x08B58874u, {0x71u});
        call_set(rt, ctx, 0x08B583D0u, {1u, 0xFFu, 0xFFu});
        call_set(rt, ctx, 0x08B58388u, {0x8000u, 0x8023u, 0x8023u});
        call_set(rt, ctx, 0x08B58AD0u, {0u, 0u, 0u, 1u});
        call_set(rt, ctx, 0x08B55378u, {0u, 0u, 0x1E0u, 0x110u, 0u, 0u, 0x1E0u, 0x110u});
        call_set(rt, ctx, 0x08B58AD0u, {1u, 1u, 1u, 1u});
        call_set(rt, ctx, 0x08B583D0u, {2u, 0x80u, 0x80u});
        call_set(rt, ctx, 0x08B58388u, {0x8000u, 0x8000u, 0x8000u});
        tail = true;
    }
    if (tail) jump(ctx, 0x08AFBEF4u);
}

// 0x08C42530: the first of the elements [a0, a1) (4-byte pointers to a pointer to a string) whose string 0x08B35FD8(**element, a2) finds equal to the key a2, or a1 when none
// (the search is unrolled by four with a remainder of up to three). v0 = that position.
void find_element_by_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 position = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {21u, 0x14u}, {18u, 0x8u}, {16u, 0x0u}, {31u, 0x18u}, {19u, 0xCu}, {17u, 0x4u}});
    const auto matches = [&](u32 element) {
        ctx.gpr[17] = element;
        return call_set(rt, ctx, 0x08B35FD8u, {word(rt, word(rt, element)), key}) == 0u;
    };
    const s32 blocks = static_cast<s32>(last - position) >> 4;
    ctx.gpr[20] = static_cast<u32>(blocks);
    ctx.gpr[21] = last;
    ctx.gpr[18] = key;
    ctx.gpr[16] = position;
    for (s32 block = 0; block < blocks; ++block) {
        ctx.gpr[19] = static_cast<u32>(block + 1);
        for (u32 offset = 0u; offset < 0x10u; offset += 4u) {
            if (matches(position + offset)) {
                ctx.gpr[2] = position + offset;
                return;
            }
        }
        position += 0x10u;
        ctx.gpr[16] = position;
    }
    const s32 remaining = static_cast<s32>(last - position) >> 2;
    u32 checks = remaining == 3 ? 3u : remaining == 2 ? 2u : remaining == 1 ? 1u : 0u;
    for (u32 offset = 0u; offset < checks * 4u; offset += 4u) {
        if (matches(position + offset)) {
            ctx.gpr[2] = position + offset;
            return;
        }
    }
    ctx.gpr[2] = last;
}

// 0x08B413F0 (a0 = the object, a3 = a block of 64-bit values, t0 = a kind, t2 / t3 = two arguments): only for kind 0x20 (else v0 = 0x20): 0x08B3F098(object + 0x8DC, a1, t2, t3) must
// find a record whose byte +4 is set (else v0 = 0); the handle at +0xB0 gives a 64-bit value R through its virtual +0x1C; the magnitude of block[+8] - R is handed to
// 0x08B3EA3C(*(a0 + 0x930), ...) and, when 0x08B3EA88(*(a0 + 0x930), 0x14) is below it, v0 = 1; otherwise block[+0x18] + (block[+0x10] - R) halved (rounding toward
// zero) is stored at +0x920 / +0x924 (v0 = its low word).
void store_midpoint_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 block = ctx.gpr[7];
    const u32 kind = ctx.gpr[8];
    const u32 argument_a = ctx.gpr[10];
    const u32 argument_b = ctx.gpr[11];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {21u, 0x14u}, {20u, 0x10u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x18u}});
    ctx.gpr[2] = 0x20u;
    ctx.gpr[19] = block;
    ctx.gpr[18] = object;
    if (kind != 0x20u) return;
    const u32 record = call_set(rt, ctx, 0x08B3F098u, {object + 0x8DCu, ctx.gpr[5], argument_a, argument_b});
    if (record == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = rt.memory().load8(record + 4u);
    if (ctx.gpr[2] == 0u) return;
    const u32 handle = word(rt, object + 0xB0u);
    ctx.gpr[3] = word(rt, handle); // a method that returns only v0 hands the vtable on as the high word
    const u32 low = call_indirect(rt, ctx, word(rt, ctx.gpr[3] + 0x1Cu), {handle});
    const u32 high = ctx.gpr[3];
    ctx.gpr[20] = low;
    ctx.gpr[21] = high;
    const std::uint64_t reference = (static_cast<std::uint64_t>(high) << 32) | low;
    const auto pair_at = [&](u32 offset) { return (static_cast<std::uint64_t>(word(rt, block + offset + 4u)) << 32) | word(rt, block + offset); };
    const std::int64_t difference = static_cast<std::int64_t>(pair_at(8u) - reference);
    const std::uint64_t magnitude = static_cast<std::uint64_t>(difference < 0 ? -difference : difference);
    ctx.gpr[16] = static_cast<u32>(magnitude);
    ctx.gpr[17] = static_cast<u32>(magnitude >> 32);
    // a1 is what the 64-bit absolute value leaves there: the borrow of its low word.
    const u32 sign = difference < 0 ? 0xFFFFFFFFu : 0u;
    const u32 borrow = (static_cast<u32>(difference) ^ sign) < static_cast<u32>(magnitude) ? 1u : 0u;
    call_set(rt, ctx, 0x08B3EA3Cu, {word(rt, object + 0x930u), borrow, static_cast<u32>(magnitude), static_cast<u32>(magnitude >> 32)});
    call_set(rt, ctx, 0x08B3EA88u, {word(rt, object + 0x930u), 0x14u});
    const std::uint64_t limit = (static_cast<std::uint64_t>(ctx.gpr[3]) << 32) | ctx.gpr[2];
    if (static_cast<std::int64_t>(limit) < static_cast<std::int64_t>(magnitude)) {
        ctx.gpr[2] = 1u;
        return;
    }
    const std::int64_t sum = static_cast<std::int64_t>(pair_at(0x18u) + (pair_at(0x10u) - reference));
    const std::uint64_t half = static_cast<std::uint64_t>(sum / 2);
    put(rt, object + 0x920u, static_cast<u32>(half));
    put(rt, object + 0x924u, static_cast<u32>(half >> 32));
    ctx.gpr[2] = static_cast<u32>(half);
    ctx.gpr[3] = static_cast<u32>(half >> 32);
}

// 0x08B308FC (a0 = the object, a1 = a pass-through, a2 / a3 / t0 / t1 = four arguments, t0 / t1 their low bytes): without a negative word +0xC, 0x08B2FC48(object, sp + 0x18, 0x10, 0, 0)
// lists n 0x98-byte entries (first two words a pair); with the byte +5 set every entry whose 0x08B36170(sp + 0x10, object + 0xA0, 6) is non-zero is run through
// 0x08B30660(object, ..., pair, a1, arguments, stack: t1, 0) and counted when that returns 0, v0 = 0 when any was, else 1; without the byte one call with (word +0xA8 | 1, word +0xAC)
// decides v0 = 1 / 0.
void run_entries_for_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 pass_through = ctx.gpr[5];
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    const u32 byte_a = ctx.gpr[8] & 0xFFu;
    const u32 byte_b = ctx.gpr[9] & 0xFFu;
    GuestFrame frame(ctx, 0x9E0u);
    SavedRegisters saved(rt, ctx, frame, {{30u, 0x9D0u}, {20u, 0x9C0u}, {23u, 0x9CCu}, {22u, 0x9C8u}, {21u, 0x9C4u}, {19u, 0x9BCu}, {18u, 0x9B8u}, {17u, 0x9B4u}, {16u, 0x9B0u}, {31u, 0x9D4u}});
    ctx.gpr[8] = byte_a;
    ctx.gpr[9] = byte_b;
    ctx.gpr[30] = pass_through;
    ctx.gpr[20] = object;
    put(rt, frame.at(0x9A0u), first);
    put(rt, frame.at(0x9A4u), second);
    put(rt, frame.at(0x9A8u), byte_a);
    put(rt, frame.at(0x9ACu), byte_b);
    ctx.gpr[2] = word(rt, object + 0xCu);
    if (static_cast<s32>(ctx.gpr[2]) < 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 entries = frame.at(0x18u);
    ctx.gpr[16] = entries;
    const s32 count = static_cast<s32>(call_set(rt, ctx, 0x08B2FC48u, {object, entries, 0x10u, 0u, 0u}));
    ctx.gpr[22] = static_cast<u32>(count);
    if (count <= 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (rt.memory().load8(object + 5u) != 0u) {
        u32 cursor = entries;
        s32 index = 0;
        s32 matched = 0;
        const u32 pattern = object + 0xA0u;
        ctx.gpr[21] = pattern;
        do {
            const u32 pair_low = word(rt, cursor);
            const u32 pair_high = word(rt, cursor + 4u);
            ctx.gpr[16] = pair_low;
            ctx.gpr[17] = pair_high;
            ++index;
            ctx.gpr[18] = static_cast<u32>(index);
            const u32 hit = call_set(rt, ctx, 0x08B36170u, {frame.at(0x10u), pattern, 6u});
            cursor += 0x98u;
            ctx.gpr[19] = cursor;
            if (hit != 0u) {
                put(rt, frame.at(0u), word(rt, frame.at(0x9ACu)));
                put(rt, frame.at(4u), 0u);
                const u32 result = call_set(rt, ctx, 0x08B30660u, {object, ctx.gpr[5], pair_low, pair_high, pass_through, word(rt, frame.at(0x9A0u)), word(rt, frame.at(0x9A4u)), word(rt, frame.at(0x9A8u))});
                ctx.gpr[2] = result < 1u ? 1u : 0u;
                matched += static_cast<s32>(ctx.gpr[2]);
                ctx.gpr[23] = static_cast<u32>(matched);
            }
        } while (index != count);
        ctx.gpr[2] = matched > 0 ? 0u : 1u;
        return;
    }
    const u32 low = word(rt, object + 0xA8u) | 1u;
    const u32 high = word(rt, object + 0xACu);
    put(rt, frame.at(0u), word(rt, frame.at(0x9ACu)));
    put(rt, frame.at(4u), 0u);
    const u32 result = call_set(rt, ctx, 0x08B30660u, {object, ctx.gpr[5], low, high, pass_through, word(rt, frame.at(0x9A0u)), word(rt, frame.at(0x9A4u)), word(rt, frame.at(0x9A8u))});
    ctx.gpr[2] = result != 0u ? 1u : 0u;
}

// 0x08A9A1A0: joins the strings of the handles in the list a1 (words from +0x14 to +0x18) with the separator a2 into the temporary at sp + 8 (0x08B89054; each handle's virtual +0xC
// makes its text at sp + 4, dropped after the append, empty representation 0x08D74FD0 freed by 0x08B8542C), assigns it to a0 (0x08A6D2D4) and drops it. v0 = a0.
void join_handle_texts(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 list = ctx.gpr[5];
    const u32 separator = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {30u, 0x40u}, {23u, 0x3Cu}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x44u}});
    constexpr u32 kEmpty = 0x08D74FD0u;
    const u32 joined = frame.at(8u);
    const u32 piece = frame.at(4u);
    ctx.gpr[22] = separator;
    ctx.gpr[21] = kEmpty;
    ctx.gpr[3] = kEmpty + 0xCu;
    ctx.gpr[20] = joined;
    ctx.gpr[18] = list;
    put(rt, joined, kEmpty + 0xCu);
    const s32 count = static_cast<s32>(word(rt, list + 0x18u) - word(rt, list + 0x14u)) >> 2;
    ctx.gpr[19] = static_cast<u32>(count);
    put(rt, frame.at(0x10u), destination);
    if (count > 0) {
        ctx.gpr[23] = piece;
        ctx.gpr[30] = 0x08CB0000u;
        for (s32 index = 0; index != count;) {
            if (index > 0) call_set(rt, ctx, 0x08B89054u, {joined, separator});
            const u32 handle = word(rt, word(rt, list + 0x14u) + (static_cast<u32>(index) << 2));
            ctx.gpr[16] = handle;
            ++index;
            ctx.gpr[17] = static_cast<u32>(index);
            if (handle == 0u) report_null(rt, ctx, 0x08CB2328u);
            call_indirect(rt, ctx, word(rt, word(rt, handle) + 0xCu), {piece, handle});
            call_set(rt, ctx, 0x08B89054u, {joined, piece});
            drop_string_reference(rt, ctx, frame, word(rt, piece), kEmpty, 0x08B8542Cu, 16u, 1u);
        }
    }
    call_set(rt, ctx, 0x08A6D2D4u, {word(rt, frame.at(0x10u)), joined});
    drop_string_reference(rt, ctx, frame, word(rt, joined), kEmpty, 0x08B8542Cu, 16u, 0u);
    ctx.gpr[2] = word(rt, frame.at(0x10u));
}

// 0x089AD88C (a0 = the destination string, a2 = a kind, a3 = four checked handles): only for kind 4 (else nothing): 0x089AB370 fills the checked object at sp + 4 (null reports
// 0x08CA50C4), the floats of the four handles' virtual +0x54 (null ones report 0x08CA50BC) are the arguments f12..f15 of 0x089A88FC(object, 0) whose result is made into a string
// (0x08A85B1C at sp), moved into a0 (0x08A5BAD8) unless it is that slot, and both strings are released (0x08A5B9EC).
void format_four_floats(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 kind = ctx.gpr[6];
    const u32 handles = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {16u, 0x10u}, {54u, 0x38u}, {53u, 0x34u}, {52u, 0x30u}});
    ctx.gpr[2] = 4u;
    ctx.gpr[18] = destination;
    ctx.gpr[17] = handles;
    if (kind != 4u) return;
    const u32 object_slot = frame.at(4u);
    ctx.gpr[20] = object_slot;
    call_set(rt, ctx, 0x089AB370u, {object_slot});
    const u32 object = word(rt, object_slot);
    ctx.gpr[19] = object;
    if (object == 0u) report_null(rt, ctx, 0x08CA50C4u);
    float values[4];
    for (unsigned i = 0; i < 4; ++i) {
        const u32 handle = word(rt, handles + i * 4u);
        ctx.gpr[16] = handle;
        if (handle == 0u) report_null(rt, ctx, 0x08CA50BCu);
        call_indirect(rt, ctx, word(rt, word(rt, handle) + 0x54u), {handle});
        values[i] = ctx.fpr[0];
        if (i < 3) ctx.fpr[22 - i] = values[i];
    }
    ctx.fpr[15] = values[3];
    ctx.fpr[12] = values[0];
    ctx.fpr[13] = values[1];
    ctx.fpr[14] = values[2];
    const u32 text = call_set(rt, ctx, 0x089A88FCu, {object, 0u});
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), text});
    if (destination != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {object_slot});
}

// 0x08B62EA0 (a0 = the table, a1 = a mode, a2 = a base, a3 = another table, t0 = an extra argument kept at sp): equal a2 and t0 with equal words +4 of a0 and a3 give 6; otherwise the
// entries of a0 (count +0xC, 8-byte entries with a flags word at +0x14 + 8 * i, walked from the last) whose flag 2 is set have their object (word +0x10 of the entry) asked, through its virtual +0x20,
// with (a1, a2 + offset, a3, t0), the offset being the flags >> 8 (read through a2 when flag 1 is set; an a1 of -3 skips such an entry): the first answer of 4 or more is returned (|1 for
// flag 1); no answer gives 1.
void query_flagged_entries(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    const u32 base = ctx.gpr[6];
    const u32 other = ctx.gpr[7];
    const u32 extra = ctx.gpr[8];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {31u, 0x34u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    put(rt, frame.at(0u), extra);
    ctx.gpr[30] = other;
    ctx.gpr[23] = mode;
    ctx.gpr[22] = base;
    ctx.gpr[21] = table;
    if (base == extra && word(rt, table + 4u) == word(rt, other + 4u)) {
        ctx.gpr[4] = 6u;
        ctx.gpr[2] = 6u;
        return;
    }
    const u32 count = word(rt, table + 0xCu);
    ctx.gpr[19] = count;
    s32 slot = static_cast<s32>(count) - 1;
    u32 object_cursor = table + count * 8u + 8u;
    for (u32 done = 0u; done != count;) {
        ctx.gpr[16] = static_cast<u32>(slot);
        ctx.gpr[18] = object_cursor;
        const u32 flags = word(rt, table + (static_cast<u32>(slot) << 3) + 0x14u);
        ++done;
        ctx.gpr[17] = done;
        const bool direct = (flags & 1u) != 0u;
        ctx.gpr[20] = flags & 1u;
        bool answered = false;
        if ((flags & 2u) != 0u) {
            u32 offset = static_cast<u32>(static_cast<s32>(flags) >> 8);
            bool skip = false;
            if (direct) {
                if (mode == 0xFFFFFFFDu) {
                    skip = true;
                    --slot;
                } else {
                    offset = word(rt, word(rt, base) + offset);
                }
            }
            if (!skip) {
                const u32 object = word(rt, object_cursor);
                ctx.gpr[4] = object;
                const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x20u), {object, mode, base + offset, other, word(rt, frame.at(0u))});
                if (!(static_cast<s32>(answer) < 4)) {
                    ctx.gpr[2] = direct ? (answer | 1u) : answer;
                    return;
                }
                answered = true;
            }
            if (skip) {
                object_cursor -= 8u;
                continue;
            }
        }
        (void)answered;
        --slot;
        object_cursor -= 8u;
    }
    ctx.gpr[4] = 1u;
    ctx.gpr[2] = 1u;
}

// 0x08A99CB0 (a0 = the list object (handles from +0x14, end +0x18), a1 = a string, a2 = the first index, a3 = a count or negative for all): for each index from a2 up to the end
// (a2 + a3, or the list size when a3 is negative) a temporary string pair is made (0x08A76AA0, 0x08A76ABC from a1 and from the entry's handle word), 0x08A7858C(sp, 0x08CF6FC0, 2, sp + 4) gives a
// checked object whose virtual +0x30 decides: non-zero returns that index, zero goes on; the temporary strings are released (0x08A5B9EC). v0 = the index or -1.
void find_matching_index(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 list = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const s32 first = static_cast<s32>(ctx.gpr[6]);
    const s32 span = static_cast<s32>(ctx.gpr[7]);
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {20u, 0x20u}, {31u, 0x34u}, {30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    s32 end = span + first;
    ctx.gpr[3] = static_cast<u32>(end);
    ctx.gpr[21] = text;
    ctx.gpr[20] = list;
    if (span < 0) end = static_cast<s32>(word(rt, list + 0x18u) - word(rt, list + 0x14u)) >> 2;
    ctx.gpr[3] = static_cast<u32>(end);
    ctx.gpr[18] = 0xFFFFFFFFu;
    if (!(first < end)) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    s32 index = first;
    ctx.gpr[18] = static_cast<u32>(index);
    ctx.gpr[22] = static_cast<u32>(end);
    u32 offset = static_cast<u32>(first) << 2;
    ctx.gpr[17] = offset;
    const u32 pair_a = frame.at(4u);
    const u32 pair_b = frame.at(8u);
    const u32 slot_end = frame.at(0xCu);
    ctx.gpr[19] = pair_a;
    ctx.gpr[23] = 0x08CF0000u;
    ctx.gpr[30] = slot_end;
    do {
        call_set(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
        call_set(rt, ctx, 0x08A76ABCu, {pair_a, text});
        call_set(rt, ctx, 0x08A76ABCu, {pair_b, word(rt, list + 0x14u) + offset});
        call_set(rt, ctx, 0x08A7858Cu, {frame.at(0u), 0x08CF6FC0u, 2u, pair_a});
        const u32 object = word(rt, frame.at(0u));
        ctx.gpr[16] = object;
        if (object == 0u) report_null(rt, ctx, 0x08CB2328u);
        const bool found = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x30u), {object}) != 0u;
        u32 cursor = slot_end - 4u;
        ctx.gpr[16] = cursor;
        for (;;) {
            call_set(rt, ctx, 0x08A5B9ECu, {cursor});
            if (cursor == pair_a) break;
            cursor -= 4u;
            ctx.gpr[16] = cursor;
        }
        ctx.gpr[4] = frame.at(0u);
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        if (found) {
            ctx.gpr[2] = static_cast<u32>(index);
            return;
        }
        ++index;
        ctx.gpr[18] = static_cast<u32>(index);
        offset += 4u;
        ctx.gpr[17] = offset;
    } while (index != end);
    ctx.gpr[18] = 0xFFFFFFFFu;
    ctx.gpr[2] = 0xFFFFFFFFu;
}

// 0x08A98E14: moves the string elements (words from +0x14 of the object a0) of the index range between a1 and a2 by one place: for a1 < a2 each of the elements a1 + 1..a2 is assigned (0x08A5BAD8,
// unless it is already that slot) to its predecessor, for a2 < a1 each of a1 - 1 down to a2 to its successor, and the string kept from element a1 (made by 0x08A76ABC) is assigned into slot a2 (and
// released, 0x08A5B9EC). v0 = 0 without a downward range, else the last call's.
void shift_string_elements(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 first = static_cast<s32>(ctx.gpr[5]);
    const s32 last = static_cast<s32>(ctx.gpr[6]);
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{22u, 0x28u}, {21u, 0x24u}, {19u, 0x1Cu}, {31u, 0x30u}, {23u, 0x2Cu}, {20u, 0x20u}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[22] = self;
    ctx.gpr[21] = static_cast<u32>(first);
    ctx.gpr[19] = static_cast<u32>(last);
    ctx.gpr[2] = first < last ? 1u : 0u;
    const u32 kept = frame.at(0u);
    const auto move_kept_into_last = [&](u32 base) {
        const u32 slot = base + (static_cast<u32>(last) << 2);
        if (slot != kept) call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, kept)});
        call_set(rt, ctx, 0x08A5B9ECu, {kept});
    };
    if (first < last) {
        call_set(rt, ctx, 0x08A76ABCu, {kept, word(rt, self + 0x14u) + (static_cast<u32>(first) << 2)});
        u32 base = word(rt, self + 0x14u);
        u32 destination = static_cast<u32>(first) << 2;
        u32 source = destination + 4u;
        ctx.gpr[23] = self + 0x14u;
        for (s32 step = 0; step != last - first;) {
            const u32 destination_slot = base + destination;
            const u32 source_slot = base + source;
            ++step;
            source += 4u;
            destination += 4u;
            if (source_slot != destination_slot) {
                call_set(rt, ctx, 0x08A5BAD8u, {destination_slot, word(rt, source_slot)});
                base = word(rt, self + 0x14u);
            }
        }
        move_kept_into_last(base);
    }
    ctx.gpr[2] = last < first ? 1u : 0u;
    if (last < first) {
        call_set(rt, ctx, 0x08A76ABCu, {kept, word(rt, self + 0x14u) + (static_cast<u32>(first) << 2)});
        u32 base = word(rt, self + 0x14u);
        u32 destination = static_cast<u32>(first) << 2;
        u32 source = destination - 4u;
        s32 index = first;
        ctx.gpr[20] = self + 0x14u;
        do {
            const u32 destination_slot = base + destination;
            const u32 source_slot = base + source;
            source -= 4u;
            destination -= 4u;
            --index;
            if (source_slot != destination_slot) {
                call_set(rt, ctx, 0x08A5BAD8u, {destination_slot, word(rt, source_slot)});
                base = word(rt, self + 0x14u);
            }
        } while (last < index);
        move_kept_into_last(base);
    }
}

// 0x08C705A4 / 0x08C5592C (width 0x10 / 8; a0 = the stream object, a1 = a block of eight words): the block is copied around the frame; with a bad / fail state (flags 5 of the word +0x14 of the virtual base at
// a0 + *(*a0 - 0xC)) it returns a0 at once; otherwise the stream buffer (+0x78 of that base) is asked through its virtual +0x14(sp + 0xA0, buffer, sp, 0x10) and a result whose first two words are both -1
// sets the fail flag 4 (0x08C54CFC). v0 = a0.
void check_stream_block(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 width) {
    const u32 self = ctx.gpr[4];
    const u32 block = ctx.gpr[5];
    GuestFrame frame(ctx, 0xD0u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0xC0u}, {31u, 0xC4u}});
    u32 words[8];
    for (u32 i = 0; i < 8u; ++i) words[i] = word(rt, block + i * 4u);
    for (u32 i = 0; i < 8u; ++i) put(rt, frame.at(0x20u + i * 4u), words[i]);
    const u32 base = self + word(rt, word(rt, self) - 0xCu);
    ctx.gpr[16] = self;
    ctx.gpr[2] = self;
    if ((word(rt, base + 0x14u) & 5u) != 0u) return;
    const u32 buffer = word(rt, base + 0x78u);
    for (u32 i = 0; i < 8u; ++i) {
        put(rt, frame.at(i * 4u), words[i]);
        put(rt, frame.at(0x80u + i * 4u), words[i]);
    }
    call_indirect(rt, ctx, word(rt, word(rt, buffer) + 0x14u), {frame.at(0xA0u), buffer, frame.at(0u), width});
    u32 result[8];
    for (u32 i = 0; i < 8u; ++i) result[i] = word(rt, frame.at(0xA0u + i * 4u));
    for (u32 i = 0; i < 8u; ++i) {
        put(rt, frame.at(0x40u + i * 4u), result[i]);
        put(rt, frame.at(0x60u + i * 4u), result[i]);
    }
    ctx.gpr[2] = self;
    if (result[0] == 0xFFFFFFFFu && result[1] == 0xFFFFFFFFu) {
        const u32 stream = self + word(rt, word(rt, self) - 0xCu);
        call_set(rt, ctx, 0x08C54CFCu, {stream, word(rt, stream + 0x14u) | 4u});
        ctx.gpr[2] = self;
    }
}

// 0x08947CF0 (a0 = the object, f0 = the result): with the fraction of 0x08947AA0 at 1.0 or more, tail-jumps to 0x089491A0(object) with f12 = the float +0x534 of *(a0 + 8); otherwise that float
// is raised (never above 1.0, never below its old value) towards a target from the constants at 0x08CF2EF8..0x08CF2F04, the floats +0x57C / +0x580 and the halfword +0x58E, stored back, and
// 0x089491A0 / 0x0895549C / 0x08947C74 (with the difference of the first two scaled by the second's result) run with it. f0 = the difference.
void ease_towards_target(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {54u, 0x18u}, {31u, 0x8u}, {16u, 0x0u}, {53u, 0x14u}, {52u, 0x10u}});
        ctx.gpr[17] = self;
        const u32 state = word(rt, self + 8u);
        ctx.gpr[16] = state;
        float current = float_at(rt, state + 0x534u);
        const float count = static_cast<float>(static_cast<s32>(signed_half(rt, state + 0x58Eu)));
        ctx.fpr[22] = count;
        ctx.fpr[20] = current;
        call_set(rt, ctx, 0x08947AA0u, {self});
        const float fraction = ctx.fpr[0];
        if (1.0f <= fraction) {
            ctx.fpr[12] = current;
            ctx.gpr[4] = self;
            tail = true;
        } else {
            const float rate = psp_mul(float_at(rt, 0x08CF2EF8u), std::bit_cast<float>(0x46151B5Eu));
            const float limit_a = rate / count;
            const float base = float_at(rt, state + 0x57Cu);
            float limit = psp_mul(base, float_at(rt, 0x08CF2EFCu));
            const float offset = psp_mul(float_at(rt, 0x08CF2F04u) - count, float_at(rt, 0x08CF2F00u));
            if (limit_a < limit) limit = limit_a;
            const float extra = float_at(rt, state + 0x580u);
            float target = offset + (limit + extra) / (base + extra);
            if (target < 0.0f) target = 0.0f;
            if (current < target) current = target;
            if (1.0f < current) current = 1.0f;
            ctx.fpr[21] = limit;
            ctx.fpr[20] = current;
            ctx.fpr[12] = current;
            put_float(rt, state + 0x534u, current);
            call_set(rt, ctx, 0x089491A0u, {self});
            const float difference = ctx.fpr[0] - limit;
            ctx.fpr[20] = difference;
            call_set(rt, ctx, 0x0895549Cu, {self});
            float scaled = psp_mul(limit, count);
            scaled = psp_mul(scaled, std::bit_cast<float>(0x38DBC304u));
            ctx.fpr[12] = psp_mul(ctx.fpr[0], scaled);
            call_set(rt, ctx, 0x08947C74u, {self});
            ctx.fpr[0] = difference;
        }
    }
    if (tail) jump(ctx, 0x089491A0u);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08BE6244(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x40u), G[30]); put(rt, frame.at(0x3Cu), G[23]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x44u), G[31]); put(rt, frame.at(0x38u), G[22]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x20u), G[16]); auto &F = ctx.fpr; G[2] = 0xAAAA0000u; G[2] = G[2] | 0xAAABu; G[30] = G[5]; G[17] = G[5]; put(rt, frame.at(0x18u), G[4]); G[3] = word(rt, G[4] + 0x4u); put(rt, frame.at(0x10u), G[6]); G[3] = G[3] - G[6]; G[3] = sra(G[3], 5); { const std::int64_t product = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])); ctx.lo = static_cast<std::uint32_t>(product); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(product) >> 32u); } G[2] = G[4] + 0x4u; G[23] = ctx.lo; { const bool tk = static_cast<std::int32_t>(G[23]) <= 0; put(rt, frame.at(0x14u), G[2]); if (tk) goto L_08BE6344; } G[16] = G[6]; G[22] = 0u; G[2] = word(rt, G[16] + 0x4u); L_08BE62B4: ; G[3] = word(rt, G[16] + 0x8u); F[0] = float_at(rt, G[16] + 0xCu); F[1] = float_at(rt, G[16] + 0x10u); F[2] = float_at(rt, G[16] + 0x14u); F[3] = float_at(rt, G[16] + 0x18u); F[4] = float_at(rt, G[16] + 0x1Cu); G[20] = G[17] + 0x20u; G[18] = G[16] + 0x20u; G[21] = G[17] + 0x40u; G[19] = G[16] + 0x40u; put(rt, G[17] + 0x4u, G[2]); G[22] = G[22] + 0x1u; G[4] = G[20]; put(rt, G[17] + 0x8u, G[3]); G[5] = G[18]; G[16] = G[16] + 0x60u; put_float(rt, G[17] + 0xCu, F[0]); put_float(rt, G[17] + 0x10u, F[1]); put_float(rt, G[17] + 0x14u, F[2]); put_float(rt, G[17] + 0x18u, F[3]); put_float(rt, G[17] + 0x1Cu, F[4]); { const bool tk = G[20] == G[18]; G[17] = G[17] + 0x60u; if (tk) goto L_08BE6320; } call_here(rt, ctx, 0x089641C4u); G[3] = word(rt, G[18] + 0x10u); put(rt, G[20] + 0x10u, G[3]); L_08BE6320: ; G[4] = G[21]; { const bool tk = G[21] == G[19]; G[5] = G[19]; if (tk) goto L_08BE633C; } call_here(rt, ctx, 0x089641C4u); G[3] = word(rt, G[19] + 0x10u); put(rt, G[21] + 0x10u, G[3]); L_08BE633C: ; if (G[23] != G[22]) { G[2] = word(rt, G[16] + 0x4u); goto L_08BE62B4; } L_08BE6344: ; G[4] = word(rt, frame.at(0x14u)); G[6] = frame.at(0u); G[5] = word(rt, G[4] + 0x0u); G[4] = G[17]; call_here(rt, ctx, 0x08BE59D4u); G[2] = word(rt, frame.at(0x18u)); G[4] = word(rt, frame.at(0x10u)); G[3] = word(rt, G[2] + 0x4u); G[2] = G[4] - G[30]; G[2] = (G[2] & ~0x1Fu) | ((0u << 0) & 0x1Fu); G[3] = G[3] - G[2]; G[2] = word(rt, frame.at(0x18u)); put(rt, G[2] + 0x4u, G[3]); G[2] = G[30]; goto exit_;  exit_: ; G[30] = word(rt, frame.at(0x40u)); G[23] = word(rt, frame.at(0x3Cu)); G[17] = word(rt, frame.at(0x24u)); G[22] = word(rt, frame.at(0x38u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[16] = word(rt, frame.at(0x20u)); } } if (tail != 0u) jump(ctx, tail); } }
// 0x08C13880 (a0 = the vector, a1 = the position, a2 = a pointer to the value): the single-element insert of a std::vector<float> ([+0] begin, [+4] end, [+8] capacity end). With room: the last element
// is copied to the end (when there is one) and the elements from the position up are moved one place with 0x08B79BAC(destination, position, bytes), the value (read first, into f20) being stored at the position.
// Full: the new size is the old one doubled (1 when empty, 0x3FFFFFFF elements being the limit: 0x08B5ADDC(0x08CA91F0); -4 bytes on overflow), the storage comes from 0x08A5BC20(bytes, 4), the elements before the
// position are copied there (0x08BEF178(begin, position, storage, &frame +2)), the value is stored, the ones after follow (0x08BEF178(position, end, ...)), the old ones are destroyed (0x08BEF140) and the old storage
// is freed (0x08A5BC54(begin, bytes, 4)). f20 is saved and restored. v0 = the new storage end when it grew.
void func_08C13880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], position = ctx.gpr[5], value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {52u, 0x30u}});
    auto &F = ctx.fpr;
    ctx.gpr[18] = value;
    ctx.gpr[17] = position;
    ctx.gpr[16] = self;
    u32 end = word(rt, self + 0x4u);
    const u32 capacity_end = word(rt, self + 0x8u);
    ctx.gpr[3] = end;
    ctx.gpr[2] = capacity_end;
    if (end != capacity_end) {
        if (end != 0u) {
            F[0] = float_at(rt, end - 0x4u);
            put_float(rt, end, F[0]);
            end = word(rt, self + 0x4u);
        }
        ctx.gpr[4] = end;
        put(rt, self + 0x4u, end + 4u);
        const u32 bytes = (end - 0x4u - position) & ~3u;
        ctx.gpr[6] = bytes;
        F[20] = float_at(rt, value);
        call_set(rt, ctx, 0x08B79BACu, {end - bytes, position, bytes});
        put_float(rt, position, F[20]);
        return;
    }
    const u32 begin = word(rt, self + 0x0u);
    const u32 size = sra(end - begin, 2u);
    ctx.gpr[2] = size;
    if (size == 0x3FFFFFFFu) call_set(rt, ctx, 0x08B5ADDCu, {0x08CA91F0u});
    u32 bytes;
    if (size == 0u) {
        bytes = 4u;
    } else {
        const u32 doubled = size << 1u;
        bytes = doubled < size ? 0xFFFFFFFCu : doubled << 2u;
    }
    ctx.gpr[20] = bytes;
    const u32 storage = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    ctx.gpr[19] = storage;
    u32 filled = call_set(rt, ctx, 0x08BEF178u, {word(rt, self + 0x0u), position, storage, frame.at(0x2u)});
    if (filled != 0u) put_float(rt, filled, float_at(rt, value));
    filled = call_set(rt, ctx, 0x08BEF178u, {position, word(rt, self + 0x4u), filled + 0x4u, frame.at(0x1u)});
    ctx.gpr[17] = filled;
    call_set(rt, ctx, 0x08BEF140u, {word(rt, self + 0x0u), word(rt, self + 0x4u), frame.at(0x0u)});
    const u32 old = word(rt, self + 0x0u);
    const u32 old_elements = sra(word(rt, self + 0x8u) - old, 2u);
    ctx.gpr[2] = old_elements;
    ctx.gpr[4] = old;
    if (old != 0u) call_set(rt, ctx, 0x08A5BC54u, {old, old_elements << 2u, 4u});
    ctx.gpr[2] = storage + bytes;
    put(rt, self + 0x8u, storage + bytes);
    put(rt, self + 0x4u, filled);
    put(rt, self + 0x0u, storage);
}
void func_0885F938(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x30u), G[30]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[2] = G[5] << 4; G[3] = G[5] << 6; G[2] = G[2] + G[3]; G[22] = G[8] >> 31; G[2] = G[2] + 0x4120u; if (G[22] != 0u) G[8] = 0u; G[30] = G[10] & 0xFFu; G[23] = 0xFFFFFFFFu; G[21] = G[9] & 0xFFu; G[20] = 0u; G[19] = G[5]; G[18] = G[4] + G[2]; G[17] = G[4]; G[16] = G[6]; put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x4u), G[7]); put(rt, frame.at(0x0u), G[8]); L_0885F9A4: ; G[4] = word(rt, G[17] + 0x5ACu); call_here(rt, ctx, 0x088D698Cu); G[5] = G[2]; { const bool tk = static_cast<std::int32_t>(G[2]) <= 0; G[4] = G[16]; if (tk) goto L_0885F9C0; } call_here(rt, ctx, 0x08897130u); L_0885F9C0: ; G[4] = G[16]; call_here(rt, ctx, 0x088977D4u); G[4] = G[16]; { const bool tk = G[2] == G[23]; G[5] = G[21]; if (tk) goto L_0885FA54; } call_here(rt, ctx, 0x0889715Cu); G[4] = G[16]; G[5] = G[22]; call_here(rt, ctx, 0x088975B4u); G[4] = word(rt, G[17] + 0x5ACu); G[4] = G[4] + 0x4u; call_here(rt, ctx, 0x088D4D9Cu); G[3] = 0x1u; if (G[2] != G[3]) { G[9] = sext(load8(G[18] + 0x4u), 8); goto L_0885FA1C; } G[2] = 0x2u; G[4] = G[16]; { const bool tk = G[19] != G[2]; G[5] = 0x1u; if (tk) goto L_0885FA18; } call_here(rt, ctx, 0x088975B4u); L_0885FA18: ; G[9] = sext(load8(G[18] + 0x4u), 8); L_0885FA1C: ; G[7] = G[16]; G[8] = G[20]; G[3] = G[9] << 6; G[2] = G[9] << 4; G[2] = G[2] + G[3]; G[4] = G[17]; G[5] = G[19]; G[2] = G[2] + G[17]; G[6] = word(rt, frame.at(0x4u)); { const bool tk = G[9] == G[23]; G[3] = G[30]; if (tk) goto L_0885FA4C; } G[3] = load8(G[2] + 0x4138u); L_0885FA4C: ; G[9] = G[3]; call_here(rt, ctx, 0x0885DF24u); L_0885FA54: ; G[20] = G[20] + 0x1u; G[3] = 0x2u; G[18] = G[18] + 0x1u; { const bool tk = G[20] != G[3]; G[16] = G[16] + 0x30u; if (tk) goto L_0885F9A4; } G[4] = word(rt, G[17] + 0x5B4u); G[6] = word(rt, frame.at(0x0u)); G[5] = G[19]; G[31] = word(rt, frame.at(0x34u)); tail = 0x088F8A84u; goto exit_;  exit_: ; G[22] = word(rt, frame.at(0x28u)); G[30] = word(rt, frame.at(0x30u)); G[23] = word(rt, frame.at(0x2Cu)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } if (tail != 0u) jump(ctx, tail); } }
// 0x088622CC (a0 = the owner; v0 = 1 when there is nothing to wait for, 0 when a record is in state 3, or after 900 waits (0x08B1A844() non-zero ends at once, v0 = 0)): while 0x08B1A844() answers 0, up to 900 times:
// when 0x088D4C9C(word(owner's holder + 0x5AC) + 4) answers 0 the table (word(word(owner) + 0x3F50), count +4, 0x188-byte records from word +0) is walked, else the byte at word(owner + 0x5AC) + 0x5BC is
// checked first (zero ends with 0). In the walk a record in state 3 (word +0x4C) ends with 0; a record in state 1 whose cursor word(table + 0x10) is -1 and for which 0x0885D4CC(record) answers non-zero sets
// that cursor to the record's word +0x1C; any other state marks the pass as waiting. A pass with no waiting record ends with 1; otherwise 0x08B2E2B8(100000) sleeps and the loop goes on.
void func_088622CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{23u, 0x1Cu}, {19u, 0xCu}, {31u, 0x24u}, {30u, 0x20u}, {22u, 0x18u}, {21u, 0x14u}, {20u, 0x10u}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[23] = 0x384u;
    ctx.gpr[19] = owner;
    u32 retries = 0x384u;
    for (;;) {
        ctx.gpr[2] = 4u;
        if (call_set(rt, ctx, 0x08B1A844u, {}) != 0u) {
            ctx.gpr[2] = 0u;  // the countdown after the label leaves 0
            return;
        }
        const u32 holder = word(rt, owner);
        const u32 checked = call_set(rt, ctx, 0x088D4C9Cu, {word(rt, holder + 0x5ACu) + 4u});
        u32 table = word(rt, word(rt, owner) + 0x3F50u);
        if (checked != 0u) {
            const u32 flags = word(rt, word(rt, owner) + 0x5ACu);
            if (load8(flags + 0x5BCu) == 0u) {
                ctx.gpr[2] = 0u;
                return;
            }
            table = word(rt, word(rt, owner) + 0x3F50u);
        } else {
            table = word(rt, word(rt, owner) + 0x3F50u);
        }
        const s32 count = static_cast<s32>(word(rt, table + 4u));
        ctx.gpr[2] = static_cast<u32>(count);
        if (count <= 0) {
            ctx.gpr[2] = 1u;
            return;
        }
        u32 waiting = 0u;
        u32 index = 0u;
        u32 offset = 0u;
        ctx.gpr[22] = 0u;
        for (;;) {
            const u32 record = word(rt, table) + offset;
            ctx.gpr[16] = record;
            const u32 state = word(rt, record + 0x4Cu);
            ctx.gpr[2] = state;
            if (state == 1u) {
                const u32 cursor = word(rt, table + 0x10u);
                ctx.gpr[2] = cursor;
                if (cursor == 0xFFFFFFFFu && call_set(rt, ctx, 0x0885D4CCu, {record}) != 0u) {
                    const u32 target = word(rt, word(rt, owner) + 0x3F50u);
                    put(rt, target + 0x10u, word(rt, record + 0x1Cu));
                }
            } else {
                waiting = 1u;
                ctx.gpr[22] = 1u;
                if (state == 3u) {
                    ctx.gpr[2] = 0u;
                    return;
                }
            }
            table = word(rt, word(rt, owner) + 0x3F50u);
            ++index;
            ctx.gpr[18] = index;
            const bool more = static_cast<s32>(index) < static_cast<s32>(word(rt, table + 4u));
            ctx.gpr[2] = more ? 1u : 0u;
            offset += 0x188u;
            ctx.gpr[17] = offset;
            if (!more) break;
        }
        if (waiting == 0u) {
            ctx.gpr[2] = 1u;
            return;
        }
        --retries;
        ctx.gpr[23] = retries;
        call_set(rt, ctx, 0x08B2E2B8u, {0x186A0u});
        if (retries == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
}
// 0x08875DB0 (a0 = self, a1 = holder of an owner pointer; s2 = 1 as the asm sets it): 0x0886B30C(word(self), word(word(holder) + 0x30)) runs first.
// Then, while 0x0886BAEC(word(self)) answers 0: if the owner's cursor (+0x28) differs from its end (+0x2C), 0x08875AD8(self, cursor) runs and the cursor
// walks forward (+0x28 incremented each step) until it reaches the end or passes a zero byte; otherwise the owner's slot (owner + 0x10 + 8 * byte +0x25)
// gives up its item at +8: its counts at +4 and +8 drop by one (ll/sc, one thread), and a count that was 1 calls the item's vtable +8, then +0xC.
// Last, 0x0886BB1C(word(self)) runs and self's counter (+0x82C) drops by one while positive; v0 = counter - 1.
void func_08875DB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    ctx.gpr[18] = 1u;
    ctx.gpr[17] = self;
    ctx.gpr[16] = holder;
    // ll/sc decrement: returns the value before it.
    const auto drop_ref = [&rt](u32 address) {
        const u32 old = word(rt, address);
        put(rt, address, old - 1u);
        return old;
    };
    call_set(rt, ctx, 0x0886B30Cu, {word(rt, self), word(rt, word(rt, holder) + 0x30u)});
    for (;;) {
        if (call_set(rt, ctx, 0x0886BAECu, {word(rt, self)}) != 0u) return;
        const u32 owner = word(rt, holder);
        if (word(rt, owner + 0x28u) != word(rt, owner + 0x2Cu)) {
            // a1 = the cursor: 0x08875AD8 hands it on to 0x08AB85F0, which builds a string from it.
            call_set(rt, ctx, 0x08875AD8u, {self, word(rt, owner + 0x28u)});
            const u32 walk = word(rt, holder);
            bool found = true;
            for (;;) {
                put(rt, walk + 0x28u, word(rt, walk + 0x28u) + 1u);
                if (!found) {
                    if (signed_byte(rt, word(rt, walk + 0x28u)) != 0u) break;
                } else {
                    found = signed_byte(rt, word(rt, walk + 0x28u)) != 0u;
                }
                if (word(rt, walk + 0x28u) == word(rt, walk + 0x2Cu)) break;
            }
            continue;
        }
        const u32 slot = owner + (static_cast<u32>(load8(owner + 0x25u)) << 3u) + 0x10u;
        const u32 item = word(rt, slot + 0x8u);
        put(rt, slot + 0x4u, 0u);
        put(rt, slot + 0x8u, 0u);
        if (item != 0u && drop_ref(item + 0x4u) == 1u) {
            call_set(rt, ctx, word(rt, word(rt, item) + 0x8u), {item});
            if (drop_ref(item + 0x8u) == 1u) call_set(rt, ctx, word(rt, word(rt, item) + 0xCu), {item});
        }
        call_set(rt, ctx, 0x0886BB1Cu, {word(rt, self)});
        const u32 pending = word(rt, self + 0x82Cu);
        ctx.gpr[2] = pending - 1u;
        if (static_cast<s32>(pending) > 0) put(rt, self + 0x82Cu, pending - 1u);
        return;
    }
}
void func_088DFDA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x48u), G[18]); put(rt, frame.at(0x4Cu), G[31]); put(rt, frame.at(0x44u), G[17]); put(rt, frame.at(0x40u), G[16]); G[5] = G[5] & 0xFFu; G[18] = G[4]; { const bool tk = G[5] == 0u; if (tk) goto L_088DFDE8; } G[17] = word(rt, G[4] + 0x138u); G[16] = word(rt, G[4] + 0x640u); call_here(rt, ctx, 0x088D9F80u); G[6] = G[2]; G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x088E5148u); G[4] = word(rt, G[18] + 0x640u); G[5] = word(rt, G[18] + 0x138u); call_here(rt, ctx, 0x088E4B80u); L_088DFDE8: ; G[2] = load8(G[18] + 0x27u); { const bool tk = G[2] == 0u; G[16] = 0u; if (tk) goto L_088DFE3C; } G[16] = word(rt, G[18] + 0x618u); G[4] = G[18]; G[5] = word(rt, G[16] + 0x22Cu); G[17] = G[16] + 0x22Cu; call_here(rt, ctx, 0x088DC858u); if (G[2] != 0u) { G[16] = 0u; goto L_088DFE3C; } G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x088D2674u); G[5] = word(rt, G[16] + 0x22Cu); G[8] = word(rt, G[17] + 0x8u); G[4] = word(rt, G[18] + 0x640u); G[6] = word(rt, G[17] + 0x4u); G[7] = 0u; G[9] = frame.at(0u); call_here(rt, ctx, 0x088E4C28u); G[16] = 0u; L_088DFE3C: ; G[17] = 0u; goto L_088DFE78; L_088DFE44: ; G[2] = word(rt, G[18] + 0xC0u); G[2] = G[2] + G[17]; G[3] = word(rt, G[2] + 0xCu); { const bool tk = G[3] == 0u; if (tk) goto L_088DFEFC; } G[2] = load8(G[2] + 0x10u); { const bool tk = G[2] == 0u; if (tk) goto L_088DFEFC; } G[4] = word(rt, G[18] + 0x640u); G[5] = G[16]; call_here(rt, ctx, 0x088E6864u); G[16] = G[16] + 0x1u; L_088DFE74: ; G[17] = G[17] + 0x2F8u; L_088DFE78: ; G[4] = G[18]; call_here(rt, ctx, 0x088D9F80u); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; { const bool tk = G[2] != 0u; G[5] = G[16]; if (tk) goto L_088DFE44; } G[4] = word(rt, G[18] + 0x14u); call_here(rt, ctx, 0x088FE2A4u); { const bool tk = G[2] == 0u; if (tk) goto L_088DFEAC; } G[4] = word(rt, G[18] + 0x640u); call_here(rt, ctx, 0x088E6B0Cu); G[16] = word(rt, G[18] + 0x640u); goto L_088DFEB8; L_088DFEAC: ; G[4] = word(rt, G[18] + 0x640u); call_here(rt, ctx, 0x088E6B84u); G[16] = word(rt, G[18] + 0x640u); L_088DFEB8: ; G[4] = G[18]; call_here(rt, ctx, 0x088D9F80u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x088E6A14u); G[16] = word(rt, G[18] + 0x640u); G[4] = G[18]; call_here(rt, ctx, 0x088DA160u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x088E698Cu); goto exit_; L_088DFEFC: ; G[4] = word(rt, G[18] + 0x640u); call_here(rt, ctx, 0x088E68F8u); G[16] = G[16] + 0x1u; goto L_088DFE74;  exit_: ; G[18] = word(rt, frame.at(0x48u)); G[17] = word(rt, frame.at(0x44u)); G[16] = word(rt, frame.at(0x40u)); } } if (tail != 0u) jump(ctx, tail); } }
void func_08A98E14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { shift_string_elements(rt, ctx); }
void func_08A99CB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { find_matching_index(rt, ctx); }
// A guest call with integer arguments (a0-a3, t0-t3) and float ones ($f12, $f13, ...), and a float result in $f0.
static float call_float(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    reg = 12u;
    for (const float value : floats) ctx.fpr[reg++] = value;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// 0x08B2A680 (a0 = the object (two byte-swapped words), a1 = the end of a buffer, a2 = a key, a3 = a flag (low byte), f12 = a scale, f13 = a second scale; v0 = a1 - 8 when the checksum matches,
// else -1): two passes of 0x08B2A370(object, a1, object, 4 / f12 = f13), then (flag set) 0x08B1EDE0(frame + 4, key ^ bswap(word(object))) and 0x08B2A634(object + 4, a1 - 4, frame + 4, 0, 0);
// 0x08B2A370(object + 4, a1 - 4, object + 4, 4 / f12 = f12). The words at object + 0 / + 4 (swapped) then feed 0x08B1EDE0(frame + 0x9CC, bswap(w4) + bswap(w0)) and, with the pair
// (bswap(w4) ^ bswap(w0), w0) stored at frame + 0 / +4, 0x08C4FE98(object + 8, a1 - 8, frame + 0x9CC, frame). The word at object + 4 becomes bswap(key ^ bswap(w4)) and
// 0x08B29E88(0, object + 8, a1 - 8) is compared (xor) with bswap(word(object + 4)): equal gives a1 - 8.
void func_08B2A680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 limit = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    const bool flag = (ctx.gpr[7] & 0xFFu) != 0u;
    const float scale = ctx.fpr[12];
    const float second_scale = ctx.fpr[13];
    GuestFrame frame(ctx, 0x13E0u);
    SavedRegisters saved(rt, ctx, frame, {{52u, 0x13D0u}, {30u, 0x13C0u}, {23u, 0x13BCu}, {18u, 0x13A8u}, {17u, 0x13A4u}, {16u, 0x13A0u}, {22u, 0x13B8u}, {21u, 0x13B4u}, {20u, 0x13B0u}, {19u, 0x13ACu}, {31u, 0x13C4u}});
    const u32 buffer = frame.at(4u);
    const u32 end_minus_8 = limit - 8u;
    const u32 end_minus_4 = limit - 4u;
    const u32 second_word = object + 4u;
    const u32 third_word = object + 8u;
    ctx.fpr[20] = scale;
    ctx.gpr[30] = key;
    ctx.gpr[23] = buffer;
    ctx.gpr[18] = object;
    ctx.gpr[17] = limit;
    ctx.gpr[16] = flag ? 1u : 0u;
    ctx.gpr[22] = third_word;
    ctx.gpr[21] = end_minus_8;
    ctx.gpr[20] = end_minus_4;
    ctx.gpr[19] = second_word;
    call_float(rt, ctx, 0x08B2A370u, {object, limit, object, 4u}, {second_scale});
    ctx.gpr[4] = buffer;
    if (flag) {
        call_set(rt, ctx, 0x08B1EDE0u, {buffer, key ^ __builtin_bswap32(word(rt, object))});
        call_set(rt, ctx, 0x08B2A634u, {second_word, end_minus_4, buffer, 0u, 0u});
    }
    call_float(rt, ctx, 0x08B2A370u, {second_word, end_minus_4, second_word, 4u}, {scale});
    const u32 first = word(rt, object);
    const u32 second = word(rt, object + 4u);
    put(rt, buffer, first);
    call_set(rt, ctx, 0x08B1EDE0u, {frame.at(0x9CCu), __builtin_bswap32(second) + __builtin_bswap32(first)});
    const u32 repeat_first = word(rt, object);
    const u32 repeat_second = word(rt, object + 4u);
    put(rt, frame.at(0u), __builtin_bswap32(repeat_second) ^ __builtin_bswap32(repeat_first));
    put(rt, frame.at(4u), repeat_first);
    call_set(rt, ctx, 0x08C4FE98u, {third_word, end_minus_8, frame.at(0x9CCu), frame.at(0u)});
    const u32 updated = __builtin_bswap32(key ^ __builtin_bswap32(word(rt, object + 4u)));
    put(rt, object + 4u, updated);
    const u32 answer = call_set(rt, ctx, 0x08B29E88u, {0u, third_word, end_minus_8});
    ctx.gpr[2] = (answer ^ __builtin_bswap32(word(rt, object + 4u))) == 0u ? end_minus_8 : 0xFFFFFFFFu;
}
void func_08B62EA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { query_flagged_entries(rt, ctx); }
void func_08C5592C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { check_stream_block(rt, ctx, 8u); }
void func_08C705A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { check_stream_block(rt, ctx, 0x10u); }
// 0x08861538 (a0 = self, a1 = out, a2 = base): returns 0 at once when base's byte +0x1C34 is zero. Otherwise out's byte +0x1C34 is set; for each of the
// word(base + 0xD70) words at base + 0xD20 + 4i, 0x0888AF70(out, base + 168 * word) runs. Then for each row r (rows at +0x1018, 0xA8 apart in base and out)
// while r < 0x088D9F80(word(self + 0x5AC)): when base's row byte +0x11 is set and out's is not, 0x0888A878(out row, base row) runs; 0x0888AD94(out, r,
// base + 0x12B8 + 0xA8 r) runs; at offset 0x1560 + 0x1B0 r, halfwords +0 and +2 of out are summed with base's and 100 words at +0x1C are copied. Returns 0.
void func_08861538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 base = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{23u, 0x1Cu}, {22u, 0x18u}, {19u, 0xCu}, {31u, 0x20u}, {21u, 0x14u}, {20u, 0x10u}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[23] = self;
    ctx.gpr[22] = out;
    ctx.gpr[19] = base;
    if (load8(base + 0x1C34u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    store8(out + 0x1C34u, 1u);
    if (static_cast<s32>(word(rt, base + 0xD70u)) > 0) {
        u32 index = 0u;
        do {
            const u32 value = word(rt, base + 0xD20u + 4u * index);
            call_set(rt, ctx, 0x0888AF70u, {out, base + value * 168u});
            index += 1u;
        } while (static_cast<s32>(index) < static_cast<s32>(word(rt, base + 0xD70u)));
    }
    u32 row = 0u;
    u32 src_row = base + 0x1018u;
    u32 dst_row = out + 0x1018u;
    u32 aux = base + 0x12B8u;
    u32 offset = 0x1560u;
    for (;;) {
        const u32 rows = call_set(rt, ctx, 0x088D9F80u, {word(rt, self + 0x5ACu)});
        if (static_cast<s32>(row) >= static_cast<s32>(rows)) {
            ctx.gpr[2] = 0u;
            return;
        }
        if (load8(src_row + 0x11u) != 0u && load8(dst_row + 0x11u) == 0u) call_set(rt, ctx, 0x0888A878u, {dst_row, src_row});
        call_set(rt, ctx, 0x0888AD94u, {out, row, aux});
        const u32 dst = out + offset;
        const u32 src = base + offset;
        const std::uint16_t sum0 = static_cast<std::uint16_t>(load16(dst) + load16(src));
        const std::uint16_t sum1 = static_cast<std::uint16_t>(load16(dst + 2u) + load16(src + 2u));
        store16(dst, sum0);
        store16(dst + 2u, sum1);
        for (u32 i = 0u; i < 100u; ++i) put(rt, dst + 0x1Cu + 4u * i, word(rt, src + 0x1Cu + 4u * i));
        row += 1u;
        src_row += 0xA8u;
        dst_row += 0xA8u;
        aux += 0xA8u;
        offset += 0x1B0u;
    }
}
void func_088779F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 input = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {31u, 0x3Cu}});
    const u32 sentinel = 0x08D75298u;
    ctx.gpr[17] = input;

    const u32 owner = call_set(rt, ctx, 0x08875878u, {object, 0u});
    ctx.gpr[18] = owner;
    if (owner == 0u) return;

    const u32 slot = frame.at(0x14u);
    ctx.gpr[16] = slot;
    call_set(rt, ctx, 0x08AB85F0u, {slot, input});
    const u32 region = call_set(rt, ctx, 0x08AB856Cu, {slot});
    ctx.gpr[17] = region;
    put(rt, frame.at(0x8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);

    for (;;) {
        const u32 item = call_set(rt, ctx, 0x08AB856Cu, {slot});
        if (item == 0u || signed_byte(rt, item) == 0u) break;
        const u32 payload = call_set(rt, ctx, 0x08B77BF4u, {item});
        call_set(rt, ctx, 0x08B71EC8u, {payload, ctx.gpr[3]});

        u32 cursor = word(rt, frame.at(0xCu));
        ctx.gpr[5] = cursor;
        put_float(rt, frame.at(0x4u), ctx.fpr[0]);
        if (cursor != word(rt, frame.at(0x10u))) {
            if (cursor == 0u) {
                cursor += 4u;
            } else {
                put_float(rt, cursor, ctx.fpr[0]);
                cursor = word(rt, frame.at(0xCu)) + 4u;
            }
            put(rt, frame.at(0xCu), cursor);
            ctx.gpr[5] = cursor;
        } else {
            call_set(rt, ctx, 0x08B9A5C4u, {frame.at(0x8u), cursor, frame.at(0x4u)});
        }
    }

    const u32 count = word(rt, frame.at(0x1Cu));
    if (static_cast<s32>(count) >= 2) {
        const u32 hit = word(rt, frame.at(0x8u));
        const u32 items = sra(word(rt, frame.at(0xCu)) - hit, 2);
        call_set(rt, ctx, 0x0890AF90u, {owner, items, hit, region});
    }
    call_set(rt, ctx, 0x08B9A574u, {word(rt, frame.at(0x8u)), word(rt, frame.at(0xCu)), frame.at(0x1u)});
    if (word(rt, frame.at(0x8u)) != 0u) call_set(rt, ctx, 0x08B35254u, {word(rt, frame.at(0x8u))});

    const u32 entry = word(rt, frame.at(0x14u));
    ctx.gpr[16] = entry - 0xCu;
    if (entry - 0xCu == sentinel) {
        ctx.gpr[2] = sentinel;
        return;
    }
    const u32 probe = call_set(rt, ctx, 0x08B60804u, {entry - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(probe) > 0) return;
    call_set(rt, ctx, 0x08B93554u, {entry - 0xCu, frame.at(0u)});
}
// 0x088779F8 (a0 = an object, a1 = a word that 0x08AB85F0 takes): owner = 0x08875878(object, 0), and no owner returns 0. Otherwise
// 0x08AB85F0 fills the slot at frame+0x14 and 0x08AB856C returns its region. While 0x08AB856C gives an entry whose first byte is set,
// the entry goes to 0x08B77BF4 and 0x08B71EC8 and the cursor word at frame+0xC takes a float (frame+4) or the 0x08B9A5C4 call. After
// the loop, a count of at least 2 (frame+0x1C, signed) runs 0x0890AF90; then 0x08B9A574 and, for a non-null frame+8, 0x08B35254 follow.
// The slot's entry is then checked: the sentinel 0x08D75298 returns at once; otherwise 0x08B60804 and, when its result is not positive,
// 0x08B93554 decide what is returned.
void func_08947CF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ease_towards_target(rt, ctx); }
void func_089AD88C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { format_four_floats(rt, ctx); }
void func_08A9A1A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { join_handle_texts(rt, ctx); }
void func_08B2D61C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[2] = 0x08D70000u; G[3] = 0x08D70000u; G[19] = 0x08D70000u; G[18] = 0x08D70000u; G[17] = G[4]; G[16] = 0x08D70000u; G[16] = 0x08D68D00u; put(rt, 0x08D68D54u, G[5]); G[2] = 0x08D70000u; G[4] = G[16]; put(rt, 0x08D68D50u, G[6]); G[2] = 0x08D70000u; G[6] = 0x40u; G[5] = 0u; put(rt, 0x08D68D58u, 0u); G[2] = 0x08D70000u; put(rt, 0x08D68D40u, 0u); G[3] = 0x08D70000u; store8(0x08D68D4Cu, 0u); put(rt, 0x08D68CF8u, 0u); put(rt, 0x08D68D44u, 0u); put(rt, 0x08D68D48u, 0u); call_here(rt, ctx, 0x08B36018u); G[4] = G[16]; G[5] = G[17]; G[6] = 0x4u; call_here(rt, ctx, 0x08B7C830u); G[5] = 0x08B30000u; G[4] = 0x08CB0000u; G[4] = 0x08CB5438u; G[5] = 0x08B2D314u; G[7] = 0x1000u; G[8] = 0x00200000u; G[9] = 0u; G[6] = 0x20u; call_here(rt, ctx, 0x08C7AA18u); put(rt, 0x08D68D48u, G[2]); G[4] = 0x14u; { const bool tk = static_cast<std::int32_t>(G[2]) < 0; G[3] = 0x1u; if (tk) goto L_08B2D76C; } call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; G[5] = 0x2u; G[6] = 0x200u; call_here(rt, ctx, 0x08B2EE10u); G[4] = G[16]; put(rt, 0x08D68D44u, G[16]); call_here(rt, ctx, 0x08B2EEB8u); call_here(rt, ctx, 0x08B2D4E0u); G[5] = 0x03410000u; G[4] = 0x08CB0000u; G[5] = G[5] | 0x5001u; G[4] = 0x08CB542Cu; G[6] = 0x08D68D48u; G[7] = 0x4u; G[8] = 0u; { const bool tk = static_cast<std::int32_t>(G[2]) >= 0; G[9] = 0u; if (tk) goto L_08B2D740; } G[4] = word(rt, 0x08D68D44u); call_here(rt, ctx, 0x08B2EE2Cu); G[4] = word(rt, 0x08D68D48u); call_here(rt, ctx, 0x08C7AA00u); G[3] = 0x3u; goto L_08B2D76C; L_08B2D740: ; call_here(rt, ctx, 0x08C7A820u); { const bool tk = static_cast<std::int32_t>(G[2]) >= 0; G[3] = 0u; if (tk) goto L_08B2D76C; } call_here(rt, ctx, 0x08B2D45Cu); G[4] = word(rt, 0x08D68D44u); call_here(rt, ctx, 0x08B2EE2Cu); G[4] = word(rt, 0x08D68D48u); call_here(rt, ctx, 0x08C7AA00u); G[3] = 0x2u; L_08B2D76C: ; G[2] = G[3]; goto exit_;  exit_: ; G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } } if (tail != 0u) jump(ctx, tail); } }
void func_08B308FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { run_entries_for_pair(rt, ctx); }
void func_08B413F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_midpoint_value(rt, ctx); }
// 0x08B44528 (a0 = the object, a1 = an id (low halfword, sign-extended); v0 = a signed halfword or -1): under the lock 0x08B344E0(object + 0x12C), the table at object + 0x454 (count
// at +0x480; flag bytes at +0x400, ids at +0x200 words, entry pointers at +0 words) is searched for the first flagged slot whose id word equals the sign-extended id; its entry pointer and the record
// it holds must be non-zero (else -1). The record's signed halfword at +0x16 is compared with the object's virtual +0x90: when it differs and is 0, the virtual +0xA0 decides: non-zero stores the
// virtual +0x90 answer (sign-extended) in the halfword and calls 0x08B43554(object, id, that), zero reports 0x08B429D0(object, 7, frame, 0xC, 1) with a block (words 0, 0, halfword id) on the
// stack. The result is the halfword read at the end, sign-extended; the lock is released with 0x08B3457C(object + 0x12C) on every path.
void func_08B44528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 id = sext(ctx.gpr[5], 16u);
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x24u}, {20u, 0x20u}, {16u, 0x10u}});
    const u32 lock = object + 0x12Cu;
    ctx.gpr[19] = lock;
    ctx.gpr[17] = object;
    ctx.gpr[18] = id;
    call_set(rt, ctx, 0x08B344E0u, {lock});
    const auto finish = [&](u32 value) {
        ctx.gpr[16] = value;
        call_set(rt, ctx, 0x08B3457Cu, {lock});
        ctx.gpr[2] = value;
    };
    const u32 table = object + 0x454u;
    const u32 count = word(rt, table + 0x480u);
    u32 slot = 0u;
    bool found = false;
    for (; slot < count; ++slot) {
        if (load8(table + 0x400u + slot) != 0u && word(rt, table + 0x200u + slot * 4u) == id) {
            found = true;
            break;
        }
    }
    if (!found) {
        finish(0xFFFFFFFFu);
        return;
    }
    const u32 entry = word(rt, table + slot * 4u);
    if (entry == 0u) {
        finish(0xFFFFFFFFu);
        return;
    }
    const u32 record = word(rt, entry);
    ctx.gpr[20] = record;
    if (record == 0u) {
        finish(0xFFFFFFFFu);
        return;
    }
    const u32 vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    const u32 stored = signed_half(rt, record + 0x16u);
    ctx.gpr[16] = stored;
    const u32 current = call_indirect(rt, ctx, word(rt, vtable + 0x90u), {object});
    if (stored != current && load16(record + 0x16u) == 0u) {
        if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0xA0u), {object}) == 0u) {
            put(rt, frame.at(8u), 0u);
            put(rt, frame.at(0u), 0u);
            store16(frame.at(8u), id);
            put(rt, frame.at(4u), 0u);
            call_set(rt, ctx, 0x08B429D0u, {object, 7u, frame.at(0u), 0xCu, 1u});
        } else {
            const u32 value = sext(call_indirect(rt, ctx, word(rt, word(rt, object) + 0x90u), {object}), 16u);
            store16(record + 0x16u, value);
            call_set(rt, ctx, 0x08B43554u, {object, id, value});
        }
    }
    finish(sext(load16(record + 0x16u), 16u));
}
void func_08C42530(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { find_element_by_string(rt, ctx); }
void func_08899BE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_up_screen_state(rt, ctx); }
// 0x088D0B0C (a0 = the object (floats +0 / +4 / +0x28, words +0xC / +0x14 / +0x18, bytes +0x24 / +0x27), a1 = a, a2 = the context; v0 = as the asm leaves it): a step of an animation clock. 0x088FAC80(frame, context, a, f12 = float(object + 0))
// fills a vector; its second float must not be negative (else nothing happens) and becomes the float at +0. 0x088FB000(context) and the floats +4 / +0 feed 0x088FB144(context, f12, f13, f14), whose integer answer n advances
// the count at +0x18 (for n > 0 only when 0x088FB028(context) - 10.0 is not above float(+4); n == 0 leaves it): the new count updates float(+0x28) through 0x088FB17C and, above the
// stored one at +0x14 (when byte +0x27 is clear), is stored there with byte +0x24 = 1 and +0xC = 0. Finally, while float(+0) is above float(+0xC), 0x088FB100(context, 0, f12 = float(+0), f13 = float(+4)) above 0
// with +0x14 == +0x18 stores float(+0) at +0xC.
void func_088D0B0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 context = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {16u, 0x10u}, {31u, 0x1Cu}, {17u, 0x14u}, {52u, 0x20u}});
    ctx.gpr[18] = context;
    ctx.gpr[16] = object;
    const auto call_floats = [&](u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
        const GuestResult done = call_guest(rt, ctx, target, arguments, floats);
        ctx.gpr[2] = done.v0;
        ctx.gpr[3] = done.v1;
        ctx.fpr[0] = done.f0;
        return done.f0;
    };
    call_floats(0x088FAC80u, {frame.at(0u), context, first}, {float_at(rt, object)});
    const float f1 = float_at(rt, frame.at(4u));
    if (f1 < 0.0f) return;
    put_float(rt, object, f1);
    const float clock = call_floats(0x088FB000u, {context}, {});
    call_floats(0x088FB144u, {context}, {clock, float_at(rt, object + 4u), float_at(rt, object)});
    const s32 steps = static_cast<s32>(ctx.gpr[2]);
    ctx.gpr[17] = static_cast<u32>(steps);
    bool advance = false;
    if (steps > 0) {
        const float f20 = float_at(rt, object + 4u);
        ctx.fpr[20] = f20;
        const float level = call_floats(0x088FB028u, {context}, {});
        advance = (level - 10.0f) <= f20;
    } else if (steps < 0) {
        advance = true;
    }
    if (advance) {
        const u32 count = static_cast<u32>(steps) + word(rt, object + 0x18u);
        ctx.gpr[2] = count;
        put(rt, object + 0x18u, count);
        const float clock_again = call_floats(0x088FB000u, {context}, {});
        const float value = call_floats(0x088FB17Cu, {context}, {clock_again, float_at(rt, object + 4u), float_at(rt, object)});
        const u32 current = word(rt, object + 0x18u);
        const u32 stored = word(rt, object + 0x14u);
        ctx.gpr[3] = current;
        put_float(rt, object + 0x28u, value);
        const bool greater = static_cast<s32>(stored) < static_cast<s32>(current);
        ctx.gpr[2] = greater ? 1u : 0u;
        if (greater) {
            ctx.gpr[2] = load8(object + 0x27u);
            if (ctx.gpr[2] == 0u) {
                put(rt, object + 0x14u, current);
                ctx.gpr[2] = 1u;
                store8(object + 0x24u, 1u);
            }
            put(rt, object + 0xCu, 0u);
        }
    }
    const float limit = float_at(rt, object);
    if (limit <= float_at(rt, object + 0xCu)) return;
    const float f0 = call_floats(0x088FB100u, {context, 0u}, {limit, float_at(rt, object + 4u)});
    if (f0 <= 0.0f) return;
    const u32 older = word(rt, object + 0x14u);
    const u32 newer = word(rt, object + 0x18u);
    ctx.gpr[3] = older;
    ctx.gpr[2] = newer;
    if (older != newer) return;
    put_float(rt, object + 0xCu, float_at(rt, object));
}
void func_0897AD70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { build_text_from_handle(rt, ctx); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_325
} // namespace gt::game

#define HOT325(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_325::name, gt::ReturnKind::kind)
// HOT325(0x08BE6244u, func_08BE6244, Word);  // no comparable synthetic case yet
HOT325(0x08C13880u, func_08C13880, Word);
// HOT325(0x0885F938u, func_0885F938, Word);  // no comparable synthetic case yet
HOT325(0x088622CCu, func_088622CC, Word);
HOT325(0x08875DB0u, func_08875DB0, Word);
// HOT325(0x088DFDA0u, func_088DFDA0, Word);  // no comparable synthetic case yet
HOT325(0x08A98E14u, func_08A98E14, Word);
HOT325(0x08A99CB0u, func_08A99CB0, Word);
HOT325(0x08B2A680u, func_08B2A680, Word);
HOT325(0x08B62EA0u, func_08B62EA0, Word);
HOT325(0x08C5592Cu, func_08C5592C, Word);
HOT325(0x08C705A4u, func_08C705A4, Word);
HOT325(0x08861538u, func_08861538, Word);
HOT325(0x088779F8u, func_088779F8, Word);
HOT325(0x08947CF0u, func_08947CF0, Word);
HOT325(0x089AD88Cu, func_089AD88C, Word);
HOT325(0x08A9A1A0u, func_08A9A1A0, Word);
// HOT325(0x08B2D61Cu, func_08B2D61C, Word);  // no comparable synthetic case yet
HOT325(0x08B308FCu, func_08B308FC, Word);
HOT325(0x08B413F0u, func_08B413F0, Word);
HOT325(0x08B44528u, func_08B44528, Word);
HOT325(0x08C42530u, func_08C42530, Word);
HOT325(0x08899BE4u, func_08899BE4, Word);
HOT325(0x088D0B0Cu, func_088D0B0C, Word);
HOT325(0x0897AD70u, func_0897AD70, Word);
