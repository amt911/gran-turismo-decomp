// Hot batch 195: thirty-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_195 {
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
// `target(a1, a2, a3)` with the errno slot (0x08D774A8) cleared first; on -1 the slot's value (when set) is stored through a0.
void call_with_errno(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target) {
    const u32 out = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    put(rt, 0x08D774A8u, 0u);
    const u32 result = call(rt, ctx, target, {first, second, third});
    if (result == 0xFFFFFFFFu) {
        const u32 error = word(rt, 0x08D774A8u);
        if (error != 0u) put(rt, out, error);
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// Two guest queries on a1 (the second one only when the first answers); when both answer, a1 is released into `target(second, a2)`.
// Returns whether that tail call is taken (v0 = the second answer).
bool query_twice(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    ctx.gpr[4] = object;
    ctx.gpr[5] = 0x08C9FF6Cu;
    if (object == 0u) return false;
    const u32 first = call(rt, ctx, 0x0886A950u, {object, 0x08C9FF6Cu});
    ctx.gpr[4] = object;
    ctx.gpr[5] = 2u;
    if (first == 0u) return false;
    const u32 second = call(rt, ctx, 0x0886A9A0u, {object, 2u});
    ctx.gpr[4] = second;
    ctx.gpr[5] = extra;
    return second != 0u;
}
// A destructor of an object that owns a reference-counted buffer at `self + buffer_slot` (the body starts 0xC in front of the
// pointer, the shared empty body is `empty`): set the first vtable, drop one reference (`0x08B60804(buffer - 4, -1)`), release
// the body through `release(body, frame)` when the count was not positive, then set the second vtable.
void release_counted_buffer(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable_before, u32 buffer_slot,
                            u32 empty, u32 release, u32 vtable_after) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = word(rt, self + buffer_slot);
    const u32 body = buffer - 0xCu;
    ctx.gpr[3] = vtable_before;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = buffer - 4u;
    put(rt, self, vtable_before);
    ctx.gpr[2] = empty;
    if (body != empty) {
        const u32 references = call(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = body;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(references) <= 0) call(rt, ctx, release, {body, frame.at(0u)});
    }
    ctx.gpr[2] = vtable_after;
    put(rt, self, vtable_after);
}
// Destructor body: set the first vtable, call the pointer-to-member at self + 8 / + 0xC / + 0x10 (low bit = virtual: the
// function comes from the vtable of the adjusted object), set the final vtable.
void call_member_then_reset(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable_before, u32 vtable_after) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 packed = word(rt, self + 0x10u);
        put(rt, self, vtable_before);
        const u32 adjust = static_cast<u32>(static_cast<s32>(packed) >> 1);
        const u32 base = word(rt, self + 8u);
        const u32 object = base + adjust;
        u32 target;
        if ((packed & 1u) != 0u) {
            ctx.gpr[3] = word(rt, self + 0xCu);
            target = word(rt, word(rt, object) + ctx.gpr[3]);
        } else {
            target = word(rt, self + 0xCu);
        }
        ctx.gpr[4] = object;
        call_indirect(rt, ctx, target, {object});
        ctx.gpr[2] = vtable_after;
        put(rt, self, vtable_after);
        ctx.gpr[4] = self;
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// A vector holder's destructor: set the vtable, `fill(begin, [self + 0x18], frame)`, free `begin` through 0x08A5BC54 (size rounded
// to whole words, alignment 4) when it is set, then run 0x08A780B0(self).
void destroy_vector_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 fill) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, vtable);
    call(rt, ctx, fill, {word(rt, self + 0x14u), word(rt, self + 0x18u), frame.at(0u)});
    const u32 begin = word(rt, self + 0x14u);
    const u32 end = word(rt, self + 0x1Cu);
    const u32 bytes = static_cast<u32>(static_cast<s32>(end - begin) >> 2) << 2;
    ctx.gpr[4] = begin;
    ctx.gpr[5] = bytes;
    ctx.gpr[6] = 4u;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
    call(rt, ctx, 0x08A780B0u, {self});
}
// `a2 > 0`: 0x08A61C18 fills a frame slot with a handle, which (the object at its address, 0x08A5BB7C reports the failure when
// null) is passed with the list and counts down into 0x08A641F4; the handle is then released with 0x08A5B9EC.
void with_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[6];
    const u32 list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = frame.at(0u);
    if (static_cast<s32>(count) <= 0) return;
    call(rt, ctx, 0x08A61C18u, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08CB02D0u;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB02D0u});
    call(rt, ctx, 0x08A641F4u, {object, list, count - 1u, list + 4u});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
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

void func_08B7A2C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_with_errno(rt, ctx, 0x08B7748Cu);
}
void func_08B80438(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_with_errno(rt, ctx, 0x08B778B0u);
}
void func_08B807FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_with_errno(rt, ctx, 0x08B77524u);
}
void func_08B82344(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_with_errno(rt, ctx, 0x08B7780Cu);
}
void func_08A66604(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_counted_buffer(rt, ctx, 0x08CD2D18u, 8u, 0x08D74FD0u, 0x08B8542Cu, 0x08CD3638u);
}
void func_08A6732C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_counted_buffer(rt, ctx, 0x08CD2EA8u, 8u, 0x08D74FD0u, 0x08B8542Cu, 0x08CD3638u);
}
void func_08BC39C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_counted_buffer(rt, ctx, 0x08CC4F50u, 4u, 0x08D77498u, 0x08C74884u, 0x08CBFF70u);
}
void func_08BC3B48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_counted_buffer(rt, ctx, 0x08CC4F08u, 4u, 0x08D75298u, 0x08B93554u, 0x08CBFF70u);
}
void func_08BBD66C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_then_reset(rt, ctx, 0x08CC52D0u, 0x08CC52E0u);
}
void func_08BCF8E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_then_reset(rt, ctx, 0x08CC53F8u, 0x08CC52E0u);
}
void func_08BD60C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_then_reset(rt, ctx, 0x08CC55F8u, 0x08CC52E0u);
}
// Structured rewrites (batch 401): helpers for the functions below. Each keeps the registers the asm sets.
// The owner at this + 0x2B0 brackets one virtual query: `0x08B344E0(owner)`, then (when this + 0x264 holds an object) the object's
// vtable[slot] called with the object, then `0x08B3457C(owner)`. The answer is v0 / v1 of the query.
void owner_slot_query(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 owner = self + 0x2B0u;
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08B344E0u, {owner});
    const u32 object = word(rt, self + 0x264u);
    u32 answer = 0u;
    u32 answer_v1 = 0u;
    if (object != 0u) {
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[4] = object;
        answer = call_indirect(rt, ctx, word(rt, ctx.gpr[3] + slot), {});
        answer_v1 = ctx.gpr[3];
    }
    call_set(rt, ctx, 0x08B3457Cu, {owner});
    ctx.gpr[2] = answer;
    ctx.gpr[3] = answer_v1;
}
// `read(buffer, 4)` through vtable slot 0x108 of the object in a0 (buffer = the frame), assembled into one word: byte i goes to
// bit 8i, or to bit 8(3 - i) when this + 0x24 is set. 0 when the read does not return 4.
void read_four_bytes(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = frame.at(0u);
    const u32 read_count = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x108u), {self, buffer, 4u});
    u32 value = 0u;
    if (read_count == 4u) {
        const bool reversed = word(rt, self + 0x24u) != 0u;
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 shift = (reversed ? 3u - index : index) * 8u;
            value |= static_cast<u32>(load8(buffer + index)) << shift;
        }
    }
    ctx.gpr[2] = value;
}
// `object = *cell` (null reports `fail_report` through 0x08A5BB7C); `value = object->vtable[slot](object)`; `query(record, object's
// v1 as a3...)` fills the frame record from the answer, then `0x08A76ABC(out, record)` and `0x08A5B9EC(record)`. v0 = out.
void query_cell_into(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 cell, u32 slot, u32 fail_report, u32 query) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, cell);
    if (object == 0u) {
        ctx.gpr[4] = fail_report;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[4] = object;
    const u32 value = call_indirect(rt, ctx, word(rt, ctx.gpr[3] + slot), {object});
    ctx.gpr[6] = value;
    ctx.gpr[7] = ctx.gpr[3];
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, query);
    call_set(rt, ctx, 0x08A76ABCu, {out, frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = out;
}
// A holder of a block at this + 0x18 (end at + 0x20) with a member at + 0x14: set the vtable, `fill(block, [self + 0x1C], frame)`,
// free the block through 0x08A5BC54 (size = end - block, not rounded) when it is set, release the member 0x08A5B9EC(self + 0x14),
// then the base 0x08A780B0(self).
void release_block_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 fill) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, vtable);
    call(rt, ctx, fill, {word(rt, self + 0x18u), word(rt, self + 0x1Cu), frame.at(0u)});
    const u32 begin = word(rt, self + 0x18u);
    const u32 bytes = word(rt, self + 0x20u) - begin;
    ctx.gpr[4] = begin;
    ctx.gpr[5] = bytes;
    ctx.gpr[6] = 4u;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x14u});
    call(rt, ctx, 0x08A780B0u, {self});
}
// Forwards to the member at source + 0x14: a null member reports 0x08CAF798 through 0x08A5BB7C; then
// `member->vtable[slot](out, member, source, extra)`, and v0 = out.
void forward_member_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, source + 0x14u);
    if (object == 0u) {
        ctx.gpr[4] = 0x08CAF798u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[4] = out;
    ctx.gpr[5] = object;
    ctx.gpr[6] = source;
    ctx.gpr[7] = extra;
    call_indirect(rt, ctx, word(rt, ctx.gpr[3] + slot), {});
    ctx.gpr[2] = out;
}
// A scratch record at sp + 4 (its first word at sp): `find(*0x08CF6648, scratch)`; when it answers, 0x08A2DCE0(sp) and, unless
// out is sp, 0x08A5BAD8(out, [sp]), then 0x08A5B9EC(sp); finally 0x08B09290(scratch). `out` = a0 at entry.
void scratch_query(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 find) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 scratch = frame.at(4u);
    const u32 slot = frame.at(0u);
    ctx.gpr[4] = scratch;
    call_here(rt, ctx, 0x08B09F98u);
    const u32 found = call_set(rt, ctx, find, {word(rt, 0x08CF6648u), scratch});
    if (found != 0u) {
        call_set(rt, ctx, 0x08A2DCE0u, {slot, scratch});
        if (out != slot) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
        call_set(rt, ctx, 0x08A5B9ECu, {slot});
    }
    call_set(rt, ctx, 0x08B09290u, {scratch});
}
// Copies the 8-word record at `record` to this + base (the two vectors and their words).
void copy_record(psprecomp::Runtime &rt, u32 base, u32 record) {
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(rt, base + offset, word(rt, record + offset));
}
// `0x08921AF0(record, self, source)` fills the record at sp; it is copied to self + base, and the answer is v0 = self + base,
// v1 = self + base + 0xC, a0 = the record's last word, f0 = its first word.
void fill_record_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 base) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 record = frame.at(0u);
    call_set(rt, ctx, 0x08921AF0u, {record, self, source});
    copy_record(rt, self + base, record);
    ctx.gpr[2] = self + base;
    ctx.gpr[3] = self + base + 0xCu;
    ctx.gpr[4] = word(rt, record + 0x1Cu);
    ctx.fpr[0] = std::bit_cast<float>(word(rt, record));
}

