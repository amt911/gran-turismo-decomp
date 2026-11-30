
// ===== merged from draft batch 239 (mergedrafts.sh) =====
// New batch main 239 (main session): functions the recompiler emitted that no src/ file defines or registers. Written by
// hand from `tools.disasm` as structured C; a draft batch, not verified by the differential gate yet.
//
// Drafted: 0x08886B00, 0x08AB6BA0, 0x089C79F0, 0x08A7D710.
// Skipped: 0x08B26EB8 (a Huffman table builder whose result is carried in $t1 through three nested relinking loops and
// two `max`/bit-mask fixups; the register shuffling could not be pinned down by hand), 0x08B2811C (an LZ/range decoder:
// two probability bit-trees, `seb`/`sllv` windows and a match copy whose source window is threaded through $t0/$t1/$t2
// across six blocks), 0x08C515B4 (a red-black-tree lower_bound/insert with a custom two-word string compare inlined three
// times; the three overlapping compare loops of the comparator could not be reduced to a clean shape by hand, so the
// insertion semantics stay unproven). Those three stay recompiled until a route or a careful read of the surrounding
// serializer names them.
//
// The input shapes the synthetic generator needs are in /tmp/claude-1000/shapes_main239.txt (as requested for this
// batch); config/synth_shapes.txt takes one struct per address, so the registers a line cannot name are described in
// the comment above each entry.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_239 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// --- calls -------------------------------------------------------------------------------------------------------------------
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// The string object's control block release the three functions below share: the block at -0xC of the data pointer is
// freed through 0x08B60804 (a0 = pointer - 4, a1 = -1) unless it is the shared empty block 0x08D74FD0, and when that
// call answers <= 0 through 0x08B8542C (a0 = pointer - 0xC, a1 = second). v0 ends as the last call's result, or the
// empty-block constant when the block is the shared one.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 second) {
    const u32 control = pointer - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (control == 0x08D74FD0u) return;
    const u32 code = call_set(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(code) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {control, second});
}

// --- 0x08886B00 --------------------------------------------------------------------------------------------------------------
// (self = a0, other = a1, text = a2): when bit 0 of the halfword at +0x26 of the object at self+0x68 is set, it returns 0
// without touching anything. Otherwise the text is split into "head:middle%tail" (head before the first ':', tail after
// the last '%'), the three parts are copied into stack buffers, and the record at self+0x184 / +0x188 and the object at
// self+0x68 are filled: a type byte at +0x24 (2 with a tail flag, 1 without), two counted strings at +0xC / +0x10 and the
// two values 0x0886B0A4(other) / 0x0886B0C8(other, 0) at +8 / +4. Returns 1.
//
// $s3 is never initialised on the empty-text path: the original uses the caller's $s3 there, so the "tail flag" local
// starts from ctx.gpr[19] rather than from a constant.

// --- 0x08AB6BA0 --------------------------------------------------------------------------------------------------------------
// (out = a0, count = a1, source = a2): copies the first entry of *source into `out` when count > 0. The entry is read
// through its virtual slot +0xC (a0 = a temporary, a1 = the entry), the temporary is run through 0x08B0EC60, its 0x3C-byte
// result is copied to the frame and the six values at +0x24..+0x38 are pushed through the six refcounted holders the
// object at +0x20 (built by 0x08A98C1C with 6) owns at +0x14 + {0,4,8,0xC,0x10,0x14}; the finished object is then
// assigned to *out. The virtual's result block at sp+0x1C is released through its control block at the end.

// --- 0x089C79F0 --------------------------------------------------------------------------------------------------------------
// (self = a0, flags = a1, tree = a2, key-argument = a3): recursive walk of the node tree at tree+0x44. The key built at
// sp+0xC is looked up in `self` first (0x089C72A0); when it is not there, the tree's first element (0x08A7BDB0) is put in
// a refcounted holder, bit 4 of its +0x60 word is cleared and, depending on (flags & 0x24) == 4, either the object at
// self+0x2C or self+0x14 is asked for a string through 0x08C011A0; node and its children (each +0xC, then the +0x54
// siblings) are then visited recursively with flags | 8. Releases its temporaries on every path.

// --- 0x08A7D710 --------------------------------------------------------------------------------------------------------------
// (self = a0, list = a1, out = a2 a refcounted holder, source = a3 a vector of entry pointers): fills `out` with the
// entries of `source` from index 1 on. The element at index 0 decides the kind: its first word is compared with the two
// type words at 0x08CF6F04 / 0x08CF6F18, and either the element's own payload (index 0) is copied into the new object at
// sp+0x14 (built from `list`) or the object's virtual slot +0x10C is called with (source, out, a temp). For each further
// index the current object's virtual slot +0x1C emits the temp and the next element (0x08A7C28C) is called through the
// object at sp+0x34 and its slot +0x10C. A null object on the way empties the result. Returns self (a0).
} // namespace
} // namespace new_batch_main_239
} // namespace gt::game

#define NEW239(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_239::name, gt::ReturnKind::kind)

