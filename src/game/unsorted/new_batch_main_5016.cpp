
// ===== merged from draft batch 253 (mergedrafts.sh) =====
// New batch, main session 253: five long functions (282-296 instructions) the recompiler emits and nothing had taken, written
// as structured C from `tools.disasm` (every branch target read; a `jal`'s delay slot read as "before the call", only a
// `bnel` / `beql` delay slot as "when the branch is taken"). Drafted, not verified: no gate ran on them here.
//
// The two that had an earlier draft (0x08C21D48, 0x08BCD6A8, from `new_batch_main_42.cpp` at 720e308) were re-read against the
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
namespace new_batch_main_253 {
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
} // namespace new_batch_main_253
} // namespace gt::game

#define NEW253(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_253::name, gt::ReturnKind::kind)

// ===== merged from draft batch 254 (mergedrafts.sh) =====
// New batch main 254: four large functions (956-1204 bytes) the recompiler emits and no src/ file defines or
// registers. Written by hand from `tools/disasm` as structured C; a draft batch, not yet verified by the
// differential gate. Three of them started as the unverified drafts in hot_batch_116 / 117 / 118 ("compared 0 in
// the full gate"), re-read line by line against the asm and fixed where they differed; the input shapes in
// /tmp/claude-1000/shapes_main254.txt are the other half of the work: these functions dereference their
// arguments, so the synthetic generator needs to know what each one points at.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_254 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose result is the v0 the caller's next instruction sees (and the next call is handed).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order):
// what the callee does not take stays as the caller had it.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call(rt, ctx, target, arguments);
}
// The same with the float arguments in f12-f15 as well.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.fpr[0] = result.f0;
    return result;
}
// A virtual call `object->slot(...)`: v1 = object[0], v0 = vtable[slot], the call, a0 = the object.
u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// The compiler's division of a byte distance by an element size: (asm `lui 0xCCCC` / `ori 0xCCCD`) a distance >> 2 is a
// multiple of 5 for 20-byte elements, so the low word of the product is the count (0xCCCCCCCD * 5 = 2^34 + 1).
constexpr u32 kDivideByFive = 0xCCCCCCCDu;
// The same for 12-byte entries (asm `lui 0xAAAA` / `ori 0xAAAB`: 0xAAAAAAAB * 3 = 2^33 + 1).
constexpr u32 kDivideByThree = 0xAAAAAAABu;
// The empty-rep string the libstdc++ copy-on-write strings share (asm `lui 0xA` / `addiu -0x7268`).
constexpr u32 kEmptyStringRep = 0x08D75298u;
// The source location 0x08A5BB7C is called with when an entry's node pointer (entry + 4) is null.
constexpr u32 kEntryAssert = 0x08CB39CCu;

