// New batch main-444 (main session): re-drafts of ten functions whose earlier drafts mismatched the original in the
// synthetic gate (or were skipped twice as too hard). Structured C written from `tools.disasm`; a `jal` / `jalr` delay
// slot runs BEFORE the call, a branch's delay slot before the branch is decided. Callee-saved registers are set where
// the asm sets them (a callee may read them) and the entry values come back at the end; `v0` (and `v1` / `f0` where the
// asm leaves them) end as the asm leaves them on every exit. No names: none has evidence.
//
// What the gate saw for the earlier drafts, and what changed here:
//  0x089DBCE8 s0 differed at the exit: the counted block's header (pointer - 0xC) and the range cursors live in s0 and
//             s1/s2 across the release calls; the body now sets them where the asm does (`release_string` / the range
//             walker keep the header and the cursor in s0 and the markers in s1/s2).
//  0x08B48A74 s0 differed: s0 holds sp + 0x80 / sp + 0xC0 (the two 0x3C-byte blocks) and sp + 0xF0 + 0x10 during the
//             calls, and v0 is v1 at the exit (1 normally, 0 on the two early exits, the `v1 = 0` sits in the branch
//             delay slots); both modelled.
//  0x088D0DC4 s0 differed: s0 = this, s1 = this + 4 * slot (stride 4, up to +0x184), s2 = the object argument, s4 =
//             source + 4, s5 = the holder, s6 = 4, s7 = 0x481907FF, fp = 1; and the two `cvt.s.w` of this's words run in
//             the delay slots, so the products use the values loaded before each call.
//  0x089A54A0 s0 differed: s0 walks the key's count, the difference and then the temporary local; s1/s2/s5/s6 hold the
//             two temporaries, the map, the found record and the insertion's answer.
//  0x08AC9B54 s0 differed: s0 is the record the lookup answers and then the new record; v0 = record + 0x28 on both the
//             early exit and the end, 0 on the two failure exits.
//  0x088B0AA0 s0 differed: s0 is the local string (sp + 4), then its block header, then the last character's index.
//  0x08AE1D6C s0 differed: s0 is the table cursor inside the inner walk; s1 the entry index, s2 the span, s3 the span's
//             end, s4 the start, s5 the end position, s6 the length, s7 the position, fp the count, and s1 / s0 are
//             post-incremented in the delay slots of the reporting call.
//  0x088726B8 the RAM at this + 0x2C differed: the matrix column took `angles` (a2) instead of the position argument
//             (a1, `lwc1 f0, 0($s3)`), and the second 0x08B4E648 call takes the $a1 the previous callee left in it (the
//             original never reloads $a1). Both fixed.
//  0x08ABEF54 v0 differed (0 instead of the vtable 0x08CD63D8): the vtable is stored at this + 0 last, which is the
//             register the asm returns; the sixteen-entry walk keeps s3/s4/s5/s6/s7 and fp on the entry's words.
//  0x08B65728 the decompiled run reached the stdio import the original did not: the index test is signed (`slti
//             a1, 8`), s3 is 8 on the inline path and index + 1 on the allocation path, and the 0x7FFFFFFF path only
//             reports when bit 0 is already shared between this + 0x10 and this + 0x14.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_444 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using GuestResult = gt::GuestResult;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

