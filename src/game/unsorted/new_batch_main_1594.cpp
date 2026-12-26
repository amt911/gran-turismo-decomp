// Main-session batch 1594 (drafted, unverified): structured C from tools.disasm. Functions that the gate mismatched or
// skipped before. Each body follows its asm: named locals, G[n] only at the call boundary, delay slots before the call,
// v0 as the asm leaves it on every exit path. Skipped (too unclear to draft): 0889A2A4, 08ADCA78, 089128E8, 08AA6A4C.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1594 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Saves and restores s0 (guest $16) around a body, as in the rest of the unsorted batches.
struct Saved {
    AllegrexContext &ctx;
    u32 s0;
    explicit Saved(AllegrexContext &c) : ctx(c), s0(c.gpr[16]) {}
    ~Saved() { ctx.gpr[16] = s0; }
};

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 sbyte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 shalf(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// Word-by-word copy in the order the asm's copy loops run (the ranges never overlap in these functions).
void copy_words(Runtime &rt, u32 destination, u32 source, u32 bytes) {
    for (u32 offset = 0; offset < bytes; offset += 4u) {
        put(rt, destination + offset, word(rt, source + offset));
    }
}

// The five "build a record, walk a constant table, drop the list" functions (0x40 frame). `message` goes to the first
// call, the table holds 8-byte records (a key word and a value word), `assertion` is the message of the null-head guard.
void table_drop(Runtime &rt, AllegrexContext &ctx, u32 self, u32 message, u32 table_begin, u32 table_end, u32 assertion) {
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    const u32 sp = ctx.gpr[29];
    const u32 record = sp + 0x8u;
    const u32 cell = sp + 0xCu;
    call(rt, ctx, 0x08A69B3Cu, {sp, message});
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {0x38u, 0x4u});
    const u32 node = call(rt, ctx, 0x08A7E914u, {storage, sp});
    put(rt, sp + 0x4u, node);
    call(rt, ctx, 0x08A76AB4u, {cell, sp + 0x4u});
    call(rt, ctx, 0x08A69D68u, {sp});
    u32 entry = table_begin;
    do {
        const u32 head = word(rt, sp + 0xCu);
        if (head == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {assertion});
        }
        const u32 key = word(rt, entry);
        const u32 value = word(rt, entry + 4u);
        call(rt, ctx, 0x08A85B1Cu, {record, value});
        entry += 8u;
        call(rt, ctx, 0x08B86E98u, {head, key, record});
        call(rt, ctx, 0x08A5B9ECu, {record});
    } while (entry != table_end);
    const u32 owner = word(rt, self);
    if (owner == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {assertion});
    }
    call(rt, ctx, 0x08A7CE50u, {owner, cell});
    call(rt, ctx, 0x08A5B9ECu, {cell});
}

// 089395C0: copies the 0x3C-byte block at a1-side staging into the frame and back, then fills a0's +0x1C/+0x20 when the
// first word is zero. v0 = 1 when the fill ran, 0 otherwise.

// 089A5994: constructor-shaped: sets two vtables, calls the member constructors, releases the list fields at
// 0x12C/0x128/0x130 (each node is the list head minus 0xC; the sentinel 0x08D74FD0 is the empty list), then calls 089A29E4.

// 0880FEE4: builds the object at a0 (vtable store, base call, 0x2E0-byte block into +0x38 and +0xE8, field fills). The
// guard byte at 0x08D75108 runs a one-time init that stores 0x08CBCFE8 at 0x08D75110 and then calls 08B64494.

// 0885A6BC and the four 0x08A4646C-family functions: the same list build and drop, with their own message, table and
// assertion (see table_drop).

// 088B31D0: destructor-shaped: resets the vtables and the four owned pointers (+0x318, +0x310, +0x2F0, +0x2E4) with
// their frees, then walks the 0x400-byte element array headed at +0x2DC (count word at head - 4) calling each element's
// vtable slot (the first word of the element's object), frees the array and clears +0x2DC/+0x2E0.

// 08AF2D98: constructor: allocates 0xA8 bytes, fills the object (a1 at +0, a2 at +4, floats 0.5/2000/1.0, flags), stores it
// into a0, and sets +4 to the 0x08D77288 table entry (guard byte 0x08D77280 runs the one-time init).

// 0898D5A0: object reset: vtables at +0 and +0x38, three list release checks (the 0x08D74FD0 sentinel is the empty
// list), buffer copies through 08BEEA84 and 08A5BC54, then 0897D548 and 0896BC0C.

// 08AD272C: teardown of the object at a0: 3304E0 on the member at +0x40B0, releases the owner at +0x29C/+0x2A0, walks
// the 0x7C-byte node list headed by the halfword at +0x2A4 (node index * 124 + 0xC), calls the 128 slots of the
// 0x3D90..0x3E0C pointer table backwards, then the owner's vtable slot 0.

} // namespace
} // namespace new_batch_main_1594
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_1594::name, gt::ReturnKind::Word)