// The `ll/sc` reference-count steps of shared objects (single-threaded here, the host never preempts inside one):
// the decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful sc); true when the
// old value was 1.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
// Releases one use of a shared object: its use count (+4) goes down; when that was the last use the virtual slot
// 8 runs, then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for
// both). An empty object (a null control block) is not released.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}
// What follows 0x08B34888(owner) when one use is dropped: a count of 0 first unlocks, tells the weak holder (+0x34 /
// +0x38, virtual slot 0) and runs 0x08B28BE0 / 0x08B64654; otherwise the count steps down and, when it reaches 0, the
// weak state is taken out (slots 8 and 0 run after the unlock, 0x08B34C1C first when the byte at +0x30 is set).
void lock_drop_use(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    if (word(rt, owner + 0x2Cu) == 0u) {
        call(rt, ctx, 0x08B34B24u, {owner});
        const u32 holder = word(rt, owner + 0x38u);
        if (holder != 0u) {
            call_virtual_at(rt, ctx, holder, 0u, {holder, word(rt, owner + 0x34u)});
            put(rt, owner + 0x38u, 0u);
            put(rt, owner + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {owner});
        call(rt, ctx, 0x08B64654u, {owner});
        return;
    }
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
    u32 dropped_second = 0u;
    u32 dropped_first = 0u;
    if (word(rt, owner + 0x2Cu) == 0u) {
        const u32 weak = word(rt, owner + 0x34u);
        if (weak != 0u) {
            dropped_second = word(rt, owner + 0x38u);
            dropped_first = weak;
            put(rt, owner + 0x34u, 0u);
            put(rt, owner + 0x38u, 0u);
        }
        if (byte_u(rt, owner + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
    }
    call(rt, ctx, 0x08B34B24u, {owner});
    if (dropped_first != 0u) call_virtual_at(rt, ctx, dropped_first, 8u, {dropped_first});
    if (dropped_second != 0u) call_virtual_at(rt, ctx, dropped_second, 0u, {dropped_second, dropped_first});
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08BBFAAC(vector, position, count, value): the libstdc++ vector<20-byte element>::insert(position, count, value)
// for the element {string pointer +0, inner vector of 16-byte records at +4 (begin, end, capacity), word +0x10}.
// Nothing when count == 0 (v0 is left as it came in).
// With room: the value is copied to the frame element at sp + 0x10 (string by 0x08B9432C, inner vector duplicated
// through 0x08B35DA0 / 0x08BBEC68, word at +0x20), the elements after the position move up by count
// (0x08BBF7E8 for the tail, then string 0x08B957D8 + inner-vector 0x08BBECF0 assignments plus the word, backwards)
// or, when fewer follow, 0x08BBF8CC / 0x08BBF9B8; 0x08BBEED0 fills the gap; the frame element's inner vector is
// destroyed (0x08BBEBE4) and freed (0x08B35254) and its string released (0x08B60804, then 0x08B93554 unless it is
// the empty rep 0x08D75298). v0 = 0x08D75298, or the release's result when the string is not the empty rep.
// Full: size + max(size, count) elements (beyond 0x0CCCCCCC = 0x08B5ADDC(0x08CA0DC4); 0x08B35DA0 allocates),
// 0x08BBF640 / 0x08BBF554 / 0x08BBF640 build the new range, 0x08BBF734 destroys the old one, 0x08B35254 frees it
// (a0 = block) and begin / end / capacity are updated; v0 = the new capacity.
// The /20 and /5 steps are the compiler's multiply: (bytes >> 2) is a multiple of 5, so the low word of
// (n * 0xCCCCCCCD) is n / 5.

// ---------------------------------------------------------------------------------------------------------------------
// 0x08874C04(self, a1, text): the record at self + 0x14 is prepared from `text` ("name:sub%extra"). With bit 0 of
// the halfword at holder + 0x26 set, a 0x68-byte object is built (vtables 0x08CBFB30 then 0x08CBFAF0, the two
// empty-string reps 0x08D752A4 at +0xC / +0x10, +0x24 / +0x25 cleared and bit 16 of the word at +0x24 cleared) and
// put into the holder's shared pointer at holder + 0 / +4 through a 0x10-byte control block (vtable 0x08CBFBB0,
// counts 1 / 1) and 0x08B8E380; the replaced control block's uses are released (counts at +4 and +8, slots 8 and
// 0xC). Then the text is split at the last ':' (0x3A) and the last '%' (0x25): the part before the ':' goes to
// sp + 8, the part after the '%' to sp + 0x28, and the middle part to sp + 0x48. When sp + 8 equals the literal at
// 0x08C9F99C and 0x0886AF64(a1) is non-zero, sp + 0x108 = formatted(sp + 0x108, 0x08C9F9A4, middle) and
// sp + 0x188 = formatted(sp + 0x188, 0x08C9F9B8, middle); the object then stores a1's results from 0x0886B0A4 (at
// the holder's +8) and 0x0886B0C8(a1, 0) (at +4), sets bit 16 of the holder's +0x24, and copies the alternate
// (byte +0x24 = 2, strings at +0xC / +0x10 through 0x08B35F60 / 0x08B945C4) or just the middle part (byte = 1, at
// +0xC). Ends 0x08B99268(self + 0x14) and 0x0886BC14(a1); v0 = 1.

// ---------------------------------------------------------------------------------------------------------------------
// 0x0894106C(self, a1, first_word, second_word, mode, f12 = x, f13 = y, f14 = z, f15 = angle) -> 0: the object's
// frame setup. With state = self[2] and spec = self[3], 0x089545BC fills the 5-word vector at sp + 8; for mode 2 / 1
// the offset spec->+0 / -spec->+0x70 is rotated by 0x08B498AC(angle) into x and y. The vector {x, z, -y} with the two
// words goes to the virtual slot 8 of the object at self[5] (when set); state +0x10 / +0x14 / +0x18 / +0x690 / +0x694
// and the cells +0x6FC / +0x700 / +0x704 are set and 0x0893C3E4 / 0x08954870 run. For the four records
// 0x08955300(self, i): a position from the transform 0x0893C780, the record's bytes +0xE9..+0xED and floats +0xBC /
// +0xD0 from the transform's fields (0x08954618 / 0x08954670 / 0x08954688); the counts go to state +0x69D / +0x69E and
// bit 4 of state +0xC is cleared. A second pass sets each record's floats +0x54 / +0x58 / +0xCC / +0x10 / +0x14 /
// +0x18 / +0x1C / +0xC from spec through 0x0894E9B4 / 0x0894E714 / 0x0893D0F4 / 0x0893D064. Then 0x08945F6C(self, 1),
// the angle 0x08B4A430(spec->+0x60 - +0x64, spec->+0x18) added to state +0x6FC, 0x0893C3E4 again, state +0x18 from
// spec->+0x5C / state->+0x3C, 0x08954870 and the copies into state +0x764.. / +0x770; unless the byte state +3 is 4,
// 0x0895A004(self[0], byte state +0).

// ---------------------------------------------------------------------------------------------------------------------
// 0x08BC9A34(result, owner_arg, a, b, t0): the shared-object construction of 0x08BD25E4 for a 0xA4-byte object
// (vtable 0x08CC5200, +0x30 = 0x08BC7ED8, +0x38 = owner_arg, members at +0x20 / +0x28 / +0x2C / +0x34 / +0x80..
// cleared) whose two 0x20-element members (+0x3C, +0x5C) are built by 0x08B3767C(member, 0x20, 0x08CA0F38 /
// 0x08CA0F40, 0x089312DC(a, b)); the owner O = *(t0) is counted under its own lock 0x08B34888 / 0x08B34B24 (three
// times, one of them after result[0] = object; the 0x14-byte control block has vtable 0x08CC5240, counts 1 / 1,
// +0xC = object, +0x10 = O, and gets the fourth count). result[1] = control, then the incoming count drops through
// the lock (O + 0x2C, weak holder +0x34 / +0x38, byte +0x30, 0x08B34C1C, 0x08B28BE0, 0x08B64654) three times: before
// the "no control block -> virtual slot 4 on the object" check, and twice around 0x08BBD79C(result + 4, object + 0x20,
// object). v0 = result.

// ---------------------------------------------------------------------------------------------------------------------
// 0x08C366E8(first, last, depth): the quicksort loop over an array of 12-byte entries {string +0, node +4, byte +8}.
// The order is the node's key at +0x14 (`slt`), then the strings at +0 (0x08B35FD8); an entry whose node is null goes
// through 0x08A5BB7C(0x08CB39CC) first. Sixteen entries or fewer return (v0 = 1, the leftover of the size test); with
// depth 0 the range is handed to 0x08C36494(first, last, last). Otherwise each round takes depth - 1, picks the median
// of first / middle / last-1 (copied into the frame element at sp: word +0, 0x08AAE214(sp + 4, pivot + 4), byte +8),
// partitions [first, last) around that copy with 0x08C35D44 (v0 = the cut), releases the copy (0x08A5B9EC(sp + 4)),
// sorts [cut, last) recursively with the reduced depth, moves last to cut and repeats while 17 entries or more
// remain; the round whose counter reaches the incoming depth hands the rest to 0x08C36494 instead (v0 = that call's
// result, as the asm leaves it, and v0 = the round counter when the range ran short first).
bool entry_less(Runtime &rt, AllegrexContext &ctx, u32 left, u32 right) {
    u32 left_node = word(rt, left + 4u);
    if (left_node == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {kEntryAssert});
        left_node = word(rt, left + 4u);
    }
    u32 right_node = word(rt, right + 4u);
    if (right_node == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {kEntryAssert});
        right_node = word(rt, right + 4u);
    }
    const s32 left_key = signed_of(word(rt, left_node + 0x14u));
    const s32 right_key = signed_of(word(rt, right_node + 0x14u));
    if (left_key < right_key) return true;
    if (right_key < left_key) return false;
    return signed_of(call(rt, ctx, 0x08B35FD8u, {word(rt, left), word(rt, right)})) < 0;
}

} // namespace
} // namespace new_batch_main_254
} // namespace gt::game

#define NEW254(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_254::name, gt::ReturnKind::kind)

// ===== merged from draft batch 256 (mergedrafts.sh) =====
// New batch 256 (main session): functions emitted by the recompiler that no src/ file defines or
// registers, and that the gate never reached with useful inputs. Written by hand from `tools/disasm`
// as structured C; this is a draft batch, not yet verified by the differential gate.
//
// The four candidates of this batch were 0x08BB35FC, 0x08BB4C74, 0x08B63BEC and 0x0894FE10. The first
// two are one template body twice: a vector/array insertion whose grow path inlines a custom pool
// allocator (`_M_refill`/`_M_allocate_chunk`: freelist buckets at +0x14..+0x24 of a global state block,
// chunk splitting, a sorted chunk list) — statically linked libstdc++ internals, ~120 instructions of
// allocator bookkeeping, not reproduced here. 0x08B63BEC is a 318-instruction recursive-descent
// state machine of the same library region (its callees are the 0x08B6xxxx helpers, and it compares
// 0x432B2B00 / 0x474E5543: the "C++" and "GNUC" four-byte tags). Both are library code, and a
// hand-written version of either could not be shown to be faithful by reading. Left recompiled.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_256 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call with float arguments ($f12, $f13) and a float result ($f0).
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<float> arguments) {
    return call_guest(rt, ctx, target, {}, arguments).f0;
}
// Absolute value the way the asm does it (`c.lt.s f, 0; neg.s`): a NaN keeps its sign bit, which
// `fabsf` would clear.
float magnitude_of(float value) { return value < 0.0f ? -value : value; }

