// Main-session batch 984: functions drafted before that mismatched the original in the gate (or were skipped twice), plus
// two neighbours. Written from `tools.disasm`, one function at a time, as structured C (named locals, `G[n]` only where
// a callee is handed a register value).
//
// The gate detail each one carried was read against the asm and is named next to the function it fixed:
// - 0x0892AB78's selector guard is the asm's `sltiu`, an UNSIGNED compare; a signed one sent a selector of 0xBFD7574A
//   into the 0x25..0x2C default (`1 << (selector - 0x25)` with a0 = 0xFFFFFFFF then wrote 0x37).
// - 0x08ACFCF8 / 0x08ACF5DC destroy only the element between the run's ends (`call; p -= 0xD4; while (p != begin)`), so
//   the element AT the low end of each run is not destroyed.
// - 0x08B144F0's second and third arguments to 0x08B136A8 / 0x08B33F44 are the value a1 was left with BY the previous
//   `jalr` (call_guest's GuestResult::a1), not the function's incoming a1.
//
// Every call passes the argument registers the original sets before the jal/jalr (`call_keep` writes v0/v1/f0/a1 back
// into ctx like the callee left them);  no callee-saved register is written. A `jalr` is modelled with v0 = its own
// target at entry (hot_common's call_indirect rule). v0 is set as the asm leaves it on every exit path.
//
// Not drafted here: 0x08AA553C (a path-join whose blocks are entered from four different points with live registers;
// it needs a state machine rather than structured C).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_984 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address.
GuestResult call_slot(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments, floats);
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 byte_signed(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 half_signed(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// Allegrex `wsbw`: the bytes of the word reversed (these module records are big-endian).
u32 swapped(u32 value) { return __builtin_bswap32(value); }

// --- 0x08ACFCF8, 0x08ACF5DC ---
// a0 = object: the destructor body. Stores the vtable 0x08CD6B38, releases self+0x5F8 and self+0x528 through 0x08B1BFAC
// and self+0x44C through 0x08AFB0F8, destroys the 0xD4-byte elements that lie strictly between the ends of the two runs
// (self+0x2A4..self+0x44C and self+0xFC..self+0x2A4) through their vtable's first slot, calls 0x08B28DC4 on self+0xB8 and
// then walks the two 0x18-byte containers at self+0xAC and self+0x94 (each releasing the reference-counted element its
// +4 cursor names and freeing the two chains behind its -8 node's +0x80 / +0x84 entries).
void release_element(Runtime &rt, AllegrexContext &ctx, u32 element) {
    const u32 first = word(rt, element + 4u);
    put(rt, element + 4u, first - 1u);
    if (first != 1u) return;
    call_slot(rt, ctx, word(rt, word(rt, element) + 8u), {element});
    const u32 second = word(rt, element + 8u);
    put(rt, element + 8u, second - 1u);
    if (second != 1u) return;
    call_slot(rt, ctx, word(rt, word(rt, element) + 0xCu), {element});
}

void destroy_container(Runtime &rt, AllegrexContext &ctx, u32 container) {
    const u32 stop = word(rt, container - 4u);
    u32 current = word(rt, container + 4u);
    while (current != stop) {
        if (current == word(rt, container)) {
            const u32 block = word(rt, current + 0x80u);
            put(rt, container + 4u, block + 0x78u);
            put(rt, container, block);
        } else {
            put(rt, container + 4u, current - 8u);
        }
        const u32 element = word(rt, word(rt, container + 4u) + 4u);
        if (element != 0u) release_element(rt, ctx, element);
        current = word(rt, container + 4u);
    }
    ctx.gpr[2] = current;
    const u32 node = word(rt, container - 8u);
    put(rt, container + 8u, 0u);
    if (node == 0u) return;
    u32 link = word(rt, node + 0x80u);
    while (link != 0u) {
        const u32 next = word(rt, link + 0x80u);
        call(rt, ctx, 0x08B35254u, {link});
        link = next;
    }
    u32 entry = node;
    while (entry != 0u) {
        const u32 next = word(rt, entry + 0x84u);
        call(rt, ctx, 0x08B35254u, {entry});
        entry = next;
    }
}

void destroy_runs(Runtime &rt, AllegrexContext &ctx, u32 self) {
    put(rt, self, 0x08CD6B38u);
    call(rt, ctx, 0x08B1BFACu, {self + 0x5F8u});
    call(rt, ctx, 0x08B1BFACu, {self + 0x528u});
    call(rt, ctx, 0x08AFB0F8u, {self + 0x44Cu});

    const u32 first_stop = self + 0x2A4u;
    if (first_stop != 0u && first_stop != self + 0x44Cu) {
        u32 element = self + 0x378u;  // self + 0x44C - 0xD4
        for (;;) {
            call_slot(rt, ctx, word(rt, word(rt, element)), {element});
            element -= 0xD4u;
            if (element == first_stop) break;
        }
    }
    const u32 second_stop = self + 0xFCu;
    if (second_stop != 0u && second_stop + 0x1A8u != second_stop) {
        u32 element = second_stop + 0x1A8u - 0xD4u;
        for (;;) {
            call_slot(rt, ctx, word(rt, word(rt, element)), {element});
            element -= 0xD4u;
            if (element == second_stop) break;
        }
    }

    call(rt, ctx, 0x08B28DC4u, {self + 0xB8u});

    const u32 marker = self + 0x88u;
    if (marker != 0u && marker != self + 0xB8u) {
        u32 count = self + 0xB8u;
        u32 container = self + 0xACu;
        for (;;) {
            count -= 0x18u;
            destroy_container(rt, ctx, container);
            if (count == marker) break;
            container -= 0x18u;
        }
    }
}



// --- 0x089F3D20 ---
// a0 = object: stores the two vtables (at +0 and +0x38), destroys the eight members at +0x24C..+0x268 through
// 0x08A5B9EC, then releases the eight reference-counted holders at +0x22C..+0x248 (each skipped when its object equals
// the empty holder 0x08D74FD0, and freed through 0x08B8542C with a one-byte frame temporary only when 0x08B60804 does
// not take it), and finally v0 = 0x089E2430(self).

// --- 0x08A7951C ---
// a0 = owner, a1 = a table of pointers, a2 = the mode (0 and 1 are handled; anything else returns v0 = 1), a3 = a slot
// that holds the object. Mode 1 asks a3's object through slot 0x7C for a count, allocates count*4 bytes, fills the
// temporary arrays at sp+4 / sp+8, walks the elements through slot 0x84 and finally hands the base, the count and the
// caller's two first arguments to the second object's slot 0xCC, then frees the array. Mode 0 (or a count of 0) only
// calls that slot with two null arguments. v0 is the last call's.
void func_08A7951C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 table = ctx.gpr[5];
    const u32 mode = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x50u);
    const u32 array = frame.at(4u);
    const u32 spare = frame.at(8u);

    if (mode == 0u) goto empty;
    if (mode != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    {
        u32 object = word(rt, holder);
        if (object == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
            object = word(rt, holder);
        }
        const u32 count = call_slot(rt, ctx, word(rt, word(rt, object) + 0x7Cu), {object}).v0;
        if (count == 0u) goto empty;
        const u32 bytes = count << 2;
        put(rt, frame.at(0x0Cu), 0u);
        put(rt, frame.at(0x10u), 0u);
        put(rt, frame.at(0x14u), 0u);
        const u32 base = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        put(rt, frame.at(0x14u), base + bytes);
        put(rt, frame.at(0x0Cu), base);
        put(rt, frame.at(0x10u), base);
        call(rt, ctx, 0x08A76AA0u, {array});
        call(rt, ctx, 0x08B85AF4u, {base, count, array, frame.at(1u)});
        call(rt, ctx, 0x08A5B9ECu, {array});
        const u32 begin = word(rt, frame.at(0x0Cu));
        put(rt, frame.at(0x10u), begin + bytes);
        u32 cursor = begin;
        for (u32 index = 0u; index != count; ++index) {
            const u32 element = cursor + (index << 2);
            u32 current = word(rt, holder);
            if (current == 0u) {
                call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
                current = word(rt, holder);
            }
            call_slot(rt, ctx, word(rt, word(rt, current) + 0x84u), {spare, current, index});
            if (element != spare) call(rt, ctx, 0x08A5BAD8u, {element, word(rt, spare)});
            call(rt, ctx, 0x08A5B9ECu, {spare});
            cursor = word(rt, frame.at(0x0Cu));
        }
        u32 target_object = word(rt, table);
        if (target_object == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
            target_object = word(rt, table);
        }
        call_slot(rt, ctx, word(rt, word(rt, target_object) + 0xCCu),
                  {target_object, owner, count, begin});
        call(rt, ctx, 0x08B856B0u, {begin, word(rt, frame.at(0x10u)), frame.at(0u)});
        const u32 start = word(rt, frame.at(0x0Cu));
        const s32 elements = static_cast<s32>(word(rt, frame.at(0x14u)) - start) >> 2;
        if (start == 0u) return;
        call(rt, ctx, 0x08A5BC54u, {start, static_cast<u32>(elements) << 2, 4u});
        return;
    }

empty:
    {
        u32 object = word(rt, table);
        if (object == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
            object = word(rt, table);
        }
        call_slot(rt, ctx, word(rt, word(rt, object) + 0xCCu), {object, owner, 0u, 0u});
    }
}

// --- 0x088173AC ---
// a0 = object (its word at +4 is the engine, re-read where the asm reloads it), a1 = the table (an s16 index array at
// +0x558 read downwards and a float pair at +0x2288 / +0x228C per row), a2 = a limit compared with each index, a3 = the
// object the byte flags live on. Clears bit 14 of the engine's +0xE0 word, sets +0xE8 to 7 and runs the two engine
// passes 0x089DE054 / 0x089DE1BC, then for each index walks backwards: flags bit 14 from the flag byte, and when the
// index equals the limit re-seeds bit 14, subtracts 20 from both floats and feeds them to 0x0896A9C4 twice. The pair
// (minus 8) and the level go to 0x089DADCC and 1.0/1.0 to 0x089DAFA4 with the index*4 as the second argument.

// --- 0x0888D3D0 ---
// a0 = owner, a1 = a context word (kept at sp+0x14), a2 = a u16 key array, a3 = the entry count. Looks two tables up
// once (0x0889414C through owner+0xC, 0x088DB5C4 through owner+4), then per key: 0x088DA788 names a float pair, and
// the first table's state word decides which of two paths runs — state 1: 0x088DB2C8 gates it, 0x088D6218 (with 1) and
// 0x088FB0C8 / 0x088FB144 decide, and the owner's virtual at +0x70 gets the key and the context; state 2: the same with
// 0x088D6218's 0 flag, then 0x0888C228 and either 0x0888D088 or the virtual at +0x6C.

// --- 0x08B144F0 ---
// a0 = object: checks the 0x40-byte block its virtual at vtable + 0x24 identifies. That virtual's v0/v1 seed 0x08B136A8
// (filling sp+8), and its leftover a1 is the second argument of both 0x08B136A8 and 0x08B33F44. 0x08B1262C names the
// block, 0x08B23A70 looks the name up, 0x08C7A848 returns a status and a length, 0x08B33F44 reads 0x40 bytes into a
// 64-byte aligned frame buffer; the bytes are folded with 0xCC, 0x08B13DC8 runs and the CRC-32 with 0x08CD7EC8 must come
// out zero. The first 16 bytes must equal 0x08B136A8's output, the next 16 sp+0x18, the words at +0x20 / +0x24 sp+0x28 /
// +0x2C, and the virtual's two words +0x28 / +0x2C. Returns (in a0 and v0) 1 when every check holds, 0 otherwise.

// --- 0x08890068 ---
// a0 = the address of a module header word: the header's own word at +4 is a byte-reversed address, so (header - that)
// is the load delta. Zero delta: nothing to do (v0 = 0). Otherwise the pointer fields at +0xDC, +0xA0, +0xA4, +0xAC,
// +0xB4, +0xBC, +0xCC, +0xEC and +0xF4 get the delta added (read, reversed, added, reversed again), the tables the
// +0xD8 count points at get their +4 / +8 / +0xC / +0x14 words fixed row by row (0x20 stride) with the rows at the
// +0x14 pointer fixed in 0x10 strides by the +0x10 count, and finally the tables at +0xEC (0x20 stride, +0xE8 count) and
// +0xF4 (0x10 stride, +0xF0 count) get their word at +8 fixed. v0 = 1.

// --- 0x08C54E74 ---
// a0 = this, a1 = the source: copy-assigns a small vector that keeps its 8-byte entries inline at +0x24 (a count of 9 or
// more allocates count*8 bytes through 0x08B6461C and zeroes all but the last pair), through the cursor at +0x68, the
// count at +0x64 and the reference-counted holder at +0x18 (0x08B6085C). The old buffer is released (0x08B61FC0) unless
// it is the inline one, 0x08B6534C runs twice, the entries are copied, the words at +4 / +8 / +0xC / +0x10 / +0x70
// follow, the lazy byte at +0x74 of both sides is set through 0x08C5477C with 0x20, the 0x6C sub-object is copied
// through a frame temporary (0x08B5C450 / 0x08B5D1E0 / 0x08B5D34C), then 0x08C548C4, 0x08B6534C with 2 and 0x08C54CFC
// (with the +0x14 word read before the +0x10 store) finish. v0 = this.

// --- 0x0892AB78 ---
// a0 = the object, a1 = the selector, a2 = a flag: the object's setter switch. Only when a2 is set and the selector is
// below 0x2D (the asm's unsigned `sltiu`) the 45-entry table at 0x08C8A8E0 picks a small setter: a bit of the word at
// +0x20 / +0x24 / +0x28 / +0x38, a byte at +7, a halfword at +8 / +0xA / +0xC / +0xE, a signed byte step at +2, or a
// bit of the byte at +0 together with the 16-bit counter at +4. Many selectors are no-ops (0, 10, 15..22, 35) and leave
// v0 alone. v0 = the value written.
} // namespace
} // namespace new_batch_main_984
} // namespace gt::game

#define NEW984(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_984::name, gt::ReturnKind::kind)
NEW984(0x08A7951Cu, func_08A7951C, Word);
