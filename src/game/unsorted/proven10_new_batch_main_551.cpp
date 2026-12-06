// New batch main-551: functions carried over from the batch 18 / batch 19 drafts and rewritten by hand against
// `tools/disasm`. Every step is the original's, in the original's order: a delay slot runs before its branch / call,
// `lui [HI]` immediates are the relocated high half of the printed `[LO]` address, the callee-saved registers are set
// where the asm sets them and put back at the end, and v0 ends as the asm leaves it on every exit path. No names: none
// has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_551_p10 {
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

// s0-s7 and fp are callee-saved: the body sets them where the original sets them (a callee may read them) and the
// caller's values come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned index = 0u; index < 8u; ++index) saved_[index] = ctx.gpr[16u + index];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned index = 0u; index < 8u; ++index) ctx_.gpr[16u + index] = saved_[index];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// f20 and f21 are callee-saved too.
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx), f20_(ctx.fpr[20]), f21_(ctx.fpr[21]) {}
    ~SavedFloats() {
        ctx_.fpr[20] = f20_;
        ctx_.fpr[21] = f21_;
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float f20_;
    float f21_;
};

u8 byte_at(Runtime &rt, u32 address) { return static_cast<u8>(rt.memory().load8(address)); }
s8 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
u16 half_at(Runtime &rt, u32 address) { return static_cast<u16>(rt.memory().load16(address)); }
s16 signed_half_at(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }

void copy_words(Runtime &rt, u32 destination, u32 source, u32 words) {
    for (u32 index = 0u; index < words; ++index) put(rt, destination + index * 4u, word(rt, source + index * 4u));
}

// A guest call with the argument registers written to ctx exactly as the original writes them before its `jal`
// (a0-a3, t0-t3 in order); a register the call does not name keeps what an earlier call left there. Afterwards v0, v1,
// f0 and a1 are what the callee left, as after the original's `jal`.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_value(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_set(rt, ctx, target, arguments).v0;
}

// The same for a callee whose float arguments the original sets in $f12 upwards.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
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
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A `lw v1, 0(object); lw v0, slot(v1); jalr v0` call.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_set(rt, ctx, function, arguments);
}

bool signed_less(u32 left, u32 right) { return static_cast<s32>(left) < static_cast<s32>(right); }
u32 sra1(u32 value) { return static_cast<u32>(static_cast<s32>(value) >> 1); }

// A shared block's release: the data pointer sits at `slot`, its control block 0xC bytes below it, and unless that is
// the shared empty holder (0x08D74FD0) the count at data - 4 decides whether 0x08B8542C frees it (its second argument is
// the stack slot the caller passes). v0 ends as the original leaves it: the empty holder's address, the count, or the
// free call's answer.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 sink) {
    constexpr u32 kEmpty = 0x08D74FD0u;
    const u32 data = word(rt, slot);
    const u32 holder = data - 0xCu;
    ctx.gpr[2] = kEmpty;
    if (holder == kEmpty) return;
    const u32 references = call_value(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {holder, sink});
}

// --- 0x08937098 and 0x089371B0 (a0 = a builder) ---------------------------------------------------------------
// The text at a0 + 0xC with 0x08CA21EC (or 0x08CA21FC) is handed to 0x08939D50(a0 + 0x1F4 / a0 + 0x2D0), then
// 0x08B0CE58(sp + 0x40) and 0x08B0EC60(sp + 0x180, sp + 0x80) fill a 60-byte record that is copied down to sp and again
// to sp + 0x40; v0 = word(sp + 0x50).
void copy_built_text(Runtime &rt, AllegrexContext &ctx, u32 field, u32 suffix) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x1D0u);
    ctx.gpr[16] = frame.at(0x80u);  // s0
    ctx.gpr[17] = self;             // s1
    call_set(rt, ctx, 0x08B7BB6Cu, {frame.at(0x80u), self + 0xCu});
    call_set(rt, ctx, 0x08B7B9ACu, {frame.at(0x80u), suffix});
    ctx.gpr[18] = frame.at(0x40u);  // s2
    call_set(rt, ctx, 0x08939D50u, {self + field, frame.at(0x80u)});
    call_set(rt, ctx, 0x08B0CE58u, {frame.at(0x40u)});
    call_set(rt, ctx, 0x08B0EC60u, {frame.at(0x180u), frame.at(0x80u)});
    copy_words(rt, frame.at(0u), frame.at(0x180u), 15u);  // 60 bytes: three 4-word rounds and three words
    copy_words(rt, frame.at(0x40u), frame.at(0u), 15u);
    ctx.gpr[2] = word(rt, frame.at(0x50u));
}