// 0x0894FE10 (a0 = object, a1 = float* ratio out, a2 = byte* flag out, a3 = float* value out,
// t0 = float* other out, f12 = an input float): the object's two per-car ratios, normalised.
//
// Evidence and shape, from the asm: the object's data object is at word +8 (`lw s4, 8(a0)`) and the
// record at word +0xC; when the sum of four values at +0x54 of 0x08955300(a0, i) is zero, or when the
// scale at data+0x6C4 does not exceed 2.777 (0x4031C71D), the function stores +0.0 through a1, a zero
// byte through a2, data+0x520 through t0, leaves a3 alone and returns 0. Otherwise it builds two
// ratios (`f21` = scale * sine(...) / word+0 of the record, `f20` = sum / (scale * 4)), writes
// `f20` through a3, a floor/ceiling flag through a2, the atan2-based angle through t0 when one ratio
// dominates, and finally a clamped 0..2 gain through data+0x564 before calling 0x0895B8C4(a0, a1's
// value); it returns 1. The four gain curves come from the float table at 0x08CF2F54 (+0x10..+0x2C,
// with the words at +0xC, +0x18 and +0x24 selecting the curve shape).
//
// `f13` is an input of the two paths that reach the linear gain (they never write it): it is the value
// that gets clamped to 0..1 there, so it is read from the entry context and kept in `value`.

} // namespace
} // namespace new_batch_main_256
} // namespace gt::game

#define MAIN256(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_256::name, gt::ReturnKind::kind)

// ===== merged from draft batch 257 (mergedrafts.sh) =====
// New batch, main session 257: long functions the recompiler emitted that no earlier batch took, written by hand as
// structured C from `tools.disasm`. Drafts only: every one is still unverified until the differential gate runs it.
//
//  0x0881FEF4  walks the scene behind an object and fills an output block (started from the draft of commit 69238b3 and
//              re-read against the asm: the mode guard there is inverted, and the last smart-pointer release leaves v0
//              as the original does).
//  0x08815DBC  a per-frame display update of an object: a mode change through the vtable, three slot updates, a
//              countdown counter, the digits, then the value blocks.
//  0x08B6683C  the two-operand soft-float core of the statically linked libgcc: a stack record per operand shape, its
//              single rounding helper 0x08B685B0, and errno (EDOM / EINVAL) at the record's exception word.
//
// v0 (and v1 where the original answers a pair) is left as the original leaves it on every exit: the last call's result
// where the original ends with a `jal`, the address it compares against where it ends with a `lui`/`addiu`, the record's
// pair, or the caller's v0 on an early return.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_257 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, target, arguments).v0;
}

// The usual release of a smart-pointer slot: nothing when it holds the static block 0x08D74FD0, else 0x08B60804 decides
// (a count; 0 or less releases) and 0x08B8542C releases with `extra` as its second argument. v0 is left as the original
// leaves it: the constant address it compares first, then the count (while it is positive), then the release's result.
void release_slot(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 extra) {
    const u32 value = word(rt, slot);
    const u32 block = value - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (block == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, extra});
}

// --- 0x0881FEF4: a1 = a mode (below 5 does nothing: the `slti`/`bnez` at the head jumps to the epilogue), a2 = the output
// block (a pointer at +0 and four smart-pointer destinations at +4 / +8 / +0xC / +0x10). The object at *(a2) is asked for a
// 16-byte value through its vtable slot +0xC, which is converted (0x08B88F44) and parsed into a 0x3C-byte block on the
// frame (0x08B10204). A non-zero first word takes the 0x08A40C14 path; a zero one walks the scene (0x08A32A94, 0x08A32350,
// 0x08B35254, 0x08A40C24, 0x08A5B9EC). Then *(a2)+4 is looked up (0x08A76ABC) and its virtual +0x70 read (0x08A40CF8,
// 0x08A41258), *(a2)+8 the same way (0x08A5BAD8), and the count from 0x08A40BF8 is handed to 0x0881FAF8 with the block at
// +0x34. For every element an identifier pair (0x08930170) and a float (virtual +0x54) go to 0x0881FB28 against the record
// at +0x48. The frame's smart pointers are released at the end.
// The three level slots reset to zero (0x0880FAC takes the slot, the value and a level index 2 / 1 / 0).
void reset_slots(Runtime &rt, AllegrexContext &ctx, u32 self) {
    call(rt, ctx, 0x08810FACu, {self, word(rt, self + 0x6Cu), 0u, 0u, 0u, 2u});
    call(rt, ctx, 0x08810FACu, {self, word(rt, self + 0x68u), 0u, 0u, 0u, 1u});
    call(rt, ctx, 0x08810FACu, {self, word(rt, self + 0x64u), 0u, 0u, 0u, 0u});
}
// The tail both non-early exits share: the shown mode byte (+0xC) becomes the state's mode word's low byte, the shown flag
// byte (+0xD) the state's flag byte; v0 is the mode word.
u32 finish(Runtime &rt, u32 self, u32 state) {
    const u32 mode = word(rt, state + 0x110u);
    rt.memory().store8(self + 0xCu, static_cast<std::uint8_t>(mode));
    rt.memory().store8(self + 0xDu, static_cast<std::uint8_t>(rt.memory().load8(state + 0x108u)));
    return mode;
}

// --- 0x08815DBC: a0 = the object (its byte at +0xC is the shown mode, +0xD the shown flag, +0x23C / +0x5C / +0x60 / +0x64 /
// +0x68 / +0x6C / +0x88 the display blocks, +0x20 a running value, +0x26C the last time and +0x270 / +0x274 / +0x278 three
// counters), a1 = the state block (its word +0xA8 is the mode, +0x8C the time, +0x90 a scale, +0x94 / +0x98 / +0x9C three
// session counts, +0xB0 the level, +0x108 a flag byte, +0x110 a mode word). A mode change goes through 0x0880F6B0 (when the
// state asks for mode 1) or 0x0880F7E0; the three +0xD0 / +0xD4 / +0xD8 blocks take the time (0x08810010); a countdown at
// +0x278 is restarted from the time delta (level / 10); the digit count at +0x274 is advanced with 0x0880DBCC (counting
// down from 9) or 0x0880DC94 (counting up); then the two value blocks are shaped by 0x08812198 from the session counts,
// the three +0x6C / +0x68 / +0x64 slots are set (0x08810FAC, only on a mode change), the +0x20 value grows by the session
// count and 0x08A69B3C / 0x08969160 / 0x08A7BFD0 produce one more block that 0x08812198 takes.
//
// v0: the sign-extended byte the last early exit compared (the shown mode), or the state's mode word at +0x110.