// A guest call; afterwards v0 / v1 / f0 hold the callee's, as after the original's `jal`, and a1 too (the next
// instruction sees the callee's leftover in a caller-saved register).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// A guest call whose argument registers are set in the context as the original sets them before the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }
u8 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s8 sbyte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
s32 swd(Runtime &rt, u32 address) { return static_cast<s32>(word(rt, address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }

// s0-s7, fp and ra are callee-saved: the body sets them where the original does and the entry values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// f20-f31 are callee-saved too (the originals spill the ones they use to their frame).
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// Copies 0x3C bytes (the original moves four words per round, then three): `from` to `to`.
void copy_block_3C(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// The compiler's string release: header = pointer - 0xC (kept in the callee-saved register `header_register`); unless it
// is the shared empty block 0x08D74FD0, 0x08B60804(pointer - 4, -1) drops a reference and a non-positive answer goes on
// to 0x08B8542C(header, marker).
constexpr u32 kEmptyString = 0x08D74FD0u;
void release_string(Runtime &rt, AllegrexContext &ctx, unsigned header_register, u32 pointer, u32 marker) {
    const u32 header = pointer - 0xCu;
    ctx.gpr[header_register] = header;
    if (header == kEmptyString) return;
    call_keep(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(ctx.gpr[2]) <= 0) call_keep(rt, ctx, 0x08B8542Cu, {header, marker});
}
// The same release with another shared block and another freer (0x08B93554 here): v0 = the shared block when it is.
void release_block_with(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 shared, u32 release, u32 marker) {
    const u32 header = pointer - 0xCu;
    ctx.gpr[16] = header;  // s0
    ctx.gpr[2] = shared;
    if (header == shared) return;
    call_keep(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(ctx.gpr[2]) > 0) return;
    call_keep(rt, ctx, release, {header, marker});
}

// One 0xC-byte element of the ranges 0x089DBCE8 destroys: `release(word, word + 4, marker)` and then 0x08B35254 for the
// element's first word when it is not null; s0 is the element at the call.
void destroy_element(Runtime &rt, AllegrexContext &ctx, u32 element, u32 marker, u32 release) {
    ctx.gpr[16] = element;
    call_keep(rt, ctx, release, {word(rt, element), word(rt, element + 4u), marker});
    const u32 held = word(rt, element);
    ctx.gpr[2] = held;
    if (held != 0u) call_keep(rt, ctx, 0x08B35254u, {held});
}
// The walk the three ranges share: last, last - 0xC, ... down to `first` (the loop test is after the body).
void destroy_elements(Runtime &rt, AllegrexContext &ctx, u32 last, u32 first, u32 marker, u32 release) {
    for (u32 element = last;; element -= 0xCu) {
        destroy_element(rt, ctx, element, marker, release);
        if (element == first) break;
    }
}

// 0x089DBCE8 (a0 = this): the vtable words 0x08CBC738 (at +0) and 0x08CBC970 (at +0x38) are stored, this + 0x13C and
// +0x138 are released (0x08A5B9EC), the counted block at this + 0x134 is freed, then three ranges of two 0xC-byte
// elements — [this + 0x11C, this + 0x134) through 0x08C06684, [this + 0x104, this + 0x11C) and [this + 0xEC, this + 0x104)
// through 0x08BF0BF0 — are destroyed from their last element down; 0x0896BC0C(this) finishes.
void func_089DBCE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[19] = self;  // s3
    put(rt, self, 0x08CBC738u);
    put(rt, self + 0x38u, 0x08CBC970u);
    call_keep(rt, ctx, 0x08A5B9ECu, {self + 0x13Cu});
    call_keep(rt, ctx, 0x08A5B9ECu, {self + 0x138u});
    ctx.gpr[17] = self + 0x11Cu;  // s1, the first range's begin
    release_string(rt, ctx, 16u, word(rt, self + 0x134u), frame.at(3u));
    ctx.gpr[18] = frame.at(2u);   // s2, the first range's marker
    destroy_elements(rt, ctx, self + 0x128u, self + 0x11Cu, frame.at(2u), 0x08C06684u);
    ctx.gpr[18] = self + 0x104u;
    ctx.gpr[17] = frame.at(1u);
    destroy_elements(rt, ctx, self + 0x110u, self + 0x104u, frame.at(1u), 0x08BF0BF0u);
    ctx.gpr[17] = self + 0xECu;
    destroy_elements(rt, ctx, self + 0xF8u, self + 0xECu, frame.at(0u), 0x08BF0BF0u);
    call_keep(rt, ctx, 0x0896BC0Cu, {self});
}

// 0x08B48A74 (a0 = this, a1 = an argument of 0x08B0EC60, a2 = a count, a3 = a limit): with this's word +0 set the answer is
// 1; otherwise 0x08B0EC60(&record, a1, a2, a3) fills 0x3C bytes at sp + 0x80 that are copied to sp, the count becomes
// 0x08B35DA0(word sp+0x10) when a2 is zero (and this's byte +4 becomes 1) or the answer is 0 when the limit is smaller
// than that word; 0x08B100D0(&output, a1, &record-with-both-counts, 1) fills 0x3C bytes at sp + 0xC0 that are copied to
// sp + 0x40, a non-zero first word there answers 0, else 0x08B48A68(this, count) runs and the answer is 1.
void func_08B48A74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x120u);
    u32 &s0 = ctx.gpr[16], &s1 = ctx.gpr[17], &s2 = ctx.gpr[18], &s3 = ctx.gpr[19];
    u32 &s4 = ctx.gpr[20], &s5 = ctx.gpr[21];
    ctx.gpr[3] = 1u;  // v1
    s5 = ctx.gpr[5];
    s4 = ctx.gpr[7];
    s3 = ctx.gpr[6];
    s1 = self;
    if (word(rt, self) == 0u) {
        s0 = frame.at(0x80u);
        call_set(rt, ctx, 0x08B0EC60u, {s0});
        copy_block_3C(rt, frame.at(0u), frame.at(0x80u));
        s0 = frame.at(0xB0u) + 0x10u;
        s2 = word(rt, frame.at(0x10u));
        ctx.gpr[3] = 0u;
        bool proceed = true;
        if (s3 == 0u) {
            s3 = call_set(rt, ctx, 0x08B35DA0u, {s2});
            put_byte(rt, s1 + 4u, 1u);
        } else {
            ctx.gpr[2] = signed_of(s4) < signed_of(s2) ? 1u : 0u;
            if (ctx.gpr[2] != 0u) proceed = false;
        }
        if (proceed) {
            s0 = frame.at(0xC0u);
            put(rt, frame.at(4u), s2);
            put(rt, frame.at(0u), s3);
            call_set(rt, ctx, 0x08B100D0u, {s0, s5, frame.at(0u), 1u});
            copy_block_3C(rt, frame.at(0x40u), frame.at(0xC0u));
            s0 = frame.at(0xF0u) + 0x10u;
            ctx.gpr[2] = word(rt, frame.at(0x40u));
            ctx.gpr[3] = 0u;
            if (ctx.gpr[2] == 0u) {
                call_set(rt, ctx, 0x08B48A68u, {s1, s3});
                ctx.gpr[3] = 1u;
            }
        }
    }
    ctx.gpr[2] = ctx.gpr[3];
}