// ===== merged from draft batch 240 (mergedrafts.sh) =====
// Main-session batch 240: functions the gate never reached with useful inputs, written by hand as structured C from
// `tools.disasm`. Three shapes:
//  - the game's acos (0x08B6A1AC): one sqrt call and two polynomial sets over the constant table at 0x08CB62C8;
//  - two libstdc++-shaped `vector<holder>::insert(pos, n, value)` bodies (0x08BA82A8 / 0x08BA996C) that differ only in
//    their helper addresses, and one `vector<element>::insert(pos, value)` body (0x08C0D100, element = 0x40 bytes);
//  - the path/segment stepper 0x088C711C and the script loader 0x08883E74, both object and float heavy.
// The holders are libstdc++'s `__shared_count` layout: control block +0 vtable, +4 strong count, +8 weak count; the last
// strong release disposes through vtable slot 2 (offset 8) and the last weak release deletes through slot 3 (offset 0xC)
// — the same object src/core/refcount.cpp handles for the engine's own holders.
// No names: none has evidence. Before registering: the four audits (frame_audit, literal_check, sp_loads, arg_reads)
// and the synthetic gate.
// Left out of the batch on purpose: 0x08C5C160 (852 B) — a nine-argument parser over two iterator-range objects with
// virtual fetches (slots 0x20 / 0x24 / 0x28) and a shared epilogue; its input shapes (two 2-word ranges, a scale, two
// limits, a flag pointer) and its state machine could not be established with confidence from the asm alone, so it
// stays undrafted rather than landing a guess.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_240 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The PSP FPU's default NaN: the acos's domain error is computed as 0.0 / 0.0 on the guest, whose result is this
// pattern, not the host's 0xFFC00000. The other two are the masks `ins` builds inside 0x08B6A1AC.
constexpr u32 kDefaultNaN = 0x7FC00000u;
constexpr u32 kMagnitudeMask = 0x7FFFFFFFu;
constexpr u32 kRootFractionMask = 0xFFFFF000u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call with float arguments ($f12...) whose $f0 the caller reads; v0 / v1 / f0 end as the callee left them.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
// A `jalr` whose target the caller has already loaded: v0 / v1 start as the original has them at the jump (a callee
// that never writes v0 returns the value it was called with), and end as the callee left them.
GuestResult invoke(Runtime &rt, AllegrexContext &ctx, u32 target, u32 v0_before, u32 v1_before,
                   std::initializer_list<u32> arguments, std::initializer_list<float> floats = {}) {
    ctx.gpr[2] = v0_before;
    ctx.gpr[3] = v1_before;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v0, (object); lw v1, slot(v0); jalr v1`: at the jalr v0 holds the vtable and v1 the target.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                         std::initializer_list<float> floats = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    return invoke(rt, ctx, target, table, target, arguments, floats);
}
// `lw v1, (object); lw v0, slot(v1); jalr v0`: at the jalr v0 holds the target and v1 the vtable.
GuestResult call_virtual_in_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                               std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    return invoke(rt, ctx, target, target, table, arguments);
}
u32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(address))); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// ---- the libstdc++ shared count: a copy takes the strong count, the last strong release disposes, the last weak
// release deletes (vtable slots 2 and 3 of the control block).
void shared_retain(Runtime &rt, u32 control) { put(rt, control + 4u, word(rt, control + 4u) + 1u); }
void shared_release(Runtime &rt, AllegrexContext &ctx, u32 control) {
    const u32 strong = word(rt, control + 4u);
    put(rt, control + 4u, strong - 1u);
    if (strong != 1u) return;
    call(rt, ctx, word(rt, word(rt, control) + 8u), {control});
    const u32 weak = word(rt, control + 8u);
    put(rt, control + 8u, weak - 1u);
    if (weak != 1u) return;
    call(rt, ctx, word(rt, word(rt, control) + 0xCu), {control});
}
// holder = {object +0, control +4}; an assignment stores the object, then keeps the new control block alive, drops the
// old one and stores the new (all of it skipped when both blocks are the same).
void shared_assign(Runtime &rt, AllegrexContext &ctx, u32 dest, u32 source) {
    const u32 object = word(rt, source);
    const u32 previous = word(rt, dest + 4u);
    put(rt, dest, object);
    const u32 control = word(rt, source + 4u);
    if (control == previous) return;
    if (control != 0u) shared_retain(rt, control);
    if (previous != 0u) shared_release(rt, ctx, previous);
    put(rt, dest + 4u, control);
}

// ---- 0x08B6A1AC: the game's acos, f12 = x, result in f0.

// ---- 0x08BA82A8 / 0x08BA996C: vector<holder>::insert(position, count, value) for a holder of two words (object,
// control). The two instantiations differ only in their helper addresses and in the length-error message.
struct HolderVectorHelpers {
    u32 copy_tail;           // moves the [end - 8 * count, end) elements into the new end
    u32 fill_range;          // fills [a0, a1) from the holder at a2
    u32 destroy_holder;      // releases the holder at a0
    u32 move_backward;       // a0 = end, a1 = count, a2 = out holder, a3 = flag
    u32 move_forward;        // a0 = from, a1 = end, a2 = dest, a3 = flag
    u32 copy_uninitialized;  // a0..a1 = range, a2 = dest, a3 = flag
    u32 fill_uninitialized;  // a0 = dest, a1 = count, a2 = value, a3 = flag
    u32 destroy_range;       // a0..a1 = range, a2 = flag
};
constexpr u32 kThrowLength = 0x08B5ADDCu;
constexpr u32 kAllocate = 0x08B35DA0u;
constexpr u32 kDeallocate = 0x08B35254u;
constexpr s32 kHolderShift = 3;  // 8-byte holders
constexpr u32 kHolderSize = 8u;
constexpr u32 kMaxHolders = 0x1FFFFFFFu;
constexpr u32 kNoBytes = 0xFFFFFFF8u;  // the `addiu s4, zero, -8` the overflow path keeps

s32 holder_count(u32 later, u32 earlier) { return static_cast<s32>(later - earlier) >> kHolderShift; }

void holder_vector_insert(Runtime &rt, AllegrexContext &ctx, const HolderVectorHelpers &h, u32 length_message) {
    const u32 vector = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 value = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    if (count == 0u) return;  // v0 is left as it came in
    const u32 end = word(rt, vector + 4u);
    if (static_cast<u32>(holder_count(word(rt, vector + 8u), end)) < count) {
        // No room: size + max(size, count) holders, then three range copies. `size` ends as the frame word the
        // throw's message and the movz choice below read.
        const u32 begin = word(rt, vector);
        const s32 size = holder_count(end, begin);
        if (kMaxHolders - static_cast<u32>(size) < count) {
            put(rt, frame.at(8u), static_cast<u32>(size));
            call(rt, ctx, kThrowLength, {length_message});
            return;
        }
        const u32 more = static_cast<u32>(size) < count ? static_cast<u32>(size) : count;
        const u32 grown = static_cast<u32>(size) + more;
        u32 bytes = kNoBytes;
        u32 fresh = 0u;
        bool allocate = true;
        if (grown >= static_cast<u32>(size)) {
            bytes = grown << kHolderShift;
            allocate = grown != 0u;
        }
        if (allocate) fresh = call(rt, ctx, kAllocate, {bytes});
        const u32 original_begin = word(rt, vector);
        const u32 filled_to = call(rt, ctx, h.copy_uninitialized, {original_begin, position, fresh, frame.at(3u)});
        call(rt, ctx, h.fill_uninitialized, {filled_to, count, value, frame.at(2u)});
        const u32 copied_to = call(rt, ctx, h.copy_uninitialized,
                                   {position, word(rt, vector + 4u), filled_to + count * kHolderSize, frame.at(1u)});
        const u32 end_before = word(rt, vector + 4u);
        const u32 begin_for_destroy = word(rt, vector);
        call(rt, ctx, h.destroy_range, {begin_for_destroy, end_before, frame.at(0u)});
        const u32 begin_after = word(rt, vector);
        if (begin_after != 0u) call(rt, ctx, kDeallocate, {begin_after, end_before, frame.at(0u)});
        const u32 new_end = fresh + bytes;
        put(rt, vector + 8u, new_end);
        put(rt, vector + 4u, copied_to);
        put(rt, vector, fresh);
        ctx.gpr[2] = new_end;
        return;
    }
    // Room: a retained copy of the value on the frame, then either a backward shift or a move out and a fill.
    put(rt, frame.at(0xCu), word(rt, value));
    const u32 control = word(rt, value + 4u);
    put(rt, frame.at(0x10u), control);
    if (control != 0u) shared_retain(rt, control);
    const u32 end_now = word(rt, vector + 4u);
    const u32 after = static_cast<u32>(holder_count(end_now, position));
    if (count < after) {
        call(rt, ctx, h.copy_tail, {end_now - count * kHolderSize, end_now, end_now, frame.at(6u)});
        const u32 source = end_now - count * kHolderSize;
        const s32 moves = holder_count(source, position);
        put(rt, vector + 4u, word(rt, vector + 4u) + count * kHolderSize);
        for (s32 index = 0; index < moves; ++index) {
            const u32 step = (static_cast<u32>(index) + 1u) * kHolderSize;
            shared_assign(rt, ctx, end_now - step, source - step);
        }
        call(rt, ctx, h.fill_range, {position, position + count * kHolderSize, frame.at(0xCu)});
    } else {
        call(rt, ctx, h.move_backward, {end_now, count - after, frame.at(0xCu), frame.at(5u)});
        const u32 moved = word(rt, vector + 4u) + (count - after) * kHolderSize;
        put(rt, vector + 4u, moved);
        call(rt, ctx, h.move_forward, {position, end_now, moved, frame.at(4u)});
        const u32 moved_again = word(rt, vector + 4u) + after * kHolderSize;
        put(rt, vector + 4u, moved_again);
        call(rt, ctx, h.fill_range, {position, end_now, frame.at(0xCu)});
    }
    call(rt, ctx, h.destroy_holder, {frame.at(0xCu)});
}

// 0x08BA82A8 (a0 = vector, a1 = position, a2 = count, a3 = value).
// 0x08BA996C: the same body with the 0x08BA9xxx helpers.
void func_08BA996C(Runtime &rt, AllegrexContext &ctx) {
    holder_vector_insert(rt, ctx,
                         HolderVectorHelpers{0x08BA9338u, 0x08BA9388u, 0x0888879Cu, 0x08BA91F8u, 0x08BA9248u,
                                             0x08BA92E8u, 0x08BA9298u, 0x08B8E594u},
                         0x08CA0740u);
}

// ---- 0x08C0D100: vector<element>::insert(position, value) for an element of 0x40 bytes — vtable +0, two words, five
// floats (+0xC..+0x1C), and two 0x10-byte members at +0x20 / +0x30 with their own copy and assignment.
constexpr u32 kElementSize = 0x40u;
constexpr u32 kElementLimit = 0x3FFFFFFu;
constexpr u32 kElementVtable = 0x08CCFC90u;
constexpr u32 kElementCopy = 0x089FA280u;        // copy-constructs a member: (dest, source)
constexpr u32 kElementAssign = 0x089FB570u;      // assigns a member: (dest, source)
constexpr u32 kElementDestroy = 0x089F9B74u;     // destroys a member: (member)
constexpr u32 kElementDestroyAll = 0x089D6684u;  // destroys an element: (element)
constexpr u32 kElementCopyRange = 0x08BE8588u;   // copy-constructs [a0, a1) at a2: (from, to, dest, flag)
constexpr u32 kElementDestroyRange = 0x08BE5988u;
constexpr u32 kElementAllocate = 0x08A5BC20u;
constexpr u32 kElementDeallocate = 0x08A5BC54u;

// The bits the original copies behind the vtable: two words and five floats.
void element_copy_value(Runtime &rt, u32 dest, u32 source) {
    const u32 first = word(rt, source + 4u);
    const u32 second = word(rt, source + 8u);
    const float f0 = float_at(rt, source + 0xCu);
    const float f1 = float_at(rt, source + 0x10u);
    const float f2 = float_at(rt, source + 0x14u);
    const float f3 = float_at(rt, source + 0x18u);
    const float f4 = float_at(rt, source + 0x1Cu);
    put(rt, dest + 4u, first);
    put(rt, dest + 8u, second);
    put_float(rt, dest + 0xCu, f0);
    put_float(rt, dest + 0x10u, f1);
    put_float(rt, dest + 0x14u, f2);
    put_float(rt, dest + 0x18u, f3);
    put_float(rt, dest + 0x1Cu, f4);
}


// ---- 0x088C711C (a1 = path object, a2 = state block): walks a piecewise path to a distance along it. a0 is unused.

// ---- 0x08883E74 (a0 = object, a1 = argument, a2 = text block, a3 = a byte): builds the object at +0x4C/+0x50.
constexpr u32 kCountedVtable = 0x08CBF458u;

} // namespace
} // namespace new_batch_main_240
} // namespace gt::game

#define MAIN240(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_240::name, gt::ReturnKind::kind)
MAIN240(0x08BA996Cu, func_08BA996C, Word);

// ===== merged from draft batch 241 (mergedrafts.sh) =====
// New batch main-241 (draft, unverified): functions the gate could not run with useful inputs. Structured C written from
// `tools.disasm`; the two old drafts (0889AD18 from hot_batch_97, 08AC9CC8 from hot_batch_115) were re-read against the
// asm and copied here, the other four are new. Input shapes: /tmp/claude-1000/shapes_main241.txt (for merging into
// config/synth_shapes.txt). Before registering: the four audits (frame_audit, literal_check, sp_loads, arg_reads) and
// the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_241 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold the callee's results, as after the original's `jal`.
// The argument registers are written into the caller context too, as the original sets them before the jal.
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                  std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = value;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return callf(rt, ctx, target, arguments).v0;
}
// A `jalr` through a vtable slot: the callee starts with v0 = its own address.
GuestResult call_slot(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return callf(rt, ctx, target, arguments);
}
// A call with the argument registers set as the original sets them before the jal (a0-a3, t0-t3, in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return callf(rt, ctx, target, arguments).v0;
}
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    return callf(rt, ctx, target, arguments, floats);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }
u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }

// $f20 / $f21 are callee-saved; the originals save and restore them.
struct SavedFloats {
    AllegrexContext &ctx;
    float f20;
    float f21;
    explicit SavedFloats(AllegrexContext &c) : ctx(c), f20(c.fpr[20]), f21(c.fpr[21]) {}
    ~SavedFloats() {
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
    }
};

// 0x0889AD18(self, op): a switch over the command id `op` (0 .. 0x45) on t = self[4][0xB04] (returns 0 when t is null).
// t is an object with a vtable; the groups come from the jump table at 0x08C89B10. The epilogue answers a0, so every
// arm sets the value it returns. The other ids answer 0.

// 0x088C85E4(self, out, mode; f12 = angle): reads two vectors through 0x088D32E0 (the kind chosen by two query calls),
// builds an orthonormal basis with the float-vector helpers, and transforms the four rows of `out` by it. A null id
// query clears self[8] and answers 0.

// 0x08B43014(self, a1, a2, a3, t0, t1, t2, t3): finds or takes a slot in the 0x80-entry table at self+0x454 and links a
// new node (the block 08B2CB18 returns for self+0xCC) into the intrusive list. Returns -1 when a query fails or the new
// slot holds a node, else the node index 08B42204 answered.

// 0x08A930E8(self, a1, a2, a3): when the list header a3 points at itself, rebuilds the string keyed object at
// self+0x38: a temporary name from 08A6972C is looked up in a2 (08BFE7D0), the pair is moved or a new element is built,
// and the found/made object is recorded in the list through 08A924F0 / 08A91A38. Otherwise it walks the list a3 and
// rebuilds the object through 08B85EB8, 08B36170 and the virtual at +0x11C. The many stack temporaries are libstdc++
// strings and the list node; only the addresses the callees take matter.

// 0x08B025D4(self, index): with the 0x4000 flag set on the record at word(self) + index*0xF0, reorders that record in
// the 0xE8/0xEA/0xE2 link fields: the 6-byte table entry at self+0x7C + (s16)record[0xEA]*6 is looked up in the map
// rooted at self+0xA0 (08C46D74 / 08C48004), the chosen index is written back and the matching map node is taken
// (08C48120). Then 08B01778 rebuilds and the record is linked into the ring at self+0xC (index at self+0x1C, nodes at
// word(self+0x24), 0xF0 bytes each). The stack words with no store (0x30, 0x34, 0x50, 0x70's upper bytes) are read as the
// original reads them: the frame's own stale contents, not a modelled value.
void func_08B025D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0xF0u);
    const u32 base = word(rt, self);
    const u32 record = base + index * 0xF0u;
    (void)call_set(rt, ctx, 0x08AFD994u, {record, self});
    if ((half_u(rt, record + 0xE2u) & 0x4000u) != 0u) {
        const u32 table = word(rt, self + 0x7Cu);
        const u32 slot = table + static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(half_u(rt, record + 0xEAu)))) * 6u;
        const s32 entry = static_cast<std::int16_t>(half_u(rt, slot));
        put8(rt, frame.at(0x70u), self);
        const u32 p10 = word(rt, frame.at(0x70u));
        const u32 p30 = word(rt, frame.at(0x30u));
        const u32 p34 = word(rt, frame.at(0x34u));
        const u32 target = base + static_cast<u32>(entry) * 0xF0u;
        put(rt, frame.at(0x10u), p10);
        put(rt, frame.at(0x00u), p30);
        put(rt, frame.at(0x04u), p34);
        put(rt, frame.at(0x7Cu), 0u);
        put(rt, frame.at(0x78u), target);
        put(rt, frame.at(0x74u), self);
        put(rt, frame.at(0x40u), p10);
        put(rt, frame.at(0x44u), self);
        put(rt, frame.at(0x48u), target);
        put(rt, frame.at(0x4Cu), 0u);
        put(rt, frame.at(0xA0u), p10);
        put(rt, frame.at(0xA4u), self);
        put(rt, frame.at(0xA8u), target);
        put(rt, frame.at(0xACu), 0u);
        put(rt, frame.at(0x3Cu), 0u);
        put(rt, frame.at(0x38u), 0u);
        put(rt, frame.at(0x90u), p30);
        put(rt, frame.at(0x94u), p34);
        put(rt, frame.at(0x98u), 0u);
        put(rt, frame.at(0x9Cu), 0u);
        put(rt, frame.at(0x14u), self);
        put(rt, frame.at(0x18u), target);
        put(rt, frame.at(0x1Cu), 0u);
        put(rt, frame.at(0x08u), 0u);
        put(rt, frame.at(0x0Cu), 0u);
        put(rt, frame.at(0x84u), 0u);
        put8(rt, frame.at(0x8Cu), byte_u(rt, frame.at(0x10u)));
        put(rt, frame.at(0x88u), self);
        s32 node_index = -1;
        if (target != 0u) {
            const u32 shifted = static_cast<u32>(static_cast<s32>(target - base) >> 4);
            node_index = static_cast<std::int16_t>(shifted * 0xEEEEEEEFu);
        }
        put16(rt, frame.at(0x82u), static_cast<std::uint16_t>(-1));
        put16(rt, frame.at(0x80u), static_cast<std::uint16_t>(node_index));
        u32 walk = 0u;
        if (node_index >= 0) walk = word(rt, self) + static_cast<u32>(node_index) * 0xF0u;
        put(rt, frame.at(0xA4u), self);
        put8(rt, frame.at(0x60u), byte_u(rt, frame.at(0x8Cu)));
        put(rt, frame.at(0xA8u), walk);
        put(rt, frame.at(0xA0u), word(rt, frame.at(0x60u)));
        put(rt, frame.at(0x6Cu), 0u);
        put(rt, frame.at(0x68u), walk);
        put(rt, frame.at(0x64u), self);
        put(rt, frame.at(0xACu), 0u);
        for (;;) {
            const u32 current = word(rt, frame.at(0xA8u));
            if (current == 0u) break;
            if (record == current) {
                (void)call_set(rt, ctx, 0x08C48004u, {frame.at(0xB0u), frame.at(0x80u), frame.at(0xA0u)});
                put(rt, frame.at(0xA0u), word(rt, frame.at(0xB0u)));
                put(rt, frame.at(0xA4u), word(rt, frame.at(0xB4u)));
                put(rt, frame.at(0xA8u), word(rt, frame.at(0xB8u)));
                put(rt, frame.at(0xACu), word(rt, frame.at(0xBCu)));
            } else {
                put(rt, frame.at(0xACu), current);
                const u32 next = call_set(rt, ctx, 0x08C46D74u, {current, frame.at(0xA0u), self});
                const s32 next_index = static_cast<std::int16_t>(static_cast<std::uint16_t>(next));
                if (next_index >= 0) put(rt, frame.at(0xA8u), word(rt, frame.at(0xA4u)) + static_cast<u32>(next_index) * 0xF0u);
                else put(rt, frame.at(0xA8u), 0u);
            }
        }
        const u32 chosen = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(half_u(rt, frame.at(0x80u)))));
        put16(rt, slot, static_cast<std::uint16_t>(chosen));
        if (static_cast<s32>(chosen) < 0) put16(rt, slot + 2u, static_cast<std::uint16_t>(half_u(rt, slot + 2u) | 0x8000u));
    }
    (void)call_set(rt, ctx, 0x08B01778u, {self, index});
    const s32 link = static_cast<std::int16_t>(half_u(rt, self + 0x1Cu));
    const u32 links = word(rt, self + 0x24u);
    u32 node = 0u;
    if (link >= 0) node = word(rt, links) + static_cast<u32>(link) * 0xF0u;
    put(rt, frame.at(0xA8u), node);
    put(rt, frame.at(0xA4u), links);
    put(rt, frame.at(0xA0u), word(rt, frame.at(0x50u)));
    put(rt, frame.at(0x5Cu), 0u);
    put(rt, frame.at(0x58u), node);
    put(rt, frame.at(0x54u), links);
    put(rt, frame.at(0xACu), 0u);
    for (;;) {
        const u32 current = word(rt, frame.at(0xA8u));
        if (current == 0u) break;
        if (record == current) {
            (void)call_set(rt, ctx, 0x08C48120u, {frame.at(0xC0u), self + 0x1Cu, frame.at(0xA0u)});
            put(rt, frame.at(0x20u), word(rt, frame.at(0xC0u)));
            put(rt, frame.at(0x24u), word(rt, frame.at(0xC4u)));
            put(rt, frame.at(0x28u), word(rt, frame.at(0xC8u)));
            put(rt, frame.at(0x2Cu), word(rt, frame.at(0xCCu)));
            break;
        }
        put(rt, frame.at(0xACu), current);
        const s32 step = static_cast<std::int16_t>(static_cast<std::uint16_t>(half_u(rt, current + 0xE8u)));
        u32 next = 0u;
        if (step >= 0) next = word(rt, frame.at(0xA4u)) + static_cast<u32>(step) * 0xF0u;
        put(rt, frame.at(0xA8u), next);
    }
    const u32 first = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(half_u(rt, self + 0x0Cu))));
    const u32 ring = self + 0x0Cu;
    s32 position = -1;
    put16(rt, record + 0xE8u, static_cast<std::uint16_t>(first));
    if (record != 0u) {
        const u32 delta = static_cast<u32>(static_cast<s32>(record - word(rt, word(rt, self + 0x14u))) >> 4);
        position = static_cast<std::int16_t>(delta * 0xEEEEEEEFu);
    }
    if (static_cast<std::int16_t>(half_u(rt, ring)) == -1) put16(rt, ring + 2u, static_cast<std::uint16_t>(position));
    put16(rt, ring, static_cast<std::uint16_t>(position));
    const u32 count = word(rt, ring + 4u) + 1u;
    put(rt, ring + 4u, count);
    ctx.gpr[2] = count;
}

// 0x08AC9CC8(self, name, create): looks the name up (08AC99A4 over the pair 08B1CE38 returns); a hit returns
// entry + 0x28. Without `create` (low byte) 0. Else a new entry (08AC9A68): for the name 0x08CB4948 an object per word
// of the zero-terminated list 08C3CEDC(0x08D00120) is made (08B62344(20) + 08AD5590, named by 08B37640, through
// 08AD5460 / 08AD542C / 08ADC988) into the vector at entry + 0x30, 08AD36AC is told the size sum and 08AC963C(entry,
// object->+0x10, text, size, index, running sum) records each; for any other name one object is made from the name
// (destroyed through its virtual slot 4 and the entry 08AC9240 on failure), pushed on that vector and recorded.
// Success sets entry->+0x28 = self, entry->+0x2C = entry and returns entry + 0x28.

} // namespace
} // namespace new_batch_main_241
} // namespace gt::game

#define NEWMAIN241(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_241::name, gt::ReturnKind::kind)
NEWMAIN241(0x08B025D4u, func_08B025D4, Word);

// ===== merged from draft batch 242 (mergedrafts.sh) =====
// New batch, main session 242: seven functions the recompiler emitted that no src/ file defines or registers. Written
// by hand from `tools/disasm` as structured C; a draft batch, not verified by the differential gate.
//
// Shapes: two walks over an intrusive list of nodes (0x08A91AEC, 0x089EB244) that hand each element to a virtual; a
// strip builder over a table of 24-byte records (0x088C9C08); a straight-line slice of a 3D transform (0x088ACFD8); the
// same binary subdivision written twice (0x08901DB8 / 0x089041C8, byte-table offset 0x98 vs 0x80 and a different
// delegate); and a UMD read loop (0x08B14188) whose imports are the unresolved `scesupPreAcc` stubs.
//
// The delay slot of a `jal` runs BEFORE the call, so values a call leaves for the next instruction are read after it and
// values stored in its delay slot are the pre-call ones. v0 (and v1 / f0 where a caller could read them) is left as the
// original leaves it on every path: the call helpers below keep v0 / v1 / f0 of the callee, which is what a callee that
// never writes v0 hands on. Guest memory only through the helpers; locals are named and typed as the asm shows them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_242 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values afterwards, and the argument registers
// the original sets before the `jal` are written to the context, so a callee that reads one the call does not pass sees
// the value the original had.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                     std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_set(rt, ctx, target, arguments).v0;
}
// `lw v1, slot(vtable); jalr v1` with v0 = the slot and v1 = the vtable, as the original leaves them.
GuestResult call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_set(rt, ctx, target, arguments);
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }

// Allegrex `trunc.w.s`: toward zero; NaN and values out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
// The compiler's float -> unsigned-bits conversion: trunc.w.s, plus the 2^31 fixup for values >= 2^31 (0x4F000000).
u32 float_bits_unsigned(float value) {
    constexpr float kTwo31 = 2147483648.0f;
    if (!(kTwo31 <= value)) return static_cast<u32>(trunc_w_s(value));
    return static_cast<u32>(trunc_w_s(value - kTwo31)) | (0x8000u << 16);
}

// -------------------------------------------------------------------------------------------------------------------
// 0x08A91AEC (a0 = object, a1 = handed to every visitor): walks word(a0 + 0x14)'s chain, asks each node's object about
// the object's own word +0x14 and either dispatches it through vtable slot 0x28 or looks the pair up in a map and runs
// the mapped visitor's slot 0x28. The chain is advanced with 0x08B5F100 until it hands back the node at sp + 0x34.

// -------------------------------------------------------------------------------------------------------------------
// 0x089EB244 (a0 = object, a1 = handed to the callbacks): takes the lock at 0x08CF575C, reads the two indices at +0x19C
// / +0x1A0 (publishing the first, or -1 when they are equal), and for index 0x19C calls 0x089E7700 first and otherwise a
// run of 0x089E75AC / 0x089E7020 / 0x089E7520 / 0x089E7340. When +0x188 (index 0x19C) or +0x18C (index 0x1A0) is set it
// builds a temporary list on the frame and runs the object's slot 0xCC over it (two or three entries, a3 = the list).

// -------------------------------------------------------------------------------------------------------------------
// 0x088C9C08 (a0 = the row container, a1 = handed to 0x08AF26F0): for every row (word +0x28 of them) and both bands
// (+0x1F8 apart) builds 20 quads over the 24-byte records at +0xAB0 + row * 0x3F0, each quad two 0x30-byte vertices
// with the packed colour (alpha 0 on the first vertex of band 0, 204 otherwise).

// -------------------------------------------------------------------------------------------------------------------
// 0x088ACFD8 (a0 = the transform object, a1 = two floats out, a2 = a matrix, a3 = another, t0 = a third): the two-sided
// slice through the plane the object's +0x42C / +0x430 scales define. Straight line, no branches.

// -------------------------------------------------------------------------------------------------------------------
// 0x08901DB8 / 0x089041C8: one body, the twins differ only in the byte table's offset in the object (0x98 vs 0x80) and
// the function the negative-level path hands the job to. a0 = object, a1 = passed through, a2 = the node (six floats:
// two control points at lane k and k + 3), a3 = the first point array, t0 = the second, t1 = the table index, t2 = the
// level, t3 = the node lane. Returns 1 when a child reports a hit, 0 otherwise.
s32 spine_step(Runtime &rt, AllegrexContext &ctx, u32 address, u32 table_offset, u32 delegate) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 node = ctx.gpr[6];
    const u32 out_a = ctx.gpr[7];
    const u32 out_b = ctx.gpr[8];
    const u32 index = ctx.gpr[9];
    const s32 level = static_cast<s32>(ctx.gpr[10]);
    const u32 lane = ctx.gpr[11];
    GuestFrame frame(ctx, 0x70u);
    const auto answer = [&](s32 value) {
        ctx.gpr[2] = static_cast<u32>(value);
        return value;
    };
    const auto recurse = [&](u32 child_node, u32 a3, u32 t0, u32 table_index, s32 child_level, u32 child_lane) {
        return static_cast<s32>(call_set(rt, ctx, address,
                                          {self, argument, child_node, a3, t0, table_index,
                                           static_cast<u32>(child_level), child_lane})
                                    .v0);
    };
    if (level < 0) {
        return answer(static_cast<s32>(call_set(rt, ctx, delegate,
                                                 {self, argument, node, out_b, lane, index,
                                                  static_cast<u32>(level), lane})
                                           .v0));
    }
    const u32 byte = rt.memory().load8(word(rt, self + table_offset) + index);
    const unsigned k = byte >> 6;
    const float weight = (static_cast<float>(byte & 0x3Fu) + 0.5f) * 0.015625f;
    const float height = psp_mul(float_at(rt, node + 4u * k), 1.0f - weight) +
                         psp_mul(weight, float_at(rt, node + 0xCu + 4u * k));
    const float to_a = float_at(rt, out_a + 4u * k) - height;
    const float to_b = float_at(rt, out_b + 4u * k) - height;
    const u32 child_lane = lane * 2u;
    const u32 copy = frame.at(0xCu);
    const u32 split = frame.at(0u);
    const u32 child_index = index + (1u << (static_cast<unsigned>(level) & 31u));
    if (psp_mul(to_a, to_b) < 0.0f) {
        // The segment crosses the surface: split it at the crossing point and pin the node's lane to the height.
        // The two point arrays are read before the node copy is written (the original loads them first).
        const float span = float_at(rt, out_b + 4u * k) - float_at(rt, out_a + 4u * k);
        const float along = psp_mul(height - float_at(rt, out_a + 4u * k), 1.0f / span);
        const float rest = psp_mul(to_b, 1.0f / span);
        const float point_a0 = float_at(rt, out_a);
        const float point_a1 = float_at(rt, out_a + 4u);
        const float point_a2 = float_at(rt, out_a + 8u);
        const float point_b0 = float_at(rt, out_b);
        const float point_b1 = float_at(rt, out_b + 4u);
        const float point_b2 = float_at(rt, out_b + 8u);
        for (u32 i = 0; i < 6u; ++i) put_float(rt, copy + 4u * i, float_at(rt, node + 4u * i));
        put_float(rt, split + 8u, psp_mul(rest, point_a2) + psp_mul(along, point_b2));
        put_float(rt, split, psp_mul(rest, point_a0) + psp_mul(along, point_b0));
        put_float(rt, split + 4u, psp_mul(rest, point_a1) + psp_mul(along, point_b1));
        put_float(rt, split + 4u * k, height);  // the asm's `swc1 f20, 0(s6)` with s6 = sp + 4k: the split's own lane, exact
        if (to_a < 0.0f) {
            put_float(rt, copy + 0xCu + 4u * k, height);
            if (recurse(copy, out_a, split, index + 1u, level - 1, child_lane) != 0) return answer(1);
            put_float(rt, copy + 0xCu + 4u * k, float_at(rt, node + 0xCu + 4u * k));
            put_float(rt, copy + 4u * k, height);
            if (recurse(copy, split, out_b, child_index, level - 1, child_lane + 1u) != 0) return answer(1);
            return answer(0);
        }
        put_float(rt, copy + 4u * k, height);
        if (recurse(copy, out_a, split, child_index, level - 1, child_lane + 1u) != 0) return answer(1);
        put_float(rt, copy + 0xCu + 4u * k, height);
        put_float(rt, copy + 4u * k, float_at(rt, node + 4u * k));
        if (recurse(copy, split, out_b, index + 1u, level - 1, child_lane) != 0) return answer(1);
        return answer(0);
    }
    // No crossing: one child over a copy of the node with one lane pinned to the height.
    for (u32 i = 0; i < 6u; ++i) put_float(rt, copy + 4u * i, float_at(rt, node + 4u * i));
    if (to_a < 0.0f) {
        put_float(rt, copy + 0xCu + 4u * k, height);
        if (recurse(copy, out_a, out_b, index + 1u, level - 1, child_lane) != 0) return answer(1);
    } else {
        put_float(rt, copy + 4u * k, height);
        if (recurse(copy, out_a, out_b, child_index, level - 1, child_lane + 1u) != 0) return answer(1);
    }
    return answer(0);
}


// -------------------------------------------------------------------------------------------------------------------
// 0x08B14188 (a0 = the reader object): a UMD read loop. Takes the handle at 0x08CB4BA0, seeks to +0x254, then reads
// +0x20000-byte chunks through 0x08B33D3C while the 64-bit byte counter lasts, advancing the offset at +0x274 and the
// state at +0x278 (0 = running, 1 = +0x27C asked to stop, 2 = a step failed). The imports are the unresolved
// `scesupPreAcc` stubs at 0x08C7B208 / 0x08C7B210 / 0x08C7B218 / 0x08C7B228 / 0x08C7B230 / 0x08C7B238.

} // namespace
} // namespace new_batch_main_242
} // namespace gt::game

#define NEW242(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_242::name, gt::ReturnKind::kind)

// ===== merged from draft batch 243 (mergedrafts.sh) =====
// New batch main 243 (main session): functions called by code already in src/ but never written by hand,
// so no route could compare them with useful inputs. Written as structured C from `tools/disasm`; this is
// a draft batch, unverified until the differential gate runs it.
//
// Skipped: 0x08C677D4 (the printf-style formatter: it lowers `sp` by a run-time amount for the argument
// buffer and its return path hands the stack pointer back through $fp, so its frame cannot be written as
// a plain GuestFrame without modelling that alloca; left for a dedicated pass).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_243 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0 / v1 / f0 as the callee left them (a callee that never sets v0 hands the
// previous one on to the code after it).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments ($f12-f$f15).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call with the argument registers set like the original (a0-a3, t0-t3) and the float registers
// $f12-$f15; v0 / v1 / f0 stay as the callee left them.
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
    return call_keepf(rt, ctx, target, arguments, float_arguments);
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 load16(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The compiler's virtual calls; the register that holds the function pointer differs between them and a
// callee that never writes v0 hands the caller whatever the original left there.
GuestResult call_slot_fn(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}
GuestResult call_slot_table(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[2] = table;  // `lw v0, 0(object); lw v1, off(v0); jalr v1`
    ctx.gpr[3] = function;
    return call_keep(rt, ctx, function, arguments);
}

// --- 0x08B7394C ---
// A command parser: memset the 0x9C8-byte output, take the record 08B7721C(index - 1, self + 0x4D8), walk
// its text with the varint reader 08B727A4 / 08B727D8, run the L / R / P command loop (08B72704 resolves a
// command byte, 08B72830 applies it), then the final 08B73410 pass with a mode-dependent cursor from
// self (+4, +8, +0x10) or record + 8. Returns 0, or 3 / 5 on the early outs.

// --- 0x08BED390 ---
// vector<T>::insert at a position; T is 0x30 bytes (word 0 = vtable, words +4 / +8, floats +0xC..+0x2C).
// When the vector is full it grows (0x08B35840 allocates, 0x08BE64BC moves the two ranges, 0x08BE58F0
// destroys the old ones); otherwise the last element is copied into the free slot, the tail is shifted up
// one slot (fields +4..+0x2C, the destination's vtable word left alone), the stack temporary built from
// a2 is copied into *position and destroyed by 0x089D6684.

// --- 0x089AC2A8 ---
// Draws a quad or a six-vertex fan: the strip kind comes from 089FA8A0(object); with 4 the six points
// (midpoint + the four corners and the closing corner) go through 089A900C / 089A9064 and the virtual at
// slot 0x10C gets a1 = 5, a2 = 6; otherwise the four corners are built, the virtual at 0x108 runs and the
// virtual at 0x10C gets a1 = 4, a2 = 4. Only points normalized by (f12, f13), which must both be > 0.

// --- 0x08AC8110 ---
// The stream driver's run loop: set the reader up (08B0C99C / 08B0C650), start the two callbacks
// (08AC79B0 over 08B2E314/08B2E134), then pump 08AC7508 / 08AC7488 / 08AC7384 until 0x566 clears or the
// 0x564 flag ends it. The teardown releases 0x570, 0x5BC and the stream; the final block releases 0x574
// and 0x598 and sets 0x569.

// --- 0x088C2A9C ---
// The per-frame state machine of a track/camera object: self+4 holds two words and self+0x24 the state
// object (its +2 halfword is the flag word, +0xA5 the state). The state picks one of the ten handlers,
// which run the object's virtuals (slots 0x14 / 0x48 / 0x4C) and the 088BF978 callback; everything ends
// by clearing flag bits 4 and 6, storing the state back and returning the new flags.

} // namespace
} // namespace new_batch_main_243
} // namespace gt::game

#define MAIN243(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_243::name, gt::ReturnKind::kind)

// ===== merged from draft batch 244 (mergedrafts.sh) =====
// New batch 244 (main session): functions the recompiler emitted that no src/ file defines or registers,
// written by hand from `tools/disasm` as structured C. A draft batch: nothing here is verified yet, and the
// input shapes its synthetic cases need were written next to the batch (one line per address), not committed.
//
// The helpers below cover the shapes this batch repeats: a guest call that leaves v0/v1/f0 as the callee left
// them (several paths test the *integer* result of a float helper), the virtual call the compiler writes, and
// the "unexpected null" check (a null jumps over a call to func_08A5BB7C with the message, then the code goes on
// with the null).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_244 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold what the callee returned, as after the `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with the argument registers set like the original sets them before the `jal` (a0-a3, t0-t3 in order)
// and the float arguments in f12-f15: what the callee is not given stays as the caller had it.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                     std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = value;
    }
    return call_keep(rt, ctx, target, arguments, floats);
}
// A virtual call as the compiler writes it: `lw v1, 0(object); lw v0, slot(v1)` and `jalr v0` with a0 = object
// unless the caller passed another set (the original's v1 / v0 hold the vtable and the target at the call).
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                         std::initializer_list<float> floats = {}) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments, floats);
}
// The null check the original compiles as "branch over a call to the null-message printer"; the code then goes on
// with the null (the printer throws in the release build, this is the debug shape).
u32 checked(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 message) {
    if (pointer == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    return pointer;
}
// Destructor of the value-object library the batch uses: func_08A5B9EC(object).
constexpr u32 kDestroy = 0x08A5B9ECu;

// The element count of a begin/end pair as the asm computes it: `subu`, `sra 2`, then compared unsigned.
u32 element_count(u32 begin, u32 end) { return static_cast<u32>(static_cast<s32>(end - begin) >> 2); }

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the empty
// rep is 0x08D74FD0, the count 4 bytes before the data): unless the rep is the empty one, func_08B60804 steps
// the count by -1 and func_08B8542C(rep, scratch) frees it when the old count was not positive.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 scratch) {
    const u32 text = word(rt, slot);
    const u32 rep = text - 0xCu;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

// f20, f21 and f22 are callee-saved: the original restores them from its frame on every exit.
struct SavedFloats {
    AllegrexContext &ctx;
    float f20, f21, f22;
    explicit SavedFloats(AllegrexContext &c) : ctx(c), f20(c.fpr[20]), f21(c.fpr[21]), f22(c.fpr[22]) {}
    ~SavedFloats() {
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
        ctx.fpr[22] = f22;
    }
};

// --- batch ---

// 0x08902884 (out = a0, object = a1, source = a2): samples the object's circular track of 40-byte points. The
// point index comes from func_08900F94(object, func_0890103C(object, source->+4)), the two angles
// source->+0 and point->+0x24 drive two func_089010A0 calls whose ratio f20 = first / second scales the
// tangents; the point's +0xC..+0x14 (or +0x18..+0x20 on the non-negative side of source->+0) is combined with
// the next point's into a direction, normalized, scaled by |source->+0|, offset by source->+0 and lifted by 3;
// out is written and returned, and func_08902554(object, sp + 0x90, out) may replace out->+4 with sp + 0x94.

// 0x0891E5BC (out = a0, target = a1, pose = a2, index = a3): with two objects looked up at `index` and the next
// stride in the pose's list, builds a matrix from their virtual +0x38 / +0x3C vectors, turns it with the +0x20..
// +0x28 floats, prints it with a 4x4 frame at sp + 0x80 and classifies target->+0x218 into target->+0x224 (1/0/3/2
// above 5, above 0, below -5, below 0), then scales by min(target->+0x218 / 30, 1) (unused) and hands the
// state's 0x48-byte table row (0x08CF213C + state * 72) to func_0891E2A8(out, target, row). Returns out; a
// missing object stores 0 first and still reaches the table.

// 0x08A54B50 (out = a0, source = a1, context = a2): builds a value object into `out` (returned). With
// source->+0x58 set: an offset s1 = context->+0x1C (or the +0xC of context->+0x18 when that is zero), the owner
// context->+0x14's virtual slot 0x120 gives a length and func_08A950D0(sp + 0x20, s1, length, 16) a record whose
// slots 0xDC / 0xD8 give two numbers; a 24-byte block (func_08A5BC20) is filled by func_08A56018, wrapped
// (func_08A5BAB8, func_08A52AA8) and func_08A57B54(sp + 0x10, sp + 0x18, sp + 0x1C, first) builds the value,
// taken by func_08A56974 and assigned to out (func_08A76ABC). With the byte clear: for every node of source's
// circular list (from source->+0x44 to the sentinel source + 0x3C, step func_08B5F16C) a 24-byte object
// (func_08A76ACC, vtable 0x08CB6B88, func_08A6972C copying node->+0x10) joins out's value list through
// func_08A57B54 / virtual slots 0xF0 and 0xA0. Temporaries are destroyed on the way out.

// 0x08AB73CC (self = a0, writer = a1): a debug dump of `self`. With self->+0x10 set: func_08AB7054(sp + 0x14, self)
// and func_08AB7004(sp + 0x10, self) produce two strings, printed through func_08A767EC(writer, 0x08CB42B0, sp + 0x14,
// sp + 0x10) and released; when self's vector at +0x14 is non-empty, each element (checked against 0x08CB4274) gets
// its virtual slot 0x18 called with the writer, wrapped in func_08A768CC / func_08A768E0. With the byte clear: a
// vector at sp + 0x18 is filled by func_08AB70A4(self); each element is converted twice (func_08AAE2D4,
// func_08AAE224) into strings that are printed (0x08CB42C4) and released, then self's +0x14 vector is walked the same
// way, then one (func_08A768E0, func_08A767EC 0x08CB42C0) pair is printed per vector element and the vector is
// destroyed. v0 is the last call's result (the vector's word count on the destroy-the-empty-vector path).

// 0x088D13E0 (holder = a0, param1 = a1, context = a2, object = a3): a per-object state machine. scene =
// func_088DCD28(context), count = scene's slot 0x8C, list = context->+0x14C's slot 0x2C; list's slots 0x34 / 0x3C /
// 0x40 fill three words at sp + 0, +4, +8 which func_088FB0C8 turns into angles; scene's slot 0x94 decides `inside`
// (how many indices answer non-zero) and the two func_088FB100 results at f22 / f21. The switch on holder->+0x54
// (table 0x08C89E94, 7 entries: 0x088D1570, 0x088D1720, 0x088D168C, 0x088D16FC, 0x088D1708, 0x088D172C twice;
// anything above 6 takes case 0 with v0 = 0): state 1 -> 2, state 3 -> 4, state 4 -> 2 when func_088D0F38 fails,
// states 5/6 -> 0; case 2 runs func_088D0F38 then func_088FB144 and ends at 5 / 6; case 0 (with `inside` non-zero)
// runs two func_088FB144 checks, and when every index was inside compares the two func_088FB100 angles, then
// func_088D390C(sp + 0xC, sp + 0x18) and func_088D2DE0 measure holder->+0 to set state 1 when the scene's slot 0x3C
// moved by more than 0x3FB2B8C3 and |f22| < |f21|. v0 keeps the register the asm leaves on every exit (the last
// call's result, the constant a case stores, or the jump table's entry address).

// 0x08A7DF34 (result = a0, source = a1): joins one or more values of `source` into `result`. The word pair at
// source->+0 / +4 is a vector of pointers whose element count (difference >> 2) decides: fewer than 2 (the small
// path) builds a temporary with func_08A5D438(sp + 0x14) and func_08A7D710(sp + 0x18, result, sp + 0x14, source)
// and, when the temporary at sp + 0x14 exists, hands it (func_08A5D444) to func_08A7DE18 with the value at
// sp + 0x18; a count of exactly 1 uses func_08A7DA34 into sp + 0x14 with the temporary at sp + 0x18 instead.
// Otherwise func_08A759BC(source) gives the count: a vector of that many pointers is allocated
// (func_08A5BC20, page 0x08A696E4), filled by func_08C251D0 and defaulted to 0x08CF6FDC, its elements 1..n-1
// built from source 0..n-2 by func_08A759E0 / func_08A6A23C; func_08A76744(sp + 0x28) and func_08A76AA0(sp + 0x14)
// wrap it, func_08A7DBB0 writes `result`, func_08A76AB4(sp + 0x18, 0x08CF6ED8) and func_08A7C28C decide whether the
// last value (func_08A759E0(sp + 0xC)) equals the global at 0x08CF6FA0 (func_08A7D24C) or must be built again from
// source and assigned to it (func_08A7DE18), then every temporary and the vector are released and v0 is the last
// call's result (the vector's word count when its begin pointer is null).

} // namespace
} // namespace new_batch_main_244
} // namespace gt::game