// --- 0x08B6683C: a two-operand 64-bit soft-float core of the statically linked runtime (FINDINGS: the 0x08B6xxxx range
// holds the "soft-float / 64-bit code", func_08B66E88 / func_08B6728C / func_08B6EF68). a0/a1 is the first 64-bit operand,
// a2/a3 the second, and the global 0x08C96698 a mode: -1 leaves the work to 0x08B685B0 alone, 0 takes the plain rounding,
// 2 raises the exception. 0x08B685B0 rounds the two operands and returns the pair; the frame holds the record
// {+0 selector, +4 the constant table 0x08CB5E38, +8/+0xC operand one, +0x10/+0x14 operand two, +0x18/+0x1C the result
// pair, +0x20 the exception word} that 0x08B6E524 finishes. What the helpers do is read off their call sites (none of them
// is named here): 0x08B6E27C / 0x08B6E4FC test a pair (zero / equal), 0x08B71980 and 0x08B71BD0 an operand's sign,
// 0x08B71394 / 0x08B71A08 / 0x08B6E52C round, 0x08B71720 builds a seed pair, 0x08B77D40 gives the errno location. The
// constant pairs 0x08CB65E0 .. 0x08CB65FC are seeds and limits.
//
// Every exit answers the recorded pair: v0 = +0x18, v1 = +0x1C (or the initial 0x08B685B0 pair on the early returns).

} // namespace
} // namespace new_batch_main_257
} // namespace gt::game

#define NEW257(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_257::name, gt::ReturnKind::kind)

// ===== merged from draft batch 258 (mergedrafts.sh) =====
// New batch main 258 (main session): functions the recompiler emitted that no src/ file defines or registers. Written by
// hand from `tools.disasm` as structured C; a draft batch, not verified by the differential gate yet.
//
// Drafted: 0x08962AC0 (a shared-pointer pair assignment), 0x08A8D574 (the scope walk behind func_08A8DAB4, a vector
// append then a tail jump here).
// Skipped: 0x08C661C4 — a formatting path through a global table and facet-like objects: it resolves 0x08D77484 /
// 0x08D77498 through 0x08B5C2B0, indexes the result, calls virtual slots 0x10 / 0x14 / 0x18 / 0x8 / 0xC of the looked-up
// objects and keeps their -0xC / -0x4 headers (0x08B6461C, 0x08C742D8, 0x08C74884, 0x08C75524, 0x08B60804); a 0x100-byte
// buffer filled 0..0xFF, compared with 0x08B36170 and copied with 0x08B79A88 feeds two further 0x08B64C80 lookups. The
// lifetimes of those facet pointers could not be pinned down by hand, so it is left for a pass that can check them.
// Skipped: 0x089F1AEC — a matrix build: ~90 float multiplies/adds whose operands are reused across f16..f31, several of
// them in the delay slots of the three 0x08A06E94 calls and two 0x089A8B68 / 0x089A8B80 answers, then four 0x089641C4 row
// writes and a virtual slot 0x10C call with six arguments. Transcribing that arithmetic without the gate risks a silent
// value difference that only shows in the callee's writes, so it is left for a pass that can compare it.
//
// The input shapes the synthetic generator needs are in /tmp/claude-1000/shapes_main258.txt (as requested for this
// batch); `config/synth_shapes.txt` takes one struct per address, so the other argument registers of each of these two
// functions fall back to the generator's own arena layout.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_258 {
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

// --- 0x08962AC0: the reference counting of the shared-pointer control blocks --------------------------------
// libstdc++'s counted base: the counter at +4 is the use count, the one at +8 the weak count, and the block's vtable
// holds the dispose routine at +8 and the destroy routine at +0xC. The asm's ll/sc pair is one increment or one
// decrement here; both leave v0 = 1 (the successful `sc` answer, the `addiu v0, zero, 1` of the retry loop), which the
// exit paths below hand back untouched, so both helpers keep ctx.gpr[2] current.
void add_reference(Runtime &rt, AllegrexContext &ctx, u32 control) {
    put(rt, control + 4u, word(rt, control + 4u) + 1u);
    ctx.gpr[2] = 1u;
}
// One decrement; when the use count falls from 1 the block's dispose slot runs and the weak count is decremented too,
// and a weak count falling from 1 runs the destroy slot.
void release_reference(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    const u32 uses = word(rt, control + 4u);
    put(rt, control + 4u, uses - 1u);
    ctx.gpr[2] = 1u;
    if (uses != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, control) + 8u), {control});
    const u32 weaks = word(rt, control + 8u);
    put(rt, control + 8u, weaks - 1u);
    ctx.gpr[2] = 1u;
    if (weaks == 1u) call_indirect(rt, ctx, word(rt, word(rt, control) + 0xCu), {control});
}

// 0x08962AC0 (out = a0, self = a1, source = a2): assigns the two shared pointers the source pair names to `out`, the
// pair's first word through func_08BE476C(out + 0x10, self, source[0], 0x80) and the second through the member at
// self + 8. out's four words are zeroed first. A set source[0] stores the new pointer, moves the reference from the
// temporary when out[1] did not hold it already (otherwise the temporary's own reference is released), releases the
// block it replaced and finally releases the temporary's reference. A set source[1] rebuilds the member: func_089625E0
// fixes the pointer, a 0x18-byte control block (vtable 0x08CC2FA8, use and weak count 1, the pointer at +0xC, the
// member's pointer at +0x10, its old control block at +0x14) comes from func_08B62344, func_08B8E380 fills out + 8..+0xC
// through func_08BE449C(out + 8, temporary pair at sp + 0, source[1], member + 8) and the replaced control block is
// released. The old block's counts are the asm's own: three increments and three releases around the allocation.

// --- 0x08A8D574: the symbol-scope lookup of the vector append --------------------------------------------------
// func_08A5BAD8(dst, *(src)): the asm's assignment, skipped when dst is the very object src names (the
// `beql s6, v0` / address compare the compiler leaves at every member assignment).
void assign_holder(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    if (destination != source) (void)call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, source)});
}
// func_08A759E0(out, vector, 0) builds a holder for item 0 (func_08A6972C), its word is read before func_08A69D68
// destroys the temporary, and the word is compared with the type's empty rep.
bool probe_first_item(Runtime &rt, AllegrexContext &ctx, u32 out, u32 vector, u32 empty_rep) {
    (void)call(rt, ctx, 0x08A759E0u, {out, vector, 0u});
    const u32 found = word(rt, out);
    (void)call(rt, ctx, 0x08A69D68u, {out});
    return found == empty_rep;
}

// 0x08A8D574 (owner = a0, vector = a1, mode = a2): the work func_08A8DAB4 hands over after it appended one item to the
// vector at owner + 0x14. A temporary holder (sp + 0x3C) starts empty (func_08A5BAB8 with the empty rep 0x08CF6ED8).
// Item 0 of `vector` is probed twice: when its word is one of the two empty reps (0x08CF6F04, then 0x08CF6F18) the
// temporary takes owner + 0x24 or owner + 0x20 through func_08A5BAD8. Otherwise the scope at owner + 0x20 goes into the
// key's holder (func_08AAE3A8) and is walked: while the scope's table at +0x24 (func_08C2B010) has no entry for item 0
// the walk moves to the parent (func_08AAE358, only while the vector holds two or more items) and ends at a null scope.
// An entry found is taken as the temporary (its word at +0x14) and, when that word's +0x14 is 8, the item is inserted
// with func_08A8D308(sp + 0x2C, owner, key, item, mode) and becomes the temporary.
// The result holder (sp + 0x40) then starts empty (func_08AAE204); an empty temporary makes its source owner + 0x20 and
// walks every item from 0, a filled one starts at item 1 and has its virtual slot 0x18 called once more at the end. Each
// step inserts through func_08A8D308 and asks the temporary's virtual slot 0x18 (a holder written at sp + 0x44 / sp) to
// move on. Finally the result goes back into owner + 0x20 (func_08A5BAD8, unless empty or its own address) and both
// temporaries are released (func_08A5B9EC); v0 is that last release's. A null scope in either walk is reported through
// func_08A5BB7C (0x08CB1D54 on the walk, 0x08CB1D60 on the temporary) and read through anyway, as the original does.

} // namespace
} // namespace new_batch_main_258
} // namespace gt::game