// 0x088D0DC4 (a0 = this, a2 = a source, a3 = a holder whose byte +0 says whether to look at all, t0 = an object): with the
// byte set, this+0x1C (its bits an integer) times 0x088FB028(object) plus this+0x20 is compared with this+0x18 (an
// integer) times 0x088FB028(object) plus this+0; unless the second is below the first, each of the four slots
// (0x088D6218(source + 4, index) read as an integer converted to float) that is not negative goes 0x088FB0C8(object) ->
// 0x088FB144(object, .., this+4, this+0) and, when that answers positively and the slot's word at this + 0x184 + 4 * index
// is 0x481907FF, 0x088FB17C(object, ..) with this's byte +0x5A set and 0x088D0C80(this, holder), whose answer becomes that
// word. v0 is what the last call left (the holder's byte when it is 0).
void func_088D0DC4(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    SavedFloats floats(ctx);
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    const u32 object = ctx.gpr[8];
    ctx.gpr[21] = holder;  // s5
    ctx.gpr[18] = object;  // s2
    ctx.gpr[17] = source;  // s1
    ctx.gpr[16] = self;    // s0
    ctx.gpr[2] = byte_at(rt, holder);
    if (ctx.gpr[2] == 0u) return;
    const float width = static_cast<float>(std::bit_cast<s32>(float_at(rt, self + 0x1Cu)));
    ctx.fpr[21] = width;
    GuestResult scale = call_guest(rt, ctx, 0x088FB028u, {object}, {});
    ctx.gpr[2] = scale.v0;
    ctx.gpr[3] = scale.v1;
    ctx.fpr[0] = scale.f0;
    const float height = static_cast<float>(std::bit_cast<s32>(float_at(rt, self + 0x18u)));
    const float upper = psp_mul(width, scale.f0) + float_at(rt, self + 0x20u);
    ctx.fpr[21] = upper;
    ctx.fpr[20] = height;
    scale = call_guest(rt, ctx, 0x088FB028u, {object}, {});
    ctx.gpr[2] = scale.v0;
    ctx.gpr[3] = scale.v1;
    ctx.fpr[0] = scale.f0;
    const float lower = psp_mul(height, scale.f0) + float_at(rt, self);
    ctx.fpr[20] = lower;
    if (lower < upper) return;
    ctx.fpr[21] = 0.0f;
    ctx.gpr[20] = source + 4u;    // s4
    ctx.gpr[23] = 0x481907FFu;    // s7
    ctx.gpr[17] = self;           // s1 walks this + 4 * index
    ctx.gpr[30] = 1u;             // fp
    ctx.gpr[22] = 4u;             // s6
    for (u32 index = 0u; index != 4u; ++index) {
        ctx.gpr[19] = index;  // s3
        const u32 raw = call(rt, ctx, 0x088D6218u, {source + 4u, index});
        const float value = static_cast<float>(std::bit_cast<s32>(raw));
        ctx.gpr[19] = index + 1u;
        if (!(value < 0.0f)) {
            GuestResult refined = call_guest(rt, ctx, 0x088FB0C8u, {object}, {value});
            ctx.gpr[2] = refined.v0;
            ctx.gpr[3] = refined.v1;
            ctx.fpr[0] = refined.f0;
            ctx.fpr[20] = refined.f0;
            GuestResult found =
                call_guest(rt, ctx, 0x088FB144u, {object}, {refined.f0, float_at(rt, self + 4u), float_at(rt, self)});
            ctx.gpr[2] = found.v0;
            ctx.gpr[3] = found.v1;
            ctx.fpr[0] = found.f0;
            if (static_cast<s32>(found.v0) > 0) {
                const u32 slot = word(rt, ctx.gpr[17] + 0x184u);  // `lw v0, 0x184(s1)`
                ctx.gpr[2] = slot;
                if (slot == 0x481907FFu) {
                    rt.memory().store8(self + 0x5Au, 1u);
                    GuestResult reach = call_guest(rt, ctx, 0x088FB17Cu, {object},
                                                   {refined.f0, float_at(rt, self + 4u), float_at(rt, self)});
                    ctx.gpr[2] = reach.v0;
                    ctx.gpr[3] = reach.v1;
                    ctx.fpr[0] = reach.f0;
                    refined = call_guest(rt, ctx, 0x088D0C80u, {self, holder}, {reach.f0});
                    ctx.gpr[2] = refined.v0;
                    ctx.gpr[3] = refined.v1;
                    ctx.fpr[0] = refined.f0;
                    put(rt, ctx.gpr[17] + 0x184u, refined.v0);
                }
            }
        }
        ctx.gpr[17] += 4u;
    }
}

