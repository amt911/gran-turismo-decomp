// New batch main-119: 18 functions of 150-170 instructions, drafted by hand from `tools/disasm` (UNVERIFIED: no gate has run).
// Every step is the original's, in the original's order: a delay slot runs before its branch / call (a branch-likely delay slot
// only when the branch is taken), `lui [HI]` immediates are the relocated high half of the printed `[LO]` address, and v0 ends as
// the asm leaves it on every exit path. Callee-saved registers are kept in locals (the original restores them before it returns),
// the dead stack is not reproduced, the frames callees read or write are (`GuestFrame`, offsets as in the original).
// The PSP's ll/sc counts are plain adds here (a single-threaded run). No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_119_s2 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

// A guest call with the argument registers written to ctx exactly as the original writes them before its `jal`
// (a0-a3, t0-t3 in order); a register the call does not name keeps what an earlier call left there. Afterwards v0
// holds the result, as after the original's `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same for a callee whose f0 / v1 the original reads afterwards.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 19u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u8 byte_at(Runtime &rt, u32 address) { return static_cast<u8>(rt.memory().load8(address)); }
s8 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
u16 half_at(Runtime &rt, u32 address) { return static_cast<u16>(rt.memory().load16(address)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }
// `trunc.w.s`: round toward zero; NaN and out-of-range values saturate like the FPU's invalid result.
s32 truncate_word(float value) {
    if (value != value || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483904.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

// The `v1 = vtable; v0 = vtable[slot]; jalr v0` pair: a virtual call with `object` as a0 and the arguments after it.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 vtable = word(rt, object);
    const u32 function = word(rt, vtable + slot);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = function;
    return call_set(rt, ctx, function, {object});
}
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, u32 second) {
    const u32 vtable = word(rt, object);
    const u32 function = word(rt, vtable + slot);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = function;
    return call_set(rt, ctx, function, {object, second});
}
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, u32 second, u32 third) {
    const u32 vtable = word(rt, object);
    const u32 function = word(rt, vtable + slot);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = function;
    return call_set(rt, ctx, function, {object, second, third});
}

// A counted string's release: the data pointer is `data`, its header 0xC bytes below; unless that is the shared empty holder
// `holder`, the count at data - 4 decides whether `free_function(header, sink)` runs. With `v0_is_holder` v0 holds `holder` (the lui/addiu pair
// the asm loads right before the test) when the test ends it.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 holder, u32 sink, u32 free_function, bool v0_is_holder = false) {
    const u32 header = data - 0xCu;
    if (v0_is_holder) ctx.gpr[2] = holder;
    if (header == holder) return;
    const u32 references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) > 0) return;
    call_set(rt, ctx, free_function, {header, sink});
}
constexpr u32 kEmptyString = 0x08D74FD0u;