#define NEWMAIN258(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_258::name, gt::ReturnKind::kind)

// ===== merged from draft batch 259 (mergedrafts.sh) =====
// New batch 259 (main session): functions no src/ file defines or registers, written by hand from
// `tools/disasm` as structured C. This is a draft: the differential gate has not run on it yet.
// Delay slots are read as "before the branch / call"; v0 (and f0 where the original ends with it)
// is what the asm leaves on every exit. s0-s7 / fp / ra and f20-f31 are callee-saved: the bodies set
// them where the asm sets them and put the caller's values back.
//
// Two of the four addresses this batch was given are left out, both libstdc++ library code (AGENTS.md: the
// statically linked SDK/libstdc++ is kept as asm until the game code is done, and neither pasted nor guessed):
//   - 0x08B6300C: a vtable member (its address appears only as a slot of the .rodata table at 0x08CDC024, next to
//     the 0x08B62674..0x08B62EA0 members and the `St9exception` / `St13...` typeinfo names) and only in .eh_frame;
//     no `jal` or `j` in .text reaches it. A 20-block `num_get`-shaped state machine over iterator pairs.
//   - 0x08C6A6C0: likewise a vtable member, slot 0x08CDB960 of the 0x08C59xxx / 0x08C6Axxx locale-and-istream
//     cluster (0x08C5AC7C's comment already calls that key a locale facet). Same shared-block maze; a faithful
//     structured rewrite is not something this draft can stand behind without the gate.
// Both need their input shapes (iterator pairs, facet objects) before they can ever be compared; skipping them
// here keeps the batch's two verified-able bodies honest.
//
// Static audits of the two bodies below (`tools.frame_audit` 0 wrong, `tools.literal_check` 0 missing):
//   - `tools.sp_loads`: the two `lw $s0, 4($sp)` at 088D85C0 / 088D8664 are modelled — s0 is the word at sp + 4,
//     which 0x08B8E380 may have written, and the C++ re-reads it from the frame (`word(rt, slot4)`).
//   - `tools.arg_reads`: 0x08B2CB18's a3 / t0 and 0x08B8E380's a3-t3 are the two known harmless kinds: the first is
//     the same three-argument call the already decompiled 0x0890F1C0 makes, the second only spills the registers it
//     is handed into its own frame (a va-list prologue) and the harness ignores that dead stack.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_259 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set the way the original's `jal` finds them: afterwards v0 / v1 /
// f0 are the callee's (a callee that never writes v0 hands the previous one back).
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void copy3(Runtime &rt, u32 destination, u32 source) {
    for (u32 at = 0u; at < 0xCu; at += 4u) put(rt, destination + at, word(rt, source + at));
}

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them (a callee may read them) and the
// caller's values come back.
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

// f20-f31 are callee-saved too.
class SavedFpr {
public:
    explicit SavedFpr(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFpr() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFpr(const SavedFpr &) = delete;
    SavedFpr &operator=(const SavedFpr &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// The reference-count word at object + 4 (an `ll`/`sc` pair in the original, one retry loop each; the case runs
// single-threaded, so one read-modify-write is the same sequence).
void add_ref(Runtime &rt, u32 object) {
    const u32 count = word(rt, object + 4u);
    put(rt, object + 4u, count + 1u);
}
// Returns the count as it was before the decrement (the original compares the value the `ll` returned).
u32 release_ref(Runtime &rt, u32 where) {
    const u32 count = word(rt, where);
    put(rt, where, count - 1u);
    return count;
}
// The shared-owner release the original inlines everywhere: the first count reaching zero runs vtable slot +8 with
// the object, the second one slot +0xC; the table is re-read for the second call.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (release_ref(rt, object + 4u) != 1u) return;
    u32 table = word(rt, object);
    call_indirect(rt, ctx, word(rt, table + 8u), {object});
    if (release_ref(rt, object + 8u) != 1u) return;
    table = word(rt, object);
    call_indirect(rt, ctx, word(rt, table + 0xCu), {object});
}

// 0x088D81C4 (a0 = object): resource-load loop. 0x08B28C44(object + 0x6CC) runs first every round; a nonzero word at
// object + 0x14 opens the body, and the byte at object + 0x6F8 ends the loop (its value is v0). The body builds the
// name "crs/" at sp + 8, loads object + 4 with 0x088D5FDC(object + 4, sp + 0xC, 0x3C), resolves the name through
// 0x08B0EC60 into a 0x3C-byte record at sp + 0x90, and takes the word at +0 / the one at +0x10 of its copy: with the
// first one zero the second one is the value that goes on. The two words at object + 0x6B4 / + 0x6B8 are reset and
// the old owner released; a nonzero value then looks up the entry at object + 0x6A4 (0x089624EC returns it), locks
// the node at +0x6C, fills a 0x80-byte block at node + 8 (0x08B2CB18) into a new 0x18-byte holder (vtable
// 0x08CC2F90), and moves the pair into the two slots with their reference counts. Everything else is bookkeeping:
// 0x08B8E380(&slot, pointer, pointer), 0x088FE08C(object + 0x18, sp + 8, +0x6B4, value), 0x088D6048(object + 4,
// sp + 8, 0x40), object + 0x640's 0x088E6A9C, the two words at +0x6C0 / +0x6C4 into +0x20 / +0x24 of *object+0x130,
// and 0x088FF228(object + 0x14, sp + 8).

// 0x088C8AE8 (a0 = object, f12 / f13 = two limits): fills a grid of 12-byte records from the object's blocks.
// 0x088D2C30(object + 4, kind) selects the two record kinds (6 or 2 for the first, 6 or 1 for the second; 9 resp. 8
// when the probe answers nonzero). The row pitch is the constant 5.0 at object + 0xAC8 (at least 1), the column pitch
// at +0xAC4, and the records go to object + 0x250 with the count at +0xACC (capacity 0x8C; a full array drops the
// rest). 0x088D32E0(record, object + 4, kind, value) builds a record; 0x08B4AA68 / 0x08B4AA34 subtract / add 3-float
// vectors, 0x08B4A720 returns the squared length, 0x08B4A5E8 scales in place and 0x088C896C(object, vector) takes
// each result. v0 is 0, except on the early exit of the row-count clamp (the value just stored) and the two early
// returns that zero the byte at object + 8.

} // namespace
} // namespace new_batch_main_259
} // namespace gt::game

#define NEW259(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_259::name, gt::ReturnKind::kind)