// 0x089A54A0 (a0 = this, a1 = a key, a2 = an output): nothing (v0 = 0) when the output's first word is null; with
// this + 0x16C as the map, 0x08BF63A8(map) must answer this + 0x170 (the end), else v0 is its answer. 0x08BF6308(map, key)
// answers the record; when it is the end, or when the key's block (word [key]) compares smaller than the record's block
// (word +0x10) through 0x08B36170 (the difference of their counts at -0xC, the call's non-zero answer replacing it), a
// local pair is built (0x08A5BAB8(&local, 0x08CF6ED8), 0x08B88F44(&other, key), 0x089FE2F0(&third, &local)) and
// 0x08BF76A8(map, record, &other) inserts, then the temporaries are released and the record becomes the insertion's answer.
// The record's word +0x14 is finally assigned the output's word unless that is the same address.
void func_089A54A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 output = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[20] = output;  // s4
    ctx.gpr[19] = key;     // s3
    ctx.gpr[2] = word(rt, output);
    ctx.gpr[16] = self;    // s0
    if (ctx.gpr[2] == 0u) return;
    const u32 map = self + 0x16Cu;
    ctx.gpr[18] = map;     // s2
    call_keep(rt, ctx, 0x08BF63A8u, {map});
    ctx.gpr[16] = self + 0x170u;
    if (ctx.gpr[2] != self + 0x170u) return;
    const u32 found = call(rt, ctx, 0x08BF6308u, {map, key});
    ctx.gpr[22] = found;   // s6
    u32 target = found + 0x14u;
    bool insert = found == self + 0x170u;
    if (!insert) {
        ctx.gpr[21] = found;  // s5
        const u32 key_block = word(rt, key);
        const u32 key_count = word(rt, key_block - 0xCu);
        ctx.gpr[16] = key_count;
        put(rt, frame.at(8u), key_count);
        const u32 record_block = word(rt, found + 0x10u);
        const u32 record_count = word(rt, record_block - 0xCu);
        ctx.gpr[17] = record_count;
        const u32 smaller = record_count < key_count ? record_count : key_count;
        put(rt, frame.at(0xCu), record_count);
        s32 difference = static_cast<s32>(key_count - record_count);
        ctx.gpr[16] = static_cast<u32>(difference);
        const u32 compared = call(rt, ctx, 0x08B36170u, {key_block, word(rt, found + 0x10u), smaller});
        if (compared != 0u) difference = static_cast<s32>(compared);
        ctx.gpr[16] = static_cast<u32>(difference);
        insert = difference < 0;
    }
    if (insert) {
        const u32 local = frame.at(4u);
        const u32 other = frame.at(0x10u);
        const u32 third = frame.at(0x14u);
        ctx.gpr[21] = local;  // s5
        ctx.gpr[17] = other;  // s1
        call_keep(rt, ctx, 0x08A5BAB8u, {local, 0x08CF6ED8u});
        ctx.gpr[16] = third;  // s0
        call_keep(rt, ctx, 0x08B88F44u, {other, key});
        call_keep(rt, ctx, 0x089FE2F0u, {third, local});
        const u32 inserted = call(rt, ctx, 0x08BF76A8u, {map, found, other});
        ctx.gpr[17] = inserted;
        call_keep(rt, ctx, 0x08A5B9ECu, {third});
        release_string(rt, ctx, 16u, word(rt, other), frame.at(0u));
        call_keep(rt, ctx, 0x08A5B9ECu, {local});
        ctx.gpr[21] = inserted;  // s5
        target = inserted + 0x14u;
    }
    if (output != target) call_keep(rt, ctx, 0x08A5BAD8u, {target, word(rt, output)});
}