// --- 0x08A9DDCC (a0 = this) -----------------------------------------------------------------------------------
// The vtable word 0x08CD48C0 at +0, 0x08A9DCB0(1), then the temporaries at +0x78, +0x74 and the block at +0x4C
// (0x08B28DC4) are released, then the shared blocks at +0x48 (sink sp + 1) and +0x44 (sink sp), the four temporaries at
// +0x40, +0x3C, +0x38 and +0x34, the blocks at +0x2C (0x08C2F9F0) and +0x24 (0x08C2F9A4), the list at +0xC
// (0x08C301B0 with the word at +0x14), and finally this itself goes to 0x08A5BB5C and to 0x08A5BC54(0x80, 4).

// --- 0x08AAF720 (a0 = the output object, a1 = a described object) ----------------------------------------------
// 0x08AAB5DC(sp + 4) opens a message, 0x08AABA8C(sp + 4, 0x08CB3A44) answers its handle; the object's virtual at +0x24
// answers a value that 0x08A7BDB0 turns into a text, and the handle is fed 0x08CB3A48, 0x08CB3A58 and 0x08CB3A5C with the
// object's +0x14 / +0x18 in between (0x08AAB710 / 0x08AAB8F0). 0x08AAB540(sp + 4) is the assembled text, handed to
// 0x08B88F44(output, text); the message's block is released and v0 = output.
void func_08AAF720(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = ctx.gpr[4];
    const u32 described = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 message = frame.at(4u);  // s2
    ctx.gpr[19] = output;              // s3
    ctx.gpr[18] = message;
    ctx.gpr[16] = described;           // s0
    call_set(rt, ctx, 0x08AAB5DCu, {message});
    const u32 handle = call_value(rt, ctx, 0x08AABA8Cu, {message, 0x08CB3A44u});
    ctx.gpr[17] = handle;  // s1
    const u32 member = call_indirect(rt, ctx, word(rt, word(rt, described) + 0x24u), {described});
    const u32 text = call_value(rt, ctx, 0x08A7BDB0u, {member});
    const u32 second = call_value(rt, ctx, 0x08AABA8Cu, {handle, text});
    const u32 third = call_value(rt, ctx, 0x08AABA8Cu, {second, 0x08CB3A48u});
    const u32 fourth = call_value(rt, ctx, 0x08AAB710u, {third, described + 0x14u});
    const u32 fifth = call_value(rt, ctx, 0x08AABA8Cu, {fourth, 0x08CB3A58u});
    const u32 sixth = call_value(rt, ctx, 0x08AAB8F0u, {fifth, word(rt, described + 0x18u)});
    call_set(rt, ctx, 0x08AABA8Cu, {sixth, 0x08CB3A5Cu});
    const u32 assembled = call_value(rt, ctx, 0x08AAB540u, {message});
    call_set(rt, ctx, 0x08B88F44u, {output, assembled});
    release_shared(rt, ctx, message, frame.at(0u));
    ctx.gpr[2] = output;
}

// --- 0x08B44698 (a0 = this, a1 = a request, a2 = passed on) ---------------------------------------------------
// The record of the block at this + 0x8DC for word(request) (0x08B3F210) or, when that answers nothing, for the key at
// request + 0x1A (0x08B3F144); a record whose word +8 is not word(request) answers 0. When the object's virtual at +0xA0
// says so, the record's three words are copied into a 0x58-byte frame (0x08B3F478 / 0x08B36018 / 0x08B3E7FC) and sent
// with 0x08B42A90(this, 0x4E25, frame, 0x58, 0, 1, 0, 0); the record's halfword at +0 goes to 0x08B41F70(this) either
// way. 0x08B402AC(this) and 0x08B43A38(this) finish and v0 = 1.