// The counted pointers' control block (`c`): the strong count at +4 (the PSP's ll/sc pair, a plain add here; v0 = 1 and v1 = the
// counter's address after it, a0 = the old count) and the weak count at +8; the last strong reference runs the virtual +8 and the last
// weak one the virtual +0xC.
void counted_add(Runtime &rt, AllegrexContext &ctx, u32 control) {
    put(rt, control + 4u, word(rt, control + 4u) + 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = control + 4u;
}
void counted_release(Runtime &rt, AllegrexContext &ctx, u32 control) {
    u32 old = word(rt, control + 4u);
    put(rt, control + 4u, old - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = control + 4u;
    ctx.gpr[4] = old;
    if (old != 1u) return;
    virtual_call(rt, ctx, control, 8u);
    old = word(rt, control + 8u);
    put(rt, control + 8u, old - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = control + 8u;
    ctx.gpr[4] = old;
    if (old != 1u) return;
    virtual_call(rt, ctx, control, 0xCu);
}
// `slot` takes over the counted pointer `incoming` (already read): the new one is counted, the old one released.
void counted_assign(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 incoming) {
    if (incoming != 0u) counted_add(rt, ctx, incoming);
    const u32 old = word(rt, slot);
    if (old != 0u) counted_release(rt, ctx, old);
    put(rt, slot, incoming);
}

// 0x0886CBE8 (a0 = target, a1 = out, a2 = text): null text gives 0. Otherwise the text is split at the first ':' (s3, or its
// length when none) and the first '.' (s0): with no '.' before the end, the piece [0, colon) goes to 0x0886B9A4(target, piece, 0);
// with one, the two pieces around it go to 0x0886B9A4(target, before, after). The object that answers gets its virtual +0x28
// called with (object, out, text + colon + 1, or 0 when there was no ':'); v0 = that answer (0 when no object).

// 0x0883FB1C (a0 = out, a1 = mode, a2 = pair of objects): nothing for mode < 2. Otherwise the count is the first object's virtual
// +0x7C; the second object's virtual +0xC fills a list at sp+4 (then 0x08A98A70(sp+8)). For each index below the count the first
// object's virtual +0x84 builds a value at sp+0xC, 0x0883B7F8 and 0x08B85EB8 make a string at sp+0x10 and 0x08B36170 compares it
// with the list's: when it answers 0 and the lengths agree, the entry of the object at sp+8 is assigned (0x08B8A03C) or appended
// (0x08A76ABC). Then the object at a0 is assigned from sp+8 (0x08A5BAD8) and the list released.
void func_0883FB1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const s32 mode = static_cast<s32>(ctx.gpr[5]);
    const u32 pair = ctx.gpr[6];  // s5
    GuestFrame frame(ctx, 0x60u);
    if (mode < 2) return;
    put(rt, frame.at(0x20u), out);
    u32 object = word(rt, pair);  // s0
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
    const u32 count = virtual_call(rt, ctx, object, 0x7Cu);  // s6
    object = word(rt, pair + 4u);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
    {
        const u32 vtable = word(rt, object);
        const u32 function = word(rt, vtable + 0xCu);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = function;
        call_set(rt, ctx, function, {frame.at(4u), object});
    }
    const u32 slot_8 = frame.at(8u);     // s7
    const u32 scratch = frame.at(0xCu);  // s4
    call_set(rt, ctx, 0x08A98A70u, {slot_8});
    if (count != 0u) {
        u32 index = 0u;  // s3
        do {
            object = word(rt, pair);
            if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
            {
                const u32 vtable = word(rt, object);
                const u32 function = word(rt, vtable + 0x84u);
                ctx.gpr[3] = vtable;
                ctx.gpr[2] = function;
                call_set(rt, ctx, function, {scratch, object, index});
            }
            const u32 key = call_set(rt, ctx, 0x0883B7F8u, {1u, scratch});
            call_set(rt, ctx, 0x08B85EB8u, {frame.at(0x10u), key, frame.at(2u)});
            const u32 listed = word(rt, frame.at(4u));  // a0
            u32 candidate = word(rt, frame.at(0x10u));  // s2
            u32 listed_length = word(rt, listed - 0xCu);       // s1
            put(rt, frame.at(0x14u), listed_length);
            u32 candidate_length = word(rt, candidate - 0xCu);  // s0
            const u32 shorter = (candidate_length < listed_length) ? frame.at(0x18u) : frame.at(0x14u);  // a3 (movz)
            put(rt, frame.at(0x18u), candidate_length);
            const u32 answer = call_set(rt, ctx, 0x08B36170u, {listed, candidate, word(rt, shorter), shorter});
            if (answer == 0u) {
                const u32 previous_length = listed_length;
                listed_length = word(rt, slot_8);  // s1 (the delay slot loads it on both paths)
                if (previous_length == candidate_length) {
                    if (listed_length == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9C42Cu});
                    const u32 entry = listed_length + 0x14u;  // s0
                    u32 end = word(rt, entry + 4u);
                    const u32 limit = word(rt, entry + 8u);
                    if (end == limit) {
                        call_set(rt, ctx, 0x08B8A03Cu, {entry, word(rt, listed_length + 0x18u), scratch});
                    } else {
                        if (end != 0u) {
                            call_set(rt, ctx, 0x08A76ABCu, {end, scratch});
                            end = word(rt, entry + 4u);
                        }
                        put(rt, entry + 4u, end + 4u);
                    }
                    candidate = word(rt, frame.at(0x10u));
                }
            }
            const u32 header = candidate - 0xCu;  // s0
            if (header != kEmptyString) {
                const u32 references = call_set(rt, ctx, 0x08B60804u, {candidate - 4u, 0xFFFFFFFFu});
                if (static_cast<s32>(references) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(1u)});
            }
            ++index;
            call_set(rt, ctx, 0x08A5B9ECu, {scratch});
        } while (count != index);
    }
    const u32 saved_out = word(rt, frame.at(0x20u));
    if (saved_out != slot_8) call_set(rt, ctx, 0x08A5BAD8u, {saved_out, word(rt, slot_8)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot_8});
    release_string(rt, ctx, word(rt, frame.at(4u)), kEmptyString, frame.at(0u), 0x08B8542Cu);
}

