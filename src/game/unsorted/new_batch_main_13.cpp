// New batch main 13: 80 functions the recompiler emitted and nothing had decompiled, written by hand from
// `tools.disasm` as structured C. DRAFT: none of them has run the differential gate yet.
//
// Shapes several addresses share are one helper with the per-function constants in the wrapper: 14 map inserts,
// 5 multimap inserts, 5 member-pointer dispatches, 4 global-list resets, 4 constructor tests, 3 virtual erases,
// 2 string assigns, 2 pair applies, 2 text compares and 2 poll loops. A helper's literals are outside what
// tools.literal_check reads (it only walks `void func_X(` bodies), so each one was read back against every
// function that uses it.
//
// Every call passes the argument registers the original sets before the `jal` (call_set writes them into ctx, so
// a register the original leaves holding an earlier call's result keeps the caller's value here); the delay slot
// of a `jal` runs BEFORE the call, and the delay slot of a `beql`/`bnel`/`bltzl`/`bgtzl` only when the branch is
// taken. v0 is set as the original leaves it on every exit path: a path ending in a call keeps that call's v0, a
// path that never writes v0 keeps the caller's. The dead stack is not reproduced; the frames callees read or write
// are (GuestFrame, offsets as in the original).
//
// No names: none of these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_13 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using std::int16_t;
using std::int8_t;
using std::uint8_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<uint8_t>(value)); }
inline u32 sign_byte(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<int8_t>(value))); }

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A call with the argument registers the original sets before the `jal` (a0-a3, t0-t3 in order).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// `lw v0, slot(vtable); jalr v0`: the callee starts with v0 = its own address, which one that never writes v0
// returns — the caller then sees the target, as the original's caller does.
inline u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments);
}
// An indirect call whose target the compiler kept out of v0 (`lw $sN, slot(vtable); jalr $sN`, `jr $t9`): v0 is
// left as the previous code set it, so a callee that never writes v0 hands that value on.
inline GuestResult call_indirect_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments, {});
}

