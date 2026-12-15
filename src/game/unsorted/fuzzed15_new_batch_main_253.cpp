// New batch, main session 253: five long functions (282-296 instructions) the recompiler emits and nothing had taken, written
// as structured C from `tools.disasm` (every branch target read; a `jal`'s delay slot read as "before the call", only a
// `bnel` / `beql` delay slot as "when the branch is taken"). Drafted, not verified: no gate ran on them here.
//
// The two that had an earlier draft (0x08C21D48, 0x08BCD6A8, from `new_batch_main_42_f15.cpp` at 720e308) were re-read against the
// asm line by line: 0x08BCD6A8 tail-calls the vtable of the block it just took over, which the old draft only did when a second
// word was non-zero (it tail-called address 0 otherwise) and 0x08C21D48 enters its "reachable fewer than held" second loop with
// the stale s2 (`self`) when `reached == 0`, which is kept as the asm leaves it.
//
// The roles below come from the accesses, not from the game: `self` is a0, `counted` a reference-counted object whose strong
// counter sits at +4 and weak one at +8 and whose vtable words at +8 and +0xC run when a counter reaches zero (the ll / sc pairs
// read as a plain load and store, as `src/game/unsorted/hot_batch_90.cpp` does: one host thread, and the `sc` success flag is 1
// in v0 either way). No name is claimed: none of these functions has evidence for one.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_253_f15 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The `seb` pseudo-instruction: the low byte of `value`, sign-extended.
s32 sign8(u32 value) { return static_cast<std::int8_t>(value & 0xFFu); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The callee-saved registers s0-s7 / fp as they were at entry (the original saves and restores them).
class SavedRegs {
public:
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};

// The ll / sc increment of a reference count (single-threaded here): v1 = the address, v0 = 1 (the successful `sc`).
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
// The decrement: leaves a0 = the old value, v1 = the address and v0 = 1 (the `sc`); true when the old value was 1.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
// Releases one use of a counted object: the strong count (+4) goes down; when that was the last use the vtable word at +8 runs
// with the object, then the weak count (+8) goes down and when that was the last one the word at +0xC runs. A null one does
// nothing.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    (void)call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    if (!count_down(rt, ctx, object + 8u)) return;
    (void)call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08C21D48 (a0 = self, a1 = argument): splices two counted-pointer sequences. 0x08A6158C(argument) answers the source holder
// and 0x08A6159C(argument, word(self+8)) the destination list, kept at frame +0x20; 0x08A76ABC(frame +0x14, holder) fills a
// first temporary whose virtual word 0x78 decides whether 0x08A98C1C(frame +0x18, 1) then 0x08A5BAD8 / 0x08A5B9EC rebuild
// frame +0x14. The element at frame +0x14 answers virtual word 0x7C = the count the destination list already holds (s7 =
// word(self+8)): equal counts run over every element with the temporary at frame +0x10 (word 0x84 is asked for the element's
// index, word 0xC4 takes the temporary), more reached than held runs the elements past the held count through frame +8 and then
// the rest through frame +8 as well (0x08A76AA0), fewer reached than held runs the held ones through frame +4 and then
// 0x08A98C1C(frame +0x18, reached - held + 1) over the range with the last element through word 0xC4. Every null element reports
// through 0x08A5BB7C, each temporary is released with 0x08A5B9EC. 0x08A61584(argument, frame +0x14) closes it; v0 is the last
// call's answer.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08BCD6A8 (a0 = self): the destructor of a composite object. The owner at self+4 is locked (0x08B34888), its 0x30 byte marks
// the "destroying" state around 0x08B34B2C when its 0x2C counter is not zero (0x08B34B24 unlocks in both cases), self+0x540 is
// told about it (0x08BBC0A0), the counted object at self+0x53C is released, the pair at self+0x528 / 0x52C is released through its
// vtable's first word, the sub-object vtables at 0x3C / 0x6C / 0x70 / 0x74 are stored (0x74 twice, the last store wins) and the
// counted objects at 0x38 / 0x2C / 0x1C / 0x14 / 0xC / 4 are released. Then the owner's own teardown: locked again; with its
// 0x2C counter zero the block at 0x38 is released through its vtable's first word, 0x08B28BE0(owner) runs and the work goes on
// in a tail call to 0x08B64654(owner); otherwise the counter goes down one and, when it reaches zero, the block at 0x34 / 0x38 is
// taken over (released through its vtable at +8) and the pair (block at 0x38, block at 0x34) goes to a tail call through the
// vtable of the former. With no such pair the function returns with the unlock's v0.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08C5F3E4 (a0 = object, a1 = fill byte, a2 = destination, a3 = source, t0 = fill end, t1 = copy length, t2 = selector):
// a range transcoder. The object's word +0xC, masked with 0xB0, picks the shape: 0x20 copies `t1` bytes first and fills the
// other (t0 - t1) after them; 0x10 with a non-zero t2 goes through the decoder state 0x08B64C80(object + 0x6C) answers (its byte
// +0x1C says whether the table is already up: 0 builds it, virtual slot 0x1C over a 256-byte identity table, sets the flag to 1
// (2 when the table differs from the identity one) and virtual slot 0x18 answers the mapped value of a selector; the bytes at
// +0x4A / +0x48 / +0x4D / +0x95 / +0x75 are the mapped values once the table is up). The source's first byte is tried against
// them in that order and, with at least two source bytes, the second one too; a matched leading byte (or two) is written to the
// destination. Everything after that is the plain shape: fill (t0 - t1) bytes with a1, then copy t1 (minus the bytes already
// taken) from the source.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0890F1C0 (a0 = out, a1 = owner, a2 = key) -> 0 or 1: 0x08B0EC60(frame +0x60, owner) fills a 0x3C-byte record that is copied
// to frame +0x18; a non-zero first word returns 0. 0x089624EC(key) answers its argument, a pair {object +0, counted block +4} (an
// empty one zeroes frame +0x10 / +0x14). Otherwise, under the lock at object +0x6C (0x08B34888 / 0x08B34B24),
// 0x08B2CB18(object + 8, record word +0x10, 0x80) gives a handle, stored at frame +0x10; the block's use count rises four times
// and falls three (releases), a 0x18-byte control block {vtable 0x08CC2F90, counts 1 / 1, handle, object, block} is allocated
// (0x08B62344) at frame +0x14 and 0x08B8E380(frame +0x14, handle, handle) links it. `out` is assigned {frame +0x10, frame
// +0x14} like a shared pointer (a changed block counts up, the old one is released); frame +0x14 is released again. When out's
// first word is non-zero a closure {0x0890EF6C, out, pointer, record word +0x10} is registered with
// 0x08AC0C38(owner, closure pointer, closure, 1), 0x08AC0B50() runs and the answer is 1, else 0.
void func_0890F1C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];    // s5
    const u32 owner = ctx.gpr[5];  // s6
    const u32 key = ctx.gpr[6];    // s1
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0xD0u);
    (void)call(rt, ctx, 0x08B0EC60u, {frame.at(0x60u), owner});
    u32 from = frame.at(0x60u);
    u32 to = frame.at(0x18u);
    for (; from != frame.at(0x90u); from += 0x10u, to += 0x10u) {  // the callee's record, four words at a time
        put(rt, to, word(rt, from));
        put(rt, to + 4u, word(rt, from + 4u));
        put(rt, to + 8u, word(rt, from + 8u));
        put(rt, to + 0xCu, word(rt, from + 0xCu));
    }
    put(rt, to + 8u, word(rt, from + 8u));
    put(rt, to, word(rt, from));
    put(rt, to + 4u, word(rt, from + 4u));
    const u32 record = word(rt, frame.at(0x28u));  // s2 / s7
    if (word(rt, frame.at(0x18u)) != 0u) {         // the record's first word says "already done"
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 pair = call(rt, ctx, 0x089624ECu, {key});  // answers its a0: the pair is the key itself
    const u32 shared = word(rt, pair);                   // s1
    if (shared == 0u) {
        put(rt, frame.at(0x10u), 0u);
        put(rt, frame.at(0x14u), 0u);
    } else {
        const u32 lock = shared + 0x6Cu;
        (void)call(rt, ctx, 0x08B34888u, {lock});
        const u32 handle = call(rt, ctx, 0x08B2CB18u, {shared + 8u, record, 0x80u});  // s2
        (void)call(rt, ctx, 0x08B34B24u, {lock});
        const u32 block = word(rt, pair + 4u);  // s1
        const u32 object = word(rt, pair);      // s3
        if (block != 0u) count_up(rt, ctx, block + 4u);
        put(rt, frame.at(0x10u), handle);
        if (block != 0u) {
            count_up(rt, ctx, block + 4u);
            count_up(rt, ctx, block + 4u);
        }
        const u32 control = call(rt, ctx, 0x08B62344u, {0x18u});
        put(rt, control + 4u, 1u);
        put(rt, control, 0x08CC2F90u);
        put(rt, control + 8u, 1u);
        put(rt, control + 0xCu, handle);
        put(rt, control + 0x10u, object);
        put(rt, control + 0x14u, block);
        if (block != 0u) count_up(rt, ctx, block + 4u);
        put(rt, frame.at(0x14u), control);
        if (block != 0u) release_counted(rt, ctx, block);
        if (word(rt, frame.at(0x14u)) == 0u) {
            // the allocation failed: the object gives the handle back
            const u32 inner_lock = object + 0x6Cu;  // s4
            (void)call(rt, ctx, 0x08B34888u, {inner_lock});
            (void)call(rt, ctx, 0x08B2CE7Cu, {object + 8u, handle});
            const u32 count = call(rt, ctx, 0x08B2D1A8u, {object + 8u});
            if (count == word(rt, object + 0x68u)) (void)call(rt, ctx, 0x08B34CA0u, {inner_lock});
            (void)call(rt, ctx, 0x08B34B24u, {inner_lock});
        }
        if (block != 0u) release_counted(rt, ctx, block);
        (void)call(rt, ctx, 0x08B8E380u, {frame.at(0x14u), handle, handle});
        if (block != 0u) release_counted(rt, ctx, block);
    }
    // out = {frame +0x10, frame +0x14}, a shared-pointer assignment
    u32 control = word(rt, frame.at(0x14u));  // s0
    const u32 previous = word(rt, out + 4u);
    put(rt, out, word(rt, frame.at(0x10u)));
    if (control != previous) {
        if (control != 0u) count_up(rt, ctx, control + 4u);
        const u32 old = word(rt, out + 4u);
        if (old != 0u) release_counted(rt, ctx, old);
        put(rt, out + 4u, control);
        control = word(rt, frame.at(0x14u));
    }
    if (control != 0u) release_counted(rt, ctx, control);
    const u32 pointer = word(rt, out);  // s1's slot: the result
    if (pointer == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, frame.at(8u), pointer);
    put(rt, frame.at(0u), 0x0890EF6Cu);
    put(rt, frame.at(0xCu), record);
    put(rt, frame.at(4u), out);
    (void)call(rt, ctx, 0x08AC0C38u, {owner, frame.at(8u), frame.at(0u), 1u});
    (void)call(rt, ctx, 0x08AC0B50u);
    ctx.gpr[2] = 1u;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08BE476C (a0 = out, a1 = pair, a2 = argument, a3 = extra) -> out: pair is {object +0, counted block +4}. A non-empty pair:
// under the lock at object +0x6C (0x08B34888 / 0x08B34B24) 0x08B2CB18(object + 8, argument, extra) gives a handle h; the block's
// use count rises four times and falls three (releases), a 0x18-byte control block {vtable 0x08CC2F90, counts 1 / 1, h, object,
// block} is allocated (0x08B62344) at frame +0xC and 0x08B8E380(frame +0xC, h, h) links it; frame +8 = h. An empty pair zeroes
// frame +8 / +0xC. Then 0x08BE43B0(frame +0, frame +8) fills a frame pair, a 0xA0-byte object (0x08B62344;
// 0x08BE45C4(object, frame +0, argument, 0) initialises it) and a 0x10-byte control block {vtable 0x08CC6928, counts 1 / 1,
// object} are allocated and stored at out +0 / +4; the object is torn down when that control allocation fails
// (0x08BE427C(object + 0x98, object), 0x08B28BE0(object + 0x6C), 0x08B2C3BC(object + 8), its +4 block released,
// 0x08B64654(object)), 0x08B8E380(out + 4, object, object) links the pair and both frame blocks (+4 and +0xC) are released.
// Returns out.

} // namespace
} // namespace new_batch_main_253_f15
} // namespace gt::game

#define NEW253(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_253_f15::name, gt::ReturnKind::kind)
NEW253(0x0890F1C0u, func_0890F1C0, Word);
