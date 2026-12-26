// New batch main 1586: DRAFT (unverified) structured C from tools.disasm. The gate has not seen these yet.
// Groups: the guarded static member built in place (13 instances of one shape, one helper), 0x088F2678 (the same
// shape with a block member), and seven functions carried from the earlier main-14 draft (the assign-or-insert
// pair, the record range moves, the guarded function-local static 0x08BC48B4, the three method registrations 0x088062D0).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1586 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// --- the guarded static member, built in place -----------------------------------------------------------------
// a0 = the outer object. `base` runs on it first; its vtable word is stored at +0; a `size`-byte block comes from
// func_35E344 and `sub_init` receives it (+`bias`); the block is stored at +`offset` and the member at +`offset`+4.
// The member is the object at `object`, built once: while the guard byte is clear, func_36041C(guard) answers
// non-zero -> the object's vtable is stored and func_36044 (guard) ends the build. v0 is 0x000A0000 (the `lui`
// left in it) unless the build ran, then whatever func_36044 answers.
void guarded_member(Runtime &rt, AllegrexContext &ctx, u32 base, u32 outer_vtable, u32 size, u32 offset, u32 sub_init,
                    u32 bias, u32 guard, u32 object, u32 object_vtable) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, base, {self});
    put(rt, self, outer_vtable);
    const u32 block = call(rt, ctx, 0x08B62344u, {size});
    call(rt, ctx, sub_init, {block + bias});
    put(rt, self + offset, block);
    ctx.gpr[2] = 0x000A0000u;
    if (signed_byte(rt, guard) == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            put(rt, object, object_vtable);
            call(rt, ctx, 0x08B64494u, {guard});
        }
    }
    put(rt, self + offset + 4u, object);
}

// --- "assign the holder's value, or insert it" (4 instances) ----------------------------------------------
// (a0 = the destination, a1 = a pointer to the holder pointer): a null holder assigns 0; else the object is
// compared against the kind `kind_getter` answers (func_08A76F20) — of that kind, the holder's value is
// assigned; otherwise `insert` fills a frame value object (the holder's pointer), which is assigned when it is
// non-null. v0 = 1 except when nothing was inserted.
void assign_or_insert(Runtime &rt, AllegrexContext &ctx, u32 kind_getter, u32 insert) {
    const u32 out = ctx.gpr[4];
    const u32 holder_ref = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, holder_ref);
    u32 result = 1u;
    if (object == 0u) {
        call(rt, ctx, 0x08A5BAD8u, {out, 0u});
    } else {
        const u32 kind = call(rt, ctx, kind_getter, {out, 0u});
        if (call(rt, ctx, 0x08A76F20u, {object, kind}) != 0u) {
            call(rt, ctx, 0x08A5BAD8u, {out, word(rt, holder_ref)});
        } else {
            call(rt, ctx, insert, {frame.at(0u), holder_ref, ctx.gpr[6]});
            const u32 value = word(rt, frame.at(0u));
            if (value != 0u) {
                call(rt, ctx, 0x08A5BAD8u, {out, value});
            } else {
                result = 0u;
            }
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        }
    }
    ctx.gpr[2] = result;
}

// A 16-byte-record range move shared by 0x08B89338 and (8-byte records) 0x08C49B00: the record count is
// (end - source) >> shift, the records are copied to `destination` and `at` advances; the tail from `at` to the
// end pointer is handed to `builder` with a frame scratch value; the end pointer shrinks by (source -
// destination) rounded down to the record size, and v0 = the original destination. A zero or negative count
// skips the copy but runs the tail.
void move_record_range(Runtime &rt, AllegrexContext &ctx, u32 builder, u32 shift, u32 record_bytes,
                       u32 round_mask) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const s32 count = static_cast<s32>(word(rt, self + 4u) - source) >> shift;
    u32 at = destination;
    u32 from = source;
    if (count > 0) {
        for (s32 i = 0; i < count; ++i) {
            for (u32 w = 0; w < record_bytes; w += 4u) put(rt, at + w, word(rt, from + w));
            at += record_bytes;
            from += record_bytes;
        }
    }
    call(rt, ctx, builder, {at, word(rt, self + 4u), frame.at(0u)});
    put(rt, self + 4u, word(rt, self + 4u) - ((source - destination) & round_mask));
    ctx.gpr[2] = destination;
}

// 0x088F2678 (a0 = the outer object): vtable 0x08CC3B48 at +0, +4 cleared, a 0x9D0-byte block from func_35E344 built
// by func_088F1BB8 and stored at +8; the member at +0xC is the guarded object 0x08D76010 (guard 0x08D76008, its
// vtable 0x08CC3B78). v0 = 0x000A0000 unless the build ran.

} // namespace
} // namespace new_batch_main_1586
} // namespace gt::game

#define MAIN1586(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1586::name, gt::ReturnKind::kind)