// --- the map insert (14 addresses) ---------------------------------------------------------------------------
// a0 = the map, a1 = a holder whose first word is the tree. The key is `key_function(map, 0)` (one of the global
// getters the wrappers name, so it reads no argument). With no tree, the holder's zero is released and the answer
// is 1. With a tree, the key is looked up (func_08A76F20): found -> the tree is released (func_08A5BAD8) and the
// answer is 1; not found -> func_08A76AA0 puts the new node in the frame's first word, which is released when it
// came back non-zero, func_08A5B9EC destroys the temporary, and the answer is 1 when a node came back, else 0.
u32 map_insert(Runtime &rt, AllegrexContext &ctx, u32 key_function) {
    const u32 map = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    u32 inserted = 1u;
    const u32 tree = word(rt, holder);
    if (tree == 0u) {
        call_set(rt, ctx, 0x08A5BAD8u, {map, 0u});
        ctx.gpr[2] = inserted;
        return inserted;
    }
    const u32 key = call_set(rt, ctx, key_function, {map, 0u});
    if (call_set(rt, ctx, 0x08A76F20u, {tree, key}) != 0u) {
        call_set(rt, ctx, 0x08A5BAD8u, {map, tree});
        ctx.gpr[2] = inserted;
        return inserted;
    }
    inserted = 0u;  // the call's delay slot
    call_set(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    const u32 node = word(rt, frame.at(0u));
    if (node != 0u) {
        inserted = 1u;  // that call's delay slot
        call_set(rt, ctx, 0x08A5BAD8u, {map, node});
    }
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = inserted;
    return inserted;
}

// --- a map erase through the holder's node (3 addresses) -----------------------------------------------------
// a1 = the argument `prepare` takes in a0 (with a1 = the pair at sp+8 it fills), a2 = the holder. With no node,
// `erase` runs on the pair at sp+4 with the two words `prepare` returned, the holder is released when it is not
// that pair, and the temporary is destroyed. With a node, `erase` runs on the frame and the node's virtual at
// vtable + 0xF4 (a0 = node, a1 = the frame) does the work before the same destruction. v0 = func_08A5B9EC's.
void map_erase(Runtime &rt, AllegrexContext &ctx, u32 prepare, u32 erase) {
    const u32 argument = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 pair = frame.at(8u);
    const u32 temporary = frame.at(4u);
    call_set(rt, ctx, prepare, {argument, pair});
    const u32 node = word(rt, holder);
    if (node == 0u) {
        call_set(rt, ctx, erase, {temporary, ctx.gpr[5], word(rt, pair), word(rt, pair + 4u)});
        if (holder != temporary) call_set(rt, ctx, 0x08A5BAD8u, {holder, word(rt, temporary)});
        ctx.gpr[2] = call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        return;
    }
    const u32 target = word(rt, word(rt, node) + 0xF4u);
    call_set(rt, ctx, erase, {frame.at(0u), ctx.gpr[5], word(rt, pair), word(rt, pair + 4u)});
    call_indirect_keep(rt, ctx, target, {node, frame.at(0u)});
    ctx.gpr[2] = call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// --- a map insert keyed by a value read from the frame (5 addresses) -----------------------------------------
enum class KeyLoad { UnsignedHalf, UnsignedByte, SignedHalf, SignedByte };

// --- the member-pointer dispatch (5 addresses) ---------------------------------------------------------------

// --- reset the global list at 0x08D75F5C (4 addresses) -------------------------------------------------------

// --- two stack-built pieces handed to a setter (2 addresses) -------------------------------------------------

// --- assign into a string object (2 addresses) ---------------------------------------------------------------
// a0 = the string object, a1 = a value passed through, a2 = an offset added to the object's data pointer. The
// first call (a0 = data + offset, a1 = the object's length, a2 = a1) returns the destination block; its byte
// content (0xC) is copied when the length is 1 (func_08B79A88 otherwise), the length is stored at +0, a marker byte
// (the const char at `marker`) follows the content, +8 is zeroed, and v0 = the block + 0xC.
void string_assign(Runtime &rt, AllegrexContext &ctx, u32 first_call, u32 marker) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 offset = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call_set(rt, ctx, first_call, {word(rt, self) + offset, word(rt, self + 4u), value});
    const u32 length = word(rt, self);
    const u32 content = block + 0xCu;
    if (length != 0u) {
        if (length == 1u) put8(rt, content, byte_at(rt, self + 0xCu));
        else call_set(rt, ctx, 0x08B79A88u, {content, self + 0xCu, length});
    }
    const u32 terminator = byte_at(rt, marker);
    put(rt, block, length);
    put(rt, block + 8u, 0u);
    put8(rt, content + length, terminator);
    ctx.gpr[2] = content;
}

// --- a constructor plus two name tests (4 addresses) ---------------------------------------------------------

// --- a handle stored into an object (2 addresses) -----------------------------------------------------------

// 0x08C0E054 (a0 = the first record, a1 = the end, a2 = the output): for every 0xC-byte record from a0 to a1
// (exclusive), func_08B35840(0x10, (its word at +4 minus its word at +0) rounded down to 32) allocates the block the
// output's words at +0 / +4 point into (+8 is its end), and func_08C0D7F8(the record's +0 / +4, the block, sp) fills
// it, leaving its answer at +4. v0 = the output record the loop stopped at (a2 + 0xC per record).

// 0x08B28524 (a0 = object): with a positive count at +4, func_08B28470(a0) non-zero answers 1; otherwise, with the
// count still positive and 0xFFFF below the word at +0x64, that word becomes 0xFFFF, the byte at +0x58 is cleared,
// and the 0x8000 bytes from where +0x5C points each go through func_08B272D4. Every other path answers
// func_08B279BC(a0), which also runs after the sweep.

// 0x08B2D4E0: bring three pieces up in order, recording the stage in the global word 0x08D68CFC (0, 1, 2, 3). A
// negative answer ends the sequence with the cleanup func_08B2D45C (a0 = 0x1CB, the stage it reads) and returns that
// answer; v0 = the third answer once the stage reaches 3.

// 0x0885765C (a0 = the output object): func_088547C4 builds a handle at sp+4 (checked against the table
// 0x08C9E188); func_08854678 resolves it, func_088A7618 reads an int, and func_08A87EEC stores that int times
// 0x38D1B717 (0.0001f) in a stack object at sp. The output is released when it is not sp, and the stack object is
// destroyed: v0 = the destruction's answer.

// 0x088DE348 (a0 = object): func_088E4AA8 on the word at +0x640, and func_088E59A0 on it when that answered
// non-zero; then func_088DA168(a0): a positive answer is the return. Otherwise the object at +0x148 answers its
// virtual at vtable +0x70, func_088E49D0 puts that into the word at +0x640, func_088DE24C(a0, 1, 0) and
// func_088E57CC run, and the work continues in the tail call func_088D9BBC(a0, 1, 0).

// 0x08ABC388 (a0, a1): walk the global list at 0x08D7718C; for each node's object (word at +4) call its virtual at
// vtable +8, then func_08B35FD8(that answer, a0). On a zero answer the object's virtual at vtable +0x28 is called,
// and a non-zero result there ends the walk with it; v0 = that result, else 0.

// 0x08ACBC78 (a0 = holder, a1 = a value): lock func_08B34888(holder's word + 0xA8) and run func_08ACBC10 on the
// holder's word; when neither of its bytes at +0xA5 / +0xA4 is set, func_08ACB788 runs, the virtual at its vtable
// +0x1C is called and +0xA5 becomes 1 (answer 1; else 0). Unlock func_08B34B24 and v0 = the answer.

// 0x08B0E4B8 (a0 = object): lock func_08B34888(object + 4); the total starts at the int at +0x108 converted to
// float, and each node of the list at +0xFC (next at +8) adds the f0 of its object's virtual at vtable +0x14. When
// the count at +0x104 is non-zero the total is divided by its float. Unlock and f0 = the answer (1.0f when both the
// list and the count are empty).

// 0x08C2B458 (a0 = a list head): walk the list from the word at +0 until it points back at the head. For each node
// func_08C2AA40(a0 = its word at +0xC, a1 = its word at +0x10, a2 = sp) trims the array, the array at +0xC is
// released (count from +0x14, element 4) when it exists, func_08A69D68 releases +8, and the node's 0x18 bytes are
// released (element 4). A list already pointing at its head leaves v0 alone.

// 0x08C328B4 (a0 = holder, a1 = object, a2 = the output holder): func_08A950D0 builds a 0x10-byte record at sp from
// the holder's word at +8; the object at a1 + 4 (func_08A5BB7C against 0x08CB30B0 when null) takes its virtual at
// vtable +0x110 with a0 = the object, a1 = the record's word at +0x14 and a2 = the holder's word at +8. The output
// is released when it is not sp, then the record: v0 = that destruction's answer.

// 0x0881EF0C (a0 = the output holder): func_0881BD98 builds a handle at sp (checked against 0x08C98F48),
// func_0881B068 resolves it, func_0881AA7C reads a value, func_08A950D0 builds a 0x10-byte record at sp+4 from that
// value, and func_0881B324 takes the resolved object with the record's word at +0x14. The output is released when it
// is not sp+4, then the record: v0 = that destruction's answer.

// 0x088D0CCC (a0 = the output object, a1, a2 = a value): func_088DCD28(a2) names an object; its virtual at vtable
// +0x8C gives a count, and for every index below it the virtual at vtable +0x90 runs: a non-zero answer increments
// the word at +0x5C of the output, a zero answer lowers the answer to 0. The byte at +0x5B of the output becomes
// that answer (1 when every call answered non-zero, and 0 when the count was not positive).

// 0x088E649C (a0 = a holder, a1 = a byte): with the lock func_08B344E0 taken on the object's block at +0xEC, the
// virtual at its vtable +0x50 (a1 = -1) answers an object whose byte at +0xA goes to the value; unlock
// func_08B3457C. When the second object at +4 exists the same runs on its block, and the work continues in the tail
// call func_08B3457C on that block.

// 0x089C9528 (a0 = object): the destructor. Store the vtable 0x08CBB888, trim the array at +0x14 through
// func_08C012FC, point its words at +0x10 / +0xC at +0x18 and clear +8 / +0x14, run func_089C946C, release the
// arrays at +0x48 (func_08C01C34), +0x40, +0x3C and +0x38, release +0x30 (func_08C00980), trim +0x14 again,
// func_08A780B0, and continue in the tail call func_08A5BC54(a0, 0x80, 4).

// 0x08A13F1C (a0 = object): the constructor. Store the vtable 0x08CD0418, func_08ACF184(global 0x08CFFAAC, 0), the
// byte at +0x41 becomes 1, then func_08A1371C, func_08B28C74(+0x10), func_08B1B99C(+0x3C), func_08A12AE0,
// func_08ACEF04(+0x240), func_08B28BE0(+0x200), func_08A19DD4(+0x178), func_08A19DD4(+0x140), func_08B241A0(+0xA0),
// func_08C15D30(+0x5C), func_08B28BE0(+0x10), and continue in the tail call func_089C16C8(a0).

// 0x08A142C8 (a0 = object, a1 = a string cell): lock func_08B34888(object + 0xAC) and wait out the word at +0x108
// (func_08B34B2C) before it is compared-and-set to 1; func_08B7C830 copies 0x1F bytes of the cell into +0x18D;
// unlock (func_08B34B24), func_08B28C74 on +0xD8, and the work continues in the tail call func_08B28C44(object + 0xAC).

// 0x08A2D434 (a0 = object, a1 = a value): func_08B0979C(a0), func_08A2D338(sp, a1) builds a handle at sp (checked
// against 0x08CAC2A8), func_08A2D1B8 reads its object, func_08B0A034 combines it with the first answer,
// func_08A97A6C stores the result in a record at sp+4; the output is released when it is not sp+4, then the record and
// the handle are destroyed. v0 = the last destruction's answer.

// 0x08A9AF28 (a0 = a vector at +0x14, a1 = a wanted count): round the capacity up from 1 by doubling until it covers
// a1 + 1, then grow the vector: func_08B85798 moves the elements (capacity >= count) or func_08B85F30 grows it
// (capacity < count). The temporary from func_08A76AA0 is destroyed; v0 = that destruction's answer.

// 0x08AD83B8 (a0 = the buffer, a1 = a text, a2, a3, t0, t1 = the arguments after the format): the text's first '/'
// is skipped (func_08B7C9E4 with 0x2F) and func_08B37640 formats into 0x400 bytes at sp with the table 0x08C9084C and
// the va-list words at sp+0x820; func_08B373EC then func_08AD8464 finish it. v0 = the last answer.

// 0x08B59F6C (a0 = a table, a1 = the wanted word): a hash probe. The index at +0x202 (0xFF ends it) picks a
// 0x10-byte slot; its word at +8 is compared with the wanted one and the next index is the slot's byte at +3. A match
// runs func_08B59BC0(a0, +0x202, index) and func_08B59D6C(a0, index), and answers 1; no match (or a null wanted
// word) answers 0.

// 0x08BBB988 (a0 = a table holder, a1 = an index, a2 = the output record): the entry is a1*4 into the table's word
// at +4; func_08B03BB4 looks the entry's halfword at +0 up in func_08B03BB4's owner (a0 = the holder's word at
// +0x1C). The output gets: the entry's +2 sign-extended to 15 bits at +0, zero at +2, the object at +4, the object's
// +0x20 / +0x38 / +0x50 at +8 / +0x10 / +0x14 and — unless the object's word at +0xE2 has bit 0 — the object's
// +0xB0 at +0xC. v0 = 1 when the object's bit 2 of +0xE2 is clear or the entry's +2 has bit 15 set, else 0.

// 0x08BD5D54 (a0 = the map's holder, a1 = a key holder): walk the list at a0 + 0x98 while its nodes' strings (word at
// +8, length at -0xC) compare below the key's string (func_08B36170 over the shorter length); a node whose length
// equals the key's ends the walk, and a non-zero compare moves to the node's next word. v0 = the node reached (the
// sentinel a0 + 0x98 when the walk ends).

// 0x0885FCA4 (a0 = a holder): the object at the holder's word + 0x5AC is created by func_088D6AD0; a loop of at most
// 0x1C2 rounds waits for it: func_088D6B38 answers 1 (return 1), func_08B1A844 answers non-zero (return 0), the poll
// func_088D4C9C on its block at +4 non-zero with its byte at +0x5BC non-zero returns 0, and func_08B2E2B8(0x186A0)
// ends each round. A loop that runs out answers 0.

// 0x0886E648 (a0 = object): the destructor. Store the vtable 0x08CBF770, run func_0886A8B8(+0, index 0..2, 0),
// func_0886AA0C for 2, 5 and 6, then release the member at +0x70 through the virtual at its vtable +0 (a1 = the word
// at +0x70) when +0x74 holds one; continue in the tail call func_0886A858(a0).

// 0x0888CAFC (a0 = object, a1 = unused, a2 = a selector, a3 = a direction): func_088DA788(object's word at +4)
// answers a record whose word at +0x618 is the table. Selector 1 reads the pair at +0x210 / +0x214 and the object's
// word at +0x70; any other selector's index at +0x30 picks a 0xC-byte entry (index*16 - index*4) into that table
// (words at +0x10 / +0x14) and the object's word at index*4 + 0x100. v0 = the direction ? that word - the entry's
// : the entry's - that word; v1 (and a3) = a1's word at +0x14 minus the pair's second word (the other order when
// the direction is set).

// 0x088B3D38 (a0 = a source, a1 = a destination sink): func_08BB15E4(sink, sp) with the source's count at +4 stored
// at sp first; every one of that many entries (word at +0 plus the index) goes through func_08BB1610(sink, entry);
// then func_088BA424(sink, word at +8, (word at +0xC + 0x1F) >> 5 << 2), func_08BB1610(sink, +0x12) and
// func_08BB163C(that answer, +0x13). v0 = the last answer.

// 0x088EC56C (a0, a1, a2 = the object): func_088EDD5C gets a 0x1C-byte stack descriptor built from the object's
// words at +0xC0 and the first answer's at +0x10 when the object's word at +0xB4 exists; the object's own virtual at
// vtable +0xA0 answers, and a non-zero answer runs func_088EE154(a0 = object, a1 = the caller's a0). v0 = 0 on the
// paths that do not call.

// 0x0893A4AC (a0 = object, a1, a2, a3): func_08939F4C(a0), func_0893A210(a0) gives a handle, func_0893A0D0(a0, it)
// stores a1 in it, func_0893A3A4(a0, it) stores a2, func_0893A104(a0, it) answers the slot where 1 is stored through
// func_0893A3DC(a0, it), and func_08B79A88 copies a3 into that slot's object with a2 = the object's word at +4; the
// work continues in the tail call func_08939F54(a0).

// 0x0896BABC (a0 = object): the destructor. Store the vtable 0x08CB92F8 and 0x08CB9530 at +0x38, func_08965B78 on
// the word at +0x80, func_08968F98 on the word at +0xD0, then the object at +0xCC - 0xC is released when it is not the
// table 0x08D74FD0 (func_08B60804 answers > 0, else func_08B8542C); release +0xA0, func_089B8884(+0x84),
// func_089BBAC8(a0), and func_08A5BC54(a0, 0xF0, 4). v0 = the last answer.

} // namespace
} // namespace new_batch_main_13
} // namespace gt::game

#define NEW13(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_13::name, gt::ReturnKind::kind)