// Owner query: vtable slot 0x50 of this + 0x264 (helper owner_slot_query).
void func_089BF1B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { owner_slot_query(rt, ctx, 0x50u); }
// Owner query: vtable slot 0x54 of this + 0x264 (helper owner_slot_query).
void func_089BF228(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { owner_slot_query(rt, ctx, 0x54u); }
// Owner query: vtable slot 0x58 of this + 0x264 (helper owner_slot_query).
void func_089BF2A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { owner_slot_query(rt, ctx, 0x58u); }
// Reads a 4-byte word through the object's vtable slot 0x108 and assembles it (helper read_four_bytes).
void func_08C39BB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_four_bytes(rt, ctx); }
// Same as func_08C39BB4 (helper read_four_bytes).
void func_08C39D94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_four_bytes(rt, ctx); }
// Query of the object at *a1 (slot 0x50), its answer passed to 0x08A5DEE8; a1 = the output pointer. Helper query_cell_into.
void func_08AA2330(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { query_cell_into(rt, ctx, ctx.gpr[5], 0x50u, 0x08CB2B50u, 0x08A5DEE8u); }
// Query of the object at *a1 (slot 0x40), its answer passed to 0x08A83160 (helper query_cell_into).
void func_08AA23A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { query_cell_into(rt, ctx, ctx.gpr[5], 0x40u, 0x08CB2B50u, 0x08A83160u); }
// Query of the object at *a2 (slot 0x50), its answer passed to 0x08A5DEE8 (helper query_cell_into).
void func_08A5DF58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { query_cell_into(rt, ctx, ctx.gpr[6], 0x50u, 0x08CB0080u, 0x08A5DEE8u); }
// Query of the object at *a2 (slot 0x40), its answer passed to 0x08A83160 (helper query_cell_into).
void func_08A831D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { query_cell_into(rt, ctx, ctx.gpr[6], 0x40u, 0x08CB168Cu, 0x08A83160u); }
// Vector holder destructor: vtable 0x08CB7108, fill 0x08B856B0, free the buffer, base 0x08A780B0 (helper destroy_vector_holder).
void func_08A9893C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_vector_holder(rt, ctx, 0x08CB7108u, 0x08B856B0u); }
void func_08B87970(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_vector_holder(rt, ctx, 0x08CB89B8u, 0x08B876E0u);
}
// Block holder destructor: vtable 0x08CCD748, fill 0x08C249F8, free the block, release the member at + 0x14, base 0x08A780B0 (helper release_block_holder).
void func_08A716A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { release_block_holder(rt, ctx, 0x08CCD748u, 0x08C249F8u); }
// Block holder destructor: vtable 0x08CCD748, fill 0x08C249F8, free the block, release the member at + 0x14, base 0x08A780B0 (helper release_block_holder).
void func_08A7171C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { release_block_holder(rt, ctx, 0x08CCD748u, 0x08C249F8u); }
void func_08A642C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    with_handle(rt, ctx);
}
void func_08A64340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    with_handle(rt, ctx);
}
// Forwards to the member at a1 + 0x14: vtable slot 0x140 with (out, member, a1, a2) (helper forward_member_call).
void func_08A56630(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx, 0x140u); }
// Forwards to the member at a1 + 0x14: vtable slot 0x130 with (out, member, a1, a2) (helper forward_member_call).
void func_08A56784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx, 0x130u); }
// func_08A56784 with other constants:
void func_08A56504(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx, 0x138u); }
// Scratch-record query through 0x08B09438 (helper scratch_query).
void func_08A2F5B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scratch_query(rt, ctx, 0x08B09438u); }
// Scratch-record query through 0x08B09528 (helper scratch_query).
void func_08A2F628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scratch_query(rt, ctx, 0x08B09528u); }
// Stores the record that 0x08921AF0 fills (two vectors) at this + 0x220 (helper fill_record_at).
void func_08921CA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { fill_record_at(rt, ctx, 0x220u); }
// Stores the record that 0x08921AF0 fills (two vectors) at this + 0x200 (helper fill_record_at).
void func_08921DAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { fill_record_at(rt, ctx, 0x200u); }
void func_088753A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool take_tail;
    {
        GuestFrame frame(ctx, 0x10u);
        take_tail = query_twice(rt, ctx);
    }
    if (take_tail) tail_call(ctx, 0x088852BCu, {ctx.gpr[4], ctx.gpr[5]});
}
void func_088758FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool take_tail;
    {
        GuestFrame frame(ctx, 0x10u);
        take_tail = query_twice(rt, ctx);
    }
    if (take_tail) tail_call(ctx, 0x088852B4u, {ctx.gpr[4], ctx.gpr[5]});
}
// Finds a slot of this + 0x118 (two words) that is free (-1) or holds a1; the slot takes a1 and the object at this + 0xB8 + 0x30 * slot
// gets `0x08897470` (a2 in a1). Returns 1 when a slot was taken, 0 otherwise.
void func_0885D950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    ctx.gpr[5] = extra;
    ctx.gpr[8] = 2u;
    ctx.gpr[9] = 0xFFFFFFFFu;
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 slot_address = self + 0x118u + 4u * index;
        const u32 slot = word(rt, slot_address);
        if (slot != 0xFFFFFFFFu && slot != value) continue;
        ctx.gpr[4] = self + 0xB8u + 0x30u * index;
        ctx.gpr[7] = index + 1u;
        call_here(rt, ctx, 0x08897470u);
        put(rt, slot_address, value);
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = self + 0x118u;
    ctx.gpr[4] = self + 8u;
    ctx.gpr[7] = 2u;
}
// Sets the byte a1 at this + 0x24, then at byte + 0xB of each word the object at this + 0xC's query (0x088F8EE8) fills in the frame.
void func_08865F7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, self + 4u);
    ctx.gpr[4] = object;
    if (object == 0u) return;
    store8(self + 0x24u, value);
    call_here(rt, ctx, 0x0892BB04u);
    const u32 count = call_set(rt, ctx, 0x088F8EE8u, {word(rt, self + 0xCu), ctx.gpr[2], frame.at(0u), 4u});
    if (static_cast<s32>(count) <= 0) return;
    u32 entry = 0u;
    for (u32 index = 0u; index < count; ++index) {
        entry = word(rt, frame.at(4u * index));
        store8(entry + 0xBu, value);
    }
    ctx.gpr[2] = entry;
    ctx.gpr[3] = frame.at(4u * count);
    ctx.gpr[4] = count;
    ctx.gpr[5] = value;
    ctx.gpr[6] = count;
}
// Calls 0886A9A0(self, 6); when it answers 0, 0886AAA4(self, block) with block = word(self + 0x70) + 0x28. Then 08874BE0(block, arg),
// and when that answers 0, 0886AA0C(self, 6). Answers 0 when 08874BE0 answered 0, else 1.
void func_0886DF90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[5] = 6u; G[16] = G[4]; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[16]; if (G[2] == 0u) { G[5] = word(rt, G[16] + 0x70u) + 0x28u; call_here(rt, ctx, 0x0886AAA4u); } G[4] = word(rt, G[16] + 0x70u) + 0x28u; G[5] = G[17]; call_here(rt, ctx, 0x08874BE0u); G[4] = G[16]; G[5] = 6u; G[3] = 1u; if (G[2] == 0u) { call_here(rt, ctx, 0x0886AA0Cu); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
// Destructor body: sets the vtable 0x08CC1460, calls 08882854(word(self + 0xC), word(self + 8)); when word(self + 0x10) is set,
// calls its slot 0 (a0 = that pointer, a1 = word(self + 0xC)) and clears self + 0x10 and self + 0xC. Then sets the vtable 0x08CBF428
// and tail-calls 08B64654(self).
void func_08882928(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC1460u; G[16] = G[4]; G[17] = G[16] + 0xCu; G[4] = word(rt, G[4] + 0xCu); G[5] = word(rt, G[16] + 8u); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08882854u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0xCu, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
// When word(self + 0x40) is set and the u16 at +0x26 of the record at self + 0x68 has bit 0 clear: calls 088858B0(self) and
// 08884B98(self), then tail-jumps to 08886B00(self, arg, word(self + 0x184)).
void func_08886E04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t arg = G[5];
        G[16] = self;
        G[17] = arg;
        G[2] = word(rt, self + 0x40u);
        if (G[2] != 0u) {
            G[3] = word(rt, self + 0x68u);
            G[2] = load16(G[3] + 0x26u) % 2u;
            if (G[2] == 0u) {
                call_here(rt, ctx, 0x088858B0u);
                G[4] = self;
                call_here(rt, ctx, 0x08884B98u);
                G[6] = word(rt, self + 0x184u);
                G[4] = self;
                G[5] = arg;
                tail = true;
            }
        }
    }
    G[16] = s0;
    G[17] = s1;
    if (tail) jump(ctx, 0x08886B00u);
}
void func_088CFA9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[5] = frame.at(0u); G[6] = frame.at(0xCu); put(rt, frame.at(0x30u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; ctx.fpr[12] = ctx.fpr[13]; ctx.fpr[13] = 0.0f; G[7] = 6u; G[2] = word(rt, G[4]); G[16] = word(rt, G[2] + 0x61Cu); G[4] = G[16]; call_here(rt, ctx, 0x088D390Cu); ctx.fpr[12] = float_at(rt, frame.at(0x10u)); G[4] = G[16]; ctx.fpr[12] = ctx.fpr[20] - ctx.fpr[12]; call_here(rt, ctx, 0x088D2DE0u); ctx.fpr[1] = ctx.fpr[0]; ctx.fpr[0] = 0.0f; if (ctx.fpr[1] < ctx.fpr[0]) ctx.fpr[1] = -ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[1]; } G[16] = s0; ctx.fpr[20] = f20; }
// Calls 088D9B9C(self); its answer is the object s0. When word(s0 + 0x1C) is 0 and 088E85C4(s0) answers 5: calls 08B344E0(self + 0xC8),
// 088E8A44(s0, 3) and 08B3457C(self + 0xC8). Answers 1 when those ran, else 0.
void func_088D75E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        G[17] = G[4];
        call_here(rt, ctx, 0x088D9B9Cu);
        G[16] = G[2];
        G[2] = word(rt, G[2] + 0x1Cu);
        G[4] = G[16];
        bool ok = false;
        if (G[2] == 0u) {
            G[17] += 0xC8u;
            call_here(rt, ctx, 0x088E85C4u);
            G[3] = 5u;
            G[4] = G[17];
            if (G[2] == G[3]) {
                call_here(rt, ctx, 0x08B344E0u);
                G[4] = G[16];
                G[5] = 3u;
                call_here(rt, ctx, 0x088E8A44u);
                G[4] = G[17];
                call_here(rt, ctx, 0x08B3457Cu);
                ok = true;
            }
        }
        G[2] = ok ? 1u : 0u;
    }
    G[16] = s0;
    G[17] = s1;
}
// Calls 088DC858(self, a0, a2, a3) with self = a1 and s2 = frame slot 0x10. When it answers nonzero: 088E4DFC(word(self + 0x640)),
// then 088D2594(word(self + 0x618), word(frame + 8), s2). Sets byte self + 0x28 to 1.
void func_088DCF58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x60u);
        const std::uint32_t self = G[5];
        const std::uint32_t first = G[4];
        G[17] = self;
        G[5] = first;
        G[4] = self;
        G[18] = frame.at(0x10u);
        call_here(rt, ctx, 0x088DC858u);
        G[5] = frame.at(0u);
        G[6] = frame.at(8u);
        G[7] = frame.at(4u);
        G[8] = G[18];
        if (G[2] != 0u) {
            G[4] = word(rt, self + 0x640u);
            G[16] = word(rt, self + 0x618u);
            call_here(rt, ctx, 0x088E4DFCu);
            G[5] = word(rt, frame.at(8u));
            G[4] = G[16];
            G[6] = G[18];
            call_here(rt, ctx, 0x088D2594u);
        }
        G[2] = 1u;
        store8(self + 0x28u, G[2]);
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Dispatch on a0: func_088E511C(a0) runs first; when it answers nonzero, func_088E6548(a0) runs, then the call tail-jumps
// through slot 0x6C of the vtable of the object stored at *a0, with a0 = that object, a2 and a3 as on entry, v0 = vtable.
// When the first answer is 0 it returns with v0 = 0.
void func_088E6648(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    u32 target = 0u;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x088E511Cu);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = self;
            call_here(rt, ctx, 0x088E6548u);
            const u32 object = word(rt, self);
            const u32 vtable = word(rt, object);
            ctx.gpr[4] = object;
            ctx.gpr[6] = a2;
            ctx.gpr[7] = a3;
            ctx.gpr[2] = vtable;
            target = word(rt, vtable + 0x6Cu);
            tail = true;
        }
    }
    if (tail) jump(ctx, target);
}
// With obj = word(self): when byte obj + 0x52D is 0, calls 08B344E0(obj + 0xEC), then slot 0x50 of word(obj)'s vtable with
// (word(self), -1). When that answer p is set, sets byte p + 6 and byte word(self) + 0x52D to 1. Then tail-jumps to 08B3457C(word(self) + 0xEC).
void func_088E6B0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self);
    const u32 done = sext(load8(object + 0x52Du), 8u);
    ctx.gpr[2] = done;
    ctx.gpr[3] = object;
    ctx.gpr[4] = object + 0xECu;
    if (done != 0u) return;
    call_set(rt, ctx, 0x08B344E0u, {object + 0xECu});
    const u32 owner = word(rt, self);
    const u32 vtable = word(rt, owner);
    const u32 method = word(rt, vtable + 0x50u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    const u32 answer = call_set(rt, ctx, method, {owner, 0xFFFFFFFFu});
    ctx.gpr[3] = 1u;
    if (answer != 0u) {
        store8(answer + 6u, 1u);
        const u32 reloaded = word(rt, self);
        ctx.gpr[2] = reloaded;
        store8(reloaded + 0x52Du, 1u);
    }
    ctx.gpr[4] = word(rt, self) + 0xECu;
    jump(ctx, 0x08B3457Cu);
}
void func_088E798C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[7] = 6u; G[18] = G[4]; G[17] = G[5]; G[5] = frame.at(0u); G[16] = frame.at(0xCu); G[6] = G[16]; put(rt, frame.at(0x30u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[13]; ctx.fpr[13] = 0.0f; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] + 0x61Cu); call_here(rt, ctx, 0x088D390Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[18]; G[5] = G[17]; G[6] = frame.at(0u); G[7] = G[16]; call_here(rt, ctx, 0x088E7894u); } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
// Per-frame update of the pair at self+0x9B8 / +0x9C0 with the factor f12: the scaled float at +0x9BC raises +0x9C0 when it is
// larger, and the sum of the difference and +0x9B8 goes to func_088F5DF0 (f12) when positive, after which +0x9B8 is cleared.
// The call sees a0 = self + 0x844. f20 is 0 during the body and restored at the end.
void func_088F1AE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float f20 = ctx.fpr[20];
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, frame.at(0x10u), bits_of(f20));
        ctx.fpr[20] = 0.0f;
        ctx.fpr[2] = ctx.fpr[20];
        ctx.fpr[0] = float_at(rt, self + 0x9BCu) * ctx.fpr[12];
        ctx.fpr[1] = float_at(rt, self + 0x9C0u);
        if (ctx.fpr[1] < ctx.fpr[0]) {
            ctx.fpr[2] = ctx.fpr[0] - ctx.fpr[1];
            put_float(rt, self + 0x9C0u, ctx.fpr[0]);
        }
        ctx.gpr[4] = self + 0x844u;
        ctx.fpr[0] = float_at(rt, self + 0x9B8u);
        ctx.fpr[0] = ctx.fpr[2] + ctx.fpr[0];
        ctx.fpr[12] = ctx.fpr[0];
        if (ctx.fpr[20] < ctx.fpr[0]) {
            call_here(rt, ctx, 0x088F5DF0u);
            put_float(rt, self + 0x9B8u, ctx.fpr[20]);
        }
    }
    ctx.fpr[20] = f20;
}
// Table init for the record at a0: halfwords +8 = -1 and +0xA = 0. Each of the 255 words of the table at word(self+4), one
// 0x40-byte row apart, keeps its high bits and takes the row index (1..255) in its low 13 bits. The word at table+0x3FC0 gets
// its low 13 bits set, six words at self+0xC..+0x20 are cleared, and self+0x198 = 0x1234 (v0 = 0x1234, v1 = that table word).
void func_088F2BE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    store16(self + 8u, 0xFFFFFFFFu);
    store16(self + 0xAu, 0u);
    u32 row = 0u;
    for (u32 index = 1u; index != 0x100u; ++index) {
        const u32 entry_addr = word(rt, self + 4u) + row;
        const u32 entry = word(rt, entry_addr);
        put(rt, entry_addr, ((entry >> 13) << 13) | (index & 0x1FFFu));
        row += 0x40u;
    }
    const u32 slot = word(rt, self + 4u) + 0x3FC0u;
    const u32 slot_word = ((word(rt, slot) >> 13) << 13) | 0x1FFFu;
    put(rt, slot, slot_word);
    for (u32 k = 0u; k != 6u; ++k) put(rt, self + 0xCu + 4u * k, 0u);
    ctx.gpr[2] = 0x1234u;
    ctx.gpr[3] = slot_word;
    put(rt, self + 0x198u, 0x1234u);
}
// Calls 08B79BAC(a1, a3, 12), 08B79BAC(a2, t0, 12) and 088FB3D8(a0, a1, a2, 0).
void func_088FB8F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    const std::uint32_t s3 = G[19];
    {
        GuestFrame frame(ctx, 0x20u);
        const std::uint32_t obj = G[4];
        const std::uint32_t a1 = G[5];
        const std::uint32_t a2 = G[6];
        const std::uint32_t a3 = G[7];
        const std::uint32_t t0 = G[8];
        G[19] = obj;
        G[17] = a1;
        G[18] = a2;
        G[16] = t0;
        G[4] = a1;
        G[5] = a3;
        G[6] = 0xCu;
        call_here(rt, ctx, 0x08B79BACu);
        G[4] = a2;
        G[5] = t0;
        G[6] = 0xCu;
        call_here(rt, ctx, 0x08B79BACu);
        G[4] = obj;
        G[5] = a1;
        G[6] = a2;
        G[7] = 0u;
        call_here(rt, ctx, 0x088FB3D8u);
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
}
// When a1 and a2 are both set and the byte at a0 is 0: calls 08915DEC(a1) and 08916098(a1, a2), then sets the byte at a0 to 1,
// word(a0 + 8) = a1 and word(a0 + 4) = -1.
void func_08910B8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t slot = G[4];
        const std::uint32_t target = G[5];
        const std::uint32_t arg = G[6];
        G[17] = slot;
        G[16] = target;
        G[18] = arg;
        if (target != 0u && arg != 0u) {
            G[2] = load8(slot);
            G[4] = target;
            if (G[2] == 0u) {
                call_here(rt, ctx, 0x08915DECu);
                G[4] = target;
                G[5] = arg;
                call_here(rt, ctx, 0x08916098u);
                G[2] = 1u;
                store8(slot, G[2]);
                G[2] = 0xFFFFFFFFu;
                put(rt, slot + 8u, target);
                put(rt, slot + 4u, G[2]);
            }
        }
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Calls 0892B714(a2) and 08B21938(result), stores the result at self + 0x2C. Then calls slot 0x14 of the vtable of word(a1)
// with (a1, a2); stores its answer at word(self + 0x260) and stores a2 at word(word(self + 0x260)) + 0x98.
void func_0892BA30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    const std::uint32_t s3 = G[19];
    {
        GuestFrame frame(ctx, 0x20u);
        const std::uint32_t self = G[4];
        const std::uint32_t a1 = G[5];
        const std::uint32_t a2 = G[6];
        G[17] = self;
        G[19] = a1;
        G[18] = a2;
        G[4] = a2;
        call_here(rt, ctx, 0x0892B714u);
        G[4] = G[2];
        call_here(rt, ctx, 0x08B21938u);
        put(rt, self + 0x2Cu, G[2]);
        G[4] = a1;
        G[5] = a2;
        G[3] = word(rt, a1);
        G[2] = word(rt, G[3] + 0x14u);
        G[16] = word(rt, self + 0x260u);
        call_here(rt, ctx, G[2]);
        put(rt, G[16], G[2]);
        G[2] = word(rt, self + 0x260u);
        put(rt, G[2] + 0x98u, a2);
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
}
// Object obj = word(self + 8). Byte obj + 4 becomes 0 when byte obj + 3 is 2, becomes a2's byte (sign-extended from a2 + 1) when
// that kind is 0 or 4, and is left alone otherwise. Then calls 08958B94(self, a1 byte at +0xB != 0) and tail-jumps to
// 0895BB58(self, a2 & 0xFF), with a2 = sign-extended byte at a1 + 1.
void func_08940218(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t arg = G[5];
        const std::uint32_t value = G[6] % 0x100u;
        G[16] = self;
        G[17] = value;
        const std::uint32_t obj = word(rt, self + 8u);
        const std::uint32_t kind = sext(load8(obj + 3u), 8u);
        const std::uint32_t src = sext(load8(arg + 1u), 8u);
        G[6] = src;
        if (kind == 2u) {
            store8(obj + 4u, 0u);
        } else if (kind == 4u || kind == 0u) {
            store8(obj + 4u, src);
        }
        const std::uint32_t flag = sext(load8(arg + 0xBu), 8u);
        G[4] = self;
        G[5] = flag != 0u ? 1u : 0u;
        call_here(rt, ctx, 0x08958B94u);
        G[4] = self;
        G[5] = value;
    }
    G[16] = s0;
    G[17] = s1;
    jump(ctx, 0x0895BB58u);
}
// Scale of the pair at self+0x57C / +0x580 by the factor f12. self = word(a0+8), cfg = word(a0+0xC)+0x170. The flag byte
// self+0x579 selects the test: flag clear, the sum runs while the signed half at +0x58E is below the half at cfg+0xCC and
// otherwise the flag is set; flag set, the sum runs while the half is below (cfg+0xCC - 0x1F4), and the flag is cleared
// then. The result (sum * f12, or 0) minus f1 goes to func_0894BFF4 in f12 (f13 = +0x590), with a0 = cfg and a1 = self.
// v0 and v1 are left as the emitter leaves them.
void func_08949128(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = word(rt, ctx.gpr[4] + 8u);
    const u32 cfg = word(rt, ctx.gpr[4] + 0xCu) + 0x170u;
    const u32 limit = load16(cfg + 0xCCu);
    const s32 half = static_cast<s32>(sext(load16(self + 0x58Eu), 16u));
    bool sum = false;
    if (load8(self + 0x579u) == 0u) {
        ctx.gpr[3] = limit;
        ctx.gpr[2] = 1u;
        if (half < static_cast<s32>(limit)) {
            sum = true;
        } else {
            store8(self + 0x579u, 1u);
        }
    } else {
        const u32 threshold = limit - 0x1F4u;
        const bool less = half < static_cast<s32>(threshold);
        ctx.gpr[2] = threshold;
        ctx.gpr[3] = less ? 1u : 0u;
        if (less) {
            store8(self + 0x579u, 0u);
            sum = true;
        }
    }
    if (sum) {
        ctx.fpr[0] = float_at(rt, self + 0x57Cu);
        ctx.fpr[1] = float_at(rt, self + 0x580u);
        ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1];
        ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[12];
    } else {
        ctx.fpr[1] = float_at(rt, self + 0x580u);
        ctx.fpr[0] = 0.0f;
    }
    ctx.fpr[12] = ctx.fpr[0] - ctx.fpr[1];
    ctx.fpr[13] = float_at(rt, self + 0x590u);
    ctx.gpr[4] = cfg;
    ctx.gpr[5] = self;
    jump(ctx, 0x0894BFF4u);
}
// Scan of the four entries that func_08955300(a0, i) returns for i = 0..3: the first one whose float at +0x90 is not 0 ends
// the scan with v0 = 1, otherwise v0 = 0. f20 is 0 during the scan (saved in the frame) and restored at the end.
void func_0895C0C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float f20 = ctx.fpr[20];
    const u32 owner = ctx.gpr[4];
    bool found = false;
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, frame.at(0x10u), bits_of(f20));
        ctx.fpr[20] = 0.0f;
        for (u32 index = 0u; index != 4u; ++index) {
            ctx.gpr[4] = owner;
            ctx.gpr[5] = index;
            call_here(rt, ctx, 0x08955300u);
            ctx.fpr[0] = float_at(rt, ctx.gpr[2] + 0x90u);
            if (!(ctx.fpr[0] == ctx.fpr[20])) {
                found = true;
                break;
            }
        }
        ctx.gpr[2] = found ? 1u : 0u;
    }
    ctx.fpr[20] = f20;
}
void func_089B0044(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = 0x08CF4ACCu; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; if (G[16] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[17] + 0x40u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[17]; put(rt, G[17] + 0x40u, G[16]); G[5] = G[16]; call_here(rt, ctx, 0x089AFE84u); G[4] = 0x08CF4ACCu; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
// Calls 08A36C3C(frame slot 0), then reads the word it stored there (h). When h is 0, reports through 08A5BB7C(0x08CA5910).
// Then calls 08A34DA8(h, 0x08CA5918) and 08A5B9EC(frame slot 0), and finally 089B601C(self, a1).
void func_089B6244(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x20u);
        const std::uint32_t self = G[4];
        const std::uint32_t arg = G[5];
        G[18] = self;
        G[17] = arg;
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A36C3Cu);
        G[4] = 0x08CA5910u;
        G[16] = word(rt, frame.at(0u));
        if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[5] = 0x08CA5918u;
        G[4] = G[16];
        call_here(rt, ctx, 0x08A34DA8u);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = self;
        G[5] = arg;
        call_here(rt, ctx, 0x089B601Cu);
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Calls 089B5BD8(self, a2) -> v; then 08B207A4(self + 0x138, v) when v >= 0 (signed). When a1 is set: calls 089B7A08(self, a1)
// and tail-jumps to 089B6E88(self, a1).
void func_089B7C80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t arg = G[5];
        G[17] = arg;
        G[5] = G[6];
        G[16] = self;
        call_here(rt, ctx, 0x089B5BD8u);
        G[5] = G[2];
        G[4] = self + 0x138u;
        if (static_cast<std::int32_t>(G[2]) >= 0) call_here(rt, ctx, 0x08B207A4u);
        G[4] = self;
        G[5] = arg;
        if (arg != 0u) {
            call_here(rt, ctx, 0x089B7A08u);
            G[4] = self;
            G[5] = arg;
            tail = true;
        }
    }
    G[16] = s0;
    G[17] = s1;
    if (tail) jump(ctx, 0x089B6E88u);
}
void func_089C1E34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = word(rt, self + 0x60u) & 0x200u;
    u32 argument = 0u;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {});
        ctx.gpr[16] = self;
        ctx.gpr[2] = flags;  // v0 still holds the masked word on the path that does nothing
        if (flags != 0u) {
            call_here(rt, ctx, 0x08A0F8C8u);
            put(rt, self + 0x78u, ctx.gpr[2]);
            ctx.gpr[3] = load8(self + 0xC8u);
            ctx.gpr[4] = self;
            if (ctx.gpr[3] != 0u) {
                argument = self + 0x80u;
                ctx.fpr[12] = 1.0f;
            } else {
                argument = self + 0x90u;
                ctx.fpr[12] = float_at(rt, self + 0xA0u);
            }
            ctx.gpr[5] = argument;
            tail = true;
        }
    }
    if (tail) tail_call(ctx, 0x089C1A1Cu, {self, argument});
}
// A gauge refresh: when bit 9 of the word at self + 0x60 is set, 0x08A0F8C8 refreshes the object, its result is kept at
// self + 0x78, and the tail call 0x089C1A1C runs with (self, self + 0x90) and f12 = 1.0 -- or, when the byte at self + 0xC8
// is set, with (self, self + 0x80) and f12 = the float at self + 0xA0.
// A state change through a temporary handle: 0x08969188(sp + 4, sp, a2) builds it, 0x089CDDF8(self, a1, sp + 4) applies it,
// the handle is released with 0x08A5B9EC, and 0x089CFCCC(self, word(self + 0x198)) gives the value stored at self + 0x1A0
// while the state word at self + 0x1C0 becomes 2.
void func_089CFD28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = frame.at(4u); G[18] = G[5]; G[5] = frame.at(0u); G[17] = G[4]; G[4] = G[16]; put(rt, frame.at(0u), G[6]); call_here(rt, ctx, 0x08969188u); G[5] = G[18]; G[6] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x089CDDF8u); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = word(rt, G[17] + 0x198u); G[4] = G[17]; call_here(rt, ctx, 0x089CFCCCu); G[3] = 2u; put(rt, G[17] + 0x1C0u, G[3]); put(rt, G[17] + 0x1A0u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// A float field of an entry picked from a table: with the byte at self + 0x8C set, the entry is selected through the virtual at
// vtable + 0x1C8 (offset by a1, one back) and the float at its + 0xC is the result; otherwise the virtual at vtable + 0x1D0
// alone gives the entry and the float at its + 0x10.
void func_089DA4E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[2] = load8(G[4] + 0x8Cu); G[17] = G[4]; if (G[2] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1C8u); G[16] = word(rt, G[3] + 0x1D0u); call_here(rt, ctx, G[2]); G[2] -= G[18]; G[4] = G[17]; G[5] = G[2] - 1u; call_here(rt, ctx, G[16]); ctx.fpr[0] = float_at(rt, G[2] + 0xCu); } else { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1D0u); call_here(rt, ctx, G[2]); ctx.fpr[0] = float_at(rt, G[2] + 0x10u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Constructor body: 0x08A0FDD8(self), the two vtables at self and self + 0x38, 1.0 at + 0x80, 2.0 at + 0x88, and the fields
// + 0x78, + 0x7C, + 0x84, + 0x8C, + 0x90, + 0x94, + 0x9C, + 0x98 and + 0x99 cleared.
void func_089F61A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {});
    ctx.gpr[16] = self;
    call_here(rt, ctx, 0x08A0FDD8u);
    ctx.gpr[2] = 0x08CC7E40u;  // v0 / v1 as the original leaves them
    ctx.gpr[3] = 0x08CC800Cu;
    put(rt, self, 0x08CC7E40u);
    put(rt, self + 0x38u, 0x08CC800Cu);
    put_float(rt, self + 0x80u, 1.0f);
    put_float(rt, self + 0x88u, 2.0f);
    put(rt, self + 0x9Cu, 0u);
    put(rt, self + 0x78u, 0u);
    put(rt, self + 0x7Cu, 0u);
    put(rt, self + 0x84u, 0u);
    put(rt, self + 0x8Cu, 0u);
    put(rt, self + 0x90u, 0u);
    put(rt, self + 0x94u, 0u);
    store8(self + 0x98u, 0u);
    store8(self + 0x99u, 0u);
}
// When a1 > 0: the object at *a2 (asserted), its virtual at vtable + 0x30 called on itself, and the answer picks the tail
// target 0x08A4CD0C when it is nonzero or 0x08A4CD14 otherwise.
void func_08A1ED00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[5];
    const u32 slot = ctx.gpr[6];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {});
        if (static_cast<s32>(count) > 0) {
            const u32 object = word(rt, slot);
            ctx.gpr[16] = object;
            if (object == 0u) {
                ctx.gpr[4] = 0x08CAA480u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 vtable = word(rt, object);
            ctx.gpr[3] = vtable;
            ctx.gpr[4] = object;
            ctx.gpr[2] = word(rt, vtable + 0x30u);
            call_here(rt, ctx, ctx.gpr[2]);
            target = ctx.gpr[2] != 0u ? 0x08A4CD0Cu : 0x08A4CD14u;
        }
    }
    if (target != 0u) tail_call(ctx, target, {ctx.gpr[4], ctx.gpr[5]});
}
// Destructor: set the vtable and run 0x08A3D718 on the buffer at self + 0x14; when the body at self + 0x18 is set, release it
// through its first virtual and clear both slots; then 0x08A780B0(self) and the tail free of self (0x1C bytes, alignment 4).
void func_08A3DBDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD13B0u; G[16] = G[4]; G[17] = G[4] + 0x14u; G[4] = word(rt, G[4] + 0x14u); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08A3D718u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x14u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x1Cu; G[6] = 4u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5BC54u); }
// Build a handle: 0x08A40E90(sp + 4, a3) and 0x08A40CF8(sp, a1) produce it, 0x08A413B0(object at sp, sp + 4) uses it, and
// both frame slots are released with 0x08A5B9EC.
void func_08A41414(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[4] = G[17]; G[16] = G[5]; G[5] = G[7]; call_here(rt, ctx, 0x08A40E90u); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08A40CF8u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CADBCCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[17]; G[4] = G[16]; call_here(rt, ctx, 0x08A413B0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// Constructor body: 0x08A76ACC(self), the vtable at self, two empty list headers at self + 0x14 and self + 0x2C (each
// pointing at its own body, self + 0x18 and self + 0x30) and the shared sentinel at self + 0x44.
void func_08A43180(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first_list = self + 0x14u;
    const u32 first_body = self + 0x18u;
    const u32 second_list = self + 0x2Cu;
    const u32 second_body = self + 0x30u;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {});
    ctx.gpr[16] = self;
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CB88A8u);
    ctx.gpr[3] = first_list;
    ctx.gpr[4] = second_list;
    ctx.gpr[5] = first_body;
    ctx.gpr[6] = second_body;
    put(rt, first_list + 0x14u, 0u);
    put(rt, first_list + 0x10u, first_body);
    put(rt, first_list + 4u, 0u);
    put(rt, first_list + 8u, 0u);
    put(rt, first_list + 0xCu, first_body);
    put(rt, second_list + 0x10u, second_body);
    put(rt, second_list + 4u, 0u);
    put(rt, second_list + 0x14u, 0u);
    put(rt, second_list + 8u, 0u);
    put(rt, second_list + 0xCu, second_body);
    ctx.gpr[2] = 0x08D74FD0u + 0xCu;
    put(rt, self + 0x44u, ctx.gpr[2]);
}
// Forward a0 to the virtual at vtable + 0x5C of the object at *a1 (asserted), with a frame slot as its output, then
// 0x08A565C0(self, slot, a2) and the slot is released.
void func_08A56F08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[4] = 0x08CAF778u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = frame.at(0u); G[6] = G[18]; call_here(rt, ctx, 0x08A565C0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Destructor: set the vtable, 0x08A6AFBC(self), drop one reference on the counted buffer at self + 0x1C (0x08B60804 on
// buffer - 4 with -1; when the count is not positive the body at buffer - 0xC is released with 0x08B8542C), then
// 0x08A72308(self).
void func_08A6B4A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {});
    ctx.gpr[2] = 0x08CD2338u;
    ctx.gpr[17] = self;
    put(rt, self, 0x08CD2338u);
    call_here(rt, ctx, 0x08A6AFBCu);
    const u32 buffer = word(rt, self + 0x1Cu);
    ctx.gpr[3] = buffer;
    ctx.gpr[2] = 0x08D74FD0u;
    ctx.gpr[4] = buffer - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    const u32 body = buffer - 0xCu;
    ctx.gpr[16] = body;
    if (body != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = body;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08A72308u);
}
// Collect a frame slot from the virtual at vtable + 0x40 of the object at *a1 (asserted), fill the rest with 0x08A83160
// taking the call's v0 / v1 as a2 / a3, then release the receiver when it is not the slot itself and drop the slot.
void func_08A78F54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB0E38u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// The same collection as func_08A78F54 but through the virtual at vtable + 0x58, filled by 0x08A8B098, and the receiver is
// released before the slot.
void func_08A79214(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB0E38u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A8B098u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// When the word at *a1 is set: 0x08A76AA0(sp) builds a slot, the slot is handed to the virtual at vtable + 0x20 of the
// object at *a1 (asserted) together with a2, and the slot is released; nothing happens when that word is clear.
void func_08A7C550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {});
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[17] = extra;
    ctx.gpr[2] = word(rt, holder);  // v0 on the early return
    ctx.gpr[16] = holder;
    if (ctx.gpr[2] != 0u) {
        call_here(rt, ctx, 0x08A76AA0u);
        const u32 object = word(rt, holder);
        ctx.gpr[16] = object;
        if (object == 0u) {
            ctx.gpr[4] = 0x08CB1358u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 vtable = word(rt, object);
        ctx.gpr[3] = vtable;
        ctx.gpr[4] = object;
        ctx.gpr[5] = frame.at(0u);
        ctx.gpr[6] = extra;
        ctx.gpr[2] = word(rt, vtable + 0x20u);
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Ask the virtual at vtable + 0x18 of the object at *a1 (asserted) for a value, feed it with the holder to 0x08A91A38 into
// a frame slot, pass the slot to 0x08A7C5C8(self, slot) and release it.
void func_08A7CCB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {});
    ctx.gpr[18] = self;
    ctx.gpr[17] = holder;
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) {
        ctx.gpr[4] = 0x08CB1368u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08A7BCC0u);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[6] = holder;
    call_here(rt, ctx, 0x08A91A38u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A7C5C8u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Empty the list at self + 0x14 (0x08C28648 on it, then all its pointers become its own empty body at self + 0x18), build
// the frame slot with 0x08A76AA0(sp), release the receiver at self + 0x30 when it is not the slot, and drop the slot.
void func_08A81EB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 list = self + 0x14u;
    const u32 receiver = self + 0x30u;
    const u32 empty = self + 0x18u;
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {});
    ctx.gpr[17] = list;
    ctx.gpr[16] = self;
    ctx.gpr[18] = receiver;
    ctx.gpr[4] = list;
    ctx.gpr[5] = word(rt, list + 8u);
    ctx.gpr[16] = empty;
    call_here(rt, ctx, 0x08C28648u);
    put(rt, list + 0x10u, empty);
    put(rt, list + 0x14u, 0u);
    put(rt, list + 0xCu, empty);
    put(rt, list + 8u, 0u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A76AA0u);
    if (receiver != frame.at(0u)) {
        ctx.gpr[4] = receiver;
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Ask the object at self + 0x14 through the virtual at vtable + 8; only when it answers, the virtual at vtable + 0xC runs and
// the tail call word(vtable + 0xC0) takes (self, a1).
void func_08A853D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {});
        ctx.gpr[16] = self;
        ctx.gpr[17] = argument;
        const u32 object = word(rt, self + 0x14u);
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[4] = object;
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 8u);
        call_here(rt, ctx, ctx.gpr[2]);
        if (ctx.gpr[2] != 0u) {
            const u32 again = word(rt, self + 0x14u);
            ctx.gpr[3] = word(rt, again);
            ctx.gpr[4] = again;
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
            call_here(rt, ctx, ctx.gpr[2]);
            const u32 vtable = word(rt, self);
            ctx.gpr[3] = vtable;
            target = word(rt, vtable + 0xC0u);
        }
    }
    if (target != 0u) tail_call(ctx, target, {self, argument});
}
// Ask the virtual at vtable + 0x58 of the object at *a2 (asserted), have 0x08A8B098 collect it into a frame slot taking the
// call's v0 / v1 as a2 / a3, pass the slot to 0x08A76ABC(self, slot), drop the slot and answer self.
void func_08A8B108(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB1BE8u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A8B098u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// Register a1's object (the word at a1 + 4 gives it, + 0x30 the entry) at self + 0x28 through 0x08B88F44; when the word 0xC
// in front of self's vtable is clear, 0x08B8A4C0(self, 0x08CB2074, 9) runs; answers self.
void func_08A93500(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = 0x08CB204Cu; G[2] = word(rt, G[5] + 4u); G[16] = word(rt, G[2] + 0x30u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[16] + 0x28u; G[4] = G[17]; call_here(rt, ctx, 0x08B88F44u); G[2] = word(rt, G[17]); G[5] = 0x08CB2074u; G[3] = word(rt, G[2] - 0xCu); G[4] = G[17]; G[6] = 9u; if (G[3] == 0u) call_here(rt, ctx, 0x08B8A4C0u); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// Lock self + 0x4C, hand (a1, a2) to the virtual at vtable + 0x28 of the object at self + 0x38 (asserted), and unlock with
// the tail call 0x08B3457C(self + 0x4C).
void func_08A9BED4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x4Cu; G[16] = G[4]; G[4] = G[17]; G[19] = G[6]; G[18] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = 0x08CB2570u; G[16] = word(rt, G[16] + 0x38u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[18]; G[6] = G[19]; call_here(rt, ctx, 0x08A7CBA8u); G[4] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
// Ask the virtual at vtable + 0x58 of the object at *a1 (asserted), have 0x08A8B098 collect it into a frame slot taking the
// call's v0 / v1 as a2 / a3, pass the slot to 0x08A76ABC(self, slot), drop the slot and answer self.
void func_08AA2244(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {});
    ctx.gpr[17] = self;
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) {
        ctx.gpr[4] = 0x08CB2B50u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[4] = object;
    ctx.gpr[5] = word(rt, ctx.gpr[2] + 0x58u);
    call_here(rt, ctx, ctx.gpr[5]);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[7] = ctx.gpr[3];
    call_here(rt, ctx, 0x08A8B098u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = self;
}
void func_08AC2964(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    put(rt, out, ctx.gpr[6]);
    call_here(rt, ctx, 0x08AC287Cu);
    const u32 kind = ctx.gpr[2];
    ctx.gpr[3] = kind;
    u32 answer = 0u;
    if (kind == 1u) {
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08AC28B8u);
        put(rt, out, ctx.gpr[2]);
        answer = 1u;
    } else if (kind == 2u) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, 0x08AC28D0u);
        put(rt, out, ctx.gpr[2]);
        answer = 1u;
    }
    ctx.gpr[5] = answer;
    ctx.gpr[2] = answer;
}
void func_08AC31B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    u32 ready = 1u;
    if (load8(self + 4u) == 0u) {
        store8(self + 5u, 0u);
        put(rt, frame.at(0u), 0x08AC3DD4u);
        put(rt, frame.at(4u), self);
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0u;
        call_here(rt, ctx, 0x08B1B96Cu);
        const u32 handle = ctx.gpr[2];
        put(rt, self, handle);
        ready = 0u;
        if (handle != 0u) {
            ctx.gpr[4] = self + 0xC94u;
            call_here(rt, ctx, 0x08AC3030u);
            store8(self + 4u, 1u);
            ready = 1u;
        }
    }
    ctx.gpr[2] = ready;
    ctx.gpr[3] = ready;
}
void func_08AC5014(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = self + 8u;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.fpr[0] = 0.0f;
        ctx.fpr[1] = float_at(rt, self + 0x25ACu);
        ctx.gpr[4] = self + 8u;
        if (ctx.fpr[1] == ctx.fpr[0]) store8(self + 0x25B2u, 0u);
        const u32 pending = word(rt, self + 0x25B8u);
        put(rt, self + 0x25B8u, 0u);
        call_here(rt, ctx, 0x08B3457Cu);
        ctx.gpr[4] = pending;
        tail = pending != 0u;
    }
    if (tail) jump(ctx, 0x08B1B99Cu);
}
// Stores a2 at *a1, then 0x08AC287C(a0, a1) answers a kind: 1 calls 0x08AC28B8(a0), 2 calls 0x08AC28D0(a0) with a1 = 0.
// The callee's answer goes to *a1; v0 = a1 = 1 after either call, 0 for any other kind.
// Sets the object up once. While byte +4 is clear: byte +5 is cleared, a record (vtable 0x08AC3DD4, self) is built in the frame
// and 0x08B1B96C runs on it; its answer goes to +0, and when it is non-zero 0x08AC3030(self + 0xC94) runs and byte +4 is set.
// v0 = 1 when byte +4 was already set or the setup succeeded, 0 when the first call failed.
// Flushes the pending pointer at self + 0x25B8. Calls 0x08B344E0(self + 8); when the float at +0x25AC is zero, clears the byte at
// +0x25B2; clears the pointer, calls 0x08B3457C(self + 8) and, when the pointer was set, tails 0x08B1B99C(pointer).
// Setup of the object at a0: calls 0x08B34888(self + 8), sets byte +0x566, builds a record in the frame (vtable 0x08AC8484)
// and calls 0x08B2E314(6, 1, record) then 0x08B2E134 on its answer; that answer goes through 0x08AC79B0(frame) into +0x56C,
// and 0x08B34B24(self + 8) ends it.
void func_08AC7F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 8u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[2] = 1u; store8(G[16] + 0x566u, G[2]); G[2] = 0x08AC8484u; G[5] = 1u; G[4] = 6u; put(rt, frame.at(4u), G[16]); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08B2E314u); G[4] = G[2]; call_here(rt, ctx, 0x08B2E134u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AC79B0u); put(rt, G[16] + 0x56Cu, G[2]); G[4] = G[17]; call_here(rt, ctx, 0x08B34B24u); } G[16] = s0; G[17] = s1; }
// When a1 and a2 are both set: 0x08C7A870(a1, 0x40000001, 0) gives a handle; a negative handle ends the call (tail 0x08ACA144).
// Otherwise the handle is stored at [a2] and 0x08C7AFE8(handle) answers, which ends the call when negative. Without a tail,
// v0 = v1 = 0x80001000 when no call was made, and v0 = v1 = 0 after the second call.
void func_08ACADA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[3] = 0x80001000u;
        if (object != 0u && out != 0u) {
            ctx.gpr[4] = object;
            ctx.gpr[5] = 0x40000001u;
            ctx.gpr[6] = 0u;
            call_here(rt, ctx, 0x08C7A870u);
            ctx.gpr[4] = ctx.gpr[2];
            if (static_cast<s32>(ctx.gpr[2]) < 0) {
                tail = true;
            } else {
                put(rt, out, ctx.gpr[2]);
                call_here(rt, ctx, 0x08C7AFE8u);
                ctx.gpr[4] = ctx.gpr[2];
                ctx.gpr[3] = 0u;
                tail = static_cast<s32>(ctx.gpr[2]) < 0;
            }
        }
        if (!tail) ctx.gpr[2] = ctx.gpr[3];
    }
    if (tail) jump(ctx, 0x08ACA144u);
}
// Initialises the object at a0: flags at +0x305 (set), +0x306 and +0x304 (clear); builds a record in the frame (0x800, self,
// vtable 0x08ACE964) and calls 0x08B2E314(3, 0) and 0x08B2E134 on its answer, then 0x08B1B92C(record, frame, 0, ...) whose answer goes to +0x300.
void func_08ACCCB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    store8(self + 0x305u, 1u);
    store8(self + 0x306u, 0u);
    store8(self + 0x304u, 0u);
    put(rt, frame.at(4u), 0x800u);
    put(rt, frame.at(0xCu), self);
    put(rt, frame.at(8u), 0x08ACE964u);
    put(rt, frame.at(0u), 0u);
    ctx.gpr[4] = 3u;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08B2E314u);
    ctx.gpr[4] = ctx.gpr[2];
    call_here(rt, ctx, 0x08B2E134u);
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[4] = frame.at(8u);
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[7] = 0u;
    call_here(rt, ctx, 0x08B1B92Cu);
    put(rt, self + 0x300u, ctx.gpr[2]);
}
// Per-slot update: the slot at base + 236 * index has a flag at +0x41D. When it is set, 0x08ACD4F0(base, slot + 0x334) and
// 0x08ACD404(base, slot + 0x334) run and the flag is cleared. v0 is 236 * index when no call was made, else the last call's v0.
void func_08ACD55C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = base + index * 236u;
    const u32 table = slot + 0x334u;
    ctx.gpr[2] = index * 236u;
    ctx.gpr[4] = base;
    ctx.gpr[5] = table;
    const u32 flag = load8(slot + 0x41Du);
    ctx.gpr[3] = flag;
    if (flag != 0u) {
        call_here(rt, ctx, 0x08ACD4F0u);
        ctx.gpr[4] = base;
        ctx.gpr[5] = table;
        call_here(rt, ctx, 0x08ACD404u);
        store8(slot + 0x41Du, 0u);
    }
}
// Releases the pending pointer at self + 0xD0 (cleared first). When it was set: 0x08B344E0(self + 0x80), clears byte +0xD4,
// calls 0x08B3457C(self + 0x80) and tails 0x08B1B99C(pointer). Without a pointer it returns with nothing done.
void func_08ACD7F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    ctx.gpr[4] = self + 0x80u;
    const u32 pending = word(rt, self + 0xD0u);
    put(rt, self + 0xD0u, 0u);
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (pending != 0u) {
            call_here(rt, ctx, 0x08B344E0u);
            ctx.gpr[4] = self + 0x80u;
            store8(self + 0xD4u, 0u);
            call_here(rt, ctx, 0x08B3457Cu);
            ctx.gpr[4] = pending;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B1B99Cu);
}
// Searches the list at [a0 + 0x1C] (count [a0 + 0x18]) for the first entry whose pointer passes 0x08B35FD8(*entry, a1) with a zero
// answer. v0 = that index, or -1 when no entry matches (or the list is empty).
void func_08AD3A14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 count = word(rt, self + 0x18u);
    u32 result = 0xFFFFFFFFu;
    if (count != 0u) {
        u32 cursor = word(rt, self + 0x1Cu);
        u32 index = 0u;
        for (;;) {
            const u32 entry = word(rt, cursor);
            cursor += 4u;
            ctx.gpr[4] = word(rt, entry);
            ctx.gpr[5] = arg;
            call_here(rt, ctx, 0x08B35FD8u);
            if (ctx.gpr[2] == 0u) {
                result = index;
                break;
            }
            index += 1u;
            if (index == count) break;
        }
    }
    ctx.gpr[2] = result;
}
// Flag toggle on the object at a0. Calls 0x08AE0968(halfword at +0xEA) and reads bit 1 of its answer. With the byte at +0xE8 set
// and that bit set, adds f12 to the float at +0xFC and clears the byte; with the byte clear and the bit clear, sets the byte.
// v0 = v1 = 1 when one of those happened, else 0. f20 is saved and restored.
void func_08ADE52C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float addend = ctx.fpr[12];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), bits_of(ctx.fpr[20]));
    ctx.gpr[4] = sext(load16(self + 0xEAu), 16u);
    call_here(rt, ctx, 0x08AE0968u);
    const bool armed = load8(self + 0xE8u) != 0u;
    const bool bit = (ctx.gpr[2] & 2u) != 0u;
    u32 result = 0u;
    if (armed) {
        if (bit) {
            ctx.fpr[0] = float_at(rt, self + 0xFCu);
            store8(self + 0xE8u, 0u);
            ctx.fpr[0] = ctx.fpr[0] + addend;
            put_float(rt, self + 0xFCu, ctx.fpr[0]);
            result = 1u;
        }
    } else if (!bit) {
        store8(self + 0xE8u, 1u);
        result = 1u;
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// 0x08AEA204 (a0 = ?, a1 = a target to store into, a2 = a value; v0 = 0x08AEA178's result): 0x08AEA178(a0, sp, 0x20, 0x08C91D1C) fills 0x20
// bytes of the frame; when the target is not null the byte at sp is read (signed): zero stores the value, otherwise 0x08B77BFC(sp) gives what is
// stored instead.
void func_08AEA204(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 target = ctx.gpr[5], value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x2Cu}});
    ctx.gpr[18] = value;
    ctx.gpr[17] = target;
    const u32 result = call_set(rt, ctx, 0x08AEA178u, {ctx.gpr[4], frame.at(0u), 0x20u, 0x08C91D1Cu});
    if (target != 0u) {
        if (signed_byte(rt, frame.at(0u)) != 0u) ctx.gpr[18] = call_set(rt, ctx, 0x08B77BFCu, {frame.at(0u)});
        put(rt, target, ctx.gpr[18]);
    }
    ctx.gpr[2] = result;
}
// Loops over the `count` byte pairs at +0x1C0 (count = bits 25-29 of the word at +0x1FC, re-read after each call): calls
// 0x08B556C0(self + 16 * byte0, self + 16 * byte1) for each pair. v0 = 0 on return.
void func_08B05370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 count = (word(rt, self + 0x1FCu) >> 25) % 0x20u;
    if (static_cast<s32>(count) > 0) {
        u32 entry = self + 0x1C0u;
        u32 done = 0u;
        do {
            ctx.gpr[4] = self + (load8(entry) << 4u);
            ctx.gpr[5] = self + (load8(entry + 1u) << 4u);
            call_here(rt, ctx, 0x08B556C0u);
            done += 1u;
            entry += 2u;
        } while (static_cast<s32>(done) < static_cast<s32>((word(rt, self + 0x1FCu) >> 25) % 0x20u));
    }
    ctx.gpr[2] = 0u;
}
// Ring-buffer push of the item in a1 into the buffer at a0: calls 0x08B344E0(self + 0x48) first. When the item is set, stores it
// at slot [head] (head = word at +0), advances the head (mod 16) and, when the new head meets the limit at +4, advances the limit.
// Tails 0x08B3457C(self + 0x48); v0 is the slot address when an item was pushed.
void func_08B0A910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 0x48u; G[18] = G[5]; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; if (G[18] != 0u) { G[2] = word(rt, G[17]); G[6] = word(rt, G[17] + 4u); G[3] = (G[2] + 1u) % 0x10u; G[2] <<= 2; G[5] = (G[3] + 1u) % 0x10u; G[2] += G[17]; put(rt, G[2] + 8u, G[18]); put(rt, G[17], G[3]); if (G[3] == G[6]) put(rt, G[17] + 4u, G[5]); } } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
// Constructor of the object at a0: sets vtable 0x08CD7CA8 at +0, calls 0x08B10F7C(self) and 0x08B28BE0 on self + 0x64, then
// sets vtable 0x08CD7C98 on the sub-objects at +0x58, +0x4C and +0x40 (each through 0x08B1FD74), calls 0x08B28BE0 on self + 0x14,
// and tails 0x08B64654(self).
void func_08B119F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD7CA8u);
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08B10F7Cu);
    ctx.gpr[4] = self + 0x64u;
    call_here(rt, ctx, 0x08B28BE0u);
    put(rt, self + 0x58u, 0x08CD7C98u);
    ctx.gpr[4] = self + 0x58u;
    call_here(rt, ctx, 0x08B1FD74u);
    put(rt, self + 0x4Cu, 0x08CD7C98u);
    ctx.gpr[4] = self + 0x4Cu;
    call_here(rt, ctx, 0x08B1FD74u);
    put(rt, self + 0x40u, 0x08CD7C98u);
    ctx.gpr[4] = self + 0x40u;
    call_here(rt, ctx, 0x08B1FD74u);
    ctx.gpr[4] = self + 0x14u;
    call_here(rt, ctx, 0x08B28BE0u);
    ctx.gpr[4] = self;
    jump(ctx, 0x08B64654u);
}
// Update of the record at [a1 + 0x10]: when its first word is not negative, calls 0x08B33A24(that word). Adds the object's
// +0x254 to the record's +4 when its +0x10 count is positive, then calls 0x08B11F8C(self, self + 0xAC, +8 + the new +4) and
// stores the answer at the record's first word; the record's +0x10 becomes -1. v1 = -1 on return.
void func_08B1297C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = word(rt, G[5] + 0x10u); G[2] = word(rt, G[16]); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) call_here(rt, ctx, 0x08B33A24u); G[2] = word(rt, G[16] + 0x10u); G[3] = word(rt, G[16] + 4u); if (static_cast<std::int32_t>(G[2]) > 0) { G[2] = word(rt, G[17] + 0x254u); G[3] += G[2]; put(rt, G[16] + 4u, G[3]); } G[6] = word(rt, G[16] + 8u); G[4] = G[17]; G[5] = G[17] + 0xACu; G[6] = G[3] + G[6]; call_here(rt, ctx, 0x08B11F8Cu); G[3] = 0xFFFFFFFFu; put(rt, G[16] + 0x10u, G[3]); put(rt, G[16], G[2]); } G[16] = s0; G[17] = s1; }
// Feeds `a1` bytes through 0x08B0C650(self, chunk record) in chunks of at most 0x800 (the record is 0x08D50900 and the chunk size).
// Stops at the first negative answer, which is v0; v0 = 0 when a1 is zero.
void func_08B158BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 remaining = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[2] = 0u;
        if (remaining != 0u) {
            u32 small = remaining < 0x801u ? 1u : 0u;
            for (;;) {
                const u32 chunk = small != 0u ? remaining : 0x800u;
                remaining -= chunk;
                put(rt, frame.at(0u), 0x08D50900u);
                put(rt, frame.at(4u), chunk);
                ctx.gpr[4] = self;
                ctx.gpr[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B0C650u);
                if (static_cast<s32>(ctx.gpr[2]) < 0) break;
                small = remaining < 0x801u ? 1u : 0u;
                ctx.gpr[3] = small;
                if (remaining == 0u) break;
            }
        }
    }
}
// Advances the ring of nodes at a0 (their next pointers at +0x30): moves the current index to the next node, and when that node is
// the last one, unlinks the node after it, relinks the head, and returns 1 for a relinked ring or 0 for an emptied one. v0 = flag.
void func_08B18CEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 v1 = word(rt, self + 0xCu);
    const u32 slot = v1 == 0u ? 0u : v1 + 4u;
    put(rt, self + 0x10u, v1);
    const u32 limit = word(rt, self + 0x14u);
    const u32 item = word(rt, slot);
    put(rt, self + 0xCu, item);
    u32 flag = 1u;
    if (item == limit) {
        const u32 head = word(rt, self);
        v1 = head;
        const u32 tail = word(rt, self + 8u);
        if (head == tail) {
            flag = 0u;
            put(rt, self + 8u, 0u);
        } else {
            u32 node = head;
            u32 next = word(rt, node + 0x30u);
            while (next != tail) {
                node = next;
                next = word(rt, node + 0x30u);
            }
            put(rt, self + 8u, node);
            flag = 1u;
            const u32 following = word(rt, node + 0xCu);
            put(rt, self + 0x10u, 0u);
            put(rt, self + 0xCu, following);
            v1 = word(rt, node + 0x10u);
            put(rt, self + 0x14u, 0u);
            put(rt, self + 0x18u, v1);
        }
    }
    ctx.gpr[2] = flag;
    ctx.gpr[3] = v1;
}
// Walks the list at [0x08D773E4] (entries: next at +0, object at +4). For each entry whose inner pointer (+0xC) is set, calls
// 0x08B35FD8(inner, a0); the last entry whose answer is zero is the result. v0 = that entry, or 0 when there is none.
void func_08B1E048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 arg = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    u32 found = 0u;
    u32 node = word(rt, 0x08D773E4u);
    if (node != 0u) {
        u32 entry = word(rt, node + 4u);
        for (;;) {
            const u32 inner = word(rt, entry + 0xCu);
            if (inner != 0u) {
                ctx.gpr[4] = inner;
                ctx.gpr[5] = arg;
                call_here(rt, ctx, 0x08B35FD8u);
                if (ctx.gpr[2] == 0u) found = entry;
            }
            node = word(rt, node);
            if (node == 0u) break;
            entry = word(rt, node + 4u);
        }
    }
    ctx.gpr[2] = found;
}
// Two guest queries on self + 8 (0x08B34D40 before, 0x08B34D80 after): the answer is 1 when the two words at self match a1 and a2,
// else 0; it is returned in v0 after the second query.
void func_08B1F4F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 expect_first = ctx.gpr[5];
    const u32 expect_second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = self + 8u;
    call_here(rt, ctx, 0x08B34D40u);
    ctx.gpr[4] = self + 8u;
    u32 same = 1u;
    if (word(rt, self) != expect_first) {
        same = 0u;
    } else if (word(rt, self + 4u) != expect_second) {
        same = 0u;
    }
    call_here(rt, ctx, 0x08B34D80u);
    ctx.gpr[2] = same;
}
// Constructor of a two-link object at a0: vtable 0x08CDA928 at +0, the halfword a1 at +8, and the sub-objects' vtables at +0xC,
// +0x14 and +0x1C. Links the records at a2 and a3 (their word at +4) at +0x18 and +0x20, and bumps each linked record's count
// at +4 by one. v0 = the last count written, v1 = 0x08CDA8F8.
void func_08B38C78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0x08CDA928u; put(rt, G[4], G[2]); store16(G[4] + 8u, G[5]); G[8] = 0x08CDA908u; put(rt, G[4] + 4u, 0u); G[3] = 0x08CDA8F8u; G[2] = 0x08CDA8E8u; put(rt, G[4] + 0x10u, 0u); G[5] = word(rt, G[6] + 4u); put(rt, G[4] + 0xCu, G[2]); put(rt, G[4] + 0x14u, G[3]); put(rt, G[4] + 0x18u, G[5]); if (G[5] != 0u) { G[2] = word(rt, G[5] + 4u) + 1u; put(rt, G[5] + 4u, G[2]); } G[7] = word(rt, G[7] + 4u); put(rt, G[4] + 0x1Cu, G[3]); put(rt, G[4] + 0x14u, G[8]); put(rt, G[4] + 0x20u, G[7]); if (G[7] != 0u) { G[2] = word(rt, G[7] + 4u) + 1u; put(rt, G[7] + 4u, G[2]); } put(rt, G[4] + 0x1Cu, G[8]); }
// Accepts the object at self + 0xB0 when the state at +0xC0 is negative: clears byte +0xB8 and calls the method at vtable + 0x44
// on the object. A non-negative answer is stored at +0xC0, clears +0xBA and +0xB6, and gives v0 = 1; a negative one sets byte
// +0xB8 and gives v0 = 0. v0 = 0 when there is no object or the state is not negative.
void func_08B406A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 accepted = 0u;
    const u32 object = word(rt, self + 0xB0u);
    if (object != 0u) {
        ctx.gpr[6] = 1u;
        ctx.gpr[4] = object;
        const u32 state = word(rt, self + 0xC0u);
        if (static_cast<s32>(state) < 0) {
            store8(self + 0xB8u, 0u);
            const u32 vtable = word(rt, object);
            const u32 method = word(rt, vtable + 0x44u);
            ctx.gpr[4] = object;
            call_here(rt, ctx, method);
            accepted = 0u;
            if (static_cast<s32>(ctx.gpr[2]) < 0) {
                store8(self + 0xB8u, 1u);
            } else {
                accepted = 1u;
                put(rt, self + 0xC0u, ctx.gpr[2]);
                store8(self + 0xBAu, 0u);
                store8(self + 0xB6u, 0u);
            }
        }
    }
    ctx.gpr[2] = accepted;
}
void func_08B4115C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 source = G[5];
        const u32 flag = G[6] & 0xFFu;
        const u32 handle = word(rt, source);
        G[17] = self;
        G[18] = flag;
        G[16] = handle;
        G[4] = source;
        call_here(rt, ctx, 0x08B08A58u);
        store8(self + 0x936u, G[2]);
        const u32 vtable = word(rt, self);
        const u32 handler = word(rt, vtable + 0x34u);
        G[4] = handle;
        G[5] = flag;
        G[16] = handler;
        call_here(rt, ctx, 0x08B08998u);
        G[5] = G[2];
        G[4] = self;
        call_here(rt, ctx, handler);
        const u32 answer = G[2] != 0u ? 1u : 0u;
        if (answer != 0u) store8(self + 0xACu, flag);
        G[3] = answer;
        G[2] = answer;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