// ===== merged from draft batch 260 (mergedrafts.sh) =====
// New batch 260 (main session, draft): functions no src/ file defines or registers, written by hand from
// `tools/disasm` as structured C. Not verified by the differential gate yet.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_260 {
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
// A guest call whose float argument(s) and float result ($f0) matter; v0 keeps the callee's as well.
u32 call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
float float_call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                 std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// 0x08A4EE1C (a0 = object, a1 = a two-word kind descriptor, a2 = a flag byte): the per-frame update of the state row at
// +0x90. The kind at info+0 picks the path; each path moves the row by a step taken from the object's own fields, calls the
// row helpers (0x08A4CEDC / 0x08A4CF24 move it and answer a status, 0x08A4E6F4 resets, 0x08A4EE08 sets its flag) and, on
// the common path, appends one 16-byte entry to the ring at +0x98 (count at +0x9C, step at +0x20/+0x24, interpolation
// factors f21/f22) before asking 0x08A4CEDC once more. v0 = the final mode test on the word at +0x58, 0 on every earlier
// return (the asm ends every one of them with `a0 = 0`).

// The compiler's virtual call: v0 = the vtable (object[0]), the callee = vtable[offset], a0 = object.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[2] = table;
    const GuestResult result = call_guest(rt, ctx, function, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The 4x4 matrix 0x08B4E648 writes: identity with (x, y, z, 1) in the last row.
void put_matrix(Runtime &rt, u32 at, float x, float y, float z) {
    put_float(rt, at + 0x00u, 1.0f);
    put_float(rt, at + 0x04u, 0.0f);
    put_float(rt, at + 0x08u, 0.0f);
    put_float(rt, at + 0x0Cu, 0.0f);
    put_float(rt, at + 0x10u, 0.0f);
    put_float(rt, at + 0x14u, 1.0f);
    put_float(rt, at + 0x18u, 0.0f);
    put_float(rt, at + 0x1Cu, 0.0f);
    put_float(rt, at + 0x20u, 0.0f);
    put_float(rt, at + 0x24u, 0.0f);
    put_float(rt, at + 0x28u, 1.0f);
    put_float(rt, at + 0x2Cu, 0.0f);
    put_float(rt, at + 0x30u, x);
    put_float(rt, at + 0x34u, y);
    put_float(rt, at + 0x38u, z);
    put_float(rt, at + 0x3Cu, 1.0f);
}

// 0x0891F110 (a0 = entity, a1 = the asset object the index is resolved on, a2 = a step record: a float at +0 and a signed
// word at +0xC, a3 = an index, signed): advances the entity's phase counter (+0x23C) through 0..3 with the height at
// +0x238 as the timer, blends the two table rows the phase picks out of 0x08CF27B4 (7 floats each) by a 0..1 factor, writes
// them to +0x21C..+0x234 and rebuilds the entity's transform at +0x10 from the referenced node's own two vectors. When the
// index does not resolve, the transform row at +0x1E4 is cleared instead. v0 is left as the last call left it.

// The string helpers' release (the block at 0x08A9D3CC and its ten repeats): a temporary is one word, its buffer; the
// buffer's header sits 0xC bytes below it and the shared empty buffer (0x08D74FDC) is never released. 0x08B60804 drops a
// reference and answers the count; only a non-positive count needs 0x08B8542C to free the buffer (a1 is scratch space).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 scratch) {
    const u32 buffer = word(rt, slot);
    const u32 header = buffer - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// 0x08A9D2D8 (a0 = object, a1 = the name string object, a2 = a pointer to another string object): splits the name along its
// last '/' (0x08BFD224) and '.', keeps the directory in the second temporary and the base name in a third, and resolves it
// through 08A9C7B8 / 08A5BAD8 into the object at sp+0x40; when that has entries, 08A9C1C0 consumes them. v0 = 1 when the
// name was already accepted (0x08A9C778) or the entry list was consumed or the last step produced nothing, else 0.

// 0x08AF3870 (a0 = output object, a1 = the node/camera object, a2 = a vertex count, a3 = the vertex array, t0 = a
// transform matrix): fits the counted vertices into four passes. Each pass builds a view matrix (0x08B509EC) from the
// floating box the previous pass shrank, projects every vertex through it (0x08B4ACE0) keeping the two extreme (x/-z,
// y/-z) vertices, turns those extrema into two projection scales (0x08AF3270) and shrinks the box toward the centre at
// +0x58. The object's own two vtable calls fill the matrices at 0xB0 / 0xF0; the final pass writes the view at +0x60 and
// copies the matrix at 0xF0 into +0x20.

} // namespace
} // namespace new_batch_main_260
} // namespace gt::game

#define NEW260(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_260::name, gt::ReturnKind::kind)

// ===== merged from draft batch 261 (mergedrafts.sh) =====
// Main-session batch 261: the two vector-insert bodies 0x08BB35FC / 0x08BB4C74 (same instruction sequence, two
// template instantiations: only the word-copy helper, the walk helper and the .rodata slot holding the pool's
// once flag differ), written as structured C from `tools.disasm`.
//
// What they are, from the asm: `std::vector<4-byte item, GT's block allocator>::insert` at a position. The
// object is {begin +0, end +4, end-of-storage +8}. Room left: the last element is copied onto `end`, `end` is
// advanced, the tail [at, end-1) is moved up with 0x08B79BAC and *value lands at `at`. Full: the new storage is
// 1 element (empty) or twice the size (0xFFFFFFFC bytes when the doubling overflows, and a size of 0x3FFFFFFF
// reports through 0x08B5ADDC(0x08CA0A48) first), taken from the 8-byte block pool at 0x08D75F5C; the head
// [begin, at) is copied in, *value follows it, the tail [at, end) after that, the old range is walked
// (0x08BB1C1C, a no-op loop) and the old block is given back to the pool; then begin = new, end = the second
// copy's answer and end-of-storage = new + capacity bytes, which is also v0.
//
// The pool (its layout is read off these two functions and their siblings 0x08BB13D4 / 0x088B3460 / 0x088B2770):
// +0/+4/+8 is a plain vector of chunk pointers, +0x0C is the free-list sentinel (its first word is itself, its
// second the block count 0), +0x14 the list hint, +0x18 the block limit (0x1001, grown by half on each refill),
// +0x1C blocks handed out, +0x20 blocks in use, +0x24 their peak. A block record is {next +0, 8-byte blocks +4,
// payload +8}; the list is circular and ordered by address, and a refill coalesces the new chunk with its
// neighbours. The lazy initialiser runs on the once object 0x08D75F50 (guarded by 0x08B6441C / 0x08B64494) and
// registers 0x088B8234 through 0x08B77B1C.
//
// Not written: 0x08C66844 and 0x08C67F3C (306 instructions each, one body with a single callee swapped:
// 0x08C6F354 / 0x08C6F250). They are libstdc++'s formatted-output path, and three things in them cannot be
// reproduced faithfully from the asm alone by reading:
//  - four data-dependent stack buffers (`subu sp, sp, v0`), sized from the call's precision argument ([a2+4],
//    clamped to 6 only when negative), from a length 0x08B64C80 answers, twice that, and from the field width
//    ([a2+8]) again inside the padding loop that jumps back to 0x08C66A58 - each iteration moves sp, so the
//    decompiled body has to keep ctx.gpr[29] in step by hand;
//  - a call graph that only runs on live objects: [a1] is an object reached through its vtable (+0x18, +0x1C,
//    +0x30), [a2+0x6C] is a locale whose facet table (+0xC + 4 * index from 0x08B5C2B0) is lazily built with
//    0x08B62344 / 0x08C661C4 / 0x08B5C2F8, and the state byte at +0x1C (0, 1, 2) drives three of its branches.
//    In the synthetic arena those vtable words are garbage, so the original faults and every case is "not
//    comparable" - it needs a real stream object as captured input, not a shape;
//  - it answers a {word, byte} pair in v0/v1 (ReturnKind::DoubleWord): 0x08C66D44, its caller, reads both.
// A guessed draft of that would cost the gate a round and prove nothing, so the two are left recompiled.
//
// The callee-saved registers are set where the asm sets them (a callee may read them) and put back at the end.
// Every `beql` / `bnel` delay slot here only runs when the branch is taken (0x3644, 0x37FC, 0x385C, 0x386C,
// 0x38B0, 0x38D8, 0x3A00, 0x3A2C, 0x3A58, 0x3A80); the 0x3644 one is what makes the in-place path reload `end`
// from the object instead of the old `end` register.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_261 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers s0-s7: the original saves and restores them, so the body may set them (a callee reads
// them through the context) and they come back as they were.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
};