// 0x08AC9B54 (a0 = this, a1 = a pointer to a 64-bit key whose low word is read and whose high word is its sign, `sra 31`):
// 0x08AC99A4(key) answers a record whose +0x28 is the answer when found; otherwise 0x08AC99F4(key) answers a new one,
// 0x08B62344(0x14) a block that 0x08AD5590 sets up and 0x08AD5524(block, a1) fills: failing, the block is released through
// its virtual +4 and 0x08AC9240(record) runs, v0 = 0; succeeding, 0x08AD542C(block), 0x08ADC988(block[+0x10], &local)
// answers an entry that goes to 0x08AD36AC(record, entry), the block is appended to the record's list at +0x30 (0x08C3D12C
// when it is full), 0x08AC963C(record, block[+0x10], &local, entry, 0, 0) runs and the record gets this at +0x28 and itself
// at +0x2C. v0 = record + 0x28, or 0.
void func_08AC9B54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x830u);
    ctx.gpr[19] = self;      // s3
    ctx.gpr[17] = argument;  // s1
    const u32 low = word(rt, argument);
    const u32 sign = static_cast<u32>(static_cast<s32>(low) >> 31);
    const u32 existing = call(rt, ctx, 0x08AC99A4u, {low, sign});
    ctx.gpr[16] = existing;  // s0
    ctx.gpr[2] = existing + 0x28u;
    if (existing != 0u) return;
    const u32 key = word(rt, argument);
    const u32 record = call(rt, ctx, 0x08AC99F4u, {key, static_cast<u32>(static_cast<s32>(key) >> 31)});
    ctx.gpr[16] = record;
    const u32 block = call(rt, ctx, 0x08B62344u, {0x14u});
    ctx.gpr[18] = block;  // s2
    call_keep(rt, ctx, 0x08AD5590u, {block});
    if (call(rt, ctx, 0x08AD5524u, {block, argument}) == 0u) {
        if (block != 0u) {
            ctx.gpr[3] = word(rt, block);
            call_indirect(rt, ctx, word(rt, word(rt, block) + 4u), {block});
        }
        call_keep(rt, ctx, 0x08AC9240u, {record});
        ctx.gpr[2] = 0u;
        return;
    }
    call_keep(rt, ctx, 0x08AD542Cu, {block});
    const u32 payload = word(rt, block + 0x10u);
    ctx.gpr[20] = payload;       // s4
    ctx.gpr[21] = frame.at(4u);  // s5
    const u32 entry = call(rt, ctx, 0x08ADC988u, {payload, frame.at(4u)});
    ctx.gpr[17] = entry;         // s1
    call_keep(rt, ctx, 0x08AD36ACu, {record, entry});
    put(rt, frame.at(0u), block);
    const u32 list = record + 0x30u;
    const u32 end = word(rt, list + 4u);
    if (end == word(rt, list + 8u)) {
        call_keep(rt, ctx, 0x08C3D12Cu, {list, end, frame.at(0u)});
    } else if (end == 0u) {
        put(rt, list + 4u, 4u);  // `beql $a1, $zero` runs `$a1 += 4` and skips the store
    } else {
        put(rt, end, block);
        put(rt, list + 4u, word(rt, list + 4u) + 4u);
    }
    call_keep(rt, ctx, 0x08AC963Cu, {record, payload, frame.at(4u), entry, 0u, 0u});
    if (record == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = record + 0x28u;
    put(rt, record + 0x28u, self);
    put(rt, record + 0x2Cu, record);
}

// 0x088B0AA0 (a0 = a string object, a1 = a source that may be null): the object's word 0 becomes the shared empty string
// 0x08D752A4 (and nothing else runs when the source is null); otherwise 0x088B04F4(&local, source) and 0x08B957D8(object,
// &local) build the string and the local's block is released (0x08B93554). Then, refreshing the object's word after every
// 0x08BAFF30(object) call (the word -4's sign says one is needed), a leading '/' skips the '~' check that would else run
// 0x08BAFD74(object, 0, 0x08CA0A24, 10); while the last character (0x08B99E48(object, length - 1, 0) shortens the string) is
// '/' or ' ' the object is trimmed, and any other character answers the object itself.
void func_088B0AA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = self;         // s1
    ctx.gpr[18] = 0x08D75298u;  // s2, the shared empty block
    put(rt, self, 0x08D752A4u);
    if (source == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    ctx.gpr[16] = frame.at(4u);  // s0, the local string
    call_set(rt, ctx, 0x088B04F4u, {frame.at(4u)});
    call_set(rt, ctx, 0x08B957D8u, {self, frame.at(4u)});
    release_block_with(rt, ctx, word(rt, frame.at(4u)), 0x08D75298u, 0x08B93554u, frame.at(0u));
    u32 text = word(rt, self);
    if (static_cast<s32>(word(rt, text - 4u)) >= 0) {
        call_keep(rt, ctx, 0x08BAFF30u, {self});
        text = word(rt, self);
    }
    if (sbyte_at(rt, text) != '/') {
        if (static_cast<s32>(word(rt, text - 4u)) >= 0) {
            call_keep(rt, ctx, 0x08BAFF30u, {self});
            text = word(rt, self);
        }
        if (sbyte_at(rt, text) != '~') {
            call_keep(rt, ctx, 0x08BAFD74u, {self, 0u, 0x08CA0A24u, 0xAu});
            text = word(rt, self);
        }
    }
    u32 last = word(rt, text - 0xCu) - 1u;  // s0
    ctx.gpr[16] = last;
    if (static_cast<s32>(word(rt, text - 4u)) >= 0) {
        call_keep(rt, ctx, 0x08BAFF30u, {self});
        text = word(rt, self);
    }
    for (;;) {
        const s8 character = sbyte_at(rt, text + last);
        if (character != '/' && character != ' ') {
            ctx.gpr[2] = self;
            return;
        }
        call_keep(rt, ctx, 0x08B99E48u, {self, word(rt, text - 0xCu) - 1u, 0u});
        text = word(rt, self);
        last = word(rt, text - 0xCu) - 1u;
        ctx.gpr[16] = last;
        if (static_cast<s32>(word(rt, text - 4u)) >= 0) {
            call_keep(rt, ctx, 0x08BAFF30u, {self});
            text = word(rt, self);
        }
    }
}

