// New batch 221 (main session): draft-only, structured C written from `tools.disasm`. The differential gate decides which
// of them land: every body keeps the original's exits (v0 on each path), the call order, the delay slots (a `jal`'s
// delay slot runs before the callee) and the memory it writes. Shapes for the synthetic generator: the argument
// registers each function dereferences, one line per address.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_221_f23 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold the callee's, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The same with the callee's float arguments in $f12-$f15.
u32 call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
void swap_floats(Runtime &rt, u32 first, u32 second) {
    const float value = float_at(rt, first);
    put_float(rt, first, float_at(rt, second));
    put_float(rt, second, value);
}

// ---- 0x08C5355C: solves a 2x2 linear system ----
// a0 = the matrix in column-major order (m00, m10, m01, m11), a1 = the two-float answer, a2 = b (two floats). The
// matrix and b are copied into the frame. Row 0 is swapped with row 1 (in the matrix and in b) when |m00| < |m10|; the
// pivot's magnitude is what the two zero checks compare, and 0x08B4D1BC then leaves row 1 = row 1 + factor * row 0
// and b[1] += factor * b[0] with factor = -m10/m00 (the caller adds b's part itself). A zero pivot answers 0.
// Otherwise the back substitution writes b[1]/m11 and then (b[0] - x1*m01)/m00 to a1 and v0 = 1.

// ---- 0x08889628: copy-assigns a container of intrusive reference-counted pointers (this = a0, source = a1) ----
// 0x08889244 prepares this from the source; the source's +0x10 count picks the sub-container at this+0x40, whose
// 0x44-byte block is 12*count+0x10 past this. Its pointer range is appended or assigned a range (0x08BA9DB8 /
// 0x08BA9710), the appended temporary is released, and then every element is copied: 0x088884C4 answers each
// {value, fresh} pair, fresh is counted twice on the assignment path (as the original does), the old pointer in the
// element's +4 is released with the new one stored in its slot right after the old +4 count dropped (the original's
// store sits in the delay slot of the branch around the destructor call), and the temporary is released again.
// v0 is what the last executed call or refcount store left, as in the original.
u32 refcount_decrement(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[2] = 1u;  // a real `sc` leaves 1 on success
    return old;
}
void refcount_increment(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[2] = 1u;
}
// A `lw v0, slot(vtable); jalr v0` call on a reference-counted object: the vtable word is re-read before every call.
void virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    call(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}
// One intrusive reference dropped: -1 at +4; on the last one the destructor at vtable slot 8 runs, then -1 at +8;
// on that last one the deallocator at vtable slot 0xC runs.
void release_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (refcount_decrement(rt, ctx, object + 4u) != 1u) return;
    virtual_call(rt, ctx, object, 8u, {object});
    if (refcount_decrement(rt, ctx, object + 8u) != 1u) return;
    virtual_call(rt, ctx, object, 0xCu, {object});
}


// ---- 0x08B18534: fills a 0x40-byte entry array from a record file ----
// ---- 0x088ACD24: one animation step of eight 2D entries ----
// a0 = the object: a point at +8 and another at +0x3C, and eight 0x44-byte entries from +0x60. An entry whose +0x24
// bit 1 is set has a point at +0x14/+0x18, a block pointer at +0x40 and a block index at +0x44: the block's 0x44-byte
// cells from +0x74 hold a point per cell. The projection of (entry point - cell) on (next cell - cell) decides:
// outside [0, 1] the flag is cleared and the step skipped; an anti-clockwise next cell (cross > 0) only clears the flag;
// otherwise half of (b * projection - a) is added to the +8 point and taken off the block's +8, and the same half of
// (b * dot(u, b) + u) (u = the object's +0x3C point minus the block's) is added to the +0x3C point and taken off the
// block's +0x3C, unless the cross of u and b is negative. All vectors are 2D, through the 0x08B4ACxx helpers.
// v0 ends as 8, the loop's last comparison value.