// --- 0x0882EE14 and 0x0882EF30 (a0 = the output object) -------------------------------------------------------
// The object 0x0885E710(0x088294D0(...)) fills an array at sp + 0xC with 3 (or 4) floats (0x08917F78 / 0x08917FAC),
// each turned into a string with 0x08A87EEC(sp, float) and assigned to the same element of the array at
// word(sp + 8) + 0x14. The array is assigned to a0.
void build_float_strings(Runtime &rt, AllegrexContext &ctx, u32 filler, u32 count) {
    const u32 output = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    const u32 values = frame.at(0xCu);   // s5
    const u32 array = frame.at(8u);      // s2
    const u32 temporary = frame.at(4u);  // s1
    const u32 incoming_a1 = ctx.gpr[5];
    ctx.gpr[22] = output;  // s6
    ctx.gpr[17] = temporary;
    call_set(rt, ctx, 0x088297A8u, {temporary, incoming_a1});  // a1 is still the caller's
    const u32 object = word(rt, temporary);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 converted = call_value(rt, ctx, 0x088294D0u, {object});
    ctx.gpr[16] = converted;
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    const u32 filled = call_value(rt, ctx, 0x0885E710u, {converted});
    call_set(rt, ctx, filler, {values, filled, 0u});
    ctx.gpr[18] = array;
    call_set(rt, ctx, 0x08A98C1Cu, {array, count});
    ctx.gpr[19] = count;         // s3
    ctx.gpr[20] = frame.at(0u);  // s4
    u32 index = 0u;              // s1
    do {
        const u32 offset = index << 2;
        const u32 element = word(rt, word(rt, array) + 0x14u) + offset;
        const float value = float_at(rt, values + offset);
        ctx.gpr[16] = element;
        ++index;
        (void)call_setf(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {value});
        if (element != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {element, word(rt, frame.at(0u))});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    } while (index != count);
    if (output != array) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, array)});
    call_set(rt, ctx, 0x08A5B9ECu, {array});
}

// --- 0x08830350 (a0 = the output object) ----------------------------------------------------------------------
// 0x0885EC1C(0x088294D0(...)) answers a count; 0x088D6294(object + 4, index) fills an array at sp + 8 with that many
// strings, each assigned to the same element of the array at word(sp + 8) + 0x14. The array is assigned to a0.

// --- 0x088511E0 (a0 = the output object) ----------------------------------------------------------------------
// The object 0x088A5A90(0x08854678(...)) fills five floats (0x088A5CC0(object, sp + 0xC, sp + 0x10, sp + 0x14,
// sp + 0x18, sp + 0x1C)), each turned into a string with 0x08A87EEC(sp, float) and assigned to the same element of the
// array at word(sp + 8) + 0x14. The array is assigned to a0.

// --- 0x08856D40 (a0 = the output string) ----------------------------------------------------------------------
// 0x088A5A90(0x08854678(...)) formats 0x08C9E518 with 0x08C9E52C into the 0x80-byte buffer at sp + 0x10
// (0x08B3767C(buffer, 0x80, 0x08C9E518, answer, 0x08C9E52C)), 0x08B85EB8(sp + 4, buffer, sp + 1) converts it,
// 0x08A6D2D4(sp + 8, sp + 4) assigns the text to a0, and sp + 4 is released as a shared block.

// --- 0x088B0638 (a0 = the result pair, a1 = a container, a2 = a key) ------------------------------------------
// Under the lock at a1 + 0x20 the map at a1 + 8 with the key 0x08B93CD8(sp + 4, a2, sp + 1) answers a node whose word
// +0x18 is a counted pointer: when it exists the pair takes word(node + 0x14) and the pointer (its count at +4 rising).
// The key block at sp + 4 is released as a shared block (0x08B93554 frees it) and the lock dropped with 0x08B34B24.
// v0 = a0.