// 0x089112C8 (a0 = phase, a1 = key): static-initialiser shape. Phase 1 with key 0xFFFF initialises the tables at 0x08CF1B10..:
// two 0x08B84C84 copies (0x300 and 0x80 bytes), the unit vectors at 0x08CF1BA8.., four 0x08911214 and four 0x08911244 calls, and
// 16 groups of 3 blocks of 8 records (0x4C bytes, the record's word +0x40 pointing at itself) cleared from 0x08CEA190 (v0 = 0x08CF1B10).
// Phase 0 with key 0xFFFF runs 0x08B84D4C(0x08CF1C08) and tail-calls it with 0x08CF1C1C. Anything else: v0 = 0xFFFF.

// 0x088C2E20 (a0 = object): by the byte +0x10 of the object at +0x24: 3 asks the member at +0x1C (virtual +0x18 with 4) and, when it
// agrees and 0x088C50B8 reports at least 6, compares a float from the member (virtual +0x44 / +0x40, +0x14) against the floats of
// 0x088DF13C and reports through 0x088BF978(6 or 7, 0, object); 4 ends at once; otherwise the owner's byte +3 / +0xE / +0x69E and the
// flags decide between nothing and 0x088BF94C(member virtual +0x24(3), object).

// 0x08A31244 (a0 = out, a1 = flag, a2 = holder): with flag > 0 the object at word(a2) answers its virtual +0x30 (s0, else 0).
// 0x08B31C14(0x08D69170, sp+0x2C, 6) over six zeroed bytes: when it answers, a non-zero s0 turns the six bytes into a 48-bit value
// (shifted left by 8) and 0x08A5DEE8 builds a string that is assigned to out (0x08A5BAD8) and released (0x08A5B9EC); a zero s0 formats
// the bytes with 0x08B3767C(.., 0x12, 0x08CAC968, six byte arguments) after a 0x08B36018 clear, makes a string (0x08B85EB8, 0x08A6D2D4)
// and assigns / releases it. When it does not answer: with s0 a 0x08A5DEE8(.., a1, 0, 0) string, else the text 0x08C8E67C. All
// the strings are released at the end (v0 = the last call, or 0x08D74FD0).

// 0x088D4988 (a0 = holder of the destination record, a1 = holder of the source record): copies the fields of the source record
// (halfwords at +4 +6 +8 +0xA +0xC +0xE and four at +0x40, +0x66 and +0x7A; words at +0x10 +0x14; bytes at +0x24 +0x25 +0x48 +0x4A
// +0x4B +0x4E +0x50 +0x55 +0x4D, four at +0x58 and +0x61, and +0x60 +0x6E +0x6F +0x70 +0x72 +0x73 +0x74 +0x71 +0x76 +0x77) to the
// destination in that order, reloading both pointers for every field. v0 = the source record + 6.

// 0x088BB178 (a0 = out, a1 = table, a2 = pick, a3 = clock, t0 = flags, t1 = index): the entries at table + index (bytes +0 and +4,
// 0 meaning 100) are shifted by the clock's word +0xC (x = clock % 3 * 7, and x % 2 / 7x % 5 terms unless flags bytes +0xF / +0xE
// say otherwise), then out gets: float +0x14 = (5 * pick[3]) * 0.01 * ((3 * ((x + 1) % 3) + 0x61) * 0.01), byte +0x97 = table[9]
// with the two entries scaled by 0x089468C0((table[9] - 1) / 100) when set, floats +4 / +0xC / +0x10 and bytes +0x96 / +0x98 / +0x99.
// v0 = table byte +0xA.

// 0x0888C2B8 (a0 = object, a1 = a request): each of the n = 0x08893D14(word(a0+0x10)) entries (0x08893D38(.., i)) gives a three-float
// vector at sp that, with 0x08893B80 / 0x088DAF90, is offered to 0x088E0984(word(a0+4), id, sp, entry + 0x10, 0, 0) when the id is
// not negative. Then the mode word +0x1C picks 0x088928F4 (2) or 0x08892084 (1) on word +0x14; 0x088D4DB8(a1) true sets byte 1 at
// word(word(a0+4)+0x618) and runs 0x088D5A04 / 0x088D5AB8 (+4, 0 / 1). The count 0x088D9F80(word(a0+4)) drives the entries at
// word(a0+0x34) (+0x1C34 = 1, halfwords +0x1C32 and +0x1558.. from 0x088DA160 / 0x088DA1C8) and a second loop that picks a kind
// (0x088D6358, 0x088D62FC, 0x088DB2C8, 12 when 0x088D4DB8) for 0x088D31B0 / 0x088D3020 on the table at word(a0+4)+0x620.
// Ends with 0x089178D0(word(a0+8)) and 0x088936A4(word(a0+0x18), sp+0x10) with 4 stored at sp+0x10.