// 0x08AE1D6C (a0 = an argument the callback gets, a1 = a limit kept aside, a2 = an end position, a3 = a table, t0 = a
// count, t1 = a start position, t2 = a length, t3 = a flags pointer that may be null): when a1 | a2 is zero both become -1;
// while the position is below the length (signed; the loop is skipped when the length is not positive), the span is the
// rest (capped, `min`, by a2 - start when a2 is not negative), every table entry (0xC bytes apart, its word +4) at or after
// the start and before start + span is reported through 0x08AE0CD8(a0, index) while the table, the span and the count are
// all positive; the start then becomes start + span, except that when a2 is not negative and start + span >= a2 it becomes
// the a1 limit and the flags word (when there is one) gets bit 8 set. v0 = the final start.
void func_08AE1D6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 callback_argument = ctx.gpr[4];
    u32 limit = ctx.gpr[5];
    u32 end = ctx.gpr[6];
    const u32 table = ctx.gpr[7];
    const s32 count = static_cast<s32>(ctx.gpr[8]);
    u32 start = ctx.gpr[9];
    const s32 length = static_cast<s32>(ctx.gpr[10]);
    const u32 flags = ctx.gpr[11];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    ctx.gpr[30] = static_cast<u32>(count);   // fp
    ctx.gpr[22] = static_cast<u32>(length);  // s6
    ctx.gpr[21] = end;                       // s5
    ctx.gpr[20] = start;                     // s4
    if ((limit | end) == 0u) {
        limit = 0xFFFFFFFFu;
        end = 0xFFFFFFFFu;
        ctx.gpr[21] = end;
    }
    ctx.gpr[23] = 0u;  // s7, the position
    if (length > 0) {
        s32 position = 0;
        const bool end_is_set = static_cast<s32>(end) >= 0;
        const bool has_table = table != 0u;
        const bool has_count = count > 0;
        do {
            s32 span = length - position;
            if (end_is_set) {
                const s32 room = static_cast<s32>(end - start);
                if (room < span) span = room;
            }
            ctx.gpr[18] = static_cast<u32>(span);  // s2
            const u32 span_end = start + static_cast<u32>(span);
            ctx.gpr[19] = span_end;                // s3
            if (has_table && span > 0 && has_count) {
                for (s32 index = 0; index < count; ++index) {
                    const s32 value = swd(rt, table + 4u + static_cast<u32>(index) * 0xCu);
                    if (value >= static_cast<s32>(start) && value < static_cast<s32>(span_end)) {
                        ctx.gpr[17] = static_cast<u32>(index) + 1u;  // s1, the delay slot of the call
                        ctx.gpr[16] = table + 4u + (static_cast<u32>(index) + 1u) * 0xCu;
                        call_keep(rt, ctx, 0x08AE0CD8u, {callback_argument, static_cast<u32>(index)});
                    }
                }
            }
            start = span_end;
            if (end_is_set && static_cast<s32>(span_end) >= static_cast<s32>(end)) {
                start = limit;
                if (flags != 0u) put(rt, flags, word(rt, flags) | 0x100u);
            }
            ctx.gpr[20] = start;
            position += span;
            ctx.gpr[23] = static_cast<u32>(position);
        } while (position < length);
    }
    ctx.gpr[2] = start;
}

