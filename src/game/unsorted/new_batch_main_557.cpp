// New batch (main session 557): sixteen functions of 0x16C-0x174 bytes, written by hand from `tools.disasm` as structured C.
// No names: none has evidence. Every `jal`/`jalr` gets the argument registers the original sets before it; the callee-saved
// registers are saved and restored as the original does; v0 (and f0) end as the asm leaves them on every exit path.
// A `beql`/`bnel` delay slot runs only when the branch is taken, a plain branch's on both paths; the delay slot of a `jal`
// runs before the call.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_557 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }
void put_byte(Runtime &rt, u32 a, u32 value) { rt.memory().store8(a, static_cast<std::uint8_t>(value)); }

// s0-s7 and fp are callee-saved: the body sets them where the original does and the caller's values come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), fp_(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 fp_;
    u32 saved_[8];
};

// $f20 is callee-saved as well (0x089AA1C0 keeps its scale there).
class SavedFloat20 {
public:
    explicit SavedFloat20(AllegrexContext &ctx) : ctx_(ctx), value_(ctx.fpr[20]) {}
    ~SavedFloat20() { ctx_.fpr[20] = value_; }
    SavedFloat20(const SavedFloat20 &) = delete;
    SavedFloat20 &operator=(const SavedFloat20 &) = delete;

private:
    AllegrexContext &ctx_;
    float value_;
};

// A counted block (`word + 8`, base pointer - 0xC) is skipped when it is the shared empty block 0x08D74FD0 or when
// 0x08B60804(pointer - 4, -1) answers a positive count; otherwise 0x08B8542C(base, marker) frees it.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 marker) {
    if (pointer - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {pointer - 0xCu, marker});
}
void release_counted_block(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 marker) {
    release_counted(rt, ctx, word(rt, slot), marker);
}

// The list block 0x0887A28C releases: shared empty block 0x08D75298, counter 0x08B60804, free 0x08B93554.
void release_list_block(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 marker) {
    if (pointer - 0xCu == 0x08D75298u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {pointer - 0xCu, marker});
}

// The pool's free-list head: the word +0x34 while its +0x10 is `size`, else 0x08BB1D0C(pool + 0x24, pool + 0x28, &size,
// 0x08BB1B40) answers a node whose word +0 becomes the new head (also stored back into pool + 0x34).
u32 pool_free_head(Runtime &rt, AllegrexContext &ctx, u32 pool, u32 size, u32 local) {
    put(rt, local, size);
    u32 head = word(rt, pool + 0x34u);
    if (head == 0u || word(rt, head + 0x10u) != size) {
        head = word(rt, call(rt, ctx, 0x08BB1D0Cu,
                             {word(rt, pool + 0x24u), word(rt, pool + 0x28u), local, 0x08BB1B40u}));
        put(rt, pool + 0x34u, head);
    }
    return head;
}
// The object goes to the head of the list at head + 0xC after the head's word +0x1C is decremented.
void link_into_pool(Runtime &rt, u32 head, u32 object) {
    const u32 next = word(rt, head + 0xCu);
    put(rt, head + 0x1Cu, word(rt, head + 0x1Cu) - 1u);
    put(rt, object, next);
    put(rt, head + 0xCu, object);
}

// One 0xC-byte element of the ranges 0x089DBE58 destroys: the range's release call, then 0x08B35254 on its first word.
void destroy_element(Runtime &rt, AllegrexContext &ctx, u32 element, u32 marker, u32 release) {
    call(rt, ctx, release, {word(rt, element), word(rt, element + 4u), marker});
    const u32 held = word(rt, element);
    if (held != 0u) call(rt, ctx, 0x08B35254u, {held});
}

// 0x088DFDA0 (a0 = this, a1 = a flag kept as a byte): with the flag set, 0x088E5148(this + 0x640, this + 0x138,
// 0x088D9F80(this)) and 0x088E4B80(this + 0x640, this + 0x138) run; then, when this + 0x27 is set, the object at
// this + 0x618 either gives 0x088DC858 a non-zero answer or is handed to 0x088E4C28 through the local record at sp;
// the records at word(this + 0xC0) (0x2F8 bytes apart, as many as 0x088D9F80(this) answers) with a word +0xC and a
// byte +0x10 are released one by one (0x088E6864, else 0x088E68F8 when either is zero); 0x088E6B0C/0x088E6B84 chose by
// 0x088FE2A4(this + 0x14), then 0x088E6A14 and 0x088E698C finish with the counts 0x088D9F80 and 0x088DA160 answer.