// ---- 0x08B398CC: the shared "current object" of a state slot ----
// a0 = the object (0x08B0CE58 zeroes it first; the opened handle's error code lands at +0, the entry count at +0x10 and
// +0x14), a1 = the file name (also the first half of each entry's parse key), a2 = the destination array (0 when only
// counting, which makes the count -1 and the loop read to the end), a3 = how many entries to fill (the capacity), t0 = a
// flag byte: with it each entry whose type is not 3 also has its value parsed, through a string built as
// "<file> 0x08CB4C14 <entry name>" into the 0x3C-byte result at frame + 0x2B0.
// The record read into frame + 0x150 (type nibbles at +0, value at +8, name at +0x1A8, a word at frame + 0x2A8 zeroed
// before each read) gives 0 at end of file, a negative error code otherwise; records whose name matches either of the
// two keys are skipped without counting as an entry.
void func_08B18534(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 destination = ctx.gpr[6];
    const u32 capacity = ctx.gpr[7];
    const u32 flags = ctx.gpr[8] & 0xFFu;
    GuestFrame frame(ctx, 0x330u);
    // The prologue saves the caller's s0-s7, fp, ra and the flag byte; the epilogue reloads them from the frame.
    put(rt, frame.at(0x320u), ctx.gpr[30]);
    put(rt, frame.at(0x324u), ctx.gpr[31]);
    put(rt, frame.at(0x314u), ctx.gpr[21]);
    put(rt, frame.at(0x310u), ctx.gpr[20]);
    put(rt, frame.at(0x308u), ctx.gpr[18]);
    put(rt, frame.at(0x304u), ctx.gpr[17]);
    put(rt, frame.at(0x2F0u), flags);
    put(rt, frame.at(0x31Cu), ctx.gpr[23]);
    put(rt, frame.at(0x318u), ctx.gpr[22]);
    put(rt, frame.at(0x30Cu), ctx.gpr[19]);
    put(rt, frame.at(0x300u), ctx.gpr[16]);
    auto reload = [&]() {
        ctx.gpr[31] = word(rt, frame.at(0x324u));
        ctx.gpr[30] = word(rt, frame.at(0x320u));
        ctx.gpr[23] = word(rt, frame.at(0x31Cu));
        ctx.gpr[22] = word(rt, frame.at(0x318u));
        ctx.gpr[21] = word(rt, frame.at(0x314u));
        ctx.gpr[20] = word(rt, frame.at(0x310u));
        ctx.gpr[19] = word(rt, frame.at(0x30Cu));
        ctx.gpr[18] = word(rt, frame.at(0x308u));
        ctx.gpr[17] = word(rt, frame.at(0x304u));
        ctx.gpr[16] = word(rt, frame.at(0x300u));
    };
    call(rt, ctx, 0x08B0CE58u, {self});
    const u32 handle = call(rt, ctx, 0x08C7A850u, {name});
    if (static_cast<s32>(handle) < 0) {
        put(rt, self, call(rt, ctx, 0x08B1830Cu, {handle}));
        ctx.gpr[2] = self;
        reload();
        return;
    }
    const u32 count = destination != 0u ? capacity : 0xFFFFFFFFu;
    put(rt, self + 0x10u, count);
    put(rt, self + 0x14u, 0u);
    if (count == 0u) {
        call(rt, ctx, 0x08C7A860u, {handle});
        ctx.gpr[2] = self;
        reload();
        return;
    }
    for (u32 index = 0u;;) {
        put(rt, frame.at(0x2A8u), 0u);
        const u32 status = call(rt, ctx, 0x08C7A858u, {handle, frame.at(0x150u)});
        if (static_cast<s32>(status) < 0) {
            put(rt, self, call(rt, ctx, 0x08B1830Cu, {status}));
            break;
        }
        if (status == 0u) {
            ctx.gpr[5] = frame.at(0x150u);  // a1 still holds the record buffer
            put(rt, self + 0x10u, index);
            put(rt, self + 0x14u, 0u);
            break;
        }
        bool skip = call(rt, ctx, 0x08B35FD8u, {frame.at(0x1A8u), 0x08CB4C0Cu}) == 0u;
        if (!skip) skip = call(rt, ctx, 0x08B35FD8u, {frame.at(0x1A8u), 0x08CB4C10u}) == 0u;
        if (skip) {  // the original steps the index back and forward again
            if (index >= count) break;
            continue;
        }
        if (destination == 0u) {  // only counting: the entry is counted but not stored
            if (++index >= count) break;
            continue;
        }
        const u32 entry = destination + (index << 6);
        const u32 kind = word(rt, frame.at(0x150u)) & 0xF000u;
        put(rt, entry, 0u);
        if (kind == 0x1000u) put(rt, entry, 3u);
        else if (kind == 0x2000u) put(rt, entry, 1u);
        const u32 value = word(rt, frame.at(0x158u));
        put(rt, entry + 8u, value);
        put(rt, entry + 4u, value);
        call(rt, ctx, 0x08B7C830u, {entry + 0xCu, frame.at(0x1A8u), 0x33u});
        if (word(rt, frame.at(0x2F0u)) != 0u && word(rt, entry) != 3u) {
            // The builder object at frame + 0x40: {current pointer, capacity, length}, its 0x100-byte buffer at +0x4C.
            put(rt, frame.at(0x44u), 0x100u);
            put(rt, frame.at(0x40u), frame.at(0x4Cu));
            put(rt, frame.at(0x48u), 0u);
            rt.memory().store8(frame.at(0x4Cu), 0u);
            call(rt, ctx, 0x08B1CBFCu, {frame.at(0x40u), name});
            call(rt, ctx, 0x08B1CD8Cu, {frame.at(0x40u), 0x08CB4C14u});
            call(rt, ctx, 0x08B1CD8Cu, {frame.at(0x40u), entry + 0xCu});
            call(rt, ctx, 0x08B1837Cu, {frame.at(0x2B0u), word(rt, frame.at(0x40u))});
            // The original copies the 0x3C-byte parse result (0x30 bytes 0x10 at a time, then 12) to frame + 0 and
            // reads the fields from the copy.
            u32 from = frame.at(0x2B0u);
            u32 to = frame.at(0u);
            for (u32 block = 0u; block != 3u; ++block) {
                put(rt, to + 0u, word(rt, from + 0u));
                put(rt, to + 4u, word(rt, from + 4u));
                put(rt, to + 8u, word(rt, from + 8u));
                put(rt, to + 0xCu, word(rt, from + 0xCu));
                from += 0x10u;
                to += 0x10u;
            }
            ctx.gpr[5] = word(rt, from + 0xCu - 0x10u);  // a1 = the last block's fourth word, left by the copy loop
            put(rt, to + 8u, word(rt, from + 8u));
            put(rt, to + 0u, word(rt, from + 0u));
            put(rt, to + 4u, word(rt, from + 4u));
            if (word(rt, frame.at(0u)) != 0u) {
                put(rt, entry + 8u, 0u);
                put(rt, entry, 0u);
                put(rt, entry + 4u, 0u);
            } else {
                const u32 low = word(rt, frame.at(8u));
                put(rt, entry, 1u);
                put(rt, entry + 8u, word(rt, frame.at(0x10u)));
                if ((low & 1u) != 0u) {
                    put(rt, entry, 2u);
                    put(rt, entry + 4u, word(rt, frame.at(0x18u)));
                }
            }
        }
        if (++index >= count) break;
    }
    call(rt, ctx, 0x08C7A860u, {handle});
    ctx.gpr[2] = self;
    reload();
}

