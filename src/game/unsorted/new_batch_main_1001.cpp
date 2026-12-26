// Main-session batch 1001: functions drafted from `tools.disasm` (structured C, hand-written).
// DRAFT ONLY — not gated in this session: the differential gate and the synthetic gate run afterwards.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3):
// `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value. The delay
// slot of a `jal` runs BEFORE the call, a `bnel` / `beql` / `bgtzl` / `blezl` delay slot only when the branch is
// taken, and the delay slot of a non-likely branch on both paths. v0 (and v1 where a caller could read them) is set
// as the original leaves it on every path; the dead stack is not reproduced, the frames that callees read or write
// are (`GuestFrame`, offsets as in the original).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1001 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose v0 / v1 / f0 stay in the registers like the original's.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
inline u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments).v0;
}
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// A guest call with a0-a3 / t0-t3 set like the original sets them before the jal (in order): the registers the callee
// does not take keep the caller's value.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}

// 0x088DF790 (a0 = object): the object's state reset. Clears the byte and word flags, 088D5DF8(self+4) is stored at
// +0x59C, the four entries at +0x77C (+0x20 each) and +0x780 (0 each) become -1, 088DC1B8(self, 3) runs, then the
// table at +0x130 is cleared, 088D5E80(self+4) fills its +0x20 / +0x24 pair and 088DE24C(self, 1, 0) runs. Per entry
// of 088D9F80(self): 088E8184 and 088E8CC0 on *(self+0xC0)+0x2F8*i, +0x2D0 / +0x2D4 cleared and the index stamped;
// 088F89AC(*(self+0x14C)) when set, 088D9BBC(self, 0, 0), and a memset of *(self+0x644) with 0x340 zeros as a tail call.

// The copy-on-write string push_back the compiler inlined four times in func_08B5C4B0: `ch` goes at data[size], the
// size grows by one, the sharing count drops to zero and the terminator byte (the global at 0x08CDBE28) lands at
// data[new size]. A new size past the capacity, or a shared buffer (count above zero), reallocates first through
// 0x08C75840. `out` is the wrapper whose word 0 is the data pointer (its size / capacity / count live at -0xC / -8 / -4).
void string_push_back(Runtime &rt, AllegrexContext &ctx, u32 out, u32 character) {
    u32 data = word(rt, out);
    u32 size = word(rt, data - 0xCu);
    const u32 grown = size + 1u;
    if (word(rt, data - 0x8u) < grown || signed_of(word(rt, data - 4u)) > 0) {
        call_set(rt, ctx, 0x08C75840u, {out, grown});
        data = word(rt, out);
        size = word(rt, data - 0xCu);
    }
    rt.memory().store8(data + size, static_cast<std::uint8_t>(character));
    const u32 terminator = byte_u(rt, 0x08CDBE28u);
    const u32 base = word(rt, out);
    put(rt, base - 0xCu, grown);
    put(rt, base - 4u, 0u);
    rt.memory().store8(base + grown, static_cast<std::uint8_t>(terminator));
}

// A virtual call through table slot `offset` of `object` (a0 = object), as the compiler issues it: v1 = the table
// (object[0]), v0 = the slot's function address, jalr v0 — so a callee that never writes v0 hands its own address on.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_set(rt, ctx, function, {object});
}

// The intrusive reference counts the shared-owner objects carry, taken with ll/sc in the original: +4 is the strong
// count of the pointed-to resource, +8 the weak one. Reading and writing the word is the same memory effect the atomic
// pair has; `true` reports the count reached zero.
bool release_strong(Runtime &rt, u32 control) {
    const u32 old = word(rt, control + 4u);
    put(rt, control + 4u, old - 1u);
    return old == 1u;
}
bool release_weak(Runtime &rt, u32 control) {
    const u32 old = word(rt, control + 8u);
    put(rt, control + 8u, old - 1u);
    return old == 1u;
}
void add_ref(Runtime &rt, u32 control) {
    if (control != 0u) put(rt, control + 4u, word(rt, control + 4u) + 1u);
}
// One strong reference dropped: at zero the resource's slot 0x8 (dispose) runs, then the weak count is dropped and its
// own zero runs slot 0xC (deallocate).
void drop_ref(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    if (!release_strong(rt, control)) return;
    call_slot(rt, ctx, control, 0x8u);
    if (release_weak(rt, control)) call_slot(rt, ctx, control, 0xCu);
}