// The block pool of the allocator these vectors use, and its once object.
constexpr u32 kPool = 0x08D75F5Cu;
constexpr u32 kSentinel = 0x08D75F68u;  // kPool + 0x0C: {next = itself, count = 0}
constexpr u32 kOnce = 0x08D75F50u;
constexpr u32 kOnceSlot = 0x08CB6058u;
constexpr u32 kBlockLimit = 0x1001u;
constexpr u32 kAtexit = 0x088B8234u;
constexpr u32 kLengthError = 0x08CA0A48u;
constexpr u32 kMaxItems = 0x3FFFFFFFu;
constexpr u32 kThrowLength = 0x08B5ADDCu;
constexpr u32 kAlignedAllocate = 0x08B2B4D8u;
constexpr u32 kMoveBytes = 0x08B79BACu;
constexpr u32 kPlainInsert = 0x08BB13D4u;
constexpr u32 kOnceTest = 0x08B6441Cu;
constexpr u32 kOnceRelease = 0x08B64494u;
constexpr u32 kAtexitRegister = 0x08B77B1Cu;

// The lazy pool initialiser both functions run the first time they touch the pool: when the once object 0x08D75F50
// is clear and 0x08B6441C(`once`) says this call owns the initialisation, the fields are set, the once object is
// released with the sentinel as the argument, the shared vector is emptied and 0x088B8234 is registered.
// `once` is the value a0 holds before the 0x08B6441C call: the word of the .rodata slot in the growth path, the
// object's own address (0x08D75F50) in the free path.
void pool_init(Runtime &rt, AllegrexContext &ctx, u32 once) {
    if (rt.memory().load8(kOnce) != 0u) return;
    if (call(rt, ctx, kOnceTest, {once}) == 0u) return;
    put(rt, kPool + 0x18u, kBlockLimit);
    put(rt, kPool + 0x0Cu, kSentinel);
    put(rt, kPool + 0x10u, 0u);
    put(rt, kPool + 0x04u, 0u);
    put(rt, kPool + 0x08u, 0u);
    put(rt, kPool + 0x14u, kSentinel);
    put(rt, kPool + 0x1Cu, 0u);
    put(rt, kPool + 0x20u, 0u);
    put(rt, kPool + 0x24u, 0u);
    (void)call(rt, ctx, kOnceRelease, {once, kSentinel});
    put(rt, kPool, 0u);
    (void)call(rt, ctx, kAtexitRegister, {kAtexit});
}

// The free-list walk that finds the record whose successor is the first free block above `block` (the list is
// circular, so it stops when it reaches the hint again). Answers that record; the hint in `kPool + 0x14` is the
// starting point.
u32 find_record_below(Runtime &rt, u32 block) {
    const u32 hint = word(rt, kPool + 0x14u);
    u32 node = hint;
    for (;;) {
        const u32 next = word(rt, node);
        if (node >= block) {
            if (node < next) { node = next; continue; }
            if (block < next) return node;
            node = next;
            continue;
        }
        if (block < next) return node;
        if (node < next) { node = next; continue; }
        return node;
    }
}

// Gives the 8-byte block record at `start - 8` back to the pool: the block count leaves the in-use count, the
// record is spliced into the address-ordered free list (coalescing with the block after it and the one before it)
// and the hint becomes its predecessor. The asm inlines the same initialiser as the growth path (with the once
// object's own address as the argument).
void free_block(Runtime &rt, AllegrexContext &ctx, u32 start) {
    pool_init(rt, ctx, kOnce);
    const u32 block = start - 8u;
    const u32 node = find_record_below(rt, block);
    put(rt, kPool + 0x20u, word(rt, kPool + 0x20u) - word(rt, block + 4u));
    const u32 count = word(rt, block + 4u);
    const u32 successor = word(rt, node);
    if (block + (count << 3) != successor) {
        put(rt, block, successor);
    } else {
        put(rt, block + 4u, count + word(rt, successor + 4u));
        put(rt, block, word(rt, successor));
    }
    const u32 node_count = word(rt, node + 4u);
    if (block != node + (node_count << 3)) {
        put(rt, node, block);
    } else {
        put(rt, node + 4u, node_count + word(rt, block + 4u));
        put(rt, node, word(rt, block));
    }
    put(rt, kPool + 0x14u, node);
}