// --- 0x0897B6E4 (a0 = this) -----------------------------------------------------------------------------------
// 0x08A76AB4(sp, 0x08CF6ED8) sets the scan up. While 0x0897B5C0(this, sp) answers a node, the node's virtual at +0x108
// runs and the bit (word(this + 0x80) - 1) of the bitset at word(this + 0x7C) must be clear to stop (a set bit loops).
// Then 0x08977260(this) goes through 0x089ABF68 / 0x089A9570 and byte +0x1B5 is cleared.

// --- 0x08AF5A4C (a0 = a tree, a1 = an index, a2 = a destination, a3 = a base, t0 = a source) --------------------
// The record at word(a0 + 0x9C) + 128 * a1: its signed halfword +8 names a sub tree that is walked first
// (0x08B4E734(destination, a2) prepares it), a text is built with 0x08AF5830(a2, t0 + 24 * a1, record + 0x40,
// t0 + 24 * a1 + 0xC, byte(record + 0xC)) and copied to a3 + 64 * a1 as 0x40 bytes, and the signed halfword +6 names
// another sub tree walked the same way. Recursive.
void func_08AF5A4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 destination = ctx.gpr[6];
    const u32 base = ctx.gpr[7];
    const u32 source = ctx.gpr[8];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0xB0u);
    const u32 record = word(rt, tree + 0x9Cu) + (index << 7);  // s2
    const s32 first_sub = signed_half_at(rt, record + 8u);     // s6
    const u32 slot = index * 24u + source;                     // s5
    ctx.gpr[23] = tree;         // s7
    ctx.gpr[20] = source;       // s4
    ctx.gpr[19] = base;         // s3
    ctx.gpr[17] = index;        // s1
    ctx.gpr[16] = destination;  // s0
    ctx.gpr[21] = slot;         // s5
    ctx.gpr[18] = record;       // s2
    if (first_sub >= 0) {
        call_set(rt, ctx, 0x08B4E734u, {frame.at(0x40u), destination});
        call_set(rt, ctx, 0x08AF5A4Cu, {tree, static_cast<u32>(first_sub), frame.at(0x40u), base, source});
    }
    call_set(rt, ctx, 0x08AF5830u, {destination, slot, record + 0x40u, slot + 0xCu, byte_at(rt, record + 0xCu)});
    call_set(rt, ctx, 0x08B79BACu, {base + (index << 6), destination, 0x40u});
    const s32 second_sub = signed_half_at(rt, record + 6u);  // s1
    ctx.gpr[17] = static_cast<u32>(second_sub);
    if (second_sub >= 0) {
        call_set(rt, ctx, 0x08B4E734u, {frame.at(0u), destination});
        call_set(rt, ctx, 0x08AF5A4Cu, {tree, static_cast<u32>(second_sub), frame.at(0u), base, source});
    }
}

// --- 0x08C0FC84 (a0 = this, a1 = a holder) --------------------------------------------------------------------
// Two dispatch words at this + 0x18 and this + 0x20 select a handler: bit 0 set means the word is an index into the table
// the holder's word points at (handler = word(word(table + index) + base), base = word(this + 0x14) / word(this + 0x1C)),
// clear means the base itself is the handler. Each handler is called with a0 = the table + index, a1 = its dispatch word.
// The answer becomes a name (0x08B88F44 then 0x08BE9EEC into a second stack temporary) that 0x08A5BAD8 hands to the
// holder unless the holder is that temporary; both temporaries are released and v0 ends as the last release's answer.

// --- 0x08808690 (a0 = this, a1 = a pointer to a text) ---------------------------------------------------------
// 0x08B10204 builds a 0x50-byte value on the stack from word(a1); its 15 words are copied 60 bytes further down and, when
// the first word is nonzero, 0x08A40C14(self, 0x08CF6ED8) runs and v0 = self. Otherwise 0x08A32A94(&length) publishes a
// length, 0x08A32350(block, item, word(sp + 0x18), 1) attaches the item, 0x08B35254(item) finishes and
// 0x08A40C24(self, item + 0x14) is called; v0 = self either way.

