// New batch main-550: main-session drafts whose gate runs never had useful inputs. Each body follows `tools/disasm`
// step by step: a delay slot runs before its branch / call, v0 ends as the asm leaves it on every exit path, every
// argument register a callee reads is written, and signed vs unsigned follows the opcode. Drafted, not yet verified.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_550_p13 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;
using u8 = std::uint8_t;

// A guest call with the argument registers written to ctx exactly as the original writes them before its `jal`
// (a0-a3, t0-t3 in order); a register the call does not name keeps what an earlier call left there.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same for a callee whose v1 the original reads afterwards.
GuestResult call_set_both(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}

u16 half_at(Runtime &rt, u32 address) { return static_cast<u16>(rt.memory().load16(address)); }
s16 signed_half_at(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }
u32 swap_halves(u32 value) { return ((value & 0x00FF00FFu) << 8) | ((value & 0xFF00FF00u) >> 8); }
u32 swap_bytes(u32 value) { return __builtin_bswap32(value); }

// s0-s7 and fp are callee-saved: set where the original sets them, put back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// The shared-block release both 0x08C037D0 and 0x089FB48C end with: word(slot) - 0xC is the block; the sender
// 0x08D74FD0 is left alone, a positive use count means nothing is freed, otherwise 0x08B8542C(block, sink) runs.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 sink) {
    const u32 data = word(rt, slot);
    const u32 holder = data - 0xCu;
    if (holder == 0x08D74FD0u) {
        ctx.gpr[2] = 0x08D74FD0u;  // the asm's lui/addiu leave v0 = the sender on this exit
        return;
    }
    const u32 references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {holder, sink});
}

// 0x08C0C518 (a0 = this, a1 = the id, a2 = pointer to the object, t0 = a block): t0 starts 0x08AA2A30 and answers the
// second call's a1; sp receives 0x089FA424(sp, t0 + 4). Then the pairs at this + 0x18 / + 0x14 (bit 0 of the member
// selects a virtual at word(object + (member >> 1)) shifted by the adjust) and at this + 0x20 / + 0x1C are called with
// (object + half, member) and (answer + half, the 0x08AA2A30 result, sp), and 0x089F9B74(sp) ends. v0 = its answer.

// 0x08C26414: the same body as 0x08C0C518 with 0x08AA2920 / 0x08A76ABC as the two leading calls and 0x08A5B9EC(sp) at
// the end; v0 = its answer.

// 0x089FB48C (a0 = an index, a1 = a pointer to a source, a2 = the range end): 0x089F9BFC()'s table element
// (12 words * index) is erased with 0x08C0E654(element, end) unless it is `end`, 0x089F9E54() answers an object that
// 0x08B88F44(sp + 0xC, a1) fills and 0x08C0DEF8(object, sp + 0xC, end) converts. The block at word(sp + 0xC) is then
// released the shared way (sink sp) with v0 = word(sp + 4) as 0x08C0DEF8 left it, 0x08D74FD0 when nothing is freed.

// 0x08BF9DBC (first1 = a0, last1 = a1, first2 = a2, last2 = a3, out = t0): merges two sorted ranges of 8-byte elements
// (a pointer and a word); the element whose pointed-to object has the smaller signed word at +0x134 goes first, equal
// keys compare their second words (signed), and the rest of each range is copied. v0 = the end of the output.

// 0x0880410C (a0 = the thread's argument, a1 = the other): 0x08C7A940(0x05050010) and 0x08C7A958(0x00030306) size the
// module's memory, then 0x08C7AA18 builds a thread named 0x08C87C78 that starts at 0x08804220 with the stack size at
// 0x08CDC59C, the priority word 0x08CDC598 shifted by 10, the attributes word 0x08CDC594 with bit 31 set and t1 = 0.
// 0x08C7A9D0(thread, a0, a1) starts it. v0 = 0. The block after the first two calls is statically dead (both of its
// guards read a `lui 0x0000` pointer), so only its `a0 = 0x08C87C78` survives here.

// 0x08833EB8 (a0 = the output object, a2 > 0 = set, a3 = the source): the object 0x0885EDF8(0x088294D0(...)) carries the
// flag at +0x624. Set: the source object's virtual +0x3C feeds the byte (v0 = 0 / 1). Get: the byte becomes a string
// (0x08A85B1C) assigned to a0 (0x08A5BAD8).