// a0 = the two-word answer {tag 0x08CDA908, object}, a1 = the owner, a2 = the state word. The pair at frame + 0x18 holds
// {0x08CDA908, 0} while the work runs, and the object it ends with is what the answer carries, with one extra count.
// State 0: 0x08B62344 allocates 0x24 bytes, 0x08B39484 constructs them from owner + 0xC, the object is counted, copied
// into the pair (its old object released: the count at +4 drops, and at zero the object's vtable slot +4 runs with it),
// the temporary pair destroyed (0x08C50CCC), and 0x08B39148(owner) stored as the state. State 2: 0x08B1EB40(word(owner))
// answers a second key, 0x08B39148(owner) is stored, 0x08B396D4 fills a temporary pair from the owner and the state, its
// object is copied into the pair the same way, and when the state is 3 the owner's byte at +0xD decides whether
// 0x08B39548(0x24-byte object, 4, that key, pair) replaces it once more. Any other state answers the pair as it stands.
// The address checks between two frame pairs never match; the copies keep them for the shape. v0 = a0.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    const u32 remaining = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, remaining);
    if (remaining != 0u) return;
    call(rt, ctx, word(rt, word(rt, object) + 4u), {object});
}


//// END FUNCTIONS
} // namespace
} // namespace new_batch_main_221_f23
} // namespace gt::game

#define NEW221(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_221_f23::name, gt::ReturnKind::kind)
NEW221(0x08B18534u, func_08B18534, Word);
//// END REGISTRATIONS