// 0x088726B8 (a0 = this, a1 = the position (three floats, read into the second matrix's last column), a2 = the three
// angles, f12 = an angle that is negated first): a 4x4 matrix at sp (a translation of the negated angle at +8, ones on its
// diagonal) is built with 0x08B4E648(matrix, a1) and a second at sp + 0x60 (ones on its diagonal, the position in its last
// column) with 0x08B4E9D4(matrix, &second); the three rotations 0x08B4F3B0(matrix, a2 + 4), 0x08B4F2E4(matrix, a2),
// 0x08B4F47C(matrix, a2 + 8) and 0x08B4A774(&first, matrix, &first) compose them, then the same rotations and
// 0x08B4A774(&second, matrix, &second) do it again; 0x08AF43B4(this + 0xC, a1), 0x08AF43D0(this + 0xC, &first) and
// 0x08AF43EC(this + 0xC, &second) finish.
void func_088726B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 angles = ctx.gpr[6];
    const float value = -ctx.fpr[12];
    SavedRegisters saved(ctx);
    SavedFloats floats(ctx);
    GuestFrame frame(ctx, 0xD0u);
    ctx.fpr[20] = 1.0f;
    ctx.gpr[18] = self + 0xCu;      // s2
    ctx.gpr[19] = position;         // s3
    ctx.gpr[17] = angles;           // s1
    ctx.gpr[16] = frame.at(0x20u);  // s0, the matrix
    ctx.gpr[20] = frame.at(0x10u);  // s4, the composed matrix
    put_float(rt, frame.at(8u), value);
    put_float(rt, frame.at(0xCu), 1.0f);
    put_float(rt, frame.at(0x14u), 1.0f);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    call_set(rt, ctx, 0x08B4E648u, {frame.at(0x20u), position});
    put_float(rt, frame.at(0x90u), float_at(rt, position));
    put_float(rt, frame.at(0x94u), float_at(rt, position + 4u));
    put_float(rt, frame.at(0x98u), float_at(rt, position + 8u));
    put_float(rt, frame.at(0x9Cu), 1.0f);
    put_float(rt, frame.at(0x60u), 1.0f);
    put_float(rt, frame.at(0x74u), 1.0f);
    put_float(rt, frame.at(0x88u), 1.0f);
    put(rt, frame.at(0x70u), 0u);
    put(rt, frame.at(0x80u), 0u);
    put(rt, frame.at(0x64u), 0u);
    put(rt, frame.at(0x84u), 0u);
    put(rt, frame.at(0x68u), 0u);
    put(rt, frame.at(0x78u), 0u);
    put(rt, frame.at(0x6Cu), 0u);
    put(rt, frame.at(0x7Cu), 0u);
    put(rt, frame.at(0x8Cu), 0u);
    call_set(rt, ctx, 0x08B4E9D4u, {frame.at(0x20u), frame.at(0x60u)});
    ctx.fpr[12] = float_at(rt, angles + 4u);
    call_set(rt, ctx, 0x08B4F3B0u, {frame.at(0x20u)});
    ctx.fpr[12] = float_at(rt, angles);
    call_set(rt, ctx, 0x08B4F2E4u, {frame.at(0x20u)});
    ctx.fpr[12] = float_at(rt, angles + 8u);
    call_set(rt, ctx, 0x08B4F47Cu, {frame.at(0x20u)});
    // The second 0x08B4E648 takes the $a1 the previous callee left in it: the original never reloads $a1.
    const GuestResult composed =
        call_keep(rt, ctx, 0x08B4A774u, {frame.at(0u), frame.at(0x20u), frame.at(0u)});
    call_set(rt, ctx, 0x08B4E648u, {frame.at(0x20u), composed.a1});
    ctx.fpr[12] = float_at(rt, angles + 4u);
    call_set(rt, ctx, 0x08B4F3B0u, {frame.at(0x20u)});
    ctx.fpr[12] = float_at(rt, angles);
    call_set(rt, ctx, 0x08B4F2E4u, {frame.at(0x20u)});
    ctx.fpr[12] = float_at(rt, angles + 8u);
    call_set(rt, ctx, 0x08B4F47Cu, {frame.at(0x20u)});
    call_set(rt, ctx, 0x08B4A774u, {frame.at(0x10u), frame.at(0x20u), frame.at(0x10u)});
    call_set(rt, ctx, 0x08AF43B4u, {self + 0xCu, position});
    call_set(rt, ctx, 0x08AF43D0u, {self + 0xCu, frame.at(0u)});
    call_set(rt, ctx, 0x08AF43ECu, {self + 0xCu, frame.at(0x10u)});
}