// 0x0883932C (a0 = the output object): 0x08838FBC(sp + 4) answers a descriptor whose object is 0x08838DC4(descriptor)
// and 0x0893205C(object) a count. For each index, 0x08932100(object, index) answers a key and 0x08A5DEE8(sp, -, key,
// descriptor) a string (element = word(descriptor + 0x14) + index * 4) assigned over that element. Finally a0 is
// assigned from the descriptor's own first string and sp + 8 released.

// 0x088DCFD0 (a0 = a request): with word(a0 + 0x28) as the object and word(a0 + 0x20) as the id, under the lock at
// object + 0xC8, 0x088DC8C0(object, id) decides. When it answers, the lock is dropped, the handler word(a0 + 0x24) runs
// with (id, a0), the lock is taken again, the id and the words +0x30 / +0x34 become -1 and byte +0x2C zero, and a second
// 0x088DC8C0 decides: on refusal 0x088D9C24(object, id, word(object + 0x90), word(object + 0x94)) records its pair at
// word(a0 + 0x1C) + 0x2D0 / + 0x2D4 with 3 at +0x2C8 and byte +0x2B4 cleared. Otherwise 0x088E7F1C(holder) and
// 0x088E8688(holder) finish. Without a first answer ends with 0x08B3457C(lock).

// 0x08937460 (a0 = a builder): builds the texts of the first two parts (0x08B7BB6C + 0x08B7B9AC from a0 + 0xC) around
// 0x08CA220C and 0x08CDDE0C[word(a0 + 8)], keeps the sizes 0x08B62344(0xC) at word(a0 + 0x1EC) / word(a0 + 0x1F0) after
// 0x08937B44, and returns the size 0x08937BFC(word(a0 + 0x1EC), sp) plus the answer of
// 0x08937CA0(word(a0 + 0x1F0), sp, 0x08937AFC(0x10, 0x089372C8(a0, a0 + 0xC, 0x08CA21D8)), that size).

// 0x08938CB4 (a0 = this, a1 = a key, a2 = a value): under the lock at this + 0x3C, 0x0893A414(this + 0x28, key, value)
// answers whether the entry exists; when it does, word(this + 0x2C) is returned. Otherwise 0x08938684(this, key) gives an
// index whose element is word(this + 4) + index * 8 and whose word +0xC is the result: bit 0 of the halfword at
// word(this + 4) + 4 selects 0x08938940(this, word(this + 0x24) + word(element + 0x14), value), clear takes
// 0x08B79A88(value, same, that word); 0x0893A4AC(this + 0x28, key, index, value) then stores.

// 0x08983A18 (a0 = this, a2 = five source objects): each source (words +0, +4, +8, +0xC, +0x10, all null-checked with
// 0x08CA383C) answers through its vtable: the first its virtual +0x3C, kept at word(this + 0xE0); the others their
// virtual +0x54 as floats, stored at word(this + 0xE4) + 0, 4, 8 and 0xC (the word is re-read each time).

// 0x08B0DAB8: four scans over the global list 0x08D7734C, whose nodes hold an object at +4. The object's virtual +0x1C
// must answer nonzero (else 0); so must its +0x24 and +0x28 (the flag, 1 only when both scans finish); no object's
// +0x2C may answer zero. v0 = the flag, or 0 when a scan failed.
bool scan_nodes(Runtime &rt, AllegrexContext &ctx, u32 head, u32 offset) {
    for (u32 node = word(rt, head); node != 0u; node = word(rt, node)) {
        const u32 object = word(rt, node + 4u);
        if (call_indirect(rt, ctx, word(rt, word(rt, object) + offset), {object}) == 0u) return false;
    }
    return true;
}

// 0x08B33D3C (a0 = destination, a1 = source, a2 = length): the 64-byte-aligned ranges of the copy are opened with
// 0x08C7AAF0 / 0x08C7AAE8, then 0x08B33AF4, 0x08B33ACC(destination) and 0x08C7A830(destination, source, length) copy
// and 0x08B33A7C(destination) closes. A negative answer retries the copy; an answer of zero may be replaced with
// 0x80020321 by 0x08B2DE00. v0 = the last answer.