void func_08B4FBBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        G[16] = self;
        call_here(rt, ctx, 0x08B4FA78u);
        G[4] = self;
        call_here(rt, ctx, 0x08B4A744u);
        ctx.fpr[1] = 0.0f;
        G[4] = self;
        const float length = ctx.fpr[0];
        ctx.fpr[2] = std::sqrt(length);
        if (length != 0.0f) {
            G[1] = 0x3F800000u;
            ctx.fpr[12] = std::bit_cast<float>(G[1]);
            ctx.fpr[12] = ctx.fpr[12] / ctx.fpr[2];
            tail = true;
        } else {
            G[1] = 0x3F800000u;
            ctx.fpr[0] = std::bit_cast<float>(G[1]);
            put_float(rt, self + 0xCu, ctx.fpr[0]);
            put_float(rt, self + 8u, ctx.fpr[1]);
            put_float(rt, self, ctx.fpr[1]);
            put_float(rt, self + 4u, ctx.fpr[1]);
        }
    }
    G[16] = s0;
    if (tail) jump(ctx, 0x08B4A6A0u);
}
void func_08B61A08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    {
        GuestFrame frame(ctx, 0x50u);
        const u32 self = G[4];
        G[16] = self;
        call_here(rt, ctx, 0x08B61664u);
        G[4] = G[2];
        G[5] = frame.at(0u);
        call_here(rt, ctx, 0x08B7E884u);
        const bool failed = G[2] != 0u;
        const u32 mode = word(rt, frame.at(4u)) & 0xF000u;
        u32 result = 0u;
        G[2] = mode;
        if (!failed) G[3] = 0x8000u;
        if (!failed && mode == 0x8000u) {
            G[4] = self;
            const u32 size = word(rt, frame.at(0x10u));
            G[16] = size;
            call_here(rt, ctx, 0x08B61664u);
            G[4] = G[2];
            G[5] = 0u;
            G[6] = 1u;
            call_here(rt, ctx, 0x08B7E88Cu);
            result = size - G[2];
        }
        G[2] = result;
    }
    G[16] = s0;
}
// 0x08B4115C: `a1` is an object whose first word is the handle passed to 0x08B08A58 (its byte result goes to self+0x936). The
// handle and `a2 & 0xFF` go to 0x08B08998, whose result is the argument of the handler at self's vtable +0x34, called on self.
// A non-zero answer stores the flag at self+0xAC and returns 1; otherwise returns 0.
// 0x08B4FBBC: normalises the vector at self. 0x08B4FA78(self) and 0x08B4A744(self) leave a length in f0; a non-zero length gives
// 1 / sqrt(length) in f12 and tail-calls 0x08B4A6A0(self); a zero length stores (1, 0, 0, 0) at self+0 .. +0xC.
// 0x08B61A08: resolves the name at a0 to a handle (0x08B61664) and stats it into a frame buffer through 0x08B7E884. A regular file
// (st_mode & 0xF000 == 0x8000) returns word(stat+0x10) minus 0x08B7E88C(handle, 0, 1); anything else returns 0.
// 0x08B628BC: calls 0x08B62884(self, a1, a2, a3). When that answers 0, calls the virtual slot +0x18 of the object at self+8 with
// the object as a0 and a1..a3 as they came in, and returns its answer; otherwise returns 1.
void func_08B628BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; G[18] = G[7]; G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08B62884u); G[5] = G[16]; G[6] = G[17]; G[7] = G[18]; G[3] = 1u; if (G[2] == 0u) { G[4] = word(rt, G[19] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); G[3] = G[2]; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08B783B8: allocates 92 * index + 0xC bytes through 0x08B35DAC. When that gives a block, stores the index at +4, zero at +0 and the
// data pointer (block + 0xC) at +8, and clears the data through 0x08B36018(data, 0, 92 * index). Returns the block (or 0).
void func_08B783B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 index = G[5];
        const u32 size = index * 92u;
        G[16] = size;
        G[18] = index;
        G[5] = size + 0xCu;
        call_here(rt, ctx, 0x08B35DACu);
        const u32 block = G[2];
        G[17] = block;
        const u32 data = block + 0xCu;
        G[2] = data;
        G[4] = data;
        G[6] = size;
        G[5] = 0u;
        if (block != 0u) {
            put(rt, block + 4u, index);
            put(rt, block, 0u);
            put(rt, block + 8u, data);
            call_here(rt, ctx, 0x08B36018u);
        }
        G[2] = block;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// 0x08B80874: a0 = self. With a2 set, asks 0x08B80948(a0, a1, a2, a3); with a2 == 0 it asks the same for the name 0x08C97584 with a1 = 0 and
// a3 = 1. An answer of -1 stores 0 through t0 and the error code 0x8A at self, and returns -1; otherwise returns the answer.
void func_08B80874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 out_ptr = G[8];
        G[17] = self;
        G[16] = out_ptr;
        if (G[6] == 0u) {
            G[6] = 0x08C97584u;
            G[5] = 0u;
            G[7] = 1u;
        }
        call_here(rt, ctx, 0x08B80948u);
        const u32 answer = G[2];
        G[3] = answer;
        G[2] = 0xFFFFFFFFu;
        G[4] = answer;
        if (answer == 0xFFFFFFFFu) {
            G[2] = 0x8Au;
            put(rt, out_ptr, 0u);
            G[4] = 0xFFFFFFFFu;
            put(rt, self, G[2]);
        }
        G[2] = G[4];
    }
    G[16] = s0;
    G[17] = s1;
}
// 0x08BA6BA4: allocates 0x20 bytes through 0x08AF1060. When that succeeds: vtable 0x08CC1748 at +0, word(self) at +4, +8 and +0xC, the
// word at object+0x40 at the second block's +4, 1 at its +0xC, the word at object+0x44 at its +8, and word(a1) at +0x1C.
// Returns the block (0 when the allocation failed).
void func_08BA6BA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 source = G[5];
        G[17] = self;
        G[16] = source;
        G[4] = 0x20u;
        call_here(rt, ctx, 0x08AF1060u);
        const u32 block = G[2];
        const u32 second = block + 0xCu;
        G[8] = second;
        if (block != 0u) {
            const u32 object = word(rt, self);
            const u32 source_word = word(rt, source);
            put(rt, block, 0x08CC1748u);
            put(rt, block + 4u, object);
            put(rt, block + 8u, object);
            put(rt, block + 0xCu, object);
            G[3] = word(rt, object + 0x40u);
            put(rt, second + 4u, G[3]);
            G[3] = 1u;
            G[5] = word(rt, object + 0x44u);
            put(rt, second + 0xCu, G[3]);
            put(rt, second + 8u, G[5]);
            put(rt, block + 0x1Cu, source_word);
            G[4] = object;
            G[6] = source_word;
        }
    }
    G[16] = s0;
    G[17] = s1;
}
// 0x08BBD954: copies the three words at +4, +8, +0xC of the source record (a2) into each 0x10-byte slot from a0 up to a1,
// after 0x08B957D8(slot, source) for that slot. Returns nothing (v0 is the last loaded word, as the asm leaves it).
void func_08BBD954(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[17] = G[6]; if (G[5] != G[4]) { G[16] = G[4]; G[18] = G[4]; do { G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B957D8u); G[3] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); G[2] = word(rt, G[17] + 0xCu); put(rt, G[16] + 4u, G[3]); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 8u, G[4]); G[16] = G[18] + 0x10u; G[18] = G[16]; } while (G[19] != G[16]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08BBEF50: walks the 0x10-byte records from a0 up to a1 and the array at a2 with them. A destination that is set first gets
// 0x08B9432C(dest, source), then the source's words at +4, +8, +0xC are copied to dest. Returns the advanced destination.
void func_08BBEF50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { do { G[4] = G[16]; G[5] = G[17]; if (G[16] != 0u) { call_here(rt, ctx, 0x08B9432Cu); G[2] = word(rt, G[17] + 4u); G[3] = word(rt, G[17] + 8u); G[4] = word(rt, G[17] + 0xCu); put(rt, G[16] + 4u, G[2]); put(rt, G[16] + 8u, G[3]); put(rt, G[16] + 0xCu, G[4]); } G[17] += 0x10u; G[16] += 0x10u; } while (G[18] != G[17]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08BE6B5C: copies the 0x28-byte records from a0 up to a1 onto the array at a3 (which advances too). A copied record gets the tag
// 0x08CCE6E0 at +0, words +4 and +8, floats +0xC..+0x1C and +0x20 / +0x24. a3 == 0 skips the copy but still advances the source.
// Returns the advanced destination (v0 = a3).
void func_08BE6B5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    G[7] = G[6];
    if (G[4] != G[5]) {
        G[6] = 0x08CCE6E0u;
        const u32 end = G[5];
        u32 source = G[4];
        u32 dest = G[7];
        do {
            if (dest != 0u) {
                const u32 word_a = word(rt, source + 4u);
                const u32 word_b = word(rt, source + 8u);
                const float f0 = float_at(rt, source + 0xCu);
                const float f1 = float_at(rt, source + 0x10u);
                const float f2 = float_at(rt, source + 0x14u);
                const float f3 = float_at(rt, source + 0x18u);
                const float f4 = float_at(rt, source + 0x1Cu);
                put(rt, dest + 4u, word_a);
                put(rt, dest + 8u, word_b);
                put_float(rt, dest + 0xCu, f0);
                put_float(rt, dest + 0x10u, f1);
                put_float(rt, dest + 0x14u, f2);
                put_float(rt, dest + 0x18u, f3);
                put_float(rt, dest + 0x1Cu, f4);
                const float f5 = float_at(rt, source + 0x20u);
                const float f6 = float_at(rt, source + 0x24u);
                put(rt, dest, G[6]);
                put_float(rt, dest + 0x20u, f5);
                put_float(rt, dest + 0x24u, f6);
                ctx.fpr[0] = f5;
                ctx.fpr[1] = f6;
                ctx.fpr[2] = f2;
                ctx.fpr[3] = f3;
                ctx.fpr[4] = f4;
            }
            source += 0x28u;
            dest += 0x28u;
        } while (end != source);
        G[4] = source;
        G[7] = dest;
    }
    G[2] = G[7];
}
// 0x08C0D880: walks the 0x20-byte records from a0 up to a1, copying each to the array at a2 (which advances too). A non-zero
// destination gets 0x0896418C(dest, source) first, then the source's word at +0x10 goes to dest+0x10. Returns the advanced destination.
void func_08C0D880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[18] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { G[17] = G[4]; do { G[4] = G[16]; G[5] = G[18]; G[17] += 0x20u; if (G[16] != 0u) { call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[18] + 0x10u); put(rt, G[16] + 0x10u, G[2]); } G[18] = G[17]; G[16] += 0x20u; } while (G[19] != G[17]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08C0D968: the same record walk as 0x08C0D880 (0x20-byte records, 0x0896418C(dest, source) for a non-zero destination, word +0x10
// copied). Returns the advanced destination.
void func_08C0D968(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 s3 = G[19];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 end = G[5];
        u32 source = G[4];
        u32 dest = G[6];
        G[19] = end;
        G[18] = source;
        G[16] = dest;
        if (source != end) {
            do {
                const u32 next = source + 0x20u;
                G[17] = next;
                G[4] = dest;
                G[5] = source;
                if (dest != 0u) {
                    call_here(rt, ctx, 0x0896418Cu);
                    G[2] = word(rt, source + 0x10u);
                    put(rt, dest + 0x10u, G[2]);
                }
                source = next;
                dest += 0x20u;
                G[18] = source;
                G[16] = dest;
            } while (end != source);
        }
        G[2] = dest;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
}
// 0x08C201AC: a1 is passed to 0x08A6158C twice; the second answer names an object whose first word is its vtable. Its slot +0xC4 is
// called with the first answer as a1 (after 0x08CB0284 is reported through 0x08A5BB7C when the object is null). Then a1 (a0 = the
// same a1) and the first answer are tail-called into 0x08A61584.
void func_08C201AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; G[17] = G[5]; call_here(rt, ctx, 0x08A6158Cu); G[4] = G[17]; G[18] = G[2]; call_here(rt, ctx, 0x08A6158Cu); G[16] = word(rt, G[2]); G[4] = 0x08CB0284u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xC4u); G[5] = G[18]; call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A61584u); }
// 0x08C73E84: `a0` points at an object whose word at -0xC from its vtable-like first word is the total size. The size of 0x08B35F60(a1)
// is subtracted (the remainder is `total - used`); the smaller of `used` and `total` is passed to 0x08B36170(object, a1, that size).
// A zero answer from it gives the remainder instead.
void func_08C73E84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 s3 = G[19];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 query = G[5];
        const u32 object = word(rt, G[4]);
        const u32 total = word(rt, object - 0xCu);
        G[19] = query;
        G[18] = object;
        G[16] = total;
        put(rt, frame.at(0u), total);
        G[4] = query;
        call_here(rt, ctx, 0x08B35F60u);
        const u32 used = G[2];
        G[17] = used;
        G[3] = used < total ? 1u : 0u;
        put(rt, frame.at(4u), used);
        const u32 smaller_slot = G[3] != 0u ? frame.at(4u) : frame.at(0u);
        G[2] = smaller_slot;
        const u32 remainder = total - used;
        G[4] = object;
        G[6] = word(rt, smaller_slot);
        G[5] = query;
        G[16] = remainder;
        call_here(rt, ctx, 0x08B36170u);
        if (G[2] == 0u) G[2] = remainder;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
}
// 0x08C78960: asks 0x08B61534(self + 0x24). When it answers 0, the pair (a1, a2) is stored at self+0x78 / +0x7C when a1 != 0 and a2 > 0;
// a1 == 0 with a2 == 0 stores 1 at self+0x7C. Returns self.
void func_08C78960(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 first = G[5];
        const u32 second = G[6];
        G[18] = first;
        G[17] = second;
        G[16] = self;
        G[4] = self + 0x24u;
        call_here(rt, ctx, 0x08B61534u);
        if (G[2] == 0u) {
            if (first != 0u) {
                if (static_cast<s32>(second) > 0) {
                    put(rt, self + 0x78u, first);
                    put(rt, self + 0x7Cu, second);
                }
            } else if (second == 0u) {
                G[2] = 1u;
                put(rt, self + 0x7Cu, G[2]);
            }
        }
        G[2] = self;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// 0x08C79ED8: sets self's vtable (0x08CDC374) and the one at +0xA8 (0x08CDC388), runs 0x08C786B4(self + 4), then copies the table at
// 0x08CDC358 (its word at +4 is the base, +8 the value stored into the base-relative slot) and sets vtable 0x08CDB088 at +0xA8.
// Tail-calls 0x08B6543C(self + 0xA8).
void func_08C79ED8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDC374u; G[17] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CDC388u; put(rt, G[17] + 0xA8u, G[2]); G[4] += 4u; call_here(rt, ctx, 0x08C786B4u); G[2] = 0x08CDC358u; G[4] = word(rt, G[2] + 4u); G[5] = word(rt, G[2] + 8u); G[2] = 0x08CDB088u; G[3] = word(rt, G[4] - 0xCu); put(rt, G[17], G[4]); G[3] = G[17] + G[3]; G[4] = G[17] + 0xA8u; put(rt, G[3], G[5]); put(rt, G[17] + 0xA8u, G[2]); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B6543Cu); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_195
} // namespace gt::game