// 0x08ABEF54 (a0 = this): the vtable word 0x08CD6390 is stored at +0, 0x08ABF6C0(this + 0x144) and 0x08B28DC4(this + 0x11C)
// run, then sixteen 0x10-byte entries are walked downwards from +0x110 / +0x114 / +0x118: the word at +0x110 - 0x10 * i is
// cleared whatever happens (it sits in the delay slot of the entry's test), and when the +0x118 word is set and the +0x114
// array pointer is not null, the array of 0x20-byte elements (their count in the word before it) is destroyed from the last
// element down through the first virtual of each (v0 = the vtable, v1 = the slot; the loop stops when the element reaches
// the array start), its storage (the last element - 4) is freed (0x08B61FC0), the +0x118 block too when set, and both words
// are cleared. The vtable word 0x08CD63D8 is stored last and stays in v0.
void func_08ABEF54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(4u), self);
    put(rt, self, 0x08CD6390u);
    ctx.gpr[2] = self;                // v0 = the reloaded `this` (the asm's `lw v0, 4(sp)`)
    ctx.gpr[17] = self + 0x11Cu;      // s1, in the delay slot of the first call
    call_keep(rt, ctx, 0x08ABF6C0u, {self + 0x144u});
    ctx.gpr[4] = ctx.gpr[17];         // a0 = this + 0x11C
    const u32 begin = word(rt, frame.at(4u)) + 0x1Cu;  // s0, in the delay slot of the second call
    ctx.gpr[16] = begin;
    call_keep(rt, ctx, 0x08B28DC4u, {ctx.gpr[17]});
    if (begin != 0u && begin != ctx.gpr[17]) {
        u32 remaining = 0x10u;
        u32 cleared_at = self + 0x110u;  // s3
        u32 array_at = self + 0x114u;    // s5 / s7 / s2
        u32 flag_at = self + 0x118u;     // s4 / fp / s6
        do {
            const u32 slot = word(rt, flag_at);
            put(rt, cleared_at, 0u);
            if (slot != 0u) {
                const u32 array = word(rt, array_at);
                if (array != 0u) {
                    const u32 end = array + (word(rt, array - 4u) << 5);
                    u32 last = end;  // s0: the element being destroyed, or the end when the range is empty
                    if (array != end) {
                        for (u32 element = end - 0x20u;; element -= 0x20u) {
                            const u32 virtual_table = word(rt, element);
                            ctx.gpr[2] = virtual_table;            // v0 = the vtable
                            ctx.gpr[3] = word(rt, virtual_table);  // v1 = the slot
                            const GuestResult result = call_guest(rt, ctx, ctx.gpr[3], {element}, {});
                            ctx.gpr[2] = result.v0;
                            ctx.gpr[3] = result.v1;
                            ctx.fpr[0] = result.f0;
                            last = element;
                            if (word(rt, array_at) == element) break;
                        }
                    }
                    call_keep(rt, ctx, 0x08B61FC0u, {last - 4u});
                    const u32 block = word(rt, flag_at);
                    if (block != 0u) call_keep(rt, ctx, 0x08B61FC0u, {block});
                    put(rt, array_at, 0u);
                    put(rt, flag_at, 0u);
                }
            }
            remaining -= 1u;
            cleared_at -= 0x10u;
            array_at -= 0x10u;
            flag_at -= 0x10u;
        } while (remaining != 0u);
    }
    put(rt, self, 0x08CD63D8u);
    ctx.gpr[2] = 0x08CD63D8u;
}

// 0x08B65728 (a0 = an object {+0x10 / +0x14 flag words, +0x1C / +0x20 slots, +0x24 inline table of 8 entries, +0x64
// capacity, +0x68 table pointer}, a1 = a wanted index, a2 = a flag kept as a byte): an index below 8 (signed `slti`) uses the
// inline table (capacity 8). 0x7FFFFFFF marks the special slot: bit 0 is set in the word at +0x14 and, when the word at
// +0x10 shares it, 0x08B5AA30(0x08CB5BA8) reports (the original does not return from there); otherwise the slot at +0x20
// (flag set) or +0x1C is cleared and v0 = object + 0x1C. Any other index allocates (index + 1) 8-byte entries with
// 0x08B6461C, zeroes them (unless the index is -1), copies the old table's capacity entries over, frees an old table that is
// not the inline one with 0x08B61FC0 and stores capacity / table. v0 = the table + index * 8.

} // namespace
} // namespace new_batch_main_444
} // namespace gt::game

#define NEW444(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_444::name, gt::ReturnKind::kind)
NEW444(0x088726B8u, func_088726B8, Word);
NEW444(0x088B0AA0u, func_088B0AA0, Word);
NEW444(0x088D0DC4u, func_088D0DC4, Word);
NEW444(0x089A54A0u, func_089A54A0, Word);
NEW444(0x089DBCE8u, func_089DBCE8, Word);
NEW444(0x08ABEF54u, func_08ABEF54, Word);
NEW444(0x08AC9B54u, func_08AC9B54, Word);
NEW444(0x08AE1D6Cu, func_08AE1D6C, Word);
NEW444(0x08B48A74u, func_08B48A74, Word);