// Takes `want` blocks from the pool, refilling (and growing the chunk limit by half) while no free record is big
// enough. Answers the first byte of the block, or 0 when the refill fails. `spare` is the stack word the plain
// insert gets its value from.
u32 allocate_blocks(Runtime &rt, AllegrexContext &ctx, u32 want, u32 spare) {
    for (;;) {
        const u32 circle = word(rt, kPool + 0x14u);
        u32 node = circle;
        u32 block = word(rt, node);
        if (word(rt, block + 4u) >= want) {
            // A record with room: take the blocks from its tail (or unlink it whole).
            const u32 count = word(rt, block + 4u);
            if (count == want) {
                put(rt, node, word(rt, block));
            } else {
                put(rt, block + 4u, count - want);
                block = block + ((count - want) << 3);
                put(rt, block + 4u, want);
            }
            put(rt, kPool + 0x14u, node);
            const u32 used = want + word(rt, kPool + 0x20u);
            put(rt, kPool + 0x20u, used);
            if (word(rt, kPool + 0x24u) < used) put(rt, kPool + 0x24u, used);
            return block + 8u;
        }
        // Walk the circle: every record reached is already known to be too small.
        u32 candidate = block;
        u32 predecessor = circle;
        for (;;) {
            if (candidate == circle) break;
            predecessor = candidate;
            candidate = word(rt, candidate);
            if (word(rt, candidate + 4u) >= want) {
                const u32 count = word(rt, candidate + 4u);
                if (count == want) {
                    put(rt, predecessor, word(rt, candidate));
                } else {
                    put(rt, candidate + 4u, count - want);
                    candidate = candidate + ((count - want) << 3);
                    put(rt, candidate + 4u, want);
                }
                put(rt, kPool + 0x14u, predecessor);
                const u32 used = want + word(rt, kPool + 0x20u);
                put(rt, kPool + 0x20u, used);
                if (word(rt, kPool + 0x24u) < used) put(rt, kPool + 0x24u, used);
                return candidate + 8u;
            }
        }
        // Nothing big enough: a new chunk of at least `limit` blocks, and the limit grows by half.
        const u32 limit = word(rt, kPool + 0x18u);
        const u32 blocks = want < limit ? limit : want;  // `movz s1, s3, v0` with v0 = want < limit: the larger
        const u32 chunk = call(rt, ctx, kAlignedAllocate, {0x10u, blocks << 3});
        if (chunk == 0u) return 0u;
        put(rt, spare, chunk);
        put(rt, kPool + 0x18u, limit + (limit >> 1));
        const u32 end_slot = word(rt, kPool + 0x04u);
        const u32 storage_end = word(rt, kPool + 0x08u);
        if (end_slot == storage_end) {
            (void)call(rt, ctx, kPlainInsert, {kPool, end_slot, spare});
        } else if (end_slot != 0u) {
            put(rt, end_slot, chunk);
            put(rt, kPool + 0x04u, word(rt, kPool + 0x04u) + 4u);
        } else {
            put(rt, kPool + 0x04u, 4u);
        }
        put(rt, kPool + 0x1Cu, blocks + word(rt, kPool + 0x1Cu));
        put(rt, chunk + 4u, blocks);
        const u32 payload = chunk + 8u;
        // The chunk is counted in use and then freed: the splice below takes its blocks out again.
        put(rt, kPool + 0x20u, blocks + word(rt, kPool + 0x20u));
        if (payload == 0u) continue;
        // Splice the chunk into the address-ordered list (a new chunk is above every earlier one).
        u32 after = word(rt, kPool + 0x14u);
        for (;;) {
            const u32 next = word(rt, after);
            if (after < chunk) {
                if (chunk < next) break;
                if (after < next) { after = next; continue; }
                break;
            }
            if (after < next) { after = next; continue; }
            if (chunk < next) break;
            after = next;
        }
        put(rt, kPool + 0x20u, word(rt, kPool + 0x20u) - word(rt, chunk + 4u));
        const u32 chunk_count = word(rt, chunk + 4u);
        const u32 successor = word(rt, after);
        if (chunk + (chunk_count << 3) != successor) {
            put(rt, chunk, successor);
        } else {
            put(rt, chunk + 4u, chunk_count + word(rt, successor + 4u));
            put(rt, chunk, word(rt, successor));
        }
        const u32 node_count = word(rt, after + 4u);
        if (chunk != after + (node_count << 3)) {
            put(rt, after, chunk);
        } else {
            put(rt, after + 4u, node_count + word(rt, chunk + 4u));
            put(rt, after, word(rt, chunk));
        }
        put(rt, kPool + 0x14u, after);
    }
}

// 0x08BB35FC / 0x08BB4C74: the insert. `copy_words` is 0x08BB1CAC / 0x08BB1B5C (the word copy that answers the
// advanced destination) and `walk` 0x08BB1C1C / 0x08BB1B4C (the no-op `for (p = first; p != last; p += 4)` the
// original runs over the old range); `once_slot` is the .rodata word holding the pool's once object.
void insert_at(Runtime &rt, AllegrexContext &ctx, u32 copy_words, u32 walk, u32 once_slot) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 at = ctx.gpr[5];
    const u32 value_at = ctx.gpr[6];
    ctx.gpr[18] = self;     // s2
    ctx.gpr[20] = at;       // s4
    ctx.gpr[21] = value_at; // s5
    const u32 end = word(rt, self + 4u);
    const u32 storage_end = word(rt, self + 8u);
    if (end != storage_end) {
        // Room left: move the last element onto `end`, then the tail up by one.
        u32 top = end;
        u32 last = end;
        if (end != 0u) {
            put(rt, end, word(rt, end - 4u));
            top = word(rt, self + 4u);
        } else {
            top = 0u;
        }
        const u32 bytes = ((top - 4u) - at) & ~3u;
        put(rt, self + 4u, last + 4u);
        const u32 value = word(rt, value_at);
        ctx.gpr[2] = call(rt, ctx, kMoveBytes, {top - bytes, at, bytes});
        put(rt, at, value);
        return;
    }
    // Full: the new size is one element, or twice the old one.
    const u32 old_begin = word(rt, self);
    const u32 size = static_cast<u32>(static_cast<s32>(end - old_begin) >> 2);  // `sra`
    if (size == kMaxItems) (void)call(rt, ctx, kThrowLength, {kLengthError});
    u32 capacity_bytes;
    if (size == 0u) {
        capacity_bytes = 4u;
    } else {
        const u32 doubled = size << 1;
        capacity_bytes = doubled < size ? 0xFFFFFFFCu : doubled << 2;
    }
    pool_init(rt, ctx, word(rt, once_slot));
    const u32 blocks = ((capacity_bytes + 7u) >> 3) + 1u;
    ctx.gpr[19] = blocks;   // s3
    const u32 fresh = allocate_blocks(rt, ctx, blocks, frame.at(4u));
    ctx.gpr[17] = fresh;    // s1
    // The head [begin, at) goes first and *value right behind it; the tail [at, end) follows.
    // The begin is read again here (`lw a0, 0(s2)` after the allocation).
    ctx.gpr[2] = call(rt, ctx, copy_words, {word(rt, self), at, fresh, frame.at(2u)});
    const u32 insert_at_pointer = ctx.gpr[2];
    if (insert_at_pointer != 0u) put(rt, insert_at_pointer, word(rt, value_at));
    const u32 new_end = call(rt, ctx, copy_words, {at, word(rt, self + 4u), insert_at_pointer + 4u, frame.at(1u)});
    ctx.gpr[19] = new_end;  // s3
    (void)call(rt, ctx, walk, {word(rt, self), word(rt, self + 4u), frame.at(0u), frame.at(1u)});
    // The old storage goes back to the pool when there was one.
    const u32 old_storage = word(rt, self);
    ctx.gpr[16] = old_storage;  // s0
    if (old_storage != 0u) free_block(rt, ctx, old_storage);
    ctx.gpr[2] = fresh + capacity_bytes;
    put(rt, self + 8u, ctx.gpr[2]);
    put(rt, self + 4u, new_end);
    put(rt, self, fresh);
}

// 0x08BB35FC (a0 = vector, a1 = position, a2 = value): the pool-allocator insert.

// 0x08BB4C74: the same body for the other instantiation (its helpers are 0x08BB1B5C / 0x08BB1B4C, its once slot
// 0x08CB6064).
void func_08BB4C74(Runtime &rt, AllegrexContext &ctx) { insert_at(rt, ctx, 0x08BB1B5Cu, 0x08BB1B4Cu, 0x08CB6064u); }

} // namespace
} // namespace new_batch_main_261
} // namespace gt::game

#define MAIN261(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_261::name, gt::ReturnKind::kind)
MAIN261(0x08BB4C74u, func_08BB4C74, Word);