// 0x0899FD68 (a0 = this, a1 = an object): 0x08A36C3C(&local) answers an object that 0x08A34DA8 gets told is at
// 0x08CA4A14 (0x08A5BB7C reports when it is missing) and the local is released; when bit 4 of this + 0x13C is set, three
// float calls run (0x0899D06C with this + 0x150, then 0x0899D0D0 and 0x0899D108 with this + 0x120); bit 3 of the flags is
// cleared and its old bit 2 handed to 0x089AF5E8(a1, bit) and 0x089AB114(a1, 0); with this + 0x164 set, three locals are
// built (0x08A76AA0 twice, 0x08A76AAC with the a1), the second is assigned the third's word into a1 (0x08A5BAD8) and
// released, and the object's virtual +0xCC(first, 1, second) runs, then both are released.
void func_0899FD68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[17] = self;              // s1
    ctx.gpr[18] = argument;          // s2
    ctx.gpr[19] = frame.at(8u);      // s3
    ctx.gpr[20] = frame.at(0xCu);    // s4
    call(rt, ctx, 0x08A36C3Cu, {frame.at(8u)});
    ctx.gpr[16] = word(rt, frame.at(8u));  // s0
    if (ctx.gpr[16] == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA4A0Cu});
    call(rt, ctx, 0x08A34DA8u, {word(rt, frame.at(8u)), 0x08CA4A14u});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    u32 flags = word(rt, self + 0x13Cu);
    if ((flags & 0x10u) != 0u) {
        call_float(rt, ctx, 0x0899D06Cu, {self}, {float_at(rt, self + 0x150u)});
        call_float(rt, ctx, 0x0899D0D0u, {self}, {float_at(rt, self + 0x120u)});
        call_float(rt, ctx, 0x0899D108u, {self}, {float_at(rt, self + 0x120u)});
        flags = word(rt, self + 0x13Cu);
    }
    const u32 cleared = flags & ~8u;
    put(rt, self + 0x13Cu, cleared);
    call(rt, ctx, 0x089AF5E8u, {argument, (cleared >> 2) & 1u});
    call(rt, ctx, 0x089AB114u, {argument, 0u});
    const u32 listener = word(rt, self + 0x164u);
    ctx.gpr[2] = listener;  // v0 = 0 on the path that skips the block
    if (listener != 0u) {
        const u32 first = frame.at(0xCu);   // s4
        const u32 second = frame.at(0x10u); // s3
        const u32 third = frame.at(4u);     // s0
        call(rt, ctx, 0x08A76AA0u, {first});
        call(rt, ctx, 0x08A76AA0u, {second});
        put(rt, frame.at(0u), argument);
        call(rt, ctx, 0x08A76AACu, {third, frame.at(0u)});
        if (second != third) call(rt, ctx, 0x08A5BAD8u, {second, word(rt, third)});
        call(rt, ctx, 0x08A5B9ECu, {third});
        const u32 object = word(rt, self + 0x164u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA485Cu});
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCCu), {object, first, 1u, second});
        call(rt, ctx, 0x08A5B9ECu, {second});
        call(rt, ctx, 0x08A5B9ECu, {first});
    }
}

// 0x089D0BE0 (a0 = a destination object, a1 = passed on, a2 = a kind, a3 = a pointer to a pointer): 0x089CD62C(&local)
// runs first. Kind 0: the local's object, 0x089CD884(&other, object) and 0x08A6D2D4(&third, &other), then the third is
// assigned into a0 when it is not itself (0x08A5BAD8) and released; kind 1: a3's pointer's virtual +0xC(&local, pointer)
// and 0x089CD344(a2, &local). Both then release the counted block in the local (`word + 8 - 0xC`). The local at
// sp + 0x10 is released last; v0 = that call's answer.

// 0x08AB7260 (a0 = this, a1 = an output object): 0x08AB7004(&local, this) answers a counted block in the local; 0x08B36170
// is told the object at this + 0x14, the block and the smaller of the two words before them (its non-zero answer becomes
// the count), and the block is released; then the count selects 0x08CB428C (non-zero: 0x08AB6F7C(&local2, this) and
// 0x08A767EC(output, 0x08CB428C, local2, this + 0x14's object)) or 0x08CB42A0 (zero: the same with the object word from
// the entry), and the second block is released too.

// 0x08821ADC (a0 and a1 = two keys): 0x08A6C410(&local, key) then the object's virtual +0xC(&other, object) answer two
// blocks each time; 0x08B36170 is told the first block, the second and the smaller of their counts, its non-zero answer
// becomes the count, and the count's sign bit is the result. The second block, the second local, the first block and the
// first local are released in that order.