// --- 0x08828374 (a0 = this, a1/a2 = a range, a3 = an object) --------------------------------------------------
// 0x088248E4 fills a stack temporary from (a1, a2); its item (word + 0x14) is kept and the temporary released. With a
// non-positive count 0x0885BBD8(item) answers a word pair that 0x08A5DEE8 copies into a second temporary, which is handed
// to this (0x08A5BAD8) and released. With a positive count an inner temporary is taken (0x08847008), released
// (0x08846E50, 0x08A5B9EC), and the object's virtual at +0x50 decides: 0x0885BBC8(item, the virtual's a1, its answer,
// its v1) is called. v0 = that call's answer.

// --- 0x088BF82C (a0 = this) -----------------------------------------------------------------------------------
// 0x088C50B8(&list, word(this + 0x1C), byte(word(this + 0x24) + 0x10)) fills a list, its first word is the count; the
// float at 0x088DF13C(word(this + 8), word(this + 0xC))[0] is the scale. While the count is positive, the first entry
// (0x088C50C4(&list, i)) whose float at +0x14 exceeds the scale sets the selection byte at word(this + 0x24) + 0x11; the
// entry at (count + selection - 1) mod count is taken (0x088C52A0 then 0x088C50C4), its byte stored at +0x13 of the same
// object, and the float at word(this + 4) + 0x1360 or 0x088BDEE0(this, entry) goes to that object's +0x1C.
// 0x088BE160(this) finishes.

// --- 0x08927F9C (a0 = this, a1 = a list) ----------------------------------------------------------------------
// 0x089273D8(self) answers an object whose +0x2C virtual decides whether the list is walked: with a nonzero answer the loop
// calls 0x088DD0E4(list, index) and, when that answers nonzero, 0x088E1B90(list, index) is asked and a nonzero answer sets
// the flag; 0x088D9F80(list) is the count and the index stops below it. 0x088D6358(list + 4) == 7 asks 0x089273B4(self);
// that, or the loop flag, toggles byte this + 0x1FCE. Finally the +0xC virtual (0x80) increments a wrap-around counter at
// this + 0x1FC0 (0..2) and v0 = its new value.

// --- 0x0897B5C0 (a0 = this, a1 = a holder) --------------------------------------------------------------------
// Destroys the first entry of the list at this + 0x18 (0x08B344E0 locks this + 0x20, 0x08B3457C unlocks it) and walks the
// rest: each entry's payload at + 8 is compared with the holder through its virtual at +0x110, and while that answers
// nonzero the entry is released (0x08B5C094, 0x08A5B9EC of + 8, 0x08A5BC54(entry, 0xC, 4)). v0 = 1 once the list was
// non-empty, 0 when it was empty.

// --- 0x08A03ED8 (a0 = an output array of floats, a1 = a holder) -----------------------------------------------
// 1.0f at +0..+0xC, -1 at +0x10, then for each of the word(a1) object's +0x7C virtual answers the element fetched by its
// +0x84 virtual (into a stack holder) has its +0x54 float stored at a0 + index * 4; the holder is released each round.
// v0 = a0.

// --- 0x08A392C8 (a1 = passed on, a2 = a mode, a3 = a pair of holders) -----------------------------------------
// Mode 1 takes the float of the +0x54 virtual of word(a3) as the second argument (the first is 0); below 2 the pair is
// (0, 1.0f); 2 and above takes word(a3)'s float for the first argument and word(a3 + 4)'s for the second.
// 0x08A391F0(&holder, a1) answers an object that 0x08A38F98 receives with the two floats, then the holder is released.

} // namespace
} // namespace new_batch_main_551_p10
} // namespace gt::game

#define NEW551(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_551_p10::name, gt::ReturnKind::kind)

NEW551(0x08AAF720u, func_08AAF720, Word);
NEW551(0x08AF5A4Cu, func_08AF5A4C, Word);