#define HOT195(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_195::name, gt::ReturnKind::kind)
HOT195(0x08B7A2C8u, func_08B7A2C8, Word);
HOT195(0x08B80438u, func_08B80438, Word);
HOT195(0x08B807FCu, func_08B807FC, Word);
HOT195(0x08B82344u, func_08B82344, Word);
HOT195(0x08A66604u, func_08A66604, Word);
HOT195(0x08A6732Cu, func_08A6732C, Word);
HOT195(0x08BC39C8u, func_08BC39C8, Word);
HOT195(0x08BC3B48u, func_08BC3B48, Word);
HOT195(0x08BBD66Cu, func_08BBD66C, Word);
HOT195(0x08BCF8E0u, func_08BCF8E0, Word);
HOT195(0x08BD60C8u, func_08BD60C8, Word);
HOT195(0x089BF1B0u, func_089BF1B0, DoubleWord);
HOT195(0x089BF228u, func_089BF228, DoubleWord);
HOT195(0x089BF2A0u, func_089BF2A0, DoubleWord);
HOT195(0x08C39BB4u, func_08C39BB4, Word);
HOT195(0x08C39D94u, func_08C39D94, Word);
HOT195(0x08AA2330u, func_08AA2330, Word);
HOT195(0x08AA23A8u, func_08AA23A8, Word);
// HOT195(0x08A5DF58u, func_08A5DF58, Word);  // no comparable synthetic case yet
HOT195(0x08A831D0u, func_08A831D0, Word);
// HOT195(0x08A9893Cu, func_08A9893C, Word);  // no comparable synthetic case yet
HOT195(0x08B87970u, func_08B87970, Word);
HOT195(0x08A716A4u, func_08A716A4, Word);
HOT195(0x08A7171Cu, func_08A7171C, Word);
HOT195(0x08A642C8u, func_08A642C8, Word);
HOT195(0x08A64340u, func_08A64340, Word);
// HOT195(0x08A56630u, func_08A56630, Word);  // no comparable synthetic case yet
HOT195(0x08A56784u, func_08A56784, Word);
HOT195(0x08A56504u, func_08A56504, Word);
HOT195(0x08A2F5B0u, func_08A2F5B0, Word);
HOT195(0x08A2F628u, func_08A2F628, Word);
HOT195(0x08921CA0u, func_08921CA0, Word);
HOT195(0x08921DACu, func_08921DAC, Word);
HOT195(0x088753A0u, func_088753A0, Word);
HOT195(0x088758FCu, func_088758FC, Word);
HOT195(0x0885D950u, func_0885D950, Word);
HOT195(0x08865F7Cu, func_08865F7C, Word);
// HOT195(0x0886DF90u, func_0886DF90, Word);  // no comparable synthetic case yet
// HOT195(0x08882928u, func_08882928, Word);  // no comparable synthetic case yet
HOT195(0x08886E04u, func_08886E04, Word);
// HOT195(0x088CFA9Cu, func_088CFA9C, Float);  // no comparable synthetic case yet
HOT195(0x088D75E0u, func_088D75E0, Word);
HOT195(0x088DCF58u, func_088DCF58, Word);
HOT195(0x088E6648u, func_088E6648, Word);
HOT195(0x088E6B0Cu, func_088E6B0C, Word);
// HOT195(0x088E798Cu, func_088E798C, Word);  // no comparable synthetic case yet
HOT195(0x088F1AE8u, func_088F1AE8, Word);
HOT195(0x088F2BE8u, func_088F2BE8, Word);
HOT195(0x088FB8F8u, func_088FB8F8, Word);
HOT195(0x08910B8Cu, func_08910B8C, Word);
HOT195(0x0892BA30u, func_0892BA30, Word);
HOT195(0x08940218u, func_08940218, Word);
HOT195(0x08949128u, func_08949128, Word);
HOT195(0x0895C0C8u, func_0895C0C8, Word);
// HOT195(0x089B0044u, func_089B0044, Word);  // no comparable synthetic case yet
HOT195(0x089B6244u, func_089B6244, Word);
HOT195(0x089B7C80u, func_089B7C80, Word);
HOT195(0x089C1E34u, func_089C1E34, Word);
// HOT195(0x089CFD28u, func_089CFD28, Word);  // no comparable synthetic case yet
// HOT195(0x089DA4E0u, func_089DA4E0, Float);  // no comparable synthetic case yet
HOT195(0x089F61A0u, func_089F61A0, Word);
HOT195(0x08A1ED00u, func_08A1ED00, Word);
// HOT195(0x08A3DBDCu, func_08A3DBDC, Word);  // no comparable synthetic case yet
// HOT195(0x08A41414u, func_08A41414, Word);  // no comparable synthetic case yet
HOT195(0x08A43180u, func_08A43180, Word);
// HOT195(0x08A56F08u, func_08A56F08, Word);  // no comparable synthetic case yet
HOT195(0x08A6B4A0u, func_08A6B4A0, Word);
// HOT195(0x08A78F54u, func_08A78F54, Word);  // no comparable synthetic case yet
HOT195(0x08A79214u, func_08A79214, Word);
HOT195(0x08A7C550u, func_08A7C550, Word);
HOT195(0x08A7CCB8u, func_08A7CCB8, Word);
HOT195(0x08A81EB4u, func_08A81EB4, Word);
HOT195(0x08A853D0u, func_08A853D0, Word);
// HOT195(0x08A8B108u, func_08A8B108, Word);  // no comparable synthetic case yet
// HOT195(0x08A93500u, func_08A93500, Word);  // no comparable synthetic case yet
// HOT195(0x08A9BED4u, func_08A9BED4, Word);  // no comparable synthetic case yet
HOT195(0x08AA2244u, func_08AA2244, Word);
HOT195(0x08AC2964u, func_08AC2964, Word);
HOT195(0x08AC31B4u, func_08AC31B4, Word);
HOT195(0x08AC5014u, func_08AC5014, Word);
// HOT195(0x08AC7F94u, func_08AC7F94, Word);  // no comparable synthetic case yet
HOT195(0x08ACADA8u, func_08ACADA8, Word);
HOT195(0x08ACCCB4u, func_08ACCCB4, Word);
HOT195(0x08ACD55Cu, func_08ACD55C, Word);
HOT195(0x08ACD7F4u, func_08ACD7F4, Word);
HOT195(0x08AD3A14u, func_08AD3A14, Word);
HOT195(0x08ADE52Cu, func_08ADE52C, Word);
HOT195(0x08AEA204u, func_08AEA204, Word);
HOT195(0x08B05370u, func_08B05370, Word);
HOT195(0x08B0A910u, func_08B0A910, Word);
HOT195(0x08B119F8u, func_08B119F8, Word);
// HOT195(0x08B1297Cu, func_08B1297C, Word);  // no comparable synthetic case yet
HOT195(0x08B158BCu, func_08B158BC, Word);
HOT195(0x08B18CECu, func_08B18CEC, Word);
HOT195(0x08B1E048u, func_08B1E048, Word);
HOT195(0x08B1F4F4u, func_08B1F4F4, Word);
// HOT195(0x08B38C78u, func_08B38C78, Word);  // no comparable synthetic case yet
HOT195(0x08B406A0u, func_08B406A0, Word);
HOT195(0x08B4115Cu, func_08B4115C, Word);
HOT195(0x08B4FBBCu, func_08B4FBBC, Word);
HOT195(0x08B61A08u, func_08B61A08, Word);
// HOT195(0x08B628BCu, func_08B628BC, Word);  // no comparable synthetic case yet
HOT195(0x08B783B8u, func_08B783B8, Word);
HOT195(0x08B80874u, func_08B80874, Word);
HOT195(0x08BA6BA4u, func_08BA6BA4, Word);
HOT195(0x08BBD954u, func_08BBD954, Word);
HOT195(0x08BBEF50u, func_08BBEF50, Word);
HOT195(0x08BE6B5Cu, func_08BE6B5C, Word);
HOT195(0x08C0D880u, func_08C0D880, Word);
HOT195(0x08C0D968u, func_08C0D968, Word);
// HOT195(0x08C201ACu, func_08C201AC, Word);  // no comparable synthetic case yet
HOT195(0x08C73E84u, func_08C73E84, Word);
HOT195(0x08C78960u, func_08C78960, Word);
// HOT195(0x08C79ED8u, func_08C79ED8, Word);  // no comparable synthetic case yet