// 0x08830BFC (a0 = a destination object, a1 = a key, a2 = a kind, a3 = a holder): 0x088297A8(&local, key) answers an
// object, 0x088294D0(object) a value that is kept, and the local is released; a kind of 2 or more takes the virtual +0x3C
// of the holder's word +4 as a count (0x08A5BB7C reports a missing object), kind 1 leaves the count zero, and kind 0 or
// less skips the holder's word check. A holder with a word +0 tests 0x08847008(&other, holder), 0x08846E50(other) and
// passes that answer plus 0 to 0x08860500(value, answer, 0, count != 0); without one it passes 0 and 1. Then
// 0x08A85B1C(&local, flag) runs with 1 when 0x08860500 answered non-zero, the destination is assigned the local
// (0x08A5BAD8) and both are released. v0 = the last release call's.

// 0x0885C3C8 (a0 = a pointer to the object pointer): 0x08B344E0(a0 + 8, a1) runs first, then the object's fields +4, +8,
// +0xC (= 1), the bytes +0x14..+0x19 (= 0), +0x10 and +0x28/+0x2C (= -1) are set, the objects at +0x7C, +0x80, +0x84 and
// +0x88 are released (0x088D5AFC, 0x0889406C, 0x08893D08, 0x088D43E4), the helper at +0x78 is released through its first
// virtual (with its word +0) and freed (0x08B64654), the four records of this->word (0x188 bytes apart) are reset
// (0x0885D5E0), the words +0x1C and +0x20 are set to -1, and 0x08B3457C(a0 + 8) finishes (a tail call with
// v0 = word(a0) + 4).

// 0x08860FF8 (a0 = this, a1 = an index, a2 = a value, a3 = an argument): 0x088A79AC(sp, 0) fills a record and
// word(this) + index * 0x50 + 0x4120 is the entry's record. Two of the 0x30-byte locals at sp + 0x40 are built
// (0x08897B8C), then 0x08866510(record + 0x44, record + 0x48, &local, sp, sp + 0x40) answers the byte at sp + 0x12 that
// this keeps as its index when the value is smaller (else the index becomes the byte and the byte its successor); the
// 0x30-byte entry at sp + 0x40 + index * 0x30 gets 0x08897470(entry, argument) and, unless the record's byte +0x18 is
// set, the record the signed halfword +0x1E selects from word(word(this) + 0x3F50) (0x188 bytes apart) gets
// 0x0885D868(record, index, argument); sp + 0x11 becomes 1 and 0x088661B8 runs with both counts and the two locals;
// then 0x088978B4(sp + 0x70), 0x088978B4(sp + 0x40) and 0x088A7548(sp) finish.

// 0x08866B40 (a0 = this, a1 = a pointer to two words): 0x0890B3D8 and 0x0890B56C get the object at this + 0x98, which then
// gets 0x0890B3E0(object, word a1+4, 0, 1.0f); 0x08AF2640(this + 0x4524) and 0x08916C58(this + 0x45DC, word a1) run (its
// answer, 0 if none, becomes (answer == 0 ? 0 : answer + 4) in the object's word +0x30); a record at sp + 0x14 built from
// the object's words +0x20, +8, +0x10, +0x18, +0x28, +0xE0, that count and this + 0x4524 is handed to
// 0x0888A0F4(this + 0x4584, &record, this + 0x45D4, word a1) and, when the answer is non-zero, also to
// 0x08917060(answer, &record, ...); a three-word record (this + 0x3F98, this + 0x98, 0) reaches the virtuals at +0x30 and
// +0x14 of this + 0x94.

// 0x089DBE58 (a0 = this): the vtable words 0x08CBC738 (at +0) and 0x08CBC970 (at +0x38) are stored, this + 0x13C and
// +0x138 are released (0x08A5B9EC), the counted block at this + 0x134 is freed, and three ranges of two 0xC-byte elements
// each — [this + 0x11C, this + 0x134) through 0x08C06684, [this + 0x104, this + 0x11C) and [this + 0xEC, this + 0x104)
// through 0x08BF0BF0 — are destroyed from their last element down; 0x0896BC0C(this) finishes.

// 0x08B2D61C (a0 = an argument kept in s1, a1 and a2 = two words stored in the module's state 0x08D68D00): clears the
// state block (0x40 bytes through 0x08B36018), sets its words +0x40, +0x44, +0x48, +0x4C, +0x50, +0x54, +0x58 and
// 0x08D68CF8, copies the a0 through 0x08B7C830(state, a0, 4), opens a channel (0x08C7AA18) whose handle goes to +0x48 (a
// negative one answers 1), allocates 0x14 bytes for +0x44 (0x08B62344, set up by 0x08B2EE10 and 0x08B2EEB8), starts it
// (0x08B2D4E0: a negative answer releases the block and the handle and returns 3) and registers 0x03415001 on the handle
// (0x08C7A820: a negative answer releases both after 0x08B2D45C and returns 2); otherwise 0.