// 0x08B44F40 (a0 = this, a1 = passed to 0x08B3F098): word(this + 0xBC) is cleared and, when the object's virtual +0xA0
// answers, under the lock at this + 0x12C the object at word(this + 0xB0) answers its virtual +0x3C and
// 0x08B3F098(this + 0x8DC, a1, that answer, its vtable word) decides: on success byte(v0 + 5) and byte(this + 0xB9) are
// set and 1 returned, on failure word(this + 0xBC) becomes -1 and 0 is. Without that answer the virtual +0x1C's pair goes
// to the stack, 0x08B429D0(this, 3, sp, 0x10, 1) runs and its refusal again sets -1. v0 = 1 or 0.

// 0x08C037D0 (a0 = this, a1 = the output string, a2 = pointer to the object): the object (word(a2)) goes to the member
// described by this + 0x18 / + 0x14 (bit 0 of the first word selects a virtual at word(object + (word >> 1)) offset by
// the second; otherwise the second word is the plain function) called with (object + half, first word). Its answer goes
// the same way through this + 0x20 / + 0x1C, called with (sp + 4, answer + half). That temporary becomes the string
// 0x08BE9EEC(sp + 8, sp + 4), assigned to a1; the string is released and sp + 4 as a shared block (sink sp).
void func_08C037D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = output;  // s2
    ctx.gpr[16] = self;    // s0
    const u32 object = word(rt, holder);
    const u32 member = word(rt, self + 0x18u);
    const u32 adjust = word(rt, self + 0x14u);
    const s32 half = static_cast<s32>(member) >> 1;
    const u32 target = object + static_cast<u32>(half);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    ctx.gpr[2] = function;
    const u32 answer = call_set(rt, ctx, function, {target, adjust, object});
    const u32 second = word(rt, self + 0x20u);
    const u32 second_plain = word(rt, self + 0x1Cu);
    const s32 second_half = static_cast<s32>(second) >> 1;
    const u32 second_target = answer + static_cast<u32>(second_half);
    const u32 second_function = (second & 1u) != 0u ? word(rt, word(rt, second_target) + second_plain) : second_plain;
    ctx.gpr[16] = frame.at(4u);  // s0 = sp + 4
    call_set(rt, ctx, second_function, {frame.at(4u), second_target, answer});
    call_set(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    release_shared(rt, ctx, frame.at(4u), frame.at(0u));
}
// func_08C037D0 with other constants:
void func_08BF2C58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = output;  // s2
    ctx.gpr[16] = self;    // s0
    const u32 object = word(rt, holder);
    const u32 member = word(rt, self + 0x18u);
    const u32 adjust = word(rt, self + 0x14u);
    const s32 half = static_cast<s32>(member) >> 1;
    const u32 target = object + static_cast<u32>(half);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    ctx.gpr[2] = function;
    const u32 answer = call_set(rt, ctx, function, {target, adjust, object});
    const u32 second = word(rt, self + 0x20u);
    const u32 second_plain = word(rt, self + 0x1Cu);
    const s32 second_half = static_cast<s32>(second) >> 1;
    const u32 second_target = answer + static_cast<u32>(second_half);
    const u32 second_function = (second & 1u) != 0u ? word(rt, word(rt, second_target) + second_plain) : second_plain;
    ctx.gpr[16] = frame.at(4u);  // s0 = sp + 4
    call_set(rt, ctx, second_function, {frame.at(4u), second_target, answer});
    call_set(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    release_shared(rt, ctx, frame.at(4u), frame.at(0u));
}
void func_08BFC1A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = output;  // s2
    ctx.gpr[16] = self;    // s0
    const u32 object = word(rt, holder);
    const u32 member = word(rt, self + 0x18u);
    const u32 adjust = word(rt, self + 0x14u);
    const s32 half = static_cast<s32>(member) >> 1;
    const u32 target = object + static_cast<u32>(half);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    ctx.gpr[2] = function;
    const u32 answer = call_set(rt, ctx, function, {target, adjust, object});
    const u32 second = word(rt, self + 0x20u);
    const u32 second_plain = word(rt, self + 0x1Cu);
    const s32 second_half = static_cast<s32>(second) >> 1;
    const u32 second_target = answer + static_cast<u32>(second_half);
    const u32 second_function = (second & 1u) != 0u ? word(rt, word(rt, second_target) + second_plain) : second_plain;
    ctx.gpr[16] = frame.at(4u);  // s0 = sp + 4
    call_set(rt, ctx, second_function, {frame.at(4u), second_target, answer});
    call_set(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    release_shared(rt, ctx, frame.at(4u), frame.at(0u));
}
void func_08C08F7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = output;  // s2
    ctx.gpr[16] = self;    // s0
    const u32 object = word(rt, holder);
    const u32 member = word(rt, self + 0x18u);
    const u32 adjust = word(rt, self + 0x14u);
    const s32 half = static_cast<s32>(member) >> 1;
    const u32 target = object + static_cast<u32>(half);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    ctx.gpr[2] = function;
    const u32 answer = call_set(rt, ctx, function, {target, adjust, object});
    const u32 second = word(rt, self + 0x20u);
    const u32 second_plain = word(rt, self + 0x1Cu);
    const s32 second_half = static_cast<s32>(second) >> 1;
    const u32 second_target = answer + static_cast<u32>(second_half);
    const u32 second_function = (second & 1u) != 0u ? word(rt, word(rt, second_target) + second_plain) : second_plain;
    ctx.gpr[16] = frame.at(4u);  // s0 = sp + 4
    call_set(rt, ctx, second_function, {frame.at(4u), second_target, answer});
    call_set(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    release_shared(rt, ctx, frame.at(4u), frame.at(0u));
}
void func_08C157C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = output;  // s2
    ctx.gpr[16] = self;    // s0
    const u32 object = word(rt, holder);
    const u32 member = word(rt, self + 0x18u);
    const u32 adjust = word(rt, self + 0x14u);
    const s32 half = static_cast<s32>(member) >> 1;
    const u32 target = object + static_cast<u32>(half);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    ctx.gpr[2] = function;
    const u32 answer = call_set(rt, ctx, function, {target, adjust, object});
    const u32 second = word(rt, self + 0x20u);
    const u32 second_plain = word(rt, self + 0x1Cu);
    const s32 second_half = static_cast<s32>(second) >> 1;
    const u32 second_target = answer + static_cast<u32>(second_half);
    const u32 second_function = (second & 1u) != 0u ? word(rt, word(rt, second_target) + second_plain) : second_plain;
    ctx.gpr[16] = frame.at(4u);  // s0 = sp + 4
    call_set(rt, ctx, second_function, {frame.at(4u), second_target, answer});
    call_set(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    release_shared(rt, ctx, frame.at(4u), frame.at(0u));
}
void func_08C37320(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = output;  // s2
    ctx.gpr[16] = self;    // s0
    const u32 object = word(rt, holder);
    const u32 member = word(rt, self + 0x18u);
    const u32 adjust = word(rt, self + 0x14u);
    const s32 half = static_cast<s32>(member) >> 1;
    const u32 target = object + static_cast<u32>(half);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    ctx.gpr[2] = function;
    const u32 answer = call_set(rt, ctx, function, {target, adjust, object});
    const u32 second = word(rt, self + 0x20u);
    const u32 second_plain = word(rt, self + 0x1Cu);
    const s32 second_half = static_cast<s32>(second) >> 1;
    const u32 second_target = answer + static_cast<u32>(second_half);
    const u32 second_function = (second & 1u) != 0u ? word(rt, word(rt, second_target) + second_plain) : second_plain;
    ctx.gpr[16] = frame.at(4u);  // s0 = sp + 4
    call_set(rt, ctx, second_function, {frame.at(4u), second_target, answer});
    call_set(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    release_shared(rt, ctx, frame.at(4u), frame.at(0u));
}
// func_08C037D0 with other constants:
void func_08C05DAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = output;  // s2
    ctx.gpr[16] = self;    // s0
    const u32 object = word(rt, holder);
    const u32 member = word(rt, self + 0x18u);
    const u32 adjust = word(rt, self + 0x14u);
    const s32 half = static_cast<s32>(member) >> 1;
    const u32 target = object + static_cast<u32>(half);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    ctx.gpr[2] = function;
    const u32 answer = call_set(rt, ctx, function, {target, adjust, object});
    const u32 second = word(rt, self + 0x20u);
    const u32 second_plain = word(rt, self + 0x1Cu);
    const s32 second_half = static_cast<s32>(second) >> 1;
    const u32 second_target = answer + static_cast<u32>(second_half);
    const u32 second_function = (second & 1u) != 0u ? word(rt, word(rt, second_target) + second_plain) : second_plain;
    ctx.gpr[16] = frame.at(4u);  // s0 = sp + 4
    call_set(rt, ctx, second_function, {frame.at(4u), second_target, answer});
    call_set(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    release_shared(rt, ctx, frame.at(4u), frame.at(0u));
}

// 0x088287C4 (a0 = the output object, a2 > 0 = set, a3 = the source): 0x088248E4(sp + 8) answers an object whose word
// +0x14 is taken before the temporary is released. Set: a non-zero word(source) converts through 0x088435A8(sp + 4,
// source) and 0x08843404, else the member is cleared with 0x0885BEE0(member, 0). Get: 0x0885BF50(member) becomes a
// string at sp (0x08844530) assigned to a0.

// 0x0882EC60 (a0 = the output object, a2 > 0 = set, a3 = the source): the object 0x0885EE58(0x088294D0(...)) carries the
// member. Set: the source object's virtual +0x3C feeds 0x0889367C(member, answer). Get: 0x08893674(0x0885EE4C(member))
// becomes a string (0x08A85B1C) assigned to a0.

// 0x088330DC (a0 = the output object): the object 0x08893768(0x0885EE58(...)) answers a signed halfword at +6: that many
// entries (its own halfwords at +0x560, stride 2) become strings through 0x08A85B1C and are assigned, one by one, to the
// array (0x08A98C1C(sp + 8, count), elements at word(sp + 8) + 0x14) that is finally assigned to a0.

// 0x08857798 (a0 = the output object): 0x08854678(0x088547C4(sp + 8)) answers the object, whose two-element array
// (0x08A98C1C(sp + 0xC, 2), elements at word(sp + 0xC) + 0x14) takes 0x088A60A8(object) then 0x088A60C8(object) as
// strings (0x08A85B1C, 0x08A5BAD8). The array is assigned to a0 and both temporaries are released.

// 0x0885CA48 (a0 = a holder, a1 = an index): the record at word(word(a0)) + 392 * index (95 * 8 = 7 * 56), whose id at
// +0x1C must not be -1, offers its two entries (0x0885D56C(record, index), index 0 and 1) to
// 0x08860FF8(word(a0 + 4), id, count, answer) while they answer, counting up. When fewer than two did, two more
// (0x0885DA7C) are offered the same way and the accepted ones stored with 0x0885D8CC(record, count, index). v0 = -1 for
// a record without id, 0 when both rounds were full, else the last call's answer.

// 0x08890E8C (a0 = passed to 0x08890CC8, a1 = a source object, a2 = a flag byte): 0x0888F548(a0) answers the block that
// the flag byte (wsbw), the word at a1 + 0x38, the pair of 0x08B2DEE4 and four 8-byte entries (0x088DF13C's words +0x70 /
// +0x7C, 0x088DA1C8's halfword) are byte-swapped into; the block's word +0x6C comes from 0x088CEF68(word(a1 + 0x628))
// when the flag is set (0 otherwise). v0 = that word.

// 0x088E15BC (a0 = an index, a1 = this): the slot at word(this + 0x780) + 8 * index takes the index and this, and the
// record at word(this + 0xC0) + 760 * index is started (0x088E7F94(record, word(record + 0x1C), 0, 0)) under the lock at
// this + 0xC8. 0x08B1A338(sp, this + 0x718, sp + 8) then fills the shared pair at sp + 4, whose two use counts at +4 and
// +8 the virtuals +8 and +0xC finish as they reach zero; the two-directory object at a1 + 0x780 reading back is a wild
// pointer, so the caller's word stays as the asm leaves it.

} // namespace
} // namespace new_batch_main_550_p13
} // namespace gt::game

#define NEWMAIN550(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_550_p13::name, gt::ReturnKind::kind)
NEWMAIN550(0x08C037D0u, func_08C037D0, Word);
NEWMAIN550(0x08BF2C58u, func_08BF2C58, Word);
NEWMAIN550(0x08BFC1A0u, func_08BFC1A0, Word);
NEWMAIN550(0x08C08F7Cu, func_08C08F7C, Word);
NEWMAIN550(0x08C157C4u, func_08C157C4, Word);
NEWMAIN550(0x08C37320u, func_08C37320, Word);
NEWMAIN550(0x08C05DACu, func_08C05DAC, Word);