#define NEW244(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_244::name, gt::ReturnKind::kind)

// ===== merged from draft batch 245 (mergedrafts.sh) =====
// New batch, main session 245: functions the recompiler emitted that no src/ file defines or registers. Written by
// hand from `tools/disasm` as structured C; a draft batch, not yet verified by the differential gate. The helpers below
// cover the shapes it repeats: a guest call that leaves v0/v1/f0 as the callee leaves them, the byte readers, and the
// frame guard for the callee-saved floats.
//
// Input shapes (the gate's synthetic generator needs them; see /tmp/claude-1000/shapes_main245.txt): 0x089419D8 writes
// a 0x60-byte section and reads a 0x18-byte record, 0x08AA6E38 reads a cursor word and walks the byte string it points
// at, 0x08B137E0 walks the record array at +0x2D4 of a large section (its record count at +0x4D4 is past the 1024-byte
// shape cap, so most synthetic inputs end in the same fault as the original and are simply not comparable).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_245 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s16 = std::int16_t;
using s8 = std::int8_t;
using GuestResult = gt::GuestResult;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them (a callee that never writes v0 hands the caller's value on).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments in $f12-$f19.
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lbu` / `lhu` / `lh` / `seb` widen a loaded field the way the instruction does.
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
s16 half_s(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<s8>(value))); }

// $f20 and $f22 are callee-saved: the body sets them where the original does and the caller's values come back at exit.
class SavedFloats {
public:
    SavedFloats(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(0u) {
        for (const unsigned reg : registers) {
            saved_[count_] = ctx.fpr[reg];
            indexes_[count_] = reg;
            ++count_;
        }
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < count_; ++i) ctx_.fpr[indexes_[i]] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[8]{};
    unsigned indexes_[8]{};
    unsigned count_;
};

// The flag word the two vector writers check (0x08CDE508 + 0x14D); nonzero stores the vectors straight.
constexpr u32 kVectorFlagBase = 0x08CDE508u;

// 0x089419D8 (a0 = the section to fill, a1 = the packed record, a2 = a percentage byte, a3 = the mode, t0 = a config
// object, f12 = a scale): fills the section's twelve parameters. In modes 1 and 3 the first value is the halfword at
// +0x12 through 0x0895EDD8 (fourth and fifth float arguments), otherwise the halfword at +0x10 times 980, scaled by
// the byte's percentage twice. 0x089416B8 turns the byte into the second scale. Modes 1 and 2 read two more halves as
// spline weights (0x0895EE04); every other mode reads four bytes (0x089416D4). Each pair of vectors then goes through
// 0x08941750, and with the flag at 0x08CDE655 set it is stored into the section as is, otherwise 0x08941784 writes it
// (a0-a2 point at the three x/y/z words, a3 is the config object, t0 the axis table).

// 0x08AA6E38 (a0 = a flag byte: zero takes the signed form, anything else the unsigned one; a1 = the format
// character; a2 = the reader's cursor word; a3 = a word holding the destination object): reads the value the character
// asks for out of the byte stream the cursor points at (B/b one byte, s two, i/f four, l/d eight, big-endian across the
// bytes), formats it into a temporary string object on the frame and appends that to the destination's vector at
// +0x14. Every formatter is picked by the character (0x08AB19B0 unsigned byte, 0x08A960C0 signed byte, 0x08AB022C
// unsigned half, 0x08A7334C signed half, 0x08A5FA8C int, 0x08A5DEE8 64-bit, 0x08A85B1C unsigned, 0x08A87EEC float,
// 0x08A8B098 another 64-bit); the temporary is released after the append. With the append room exhausted the vector
// grows through 0x08B8A03C, else the write pointer advances.

// 0x08B137E0 (a0 = the section, a1 = a key, a2 = a class byte): finds the key among the 8-byte records at +0x2D4
// (count at +0x4D4, the key being the halfword at record+4) by bubbling the matching record into order (the class
// bytes at record+6/+7 through 0x08B1205C decide); when it is absent, allocates the record's buffer for the key's
// range (the halfword pair at word(+0x248)[2*key] / [2*key+1], 64 bytes each) through 0x08B2BFDC, dropping the last
// record while that fails, finds the insertion point by the class bytes and stores the record. The buffer's answer
// from 0x08B2C1C0 is returned, and 0x08B2C1C0's argument (the record) is left at +0x2D0.

// 0x08908A14 (a0 = the output object, a1 = a path object whose word at +0x98 is the node list, a2 = the control
// array of six floats: four values at 0,4,8,0xC and their weights at 0xC,0x10,0x14, i.e. four (value, rate) pairs).
// 0x08908260 fills sp+0/sp+4 with two parameters (the path object at +0x20, the control array, the two outputs).
// The frame holds a table of 24-byte records from sp+8, each {node, parent level, step, value[3]}: levels 0 and 1
// are seeded with the two interpolations of the control array's first and last pair, then the loop walks the node
// list. A node's low two bits pick which of the four stencils it uses (0 ends the branch and asks 0x0890835C
// whether to accept it, storing the node's offset at a0+0x34); the stencil is evaluated (the node's value at +4
// against the four values and weights), the result pushed as a new level, and the walk either follows the node's
// +8 link or backtracks to the record's saved node and parent level. The return is 1 when a branch was accepted and
// 0 when the list is exhausted.
} // namespace
} // namespace new_batch_main_245
} // namespace gt::game

#define NEW245(address, name) GT_DECOMP(address, gt::game::new_batch_main_245::name, gt::ReturnKind::Word)