// 0x0889E258 (a0 = object, a1 = {pointer, control} pair): rebinds object[0x24]'s owner. Takes four references on the
// pair's control block, 08B34888(object[0x24]) runs, and when object[0x24][0x2C] is null 0889DE18(object) answers the
// whole rebind instead. Otherwise a 0x10-byte owner (vtable 0x08CC2530, the object, the pair's pointer, the control
// block) is allocated, the old owner at +0x34[4] is released through slot 0, the owner goes to +0x34, the lazily
// guarded singleton at 0x08D75F10 (vtable 0x08CC2560) behind 08B6441C / 08B64494 lands at +0x34[4], one reference is
// dropped, 08B34B24(object[0x24]) runs, and the last two references are dropped - the second one ends in a tail call
// to the resource's slot 0xC when it deallocates. v0 is the last callee's on the whole path that ends at 0889E510, 1
// on the 0889E514 exits, and the vtable pointer into the tail call.

// The 8-byte {first, second} pair push_back the compiler inlined four times in func_08B38E74: the pair is built in
// `scratch` and, when the end pointer already equals the capacity, 0x08C4F48C(vector, end, scratch) grows the vector;
// otherwise the pair lands at the end and the end pointer moves by 8 (a null end only bumps the end pointer, as the
// original does — an inconsistent {0, capacity != 0} vector is the only way to reach it).
void vector_push_pair(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 first, u32 second, u32 scratch) {
    put(rt, scratch, first);
    put(rt, scratch + 4u, second);
    const u32 end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        call_set(rt, ctx, 0x08C4F48Cu, {vector, end, scratch});
        return;
    }
    if (end != 0u) {
        put(rt, end, first);
        put(rt, end + 4u, second);
        put(rt, vector + 4u, word(rt, vector + 4u) + 8u);
    } else {
        put(rt, vector + 4u, 8u);
    }
}

// Emits the parse error 0x08B388D4(message) and hands its answer back in v0 and v1 (the original's `v0 = v1 = answer`).
void parse_error(Runtime &rt, AllegrexContext &ctx, u32 message) {
    const u32 answer = call(rt, ctx, 0x08B388D4u, {message});
    ctx.gpr[2] = answer;
    ctx.gpr[3] = answer;
}

inline u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }

// 0x0896E614 (a0 = destination handle slot, a2 = mode, a3 = source): builds a local through 08969244(sp+0x10) first.
// Mode 0: 08966B20(*(sp+0x10), +0x14, +0x18, +0x1C, +0x20) answers four handles, 08A98C1C(+0x24, 4) a four-slot
// container whose four elements (word(container+0x14) + 4k) take copies of them through 08A85B1C / 08A5BAD8 with the
// frame temporaries at +0xC / +8 / +4 / +0, and the container is assigned into a0 when it is a different slot. Mode 1:
// the container is built from a3 by 08A98674 and, with exactly four elements, each element's object is asked through
// table slot 0x3C and 089668D8(*(sp+0x10), the four answers) runs. Then the container and the local are destroyed by
// 08A5B9EC; v0 is whatever the last callee left (no path writes it).

// Drops one intrusive reference at `slot` (the object it points at loses one count and runs table slot 4 when the count
// reaches zero); a null slot does nothing.
void release_slot(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, slot);
    if (object == 0u) return;
    const u32 count = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, count);
    if (count == 0u) call_slot(rt, ctx, object, 0x4u);
}

// Gets one reference: the count at +4 of a non-null object grows by one.
void acquire_slot(Runtime &rt, u32 slot) {
    const u32 object = word(rt, slot);
    if (object != 0u) put(rt, object + 4u, word(rt, object + 4u) + 1u);
}

} // namespace
} // namespace new_batch_main_1001
} // namespace gt::game

#define MAIN1001(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1001::name, gt::ReturnKind::kind)