// 0x08A38D28 (a0 = object, f12 = the limit): a rate tracker. The upper bound at +0x14 and the limit give the larger value, the
// floor at +0x18 the smaller of it and that (stored at +0x20, and at +0x2C when that is higher). When it equals the bound or the
// float at +0x30 is zero the clock words (0x08B2E05C: +0x38 / +0x3C and +0x48 / +0x4C) are restarted, +0x40 = -1 and the 32
// samples at +0x50 and the index at +0xD0 are cleared (v0 = object + 0x80). Otherwise 0x08B6F518 gives the elapsed milliseconds: at
// 251 and more a sample ((value - float +0x30) * 1000 / elapsed) goes at +0x50 + 4 * index (the index wraps at 32) and the clock
// restarts; when over 900000 ticks passed since +0x48 the positive samples are averaged and, with 5 or more of them,
// (floor - value at +0x20) / average goes to +0x40 when that is within it.

// 0x088638A8 (a0 = holder): a0 = word(a0), then a tail call of 0x08863630. (The disassembly runs on into the function at 0x088638B0,
// which is its own entry: only this thunk is the function.)

// 0x08863348 (a0 = object, a1, a2): 0x089624FC(object + 0x44BC) answering non-zero ends it (v0 = that answer). Otherwise
// 0x08963418(sp+8, sp) with (a1, a2) at sp / sp+4 fills two (value, counted pointer) pairs at sp+8 and sp+0x10: the first pair's
// value goes to +0x44BC and its counted pointer replaces the one at +0x44C0 (when different); the second pair's value goes to
// +0x44C4 and its counted pointer replaces the one at +0x44C8. The pair's own references are then released.

// 0x08924B30 (a0 = this, a2, a3 = two words): constructor. 0x08925FE4(this); the vtable 0x08CC5FC0 at +0; the sub-objects at
// +0x10 +0x3C +0x68 +0x94 +0xC0 +0xEC (0x089263EC, then vtable 0x08CC61C0), +0x118 / +0x174 (0x08CC6198) and +0x144 / +0x1A0
// (0x08CC6150); three records at +0x1E0 and three at +0x264 (stride 0x2C, 0x08926398); a2 at +8 and a3 at +0xC;
// 0x08926488(member, 0x08CDDC60, 1) on +0x10 +0x3C +0xC0 +0xEC and 0x08926514 on +0x118 / +0x174 with 0x08CDDC18 when a3 is 2, else
// 0x08CDDC30; each pair of records gets its virtual +8 (0x08CDDC00 / 0x08CDDBE8, 1); +0x1D0 .. +0x1DC are cleared. v0 = this + 0x1D0.

// 0x088414AC (a0 = out, a1 = count flag, a2 = holder of an object): nothing (v0 untouched) unless a1 > 0. The object's virtual +0xC
// fills a string at sp+0x10; 0x08931090 gives n entries; 0x08A98C1C(sp+0x14, n) readies a list at sp+0x14. For every entry i whose
// 0x0893119C(i, name, 0x40) is not negative the name's key (0x08930170 -> 0x08A5DEE8 -> 0x0883B7F8) is looked up with 0x08B35FD8 on the
// string: when it is not found, a string built from the name (0x08B85EB8, 0x08A6D2D4) is assigned over the list element
// word(list_object + 0x14) + 4 * used (0x08A5BAD8) and `used` rises. Then 0x08A76AA0(sp+4) and the list object's vector at +0x14 is resized
// to `used` (0x08B85798 / 0x08B85F30); out is assigned from the list (0x08A5BAD8) and the temporaries released.

