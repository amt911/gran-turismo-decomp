// Big function 0x08C614E4 (a1 = the locale's facet container; the draft's `locale_fill`, key 0x08D77494).
// Fills the 0x44-byte moneypunct-style cache at a0 from the facet the container holds for the key (see locale_fill).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C614E4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal` with its argument registers set as the original sets them before the `jal` (a0 in order): what the
// call does not pass keeps the value the context holds, as the original's unused argument registers do. Afterwards
// v0 / v1 / f0 are the callee's (a callee that never writes v0 hands the caller's previous value on).
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A guest `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v0 starts as the target (an empty virtual returns its own
// address) and afterwards holds the callee's result.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}

// The ll/sc decrement of a kernel word: the value before the decrement (the sc loop always succeeds on one core).
u32 decrement_word(Runtime &rt, u32 address) {
    const u32 before = word(rt, address);
    put(rt, address, before - 1u);
    return before;
}
void increment_word(Runtime &rt, u32 address) { put(rt, address, word(rt, address) + 1u); }


// 0x08C6304C / 0x08C614E4 (a0 = the object, a1 = a pointer to the container whose word 0 holds {?, entries, count};
// the two members differ only in the name key, 0x08D77490 / 0x08D77494). The byte at +0x43 is set, the entry for the
// key is taken (an out-of-range or empty slot throws through 0x08B5A9FC) and the object is filled from it: the entry's
// vtable slot 0x10 answers a counted string, copied into a fresh 0x08B6461C buffer (length at +0x, buffer four bytes
// below it) for the members at +0xC/+8, +0x18/+0x14, +0x20/+0x1C and +0x28/+0x24, its bytes at +0x11 / +0x12 from
// slots 8 / 0xC, its word at +0x2C from slot 0x20, the words at +0x30 / +0x34 from slots 0x24 / 0x28; +0x10 is set
// from the first character of the string when there is one. Then the entry for the key 0x08D721D4 in the container is
// taken (0x08B64C80) and its cache at +0x1C / +0x1D drives one of three paths: a filled cache (byte 1) copies the
// 11-byte table 0x08CE0E18 holds into the object's +0x38; any other non-zero state calls the entry's virtual at
// 0x1C with (object, table, table + 0xB, object + 0x38); state 0 first builds the 0..0xFF identity table on the frame,
// hands it to that virtual, marks the state and memcmpares the table with the cache, marking a mismatch as state 2.
void locale_fill(Runtime &rt, AllegrexContext &ctx, u32 key) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x170u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };

    rt.memory().store8(self + 0x43u, 1u);
    const u32 index = call_set(rt, ctx, 0x08B5C2B0u, {key}).v0;
    const u32 table = word(rt, source);
    u32 entry = 0u;
    if (index < word(rt, table + 8u)) entry = word(rt, word(rt, table + 4u) + index * 4u);
    if (entry == 0u) {
        (void)call_set(rt, ctx, 0x08B5A9FCu, {index});
        return;
    }

    // The counted string's release: an "empty" record (0x08D77498) and one whose count the decrement keeps positive
    // are left alone; otherwise 0x08C74884 deletes the record (its second argument is the frame slot, unused).
    const auto release = [&](u32 slot, u32 frame_base) {
        const u32 data = word(rt, slot);
        const u32 record = data - 0xCu;
        if (record == 0x08D77498u) return;
        if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}).v0) > 0) return;
        (void)call_set(rt, ctx, 0x08C74884u, {record, frame_base});
    };
    const auto ask = [&](u32 slot, u32 destination) {
        return virtual_call(rt, ctx, entry, slot, {destination, entry});
    };
    // One counted string: the length at data-0xC goes to `length_field` (before the temporary's release), the bytes
    // into a fresh buffer of that length, and the buffer to `buffer_field` once the second temporary is released.
    const auto import_string = [&](u32 slot, u32 length_field, u32 buffer_field, u32 first, u32 second,
                                   u32 first_frame, u32 second_frame) {
        (void)ask(slot, sp(first));
        put(rt, self + length_field, word(rt, word(rt, sp(first)) - 0xCu));
        release(sp(first), sp(first_frame));
        const u32 buffer = call_set(rt, ctx, 0x08B6461Cu, {word(rt, self + length_field)}).v0;
        (void)ask(slot, sp(second));
        (void)call_set(rt, ctx, 0x08C742D8u, {sp(second), buffer, word(rt, self + length_field), 0u});
        release(sp(second), sp(second_frame));
        put(rt, self + buffer_field, buffer);
    };

    import_string(0x10u, 0xCu, 8u, 0x34u, 0x30u, 8u, 7u);
    if (word(rt, self + 0xCu) != 0u) {
        // With a string present, its first character (a signed byte) decides the flag byte at +0x10.
        (void)ask(0x10u, sp(0x2Cu));
        u32 data = word(rt, sp(0x2Cu));
        if (static_cast<s32>(word(rt, data - 4u)) >= 0) {
            (void)call_set(rt, ctx, 0x08C75524u, {sp(0x2Cu)});
            data = word(rt, sp(0x2Cu));
        }
        const bool positive = static_cast<std::int8_t>(rt.memory().load8(data)) > 0;
        rt.memory().store8(self + 0x10u, positive ? 1u : 0u);
        release(sp(0x2Cu), sp(6u));
    } else {
        rt.memory().store8(self + 0x10u, 0u);
    }

    rt.memory().store8(self + 0x11u, static_cast<std::uint8_t>(virtual_call(rt, ctx, entry, 8u, {entry})));
    rt.memory().store8(self + 0x12u, static_cast<std::uint8_t>(virtual_call(rt, ctx, entry, 0xCu, {entry})));
    put(rt, self + 0x2Cu, virtual_call(rt, ctx, entry, 0x20u, {entry}));
    import_string(0x14u, 0x18u, 0x14u, 0x28u, 0x24u, 5u, 4u);
    import_string(0x18u, 0x20u, 0x1Cu, 0x20u, 0x1Cu, 3u, 2u);
    import_string(0x1Cu, 0x28u, 0x24u, 0x18u, 0x14u, 1u, 0u);
    const u32 upper = virtual_call(rt, ctx, entry, 0x24u, {entry});
    put(rt, sp(0x140u), upper);
    put(rt, self + 0x30u, upper);
    put(rt, sp(0x3Cu), upper);
    const u32 lower = virtual_call(rt, ctx, entry, 0x28u, {entry});
    put(rt, sp(0x140u), lower);
    put(rt, self + 0x34u, lower);
    put(rt, sp(0x38u), lower);

    // The second facet (key 0x08D721D4) and its cache state at +0x1C; the table its global at 0x08CE0E18 points to.
    const u32 global = word(rt, 0x08CE0E18u);
    const u32 cache = call_set(rt, ctx, 0x08B64C80u, {source}).v0;
    const u32 state = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(cache + 0x1Cu)));
    if (state == 1u) {
        (void)call_set(rt, ctx, 0x08B79A88u, {self + 0x38u, global, 0xBu});
        return;
    }
    if (state != 0u) {
        (void)virtual_call(rt, ctx, cache, 0x1Cu, {cache, global, global + 0xBu, self + 0x38u});
        return;
    }
    // State 0: the identity table 0..0xFF is built on the frame (the counter starts at the zero state byte).
    u32 value = 0u;
    while (value != 0x100u) {
        rt.memory().store8(sp(0x40u) + value, static_cast<std::uint8_t>(value));
        ++value;
    }
    const u32 cached = cache + 0x1Du;
    (void)virtual_call(rt, ctx, cache, 0x1Cu, {cache, sp(0x40u), sp(0x140u), cached});
    rt.memory().store8(cache + 0x1Cu, 1u);
    // 0x08B36170 (the memcmp): the tool arg_reads lists t3, but the callee's first instruction copies t3 to t2 only to
    // compare the two with each other, so no value of t3 reaches its result (the batch-95 case of the workflow).
    if (call_set(rt, ctx, 0x08B36170u, {sp(0x40u), cached, 0x100u}).v0 != 0u) rt.memory().store8(cache + 0x1Cu, 2u);
    (void)virtual_call(rt, ctx, cache, 0x1Cu, {cache, global, global + 0xBu, self + 0x38u});
}


} // namespace

void func_08C614E4(Runtime &rt, AllegrexContext &ctx) { locale_fill(rt, ctx, 0x08D77494u); }

} // namespace big_08C614E4
} // namespace gt::game

GT_DECOMP(0x08C614E4u, gt::game::big_08C614E4::func_08C614E4, gt::ReturnKind::Word);