// 0x08BB2340 (a0 = begin, a1 = end, an array of object pointers): nothing when they are equal; for every non-null object
// the count at +0x10 is decremented and, when it reaches zero, the object's word +0xC goes into the first pool
// (0x08BB1F48, its head at +0x34 sized 4) and the object's word +0xC is cleared, 0x08BB1FF0(object) runs, then the
// object itself is linked into the second pool (sized 0x14).
void func_08BB2340(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    if (begin == end) return;
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[18] = begin;  // s2
    ctx.gpr[20] = end;    // s4
    u32 cursor = begin;
    do {
        const u32 object = word(rt, cursor);  // s0
        ctx.gpr[16] = object;
        cursor += 4u;
        ctx.gpr[18] = cursor;
        if (object != 0u) {
            const u32 count = word(rt, object + 0x10u) - 1u;
            put(rt, object + 0x10u, count);
            if (count == 0u) {
                const u32 first = word(rt, object + 0xCu);  // s3
                ctx.gpr[19] = first;
                const u32 first_pool = call(rt, ctx, 0x08BB1F48u, {});
                ctx.gpr[17] = first_pool;  // s1
                const u32 head = pool_free_head(rt, ctx, first_pool, 4u, frame.at(0u));
                if (first != 0u) link_into_pool(rt, head, first);
                put(rt, object + 0xCu, 0u);  // the jal's delay slot, on both paths
                call(rt, ctx, 0x08BB1FF0u, {object});
                const u32 second_pool = call(rt, ctx, 0x08BB1F48u, {});
                ctx.gpr[17] = second_pool;
                const u32 second_head = pool_free_head(rt, ctx, second_pool, 0x14u, frame.at(0u));
                if (object != 0u) link_into_pool(rt, second_head, object);
            }
        }
    } while (cursor != end);
}

// 0x0887A28C (a0 = this, a1 = passed on): 0x08AB85F0(&local, a1) then 0x08AB856C(&local) twice (the last answer is the
// count); with the local's word +0x10 positive, 0x08B62344(0x7C) answers a block that 0x0887FFBC gets with the count and
// this's word, 0x0886A9A0(block, 3) answers a record whose word +0xC becomes 0x24 and whose word +0x10 gets bits 0-1 set
// and bit 2 cleared, 0x0886C798(&described, this's word, count) and 0x0887F7C8(block, described) connect them,
// 0x0886ADEC(block, 1) and 0x0886B2E8(this's word, block) finish, and the described block is released; the local is
// released too.

// 0x088F9F00 (a0 = this): the object at this's word 0 holds two vectors of 4-byte elements: the first (words +0x10/+0x14)
// has each element's word released through 0x08B03A40(object + 0x1C, element) and the second (words +4/+8) each element's
// signed halfword through 0x08B03A04; 0x08BBB908(object + 0x10, begin, end) and 0x08BBB6F8(object + 4, begin, end) destroy
// the ranges, then both vectors' begin/end/capacity words are moved to the stack and cleared, and each old begin is freed
// (0x08B35254) after the range destructor ran.

// 0x089AA1C0 (a0 = this, a1 = rows of 8-byte entries, a2 = a count, a3 = an argument, t0 = a holder, f12 = a scale): two
// short busy waits, then, when the holder's word 0 is set, 0x089E4BC4(word, &local, 0) and this's byte +0x118 becomes 1
// while its word +0x11C takes the holder's word (sp + 0x30 holds the local, else 0); the virtual +0x150 of this runs, then
// for each of the a2 - 1 rows (8 bytes apart) two entries are built at sp + 0 and sp + 8 (0x08B4AC54(entry, row + 8 *
// column, a3), except the first column of any row but the first, which is copied from the previous row's second entry) and
// 0x089A9E58(this, sp, block, scale) is called; the virtual +0x154 of this finishes.

// 0x08A816C4 (a0 = this, a1 = a holder): for every node of the circular list at this + 0x20 (until this + 0x18) a 4-word
// block from 0x08A5BC20(8, 4) is described at sp + 0xC, its two intrusive pointers (words +0 and +4) are assigned the
// node's words +0x10 and +0x14 (0x08A5BAD8), 0x08A76AA0(&local) and the holder's virtual +0xCC(object, &local, 2, block)
// run, the node is advanced through 0x08B5F100(node), the local is released and the described block handed back through
// 0x08B856B0(begin, end, sp) and freed (0x08A5BC54, as many bytes as the description holds).

} // namespace
} // namespace new_batch_main_557
} // namespace gt::game

#define NEW557(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_557::name, gt::ReturnKind::kind)
NEW557(0x0899FD68u, func_0899FD68, Word);
NEW557(0x08BB2340u, func_08BB2340, Word);