// 0x088A322C (a0 = object): teardown. The word +0x1C is cleared; the objects at +0x54 (after 0x0894CE2C), +0x3C and +0x44 (with byte
// +0x40) are released through their virtual +4 and cleared; the one at +0x58's second word (+0x5C) through its virtual +0, then +0x58
// is cleared and +0x5C gets the shared object 0x08D75F20 (built on first use behind the guard byte 0x08D75F18: vtable 0x08CC28B0,
// 0x08B6441C / 0x08B64494); +0x50 gets its virtual +0xC then +4 (and +0x24 .. +0x30 cleared); the blocks at +0x10, +0xC, +0x20 are
// freed (0x08B61FC0), the array of 0x430-byte objects at +8 destroyed from the end (virtual +0) and freed, then +0x4C, and the array of
// 0x14-byte records at +0x60 (0x0892C0B8 each) freed, with +0x14 cleared.

// 0x08A79AEC (a0 = out, a1 = object): the object's virtual +0x78 chooses. Non-zero: n = virtual +0x7C builds a list at sp+0xC
// (0x08A98C1C) whose elements (word(list + 0x14) + 4 * i) each take the virtual +0x84 answer of the object (assigned with 0x08A5BAD8,
// then released); out gets the list (0x08A76ABC). Zero: when the virtual +0x90 says no, 0x08A76AA0(out); otherwise 0x08A813F4(list)
// and the virtual +0xA8 gives an iterator at sp+0x10 whose objects (virtual +8 / +0xC) feed 0x08A76ABC(sp+0x14, element + 4) and the
// virtual +0xA0 of the object at sp+0xC with two strings, before out gets the list. v0 = out.

// 0x0895BD2C (a0 = object; f12 stays the caller's until the last call): a follow-the-target float. The shared state is word(a0+8) and
// the table base word(a0+0xC) + 0x270. The current value (+0x5F0, kept in f20, starting at 1.0 or the table entry at +0x58 + 4 * kind)
// moves toward a target by factor * f0-of-0x0895549C * the previous step (+0x5F0): the target comes from byte +0x5F8 / +0x5F9 and, when
// 0x0895BBA4 agrees, from a halfword at +0x48 scaled and clamped between the table entry and 1.0; the constants are the floats at
// 0x08CDE4F0 / 4F4 / 4FC / 500. Byte +0x512 is set when it moves and no flag byte (+0xE, +4) forbids it. The result is the stored value
// times 0x089491A0(a0, f12 = the float at +0x534) (f0; v0 = that call's).

// 0x088627F4 (a0 = holder): with the object s0 = word(a0) + 0x3F80 accepted by 0x08891608 and 0x08891544 (else v0 = 0), three vectors
// at sp, sp+8 and sp+0x10 are filled (0x088D65DC / 0x08894444 / 0x08893F7C) and handed to the object s5 = 0x088915C8(s0) (0x08890478 /
// 0x08890448 / 0x08890418) and to 0x08861B20; the byte-swapped word +0xD8 of 0x088915D4(s0) is the count n, stored at sp+0x94 and at
// word(word(word(a0)+0x3F50)+4). With n > 0 each index i builds a record at sp+0x18 (0x088A79AC, 0x088902EC, count = 0x0888FE78) with
// two 0x30-byte objects at sp+0x28 (0x08897B8C), the first min(count, 2) ones filled by 0x08890330, then 0x088A5928 / 0x0885DBF4 write
// into word(word(word(a0)+0x3F50)) + 0x188 * i; 0x08862150(a0, i) false destroys the objects (0x088978B4, last first), releases the
// record (0x088A7548) and answers 0. Otherwise v0 = 0x088622CC(a0) after the loop; the three vectors are released.

// 0x0889B810 (a0 = object, a1 = a byte): needs word +0x58 (and its +0x10 = s6) and word +0xB88. Four entries at sp+0xC (stride 0x10)
// are filled by the virtual +0xA8 of the object at +0xB04 (entry, i); when one of the first floats is positive, an object at sp
// (vtable 0x08CC2260, linked into word(word(a0+0xB88)+0x68) + 4) is built and, for each of the n = word(s6+0x38) records (stride 0x18 at
// word(s6+0x3C)) whose entry float is positive, the angles from 0x08B56364 / 0x08B66D54 / 0x08B66FBC / 0x08B5606C (radians to
// degrees) feed 0x08B562E0 and 0x08B54FB8(0x6D), 0x08AFA170(word(a0+0xB88), word(a0 + 4 * byte + 0xB8C), 0, 0) and 0x08B58874(0x6D).
// The object is then released (0x08AF86DC).

} // namespace
} // namespace new_batch_main_119_s2
} // namespace gt::game

#define NEW119(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_119_s2::name, gt::ReturnKind::kind)
NEW119(0x0883FB1Cu, func_0883FB1C, Word);
