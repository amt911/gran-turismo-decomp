// ---- from main-session batch 311 (draft d6a6dbe39939a9ad4189b2014088b13002f46ee3) ----
// New batch, main session 311: two large functions written by hand from `tools.disasm` as structured C. This is a
// draft batch: the synthetic gate could not compare these before (their inputs fault in the scenes), so the per-address
// input shapes that ship with this batch (reg:a0=struct:SIZE field:+OFF=ptr|int:LO..HI, see host/synth_case.hpp) matter
// as much as the code. Nothing here is verified yet.
//
// The audits: frame_audit reports 0 wrong; literal_check and arg_reads are clean; sp_loads lists seven loads of
// s0/s1/s4 from the frame at an offset they were not saved to — they are this code's own locals (+0x20, +0x34, +0x38),
// modelled as `word(rt, frame.at(..))` and as the two range locals respectively, not callee-saved reloads.
//
// Both functions keep the original's memory layout: the 0x1C-byte list nodes of the first one and the 0x1C0-byte
// display-list objects of the second are guest memory the callees read back, so every store is modelled where the asm
// makes it (including the stores in a delay slot, which happen before the branch or call they belong to).
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_311 {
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
// A guest call that leaves v0 / v1 / f0 as the callee left them (the 64-bit results and the float getters).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments (f12, f13, ...).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(vtable); lw v0, off(v1); jalr v0`: v1 holds the vtable and v0 the target as the callee starts.
u32 call_target(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 offset, std::initializer_list<u32> arguments) {
    const u32 target = word(rt, vtable + offset);
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// `lw v0, off(vtable); jalr v0`: the callee starts with v0 = the address of its own slot (a virtual that never writes
// v0 hands that on to the caller).
u32 call_vtable(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 offset, std::initializer_list<u32> arguments) {
    const u32 target = word(rt, vtable + offset);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
void copy_bytes(Runtime &rt, u32 destination, u32 source, s32 count) {
    for (s32 i = 0; i < count; i++) {
        const u32 offset = static_cast<u32>(i);
        rt.memory().store8(destination + offset, rt.memory().load8(source + offset));
    }
}

// The display flag at +0xE0 bit 14 of a graphics object: `ins v0, zero, 14, 1` clears it, `ori v0, 0x4000` sets it, and
// the value left in v0 by each is what the asm returns.
u32 clear_enabled(Runtime &rt, u32 object) {
    const u32 value = word(rt, object + 0xE0u) & ~0x4000u;
    put(rt, object + 0xE0u, value);
    return value;
}
u32 set_enabled(Runtime &rt, u32 object) {
    const u32 value = word(rt, object + 0xE0u) | 0x4000u;
    put(rt, object + 0xE0u, value);
    return value;
}

// One 0x1C-byte list node {next, prev, flag, lo, hi, buffer, length} holding `size` bytes copied from `source`, with
// the given range and flag byte, linked at the end of `list` (0x08B5C078). The asm allocates the node with
// 0x08B35DA0(0x1C) — the `addiu v0, v0, 8; beqz v0` in front of the stores guards a null `node + 8`, as `new`-like
// helpers of this engine do — and the buffer, when the length is positive, with 0x08B6461C.
void push_node(Runtime &rt, AllegrexContext &ctx, u32 list, u32 source, s32 size, u32 low, u32 high, u32 flag) {
    const u32 node = call(rt, ctx, 0x08B35DA0u, {0x1Cu});
    if (node + 8u != 0u) {
        put(rt, node + 0x0Cu, low);
        put(rt, node + 0x10u, high);
        put_byte(rt, node + 8u, flag);
        put(rt, node + 0x14u, 0u);
        put(rt, node + 0x18u, static_cast<u32>(size));  // in the `blez` delay slot: stored for every length
        if (size > 0) {
            const u32 copy = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(size)});
            put(rt, node + 0x14u, copy);
            copy_bytes(rt, copy, source, size);
        }
    }
    call(rt, ctx, 0x08B5C078u, {node, list});
}

// The four-step string an entry's identifier is built from: 0x08A69B3C builds a localized string into `text` from
// `source`, 0x08969160 opens a temporary at `temporary`, 0x08A7BFD0 formats `object` from both into the temporary, the
// temporary's first word is the handle the caller keeps (read before the release), then 0x08A5B9EC releases the
// temporary and 0x08A69D68 the text.
u32 build_handle(Runtime &rt, AllegrexContext &ctx, u32 object, u32 text, u32 temporary, u32 source) {
    call(rt, ctx, 0x08A69B3Cu, {text, source});
    call(rt, ctx, 0x08969160u, {temporary});
    call(rt, ctx, 0x08A7BFD0u, {object, temporary, text});
    const u32 handle = word(rt, temporary);
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    call(rt, ctx, 0x08A69D68u, {text});
    return handle;
}

// The object's +0x54 chain: each node's vtable +0x1B0 runs with the node as a0 (`lw v0, 0(node); lw v1, 0x1B0(v0)`), then
// the node's +0x54 word is the next one.
void walk_action(Runtime &rt, AllegrexContext &ctx, u32 node) {
    while (node != 0u) {
        call_vtable(rt, ctx, word(rt, node), 0x1B0u, {node});
        node = word(rt, node + 0x54u);
    }
}

// --- 0x08B3CA7C -----------------------------------------------------------------------------------------------------
// The gather pass of the visibility/target selection (a1 is the caller's list, a2 points at the mask word). For each of
// the object's (a0+0x10) slots whose bit is set in *a2, follow the slot array's +0xC chain and drop an entry whose
// +0x4 owner is the shared object at 0x08D694D8, whose owner answers its vtable +8 like the shared object does and is
// then rejected by its vtable +0xC, or whose vtable +0x18 answers non-zero. A survivor's vtable +0x14 fills a flag
// byte and a vector of 8-byte (lo, hi) pairs; those pairs become nodes on a temporary list, one bit buffer each.
// The nodes' ranges are merged with the running range, the peeled left/right neighbours become further nodes (flag 0),
// each surviving node's bit buffer is OR-ed into the running one, and the results are appended to a1: the flag-0 nodes
// through 0x08B3B900, the others through 0x08B3A778, and one combined node at the end.
//
// A node is 0x1C bytes: next +0, prev +4, flag byte +8, lo +0xC, hi +0x10, bit buffer +0x14, buffer length +0x18.
// 0x08B35DA0(0x1C) allocates it, 0x08B6461C(n) a buffer, 0x08B5C078(node, header) links it at the end of a list and
// 0x08C52288(header) destroys one ({next at +0, prev at +4}, the header is its own marker).
void func_08B3CA7C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xA0u);
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 mask_holder = ctx.gpr[6];

    // One bit per gathered id, sized from the global bit count at 0x08D694E4: (count / 8, signed, rounded toward zero)
    // plus one byte, which is also every node's buffer length.
    const s32 bit_count = static_cast<s32>(word(rt, 0x08D694E4u));
    const s32 byte_count = ((bit_count < 0 ? bit_count + 7 : bit_count) >> 3) + 1;
    const u32 buffer_size = static_cast<u32>(byte_count);
    u32 bits = 0u;
    if (byte_count > 0) {
        bits = call(rt, ctx, 0x08B6461Cu, {buffer_size});
        for (s32 k = 0; k < byte_count; k++) put_byte(rt, bits + static_cast<u32>(k), 0u);
    }

    const u32 list_a = frame.at(0x0Cu);
    const u32 list_b = frame.at(0x14u);
    put(rt, list_a, list_a);
    put(rt, list_a + 4u, list_a);
    put(rt, list_b, list_b);
    put(rt, list_b + 4u, list_b);
    s32 bounds_low = 0;
    s32 bounds_high = 0;
    const u32 combined_flag = 1u;

    // The slot loop. The count and the mask word are re-read every iteration, as the asm does.
    for (s32 i = 0;; i++) {
        if (!(i < static_cast<s32>(word(rt, self + 0x10u)))) break;
        const u32 masks = word(rt, mask_holder);
        const u32 byte_index = static_cast<u32>((i < 0 ? i + 7 : i) >> 3);
        if (((rt.memory().load8(masks + byte_index) >> (static_cast<u32>(i) & 7u)) & 1u) == 0u) continue;
        for (u32 entry = word(rt, word(rt, self + 4u) + static_cast<u32>(i) * 4u); entry != 0u; entry = word(rt, entry + 0xCu)) {
            const u32 owner = word(rt, entry + 4u);
            const u32 shared = word(rt, 0x08D694D4u + 4u);
            if (owner == shared) continue;
            // The asm reads the owner's vtable in a delay slot, before the null test, and re-reads the owner (and its
            // vtable) after the calls — a virtual may replace the entry's owner.
            u32 vtable = word(rt, owner);
            u32 final_owner = owner;
            if (owner != 0u && shared != 0u) {
                const u32 left = call_target(rt, ctx, vtable, 0x08u, {owner});
                const u32 other = word(rt, 0x08D694D4u + 4u);
                const u32 right = call_target(rt, ctx, word(rt, other), 0x08u, {other});
                const u32 refreshed = word(rt, entry + 4u);
                if (left != right) {
                    vtable = word(rt, refreshed);
                    final_owner = refreshed;
                } else {
                    const u32 verdict =
                        call_target(rt, ctx, word(rt, refreshed), 0x0Cu, {refreshed, word(rt, 0x08D694D4u + 4u)});
                    if (verdict != 0u) continue;
                    final_owner = word(rt, entry + 4u);
                    vtable = word(rt, final_owner);
                }
            }
            if (call_target(rt, ctx, vtable, 0x18u, {final_owner}) != 0u) continue;

            // The survivor's own id (read before the vtable call, as the delay slot does) and, after it, the bit
            // index and mask (signed / 8 and signed % 8, then sign-extended to a byte).
            const u32 id = word(rt, entry + 8u);
            const u32 list_c = frame.at(0x1Cu);
            put(rt, list_c, list_c);
            put(rt, list_c + 4u, list_c);
            const u32 gathered = frame.at(0x24u);
            put(rt, gathered + 0u, 0u);
            put(rt, gathered + 4u, 0u);
            put(rt, gathered + 8u, 0u);
            {
                const u32 owner_now = word(rt, entry + 4u);
                call_vtable(rt, ctx, word(rt, owner_now), 0x14u, {owner_now, frame.at(1u), gathered});
            }
            const s32 id_signed = static_cast<s32>(id);
            const s32 id_byte = (id_signed < 0 ? id_signed + 7 : id_signed) >> 3;
            const u32 shifted = 1u << (static_cast<u32>(id_signed % 8) & 31u);
            const u32 id_mask =
                static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(static_cast<std::uint8_t>(shifted))));

            // Each gathered pair becomes a node with its own buffer; the scratch buffer carries only the survivor's bit.
            for (u32 k = 0;; k++) {
                const u32 begin = word(rt, gathered + 0u);
                const u32 end = word(rt, gathered + 4u);
                const s32 elements = static_cast<s32>(end - begin) >> 3;
                if (!(k < static_cast<u32>(elements))) break;
                const u32 element = begin + k * 8u;
                const u32 low = word(rt, element);
                const u32 high = word(rt, element + 4u);
                const u32 flag = rt.memory().load8(frame.at(1u));
                const s32 element_bits = static_cast<s32>(word(rt, 0x08D694E4u));
                const u32 element_size = static_cast<u32>(((element_bits < 0 ? element_bits + 7 : element_bits) >> 3) + 1);
                u32 scratch = 0u;
                if (static_cast<s32>(element_size) > 0) {
                    scratch = call(rt, ctx, 0x08B6461Cu, {element_size});
                    for (u32 z = 0; z < element_size; z++) put_byte(rt, scratch + z, 0u);
                }
                const u32 at = scratch + static_cast<u32>(id_byte);
                put_byte(rt, at, rt.memory().load8(at) | id_mask);
                push_node(rt, ctx, list_c, scratch, static_cast<s32>(element_size), low, high, flag);
                if (scratch != 0u) call(rt, ctx, 0x08B61FC0u, {scratch});
            }

            // The walk 0x08C4F124 does (a no-op beyond advancing a0 to a1) then the temporary vector is released.
            call(rt, ctx, 0x08C4F124u, {word(rt, gathered), word(rt, gathered + 4u), frame.at(0u)});
            if (word(rt, gathered) != 0u) call(rt, ctx, 0x08B35254u, {word(rt, gathered)});

            // Only list C has nodes: its first node's range is the result so far (the asm copies its buffer into a
            // temporary and releases it again).
            if (word(rt, list_a) == list_a && word(rt, list_b) == list_b && word(rt, list_c) != list_c) {
                const u32 node = word(rt, list_c);
                const s32 size = static_cast<s32>(word(rt, node + 0x18u));
                u32 copy = 0u;
                if (size > 0) {
                    copy = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(size)});
                    copy_bytes(rt, copy, word(rt, node + 0x14u), size);
                }
                bounds_low = static_cast<s32>(word(rt, node + 0x0Cu));
                bounds_high = static_cast<s32>(word(rt, node + 0x10u));
                if (copy != 0u) call(rt, ctx, 0x08B61FC0u, {copy});
            }

            // List C's nodes: grow the range with each, and sort each range node into A (flag 0) or B.
            for (u32 node = word(rt, list_c); node != list_c; node = word(rt, node)) {
                const s32 low = static_cast<s32>(word(rt, node + 0x0Cu));
                const s32 high = static_cast<s32>(word(rt, node + 0x10u));
                const u32 flag = rt.memory().load8(node + 8u);
                bounds_low = low < bounds_low ? low : bounds_low;
                bounds_high = high > bounds_high ? high : bounds_high;
                push_node(rt, ctx, flag != 0u ? list_b : list_a, word(rt, node + 0x14u),
                          static_cast<s32>(word(rt, node + 0x18u)), static_cast<u32>(low), static_cast<u32>(high), flag);
            }
            call(rt, ctx, 0x08C52288u, {list_c});
        }
    }

    // List B's nodes: the parts below / above the accumulated range become new flag-0 nodes on list A, and their bit
    // buffers are OR-ed into the running one.
    if (word(rt, list_b) != list_b) {
        const s32 low_bound = bounds_low;
        for (u32 node = word(rt, list_b); node != list_b; node = word(rt, node)) {
            const s32 node_low = static_cast<s32>(word(rt, node + 0x0Cu));
            if (low_bound < node_low) {
                push_node(rt, ctx, list_a, word(rt, node + 0x14u), static_cast<s32>(word(rt, node + 0x18u)),
                          static_cast<u32>(low_bound), static_cast<u32>(node_low - 1), 0u);
            }
            const s32 node_high = static_cast<s32>(word(rt, node + 0x10u));
            const s32 high_bound = bounds_high;
            if (node_high < high_bound) {
                push_node(rt, ctx, list_a, word(rt, node + 0x14u), static_cast<s32>(word(rt, node + 0x18u)),
                          static_cast<u32>(node_high + 1), static_cast<u32>(high_bound), 0u);
            }
            // bits = bits | node buffer, through a copy the asm allocates, frees, re-allocates and copies again.
            u32 merged = 0u;
            if (static_cast<s32>(buffer_size) > 0) {
                merged = call(rt, ctx, 0x08B6461Cu, {buffer_size});
                copy_bytes(rt, merged, bits, byte_count);
                const u32 node_buffer = word(rt, node + 0x14u);
                for (u32 z = 0; z < buffer_size; z++)
                    put_byte(rt, merged + z, rt.memory().load8(merged + z) | rt.memory().load8(node_buffer + z));
            }
            if (bits != 0u) call(rt, ctx, 0x08B61FC0u, {bits});
            bits = 0u;
            if (static_cast<s32>(buffer_size) > 0) {
                bits = call(rt, ctx, 0x08B6461Cu, {buffer_size});
                copy_bytes(rt, bits, merged, byte_count);
            }
            if (merged != 0u) call(rt, ctx, 0x08B61FC0u, {merged});
        }
    }

    // List A first (0x08B3B900), then list B (0x08B3A778), then the combined range node.
    for (u32 node = word(rt, list_a); node != list_a; node = word(rt, node))
        call(rt, ctx, 0x08B3B900u, {output, node + 8u});
    for (u32 node = word(rt, list_b); node != list_b; node = word(rt, node))
        call(rt, ctx, 0x08B3A778u, {output, node + 8u});
    const u32 combined = call(rt, ctx, 0x08B35DA0u, {0x1Cu});
    if (combined + 8u != 0u) {
        put(rt, combined + 0x0Cu, static_cast<u32>(bounds_low));
        put(rt, combined + 0x10u, static_cast<u32>(bounds_high));
        put_byte(rt, combined + 8u, combined_flag);
        put(rt, combined + 0x14u, 0u);
        // The length store sits in the delay slot of the `blez`: it happens even when no buffer is allocated.
        put(rt, combined + 0x18u, buffer_size);
        if (static_cast<s32>(buffer_size) > 0) {
            const u32 copy = call(rt, ctx, 0x08B6461Cu, {buffer_size});
            put(rt, combined + 0x14u, copy);
            copy_bytes(rt, copy, bits, byte_count);
        }
    }
    call(rt, ctx, 0x08B5C078u, {combined, output});
    if (bits != 0u) call(rt, ctx, 0x08B61FC0u, {bits});
    call(rt, ctx, 0x08C52288u, {list_b});
    call(rt, ctx, 0x08C52288u, {list_a});
}

// --- 0x08815364 -----------------------------------------------------------------------------------------------------
// The per-frame update of a display-list driven panel group (a0 = the group, a1 = the frame's argument, a2 = the HUD
// description). The group's +0xAC object is its flag holder: with it null the function returns untouched, and when the
// HUD is hidden (+0x22B0 zero), its +0xF is clear or its +0xE is set, only bit 14 of the holder's +0xE0 is cleared.
// Otherwise the four component flags at +0xB0..+0xBC are cleared and, for each of the +4 count entries of the HUD
// description (its +0x558 table holding component indices below 4), the component's 64-bit identifier at +0x2A8 is
// created when empty (a string through 0x08A7BFD0, the id through 0x088A5EE0, a colour through 0x08935F64 and
// 0x089641DC) and its animation value in +0x24 is advanced by the elapsed time since the group's +0x18/+0x1C stamp
// (0x08C7AFF8 / 1000): below 0.1, 0.1..2, 2..5 and above 5 ms it picks the pan/scroll branch, the +0x2C8 position and
// its +0x2CA speed carry between frames, and the +0xE mode selects the start (1), end (2) or built (0) block.
// The branches under +0x2C8 >= 0x1E0 clear the +0xC4/+0xC8/+0xCC flags; the function always ends by setting bit 14 of
// the +0xAC holder.
// 0x0896A9C4 / 0x0896A35C (object, 0, &value, 0, 0) write the animation value at the given address; 0x08967530 /
// 0x08967538 read and clamp the component's float at +0xC8; 0x08ABC4C4 (string, 0x7FFFFFFF, 0, 1, +0x2D4) is the
// scrolling helper.
void func_08815364(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x230u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 hud = ctx.gpr[6];

    const u32 holder = word(rt, self + 0xACu);
    if (holder == 0u) return;  // v0 is the caller's, as the asm's jump to the epilogue leaves it
    if (rt.memory().load8(hud + 0x22B0u) == 0u || signed_byte_at(rt, hud + 0x0Fu) == 0 ||
        signed_byte_at(rt, hud + 0x0Eu) != 0) {
        ctx.gpr[2] = clear_enabled(rt, holder);
        return;
    }

    clear_enabled(rt, word(rt, self + 0xB0u));
    clear_enabled(rt, word(rt, self + 0xB4u));
    clear_enabled(rt, word(rt, self + 0xB8u));
    clear_enabled(rt, word(rt, self + 0xBCu));

    const s32 count = signed_half_at(rt, hud + 4u);
    if (count <= 0) {
        put_byte(rt, self + 0x0Eu, 0u);
        ctx.gpr[2] = static_cast<u32>(count);  // v0 still holds the count at the loop's exit
        return;
    }

    s32 level = -1;    // the +0x2C8 value of the entry whose index is the HUD's +0x12, as a truncated int
    s32 handled = 0;   // the entries the animation branch ran for
    const float one = 1.0f;
    const float two = 2.0f;
    const float quarter = 0.25f;

    for (s32 i = 0; i < count; i++) {
        const u32 index = static_cast<u32>(signed_half_at(rt, hud + 0x558u + static_cast<u32>(i) * 2u));
        if (index >= 4u) continue;
        const u32 slot = self + index * 8u;
        const u32 component = word(rt, self + 0xB0u + index * 4u);  // read before the empty test, as the delay slot does
        if ((word(rt, slot + 0x2A8u) | word(rt, slot + 0x2ACu)) == 0u) {
            const u32 found = call(rt, ctx, 0x0885EC28u, {word(rt, self), index});
            if (found != 0u) {
                const u32 shown = build_handle(rt, ctx, component, frame.at(0x04u), frame.at(0x20u), 0x08C98C2Cu);
                const GuestResult identifier = call_keep(rt, ctx, 0x088A5EE0u, {found});
                put(rt, slot + 0x2ACu, identifier.v1);
                put(rt, slot + 0x2A8u, identifier.v0);
                call(rt, ctx, 0x0893600Cu, {frame.at(0x50u)});
                call(rt, ctx, 0x08935B10u, {frame.at(0x50u), 0x08C98C2Cu, word(rt, slot + 0x2A8u),
                                            word(rt, slot + 0x2ACu)});
                const u32 style = call(rt, ctx, 0x088A6164u, {found});
                call(rt, ctx, 0x08932748u, {frame.at(0x50u), style});
                const u32 colour = call(rt, ctx, 0x08935F64u, {frame.at(0x50u)});
                put(rt, frame.at(0x40u), 0xFFFFFFFFu);
                put_float(rt, frame.at(0x3Cu), one);
                put_float(rt, frame.at(0x38u), one);
                put_float(rt, frame.at(0x34u), one);
                put_float(rt, frame.at(0x30u), one);
                call(rt, ctx, 0x089641DCu, {frame.at(0x30u), colour | 0xFF000000u});
                call_target(rt, ctx, word(rt, shown), 0x1BCu, {shown, frame.at(0x30u)});
                call(rt, ctx, 0x08932448u, {frame.at(0x50u)});
            }
            const u32 placed = build_handle(rt, ctx, component, frame.at(0x00u), frame.at(0x20u), 0x08C98C00u);
            call(rt, ctx, 0x0898A0CCu, {placed, hud + 0x588u + index * 128u});
        }

        // The animation value: 0x0896A35C writes it at +0x24, the +0xB8 getter says how far the entry is into its
        // own animation, and the +0x10 * handled comparison picks the pan direction.
        call(rt, ctx, 0x0896A35Cu, {component, 0u, frame.at(0x24u), 0u, 0u});
        const float current = float_at(rt, frame.at(0x24u));
        const float own = call_keepf(rt, ctx, 0x0896862Cu, {component}, {}).f0;
        const float distance = static_cast<float>(handled << 4) - current;
        float step = one;
        if (distance < 0.0f) {
            put_float(rt, frame.at(0x24u), current - two);
            call(rt, ctx, 0x0896A9C4u, {component, 0u, frame.at(0x24u), 0u, 0u});
            step = one;
        } else if (0.0f < distance) {
            if (0.0f < own) {
                step = own - quarter;
            } else {
                put_float(rt, frame.at(0x24u), current + two);
                call(rt, ctx, 0x0896A9C4u, {component, 0u, frame.at(0x24u), 0u, 0u});
                step = 0.0f;
            }
        } else {
            step = one;
            if (own < one) step = own + quarter;
        }
        call_keepf(rt, ctx, 0x089685BCu, {component}, {step});
        if (index == static_cast<u32>(signed_byte_at(rt, hud + 0x12u))) {
            call(rt, ctx, 0x0896A35Cu, {component, 0u, frame.at(0x24u), 0u, 0u});
            level = gt::trunc_word(float_at(rt, frame.at(0x24u)));
        }
        (void)set_enabled(rt, component);
        handled++;
    }

    if (handled == 0) {
        put_byte(rt, self + 0x0Eu, 0u);
        ctx.gpr[2] = static_cast<u32>(count);
        return;
    }

    if (signed_byte_at(rt, self + 0x0Eu) == 1) {
        // Mode 1: the entry's elapsed time (the 64-bit stamp at 0x08C7AFF8, in microseconds, over 1000) picks the
        // position branch, then the +0x2C8 position is wrapped by handled * 16.
        const u32 panel = word(rt, self + 0xC0u);
        const u32 inner = word(rt, panel + 0x90u);
        const GuestResult now = call_keep(rt, ctx, 0x08C7AFF8u, {self, 0u});
        const u32 low = now.v0 - word(rt, self + 0x18u);
        const u32 borrow = now.v0 < low ? 1u : 0u;
        const u32 high = now.v1 - word(rt, self + 0x1Cu) - borrow;
        const u32 elapsed_raw = call(rt, ctx, 0x08B702B4u, {low, high, 0x3E8u, 0u});
        const float elapsed = static_cast<float>(elapsed_raw) / 1000.0f;
        const s32 scale = handled << 4;
        u32 position = 0u;
        if (elapsed < 0.1f) {
            clear_enabled(rt, word(rt, self + 0xC0u));
            call_keepf(rt, ctx, 0x08967538u, {word(rt, self + 0xC0u)}, {one});
            set_enabled(rt, word(rt, self + 0xCCu));
            call(rt, ctx, 0x08A0F114u, {inner});
            position = rt.memory().load16(self + 0x2C8u);
        } else if (elapsed < 2.0f) {
            put_float(rt, self + 0x2D0u, 0.05f);
            put(rt, self + 0x2CCu, 0u);
            put_half(rt, self + 0x2C8u, 0u);
            position = 0u;
        } else if (elapsed < 5.0f) {
            const u32 panel_now = word(rt, self + 0xC0u);
            if (2.3f <= elapsed) {
                clear_enabled(rt, word(rt, self + 0xC4u));
                set_enabled(rt, word(rt, self + 0xC8u));
            }
            set_enabled(rt, panel_now);
            if (float_at(rt, self + 0x2CCu) < elapsed) {
                call_keepf(rt, ctx, 0x08ABC4C4u, {0x08C98C30u, 0x7FFFFFFFu},
                           {0.0f, one, float_at(rt, self + 0x2D4u)});
                const float advance = float_at(rt, self + 0x2D0u);
                const u32 next = static_cast<u32>(rt.memory().load16(self + 0x2C8u)) + 0x10u;
                put_float(rt, self + 0x2CCu, elapsed + advance);
                put_half(rt, self + 0x2C8u, next);
                put_float(rt, self + 0x2D0u, advance + 0.0078125f);
                position = next;
            } else {
                position = rt.memory().load16(self + 0x2C8u);
            }
        } else {
            const s32 current_pos = static_cast<std::int16_t>(rt.memory().load16(self + 0x2C8u));
            position = static_cast<u32>(current_pos % scale);
            put_half(rt, self + 0x2C8u, position);
            call_target(rt, ctx, word(rt, inner), 0x1B0u, {inner});
            position = rt.memory().load16(self + 0x2C8u);
            put_half(rt, self + 0x2CAu, 4u);
            put_byte(rt, self + 0x0Eu, 2u);
        }
        const s32 remainder = static_cast<std::int16_t>(position) % scale;
        put_float(rt, frame.at(0x24u), static_cast<float>(remainder));
        call(rt, ctx, 0x0896A9C4u, {word(rt, self + 0xC0u), 0u, frame.at(0x24u), 0u, 0u});
        ctx.gpr[2] = set_enabled(rt, word(rt, self + 0xACu));
        return;
    }

    // Modes 0 and 2: the panel's strings are rebuilt, then either the position advances (level < 0) or the animation
    // value is set to the recorded level (level >= 0).
    const s32 mode = signed_byte_at(rt, self + 0x0Eu);
    if (mode != 0) {
        const u32 handle = build_handle(rt, ctx, word(rt, self + 0xC8u), frame.at(0x1Cu), frame.at(0x20u), 0x08C98C38u);
        if (handle != 0u) {
            const u32 panel = word(rt, handle + 0x90u);
            call_target(rt, ctx, word(rt, panel), 0x1B8u, {panel});
            call_keepf(rt, ctx, 0x08967538u, {handle}, {one});
        }
    }
    if (level < 0) {
        if (signed_byte_at(rt, self + 0x0Eu) != 0) {
            call_keepf(rt, ctx, 0x08ABC4C4u, {0x08C98778u, 0x7FFFFFFFu},
                       {0.0f, one, float_at(rt, self + 0x2D4u)});
            walk_action(rt, ctx, word(rt, word(rt, self + 0xC8u) + 0x90u));
            walk_action(rt, ctx, word(rt, word(rt, self + 0xCCu) + 0x90u));
        }
        if (signed_half_at(rt, self + 0x2C8u) < 0x1E0) {
            const u32 next = static_cast<u32>(signed_half_at(rt, self + 0x2C8u)) + rt.memory().load16(self + 0x2CAu);
            const s32 wrapped = static_cast<std::int16_t>(next);
            put_half(rt, self + 0x2C8u, static_cast<u32>(wrapped));
            put_float(rt, frame.at(0x24u), static_cast<float>(wrapped));
            call(rt, ctx, 0x0896A9C4u, {word(rt, self + 0xC0u), 0u, frame.at(0x24u), 0u, 0u});
            const u32 panel = word(rt, self + 0xC0u);
            const float value = call_keepf(rt, ctx, 0x08967530u, {panel}, {}).f0;
            call_keepf(rt, ctx, 0x08967538u, {panel}, {value - 0.07f});
            const u32 speed = rt.memory().load16(self + 0x2CAu);
            put_half(rt, self + 0x2CAu, speed + 1u);
        } else {
            clear_enabled(rt, word(rt, self + 0xC0u));
            if (word(rt, self + 0xC8u) != 0u) clear_enabled(rt, word(rt, self + 0xC8u));
            if (word(rt, self + 0xCCu) != 0u) clear_enabled(rt, word(rt, self + 0xCCu));
        }
    } else {
        if (signed_byte_at(rt, self + 0x0Eu) != 0) {
            const u32 compare = call(rt, ctx, 0x08893684u, {word(rt, self + 4u), 0u});
            if (compare == static_cast<u32>(signed_byte_at(rt, hud + 0x12u))) {
                call_keepf(rt, ctx, 0x08ABC4C4u, {0x08C98C40u, 0x7FFFFFFFu},
                           {0.0f, one, float_at(rt, self + 0x2D4u)});
            }
            const u32 handle = build_handle(rt, ctx, word(rt, self + 0xC8u), frame.at(0x18u), frame.at(0x20u),
                                            0x08C98BF4u);
            if (handle != 0u) (void)set_enabled(rt, handle);
            const u32 chosen = static_cast<u32>(signed_byte_at(rt, hud + 0x12u));
            const u32 shown = build_handle(rt, ctx, word(rt, self + 0xB0u + chosen * 4u), frame.at(0x14u),
                                           frame.at(0x20u), 0x08C98C00u);
            const u32 panel = word(rt, shown + 0x90u);
            call_target(rt, ctx, word(rt, panel), 0x1B0u, {panel});
            if (word(rt, self + 0x2D8u) != 0u) {
                call(rt, ctx, 0x08A98C1Cu, {frame.at(0x20u), 2u});
                u32 object = word(rt, frame.at(0x20u));
                const u32 first_slot = word(rt, object + 0x14u);
                call(rt, ctx, 0x08A85B1Cu, {frame.at(0x10u), 0u});
                if (first_slot != frame.at(0x10u))
                    call(rt, ctx, 0x08A5BAD8u, {first_slot, word(rt, frame.at(0x10u))});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
                object = word(rt, frame.at(0x20u));
                const u32 second_slot = word(rt, object + 0x14u) + 4u;
                call(rt, ctx, 0x08A85B1Cu, {frame.at(0x0Cu), chosen});
                if (second_slot != frame.at(0x0Cu))
                    call(rt, ctx, 0x08A5BAD8u, {second_slot, word(rt, frame.at(0x0Cu))});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0Cu)});
                call(rt, ctx, 0x0899C97Cu, {frame.at(0x08u), argument, word(rt, self + 0x17Cu), self + 0x2D8u,
                                            frame.at(0x20u)});
                call(rt, ctx, 0x089A9324u, {argument, frame.at(0x08u)});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x08u)});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x20u)});
            }
        }
        put_float(rt, frame.at(0x24u), static_cast<float>(level));
        call(rt, ctx, 0x0896A9C4u, {word(rt, self + 0xC0u), 0u, frame.at(0x24u), 0u, 0u});
    }

    put_byte(rt, self + 0x0Eu, 0u);
    if (!(signed_half_at(rt, self + 0x2C8u) < 0x1E0)) {
        if (word(rt, self + 0xC4u) != 0u) clear_enabled(rt, word(rt, self + 0xC4u));
        if (word(rt, self + 0xC8u) != 0u) clear_enabled(rt, word(rt, self + 0xC8u));
        if (word(rt, self + 0xCCu) != 0u) clear_enabled(rt, word(rt, self + 0xCCu));
    }
    ctx.gpr[2] = set_enabled(rt, word(rt, self + 0xACu));
}

} // namespace
} // namespace new_batch_main_311
} // namespace gt::game

#define NEW311(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_311::name, gt::ReturnKind::kind)
NEW311(0x08B3CA7Cu, func_08B3CA7C, Word);
NEW311(0x08815364u, func_08815364, Word);

// ---- from main-session batch 312 (draft 052ee73bbc4b81a647bd616e43a746f3ea9cb41e) ----
// Main-session batch 312: two functions the gate has never compared with useful inputs, written from tools.disasm
// (structured C, named locals; G[n] only at the call boundary). Their inputs need shapes the arena cannot build on
// its own: /tmp/claude-1000/shapes_main312.txt. Before registering: the four audits (frame_audit, literal_check,
// sp_loads, arg_reads) and the synthetic gate.
//
// Audit notes (2026-11-22): frame_audit 0 wrong; literal_check 0 missing; sp_loads lists the two `lw $s2, 0x20/0x50($sp)`
// of func_08B3D4B8, which are not saved-register reloads but the list head and the map's leftmost — both modelled as
// `word(rt, frame.at(0x20u / 0x50u))`; arg_reads (run over a copy with `call`→`call_set`) lists six calls whose callee
// reads a2/t0/t2/t3 first in text order while the code initialises them on every path before the read (func_08B37E30
// sets a2/t0 at 0x08B38048/0x08B38038, func_08C51058 and func_08C50F00 set t0 right before their byte loops, and
// func_08C518D4 sets t2/t3 at 0x08C51938/0x08C51A38) — verified by reading each callee's head, not passed.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_common.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_312 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using Runtime = psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call whose v1 and f0 the caller reads too (the original's 64-bit by-value struct returns land there).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The signed index split the original computes by hand: byte = index / 8 truncated toward zero, bit = index - 8 * byte
// (an `sllv` / `srav` amount, so only its low five bits count).
struct BitAt {
    u32 byte;
    u32 amount;
};
BitAt bit_at(u32 base, s32 index) {
    const s32 byte = index / 8;
    return BitAt{base + static_cast<u32>(byte), static_cast<u32>(index - 8 * byte) & 31u};
}
u32 get_bit(Runtime &rt, u32 base, s32 index) {
    const BitAt at = bit_at(base, index);
    return (rt.memory().load8(at.byte) >> at.amount) & 1u;
}
void or_bit(Runtime &rt, u32 base, s32 index) {
    const BitAt at = bit_at(base, index);
    rt.memory().store8(at.byte, static_cast<std::uint8_t>(rt.memory().load8(at.byte) | (1u << at.amount)));
}
void zero_bytes(Runtime &rt, u32 base, s32 count) {
    for (s32 i = 0; i < count; ++i) rt.memory().store8(base + static_cast<u32>(i), 0u);
}
void copy_bytes(Runtime &rt, u32 to, u32 from, s32 count) {
    for (s32 i = 0; i < count; ++i)
        rt.memory().store8(to + static_cast<u32>(i), rt.memory().load8(from + static_cast<u32>(i)));
}

// A refcounted pointer release, inlined by the original: --word(+4), and at zero the object's virtual at vtable slot
// 4 runs with the object in a0.
void release(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 count = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, count);
    if (count != 0u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 4u), {object});
}

// The inlined push_back of a vector of 8-byte elements: with room the pair is written at `end` and `end` advances 8, a
// null `end` becomes 8 (as the original does), and a full vector goes to 0x08C4F48C (vector::_M_insert_aux).
void push_pair(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 value) {
    const u32 end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        call(rt, ctx, 0x08C4F48Cu, {vector, end, value});
        return;
    }
    if (end == 0u) {
        put(rt, vector + 4u, 8u);
        return;
    }
    put(rt, end + 4u, word(rt, value + 4u));
    put(rt, end, word(rt, value));
    put(rt, vector + 4u, word(rt, vector + 4u) + 8u);
}

// The map's key comparison, as the original inlines it (the key_comp of std::map<std::pair<u8, std::string>, …>): the
// kind byte, then the string length, then two byte walks. `Before` inserts at the lower bound; `Assign` takes the node
// the lower bound already has (the original writes the value into it).
enum class KeyOrder { Before, Assign };
KeyOrder compare_key(Runtime &rt, u32 key, u32 node_key, s32 key_length, s32 node_length) {
    if (key_length > 0) {
        const u32 key_data = word(rt, key + 4u);
        const u32 node_data = word(rt, node_key + 4u);
        const u32 first_key = load8(rt, key_data);
        const u32 first_node = load8(rt, node_data);
        if (first_key < first_node) return KeyOrder::Before;
        if (first_key == first_node) {
            for (s32 i = 1; i != key_length; ++i) {
                const u32 key_byte = load8(rt, key_data + static_cast<u32>(i));
                const u32 node_byte = load8(rt, node_data + static_cast<u32>(i));
                if (key_byte < node_byte) return KeyOrder::Before;
                if (node_byte < key_byte) break;
            }
        }
    }
    // The reverse walk: it starts at the node's first byte again and assigns on the first difference (and at its end).
    const u32 key_data = word(rt, key + 4u);
    const u32 node_data = word(rt, node_key + 4u);
    for (s32 i = 0; i < node_length; ++i) {
        if (load8(rt, node_data + static_cast<u32>(i)) != load8(rt, key_data + static_cast<u32>(i))) break;
    }
    return KeyOrder::Assign;
}

// 0x08B3D4B8 (a0 = the listener table): rebuilds the table's index for every entry that is free. v0 = the index
// func_08B37E30 answered for the table's own bitset (0x08D694E4 = the bit count, a global the callees read).
//
// Frame (0xA0): 0x18 {bitset pointer, byte count}, 0x20 a list 0x08B3CA7C fills (head at 0x20, tail 0x24), 0x28 the
// map key {kind byte, text pointer, length}, 0x34 a copy of that key for the insert, 0x44 the map (header at +4:
// colour 0x48, root 0x4C, left 0x50, right 0x54, count 0x58), 0x60 the entry, 0x64 the answer. The list's nodes carry
// {next +0, kind +8, first +0xC, second +0x10, text {pointer +0x14, length +0x18}}; the map's nodes carry the kind byte
// at +0x10, the key text at +0x14 / length at +0x18 and the value object at +0x1C.

// 0x0891B7D0 (a0 = the driver state, a1 = the transform): the per-frame orientation update. v0 = the last
// func_08B4A774's result.
//
// The frame is 0x2E0 and the callees take addresses of its blocks, so every block is written where the original writes
// it: the vectors at 0x3C..0xBC, the matrices at 0x1A0 / 0x1C0 / 0x200 / 0x240, the pointer pairs the by-value struct
// returns land in (0x00..0x30, 0x280/0x284), the quaternions at 0x148 and 0x158, and the small temporaries between.

} // namespace
} // namespace new_batch_main_312
} // namespace gt::game

#define NEW312(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_312::name, gt::ReturnKind::kind)

// ---- from main-session batch 314 (draft d8397dee3d862447e3f11570eb66d3eb6eeb5839) ----
// New batch 314 (main session): the two byte-identical copies of the library's integer reader,
// func_08C6B8FC and func_08C6C56C (740 instructions each, the same body with its own branch
// displacements and nothing else; a third copy sits at 0x08C6AC7C and is left for its own batch).
// Written by hand from `tools/disasm` as structured C. A draft batch, not yet verified by the
// differential gate.
//
// What the asm shows, and why this is `std::num_get<char, std::istreambuf_iterator<char> >::
// _M_extract_int<unsigned 32-bit>` (a statically linked piece of the C++ library, not game code):
//   - `func_08B5C2B0(0x08D77484)` is the facet-id lookup (`numpunct<char>::id`); `word(a3 + 0x6C)`
//     is the locale's `_Impl` and `word(impl + 0xC)` its cache array. A null slot gets a fresh
//     0x68-byte cache: vtable 0x08CDBAD8, the fields zeroed, filled by 0x08C661C4(locale) and
//     installed by 0x08B5C2F8(cache, index), then the slot is read again.
//   - That cache is `__numpunct_cache<char>`: +8/+0xC `_M_grouping` and its size, +0x10
//     `_M_use_grouping`, +0x24 `_M_decimal_point`, +0x25 `_M_thousands_sep`, +0x4A `_M_atoms_in`
//     ("-+xX0123456789abcdefABCDEF", 26 chars: +4 is '0', +2 'x', +3 'X', +1 '+', +22 the end used
//     as the hex digit count) and +0x64 `_M_allocated`.
//   - `word(a3 + 0xC) & 0x4A` is the stream's basefield (dec 2, hex 8, oct 0x40); `0xFFFFFFFF /
//     base` is the overflow limit; 0x08B79998 is `char_traits::find` over the atoms, 0x08B60568 is
//     `std::__verify_grouping`; the COW string at sp+4 collects one `(char)__sep_pos` per group,
//     grown by 0x08C75840 and released through 0x08B60804 / 0x08C74884.
//   - The returned pair is the advanced `__beg` iterator {_M_sbuf, _M_c} -- a 2-word
//     istreambuf_iterator in this build, so v0/v1 carry it (DoubleWord) -- and the iostate gets
//     failbit 4 and eofbit 2. Arguments: a1/a2 point at the caller's __beg/__end, a3 at the stream
//     object, t0 at the iostate, t1 at the result.
// The iterator is walked exactly as the asm does it, including libstdc++ 4.0's `equal()`: it asks
// both sides' `_M_at_eof()` (each of which reads and caches through `_M_get()`) and answers true
// when both are at eof *or* when neither is.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_314 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The guest's std::istreambuf_iterator<char>: the streambuf pointer and the cached int_type
// character, 0xFFFFFFFF while nothing was read yet and after end of stream (asm: lw a1/a2 pairs,
// every `lbu`/`sgetc` below feeds the second word).
struct Iterator {
    u32 stream;
    u32 character;
};

// basic_streambuf as the iterator reads it: +8/+0xC are `_M_in_cur` / `_M_in_end` and +0 is the
// vtable, whose slot 0x24 answers `sgetc()` on an empty buffer and slot 0x28 `sbumpc()` (asm 0xC370
// calls 0x28, 0xC35C calls 0x24).
constexpr u32 kInCur = 0x08u;
constexpr u32 kInEnd = 0x0Cu;
constexpr u32 kUnderflow = 0x24u;
constexpr u32 kUflow = 0x28u;

// std::__numpunct_cache<char>, the cache 0x08C661C4 fills (see the header comment for the offsets).
constexpr u32 kGrouping = 0x08u;
constexpr u32 kGroupingSize = 0x0Cu;
constexpr u32 kUseGrouping = 0x10u;
constexpr u32 kDecimalPoint = 0x24u;
constexpr u32 kThousandsSep = 0x25u;
constexpr u32 kAtomsIn = 0x4Au;
constexpr u32 kCacheVtable = 0x08CDBAD8u;
constexpr u32 kCacheSize = 0x68u;
constexpr u32 kNumpunctId = 0x08D77484u;

// The COW string representation this build uses: the object holds the character pointer and the
// header sits in front of it -- length at -0xC, capacity at -8, reference count at -4.
constexpr u32 kLengthOffset = 0x0Cu;
constexpr u32 kCapacityOffset = 0x08u;
constexpr u32 kRefcountOffset = 0x04u;
constexpr u32 kEmptyRep = 0x08D77498u;
constexpr u32 kEmptyData = kEmptyRep + kLengthOffset;  // 0x08D774A4
constexpr u32 kTerminal = 0x08CDBE28u;                 // the byte `_M_set_length` writes past the end

// The ios_base flags and iostate bits the asm names: 0x4A is `basefield`, 0x40 oct, 8 hex; 4 is
// failbit and 2 eofbit (`ori v0, v0, 0x4` / `ori v1, v0, 0x2`).
constexpr u32 kBasefieldMask = 0x4Au;
constexpr u32 kOct = 0x40u;
constexpr u32 kHex = 0x08u;
constexpr u32 kFailbit = 0x04u;
constexpr u32 kEofbit = 0x02u;
constexpr u32 kEof = 0xFFFFFFFFu;

// The character a read answers, as the asm compares it: the byte sign-extended (`seb a1, s4`), so a
// 0xFF byte and end of stream both compare as -1.
s32 character_of(u32 read) { return static_cast<s8>(static_cast<u8>(read)); }
s32 signed_char_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }

// `*__beg`: istreambuf_iterator::_M_get(). Reads the cached character, else asks the streambuf
// (sgetc) and caches the answer; end of stream clears the streambuf pointer (asm 0xC0DC, 0xC110 and
// the copies of that shape).
u32 iterator_get(Runtime &rt, AllegrexContext &ctx, Iterator &iterator) {
    if (iterator.stream == 0u) return kEof;
    if (iterator.character != kEof) return iterator.character;
    const u32 cur = word(rt, iterator.stream + kInCur);
    const u32 stop = word(rt, iterator.stream + kInEnd);
    u32 read;
    if (cur < stop) {
        read = rt.memory().load8(cur);
    } else {
        const u32 target = word(rt, word(rt, iterator.stream) + kUnderflow);
        read = call_indirect(rt, ctx, target, {iterator.stream});
    }
    if (read == kEof) {
        iterator.stream = 0u;
        return kEof;
    }
    iterator.character = read;
    return read;
}

// iterator::_M_at_eof(): `_M_get() == eof`, with the read and the cache update that implies.
bool iterator_at_eof(Runtime &rt, AllegrexContext &ctx, Iterator &iterator) {
    return iterator_get(rt, ctx, iterator) == kEof;
}

// `++__beg`: operator++() -- `sbumpc()` (a full buffer only moves _M_in_cur; the character it
// returns is dropped) and then the cached character is forgotten (asm 0xBC58, 0xBDC8, 0xBF88).
void iterator_incr(Runtime &rt, AllegrexContext &ctx, Iterator &iterator) {
    if (iterator.stream == 0u) return;
    const u32 cur = word(rt, iterator.stream + kInCur);
    const u32 stop = word(rt, iterator.stream + kInEnd);
    if (cur < stop) {
        put(rt, iterator.stream + kInCur, cur + 1u);
    } else {
        const u32 target = word(rt, word(rt, iterator.stream) + kUflow);
        (void)call_indirect(rt, ctx, target, {iterator.stream});
    }
    iterator.character = kEof;
}

// `__beg == __end`: equal() asks both sides' _M_at_eof(), left one first.
bool iterator_equal(Runtime &rt, AllegrexContext &ctx, Iterator &left, Iterator &right) {
    const bool left_eof = iterator_at_eof(rt, ctx, left);
    const bool right_eof = iterator_at_eof(rt, ctx, right);
    return left_eof == right_eof;
}

u32 string_size(Runtime &rt, u32 string) { return word(rt, word(rt, string) - kLengthOffset); }

// `__found_grouping += (char)__n`: basic_string::push_back with _M_set_length, as inlined at
// 0x08C6BE58 and 0x08C6BA94 -- a buffer that is too small or shared is reallocated through
// 0x08C75840 first, the character goes at size(), the reference count drops to 0 (the buffer is
// unshared) and a terminator follows the new end.
void string_append(Runtime &rt, AllegrexContext &ctx, u32 string, u32 character) {
    u32 data = word(rt, string);
    const u32 size = word(rt, data - kLengthOffset);
    const u32 capacity = word(rt, data - kCapacityOffset);
    const bool shared = static_cast<s32>(word(rt, data - kRefcountOffset)) > 0;
    if (capacity < size + 1u || shared) {
        call(rt, ctx, 0x08C75840u, {string, size + 1u});
        data = word(rt, string);
    }
    const u32 length = word(rt, data - kLengthOffset);  // reloaded after the grow, as the asm does
    rt.memory().store8(data + length, static_cast<u8>(character));
    put(rt, data - kRefcountOffset, 0u);
    put(rt, data - kLengthOffset, size + 1u);
    rt.memory().store8(data + size + 1u, rt.memory().load8(kTerminal));
}

// `~basic_string()` as the epilogue inlines it (asm 0x08C6BB50 onward, 0x08C6C2D0): the shared
// empty representation is left alone, any other buffer loses a reference and is deleted at zero.
void string_destroy(Runtime &rt, AllegrexContext &ctx, u32 string, u32 frame) {
    const u32 data = word(rt, string);
    if (data - kLengthOffset == kEmptyRep) return;
    const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - kRefcountOffset, kEof}));
    if (left <= 0) call(rt, ctx, 0x08C74884u, {data - kLengthOffset, frame});
}

// `__use_cache<__numpunct_cache<char> >()(locale)`: the cache array slot of the numpunct id, built
// and installed on first use (asm 0x08C6B950-0x08C6B97C and the creation block at 0x08C6C14C).
u32 numpunct_cache(Runtime &rt, AllegrexContext &ctx, u32 io) {
    const u32 locale = io + 0x6Cu;
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {kNumpunctId});
    const u32 slot = word(rt, word(rt, locale) + 0x0Cu) + 4u * index;
    if (word(rt, slot) != 0u) return word(rt, slot);
    const u32 cache = call(rt, ctx, 0x08B62344u, {kCacheSize});
    put(rt, cache, kCacheVtable);
    put(rt, cache + 4u, 0u);
    put(rt, cache + kGrouping, 0u);
    put(rt, cache + kGroupingSize, 0u);
    rt.memory().store8(cache + kUseGrouping, 0u);
    put(rt, cache + 0x14u, 0u);
    put(rt, cache + 0x18u, 0u);
    put(rt, cache + 0x1Cu, 0u);
    put(rt, cache + 0x20u, 0u);
    rt.memory().store8(cache + kDecimalPoint, 0u);
    rt.memory().store8(cache + kThousandsSep, 0u);
    rt.memory().store8(cache + 0x64u, 0u);
    call(rt, ctx, 0x08C661C4u, {cache, locale});
    call(rt, ctx, 0x08B5C2F8u, {word(rt, locale), cache, index});
    return word(rt, slot);
}

// The shared body of 0x08C6B8FC and 0x08C6C56C. Branches the routes and the synthetic cases do not
// take have been read against the asm by hand: the oct/hex/dec and basefield-0 bases, the '0x'
// prefix, the grouping separator at the first position (failbit), an overflowing value, the
// end-iterator-never-eof paths, and both sides of `equal()` at every increment.
void extract_unsigned(Runtime &rt, AllegrexContext &ctx) {
    Iterator begin{word(rt, ctx.gpr[5]), word(rt, ctx.gpr[5] + 4u)};
    Iterator end{word(rt, ctx.gpr[6]), word(rt, ctx.gpr[6] + 4u)};
    const u32 io = ctx.gpr[7];
    const u32 error = ctx.gpr[8];
    const u32 value = ctx.gpr[9];

    GuestFrame frame(ctx, 0x80u);
    const u32 grouping = frame.at(4u);  // the local `string __found_grouping`

    const u32 base_slot = frame.at(0x2Cu);  // where the base lives: 0x08C6BA34 reloads it from here

    const u32 cache = numpunct_cache(rt, ctx, io);
    const u32 atoms = cache + kAtomsIn;
    const u32 numbers = atoms + 4u;  // __lit + _S_izero
    const u32 basefield = word(rt, io + 0x0Cu) & kBasefieldMask;
    s32 base = basefield == kOct ? 8 : (basefield == kHex ? 16 : 10);
    put(rt, base_slot, static_cast<u32>(base));
    const bool use_grouping = rt.memory().load8(cache + kUseGrouping) != 0u;
    const s32 decimal_point = signed_char_at(rt, cache + kDecimalPoint);
    const s32 thousands_sep = signed_char_at(rt, cache + kThousandsSep);

    // bool __testeof = __beg == __end;
    bool test_eof = iterator_equal(rt, ctx, begin, end);
    s32 c = 0;
    if (!test_eof) {
        // First the sign: this instantiation is unsigned, so the '-' test folded away and only '+'
        // is compared with __lit[_S_iplus]; not a sign when it also is the separator or the point.
        c = character_of(iterator_get(rt, ctx, begin));
        const bool plus = c == signed_char_at(rt, atoms + 1u);
        if (plus && !(use_grouping && c == thousands_sep) && !(c == decimal_point)) {
            iterator_incr(rt, ctx, begin);
            if (!iterator_equal(rt, ctx, begin, end)) c = character_of(iterator_get(rt, ctx, begin));
            else test_eof = true;
        }
    }

    // Leading zeros decide the base for a stream that does not name one.
    bool found_zero = false;
    while (!test_eof) {
        if ((use_grouping && c == thousands_sep) || c == decimal_point) break;
        if (c == signed_char_at(rt, atoms + 4u) && (!found_zero || base == 10)) {
            found_zero = true;
        } else if (found_zero) {
            if (c == signed_char_at(rt, atoms + 2u) || c == signed_char_at(rt, atoms + 3u)) {
                if (basefield == 0u) {
                    base = 16;
                    put(rt, base_slot, static_cast<u32>(base));
                }
                if (base == 16) found_zero = false;
                else break;
            } else {
                if (basefield == 0u) {
                    base = 8;
                    put(rt, base_slot, static_cast<u32>(base));
                }
                break;
            }
        } else {
            break;
        }
        iterator_incr(rt, ctx, begin);
        if (!iterator_equal(rt, ctx, begin, end)) {
            c = character_of(iterator_get(rt, ctx, begin));
            if (!found_zero) break;
        } else {
            test_eof = true;
        }
    }

    // If not hex, only the base's own digits are valid input. The base is read back from its frame
    // slot here (0x08C6BA34 `lw $fp, 0x2C($sp)`, and 0x16 is put in the same register on the hex
    // path): this is the one `tools.sp_loads` line of the file, modelled as `word(rt, base_slot)`.
    const u32 loaded_base = word(rt, base_slot);
    const u32 digit_count = loaded_base == 16u ? 22u : loaded_base;
    put(rt, grouping, kEmptyData);
    if (use_grouping) call(rt, ctx, 0x08C75840u, {grouping, 32u});
    s32 separator_count = 0;  // __sep_pos
    bool overflow = false;
    const u32 scaled_max = 0xFFFFFFFFu / word(rt, base_slot);  // __max / __base, 0x08C6BA54-0x08C6BA70
    u32 result = 0;

    while (!test_eof) {
        if (use_grouping && c == thousands_sep) {
            // A separator first, or two in a row, is a failure.
            if (separator_count != 0) {
                string_append(rt, ctx, grouping, static_cast<u32>(separator_count));
                separator_count = 0;
            } else {
                put(rt, error, word(rt, error) | kFailbit);
                break;
            }
        } else if (c == decimal_point) {
            break;
        } else {
            const u32 found = call(rt, ctx, 0x08B79998u, {numbers, static_cast<u32>(c), digit_count});
            if (found == 0u) break;  // not a valid input item
            s32 digit = static_cast<s32>(found - numbers);
            if (digit > 15) digit -= 6;  // 'A'-'F' sit after the lowercase ones
            if (result > scaled_max) overflow = true;
            else {
                result *= word(rt, base_slot);  // the asm reloads the base from the slot (0x08C6BEC8)
                overflow = overflow || result > 0xFFFFFFFFu - static_cast<u32>(digit);
                result += static_cast<u32>(digit);
                ++separator_count;
            }
        }
        iterator_incr(rt, ctx, begin);
        if (!iterator_equal(rt, ctx, begin, end)) c = character_of(iterator_get(rt, ctx, begin));
        else test_eof = true;
    }

    // The grouping found has to match the one the cache holds.
    const u32 grouping_size = string_size(rt, grouping);
    if (grouping_size != 0u) {
        string_append(rt, ctx, grouping, static_cast<u32>(separator_count));
        const u32 verified = call(rt, ctx, 0x08B60568u,
                                  {word(rt, cache + kGrouping), word(rt, cache + kGroupingSize), grouping});
        if (verified == 0u) put(rt, error, word(rt, error) | kFailbit);
    }

    const u32 state = word(rt, error);
    if ((state & kFailbit) != 0u || overflow ||
        !(separator_count != 0 || found_zero || string_size(rt, grouping) != 0u)) {
        put(rt, error, word(rt, error) | kFailbit);
    } else {
        put(rt, value, result);
    }
    if (test_eof) put(rt, error, word(rt, error) | kEofbit);

    string_destroy(rt, ctx, grouping, frame.at(0u));

    ctx.gpr[2] = begin.stream;     // the advanced iterator, returned by value
    ctx.gpr[3] = begin.character;
}

} // namespace

void func_08C6B8FC(Runtime &rt, AllegrexContext &ctx) { extract_unsigned(rt, ctx); }
void func_08C6C56C(Runtime &rt, AllegrexContext &ctx) { extract_unsigned(rt, ctx); }

} // namespace new_batch_main_314
} // namespace gt::game

#define NEW314(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_314::name, gt::ReturnKind::kind)
NEW314(0x08C6B8FCu, func_08C6B8FC, DoubleWord);
NEW314(0x08C6C56Cu, func_08C6C56C, DoubleWord);

// ---- from main-session batch 318 (draft 00fb2d8bf4df156b89e29c9e9d37819f700d54e9) ----
// New batch main 318: functions never drafted, written by hand from `tools.disasm`.
// Delay slots are read as "before the branch / call": a value computed in a `jal` delay slot is computed from what the
// registers held *before* the call, and a `bc1tl` / `bnel` style delay only runs on the path that takes the branch.
// The argument registers each callee reads are the ones the original sets before the `jal`; float arguments go in
// $f12..$f15. `v0` ends where the asm leaves it on every path. No names: none has evidence beyond the access shapes in
// the comments.
//
// 0x08944AAC (717 instructions, six argument pointers, twelve callee-saved float registers): the float physics of one
// suspension corner. It builds two per-side records (a lookup plus a scaled sample), counts the object's entries at
// +0x170 and, per entry, deepens a distance over three substeps (min with a threshold), keeps the largest, then runs a
// second three-step pass over the two sides' lateral values and writes five clamped outputs. Branches the compared
// cases may not take (each read against the asm): the `word(+0x18) != 2` halves and the `word(+0x1C) != 2` zeroing,
// which the object's own data always sends the other way, and the `word(+0x18) != 2` branch of the two-side pass.
//
// 0x08BB515C (765 instructions): the class-record allocator of the pool whose state block is 0x08D75F5C (guard byte
// 0x08D75F50). It finds or creates the 0x14-byte class record for the (key, value) pair in the holder at
// func_08BB1F48() (+0x24 the map, +0x30 the current record), grows the record's chunk when its free list is empty
// (func_08B2B4D8 / func_08BB13D4, the byte size and the record stride from the record's +0x10 / +0x14), links the
// chunk's records and returns the first one in *a0. The block-insert half appears three times (the two class records
// and the holder); it is one helper here, called with the site's own scratch slots.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_318 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose v0 / v1 / f0 become the caller's registers, as after the `jal`: a callee that never writes v0
// hands the previous one on to the code after it.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments, {}).v0;
}
// The integer argument registers set like the original sets them before the `jal`, and the float ones from $f12.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 19u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments, float_arguments);
}
// `c.lt.s` chains the compiler emits for a clamp to [0, 1]: a NaN answer stays NaN, as the PSP's compares leave it.
float clamp_unit(float value) {
    if (1.0f < value) return 1.0f;
    if (value < 0.0f) return 0.0f;
    return value;
}

// 0x08944AAC (a0 = object, a1..t1 = five float outputs): see the file header. Outputs: at +0 the object+0x1360 ratio
// against 100/3 and 200/3, then four drops clamped to [0, 1]; v0 returns the last output pointer.

// The pool's guard byte and state block (0x08D75F50 / 0x08D75F5C) on first use; the same block func_08BB6964 uses.
constexpr u32 kPoolGuard = 0x08D75F50u;
constexpr u32 kPoolState = 0x08D75F5Cu;

void ensure_pool_state(Runtime &rt, AllegrexContext &ctx) {
    if (rt.memory().load8(kPoolGuard) != 0u) return;
    if (call_set(rt, ctx, 0x08B6441Cu, {kPoolGuard}) == 0u) return;
    put(rt, kPoolState + 0x18u, 0x1001u);
    put(rt, kPoolState + 0x0Cu, 0x08D75F68u);
    put(rt, kPoolState + 0x10u, 0u);
    put(rt, kPoolState + 0x04u, 0u);
    put(rt, kPoolState + 0x08u, 0u);
    put(rt, kPoolState + 0x14u, 0x08D75F68u);
    put(rt, kPoolState + 0x1Cu, 0u);
    put(rt, kPoolState + 0x20u, 0u);
    put(rt, kPoolState + 0x24u, 0u);
    put(rt, kPoolState + 0x00u, 0u);
    call_set(rt, ctx, 0x08B64494u, {kPoolGuard});
    call_set(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
}

// The free list of the pool (func_08BB6964's shape): `bytes` worth of 8-byte units come from the first fitting block
// of the address-ordered ring at state +0x14, split when larger; the whole ring without a fit grows the pool by
// max(need, growth) units from func_08B2B4D8(0x10, units * 8), recorded in the state's vector (func_08BB13D4 when
// full) and merged into the ring. `grow_slot` is the stack word the grow call passes the fresh block through.
// Returns the block's user pointer (header + 8) or 0.
u32 pool_alloc(Runtime &rt, AllegrexContext &ctx, u32 bytes, u32 grow_slot) {
    const u32 need = ((bytes + 7u) >> 3) + 1u;
    u32 previous = word(rt, kPoolState + 0x14u);
    u32 block = word(rt, previous);
    u32 size = word(rt, block + 4u);
    for (;;) {
        if (!(size < need)) {
            u32 chosen = block;
            if (need == size) {
                put(rt, previous, word(rt, block));
            } else {
                const u32 rest = size - need;
                put(rt, block + 4u, rest);
                chosen = block + (rest << 3);
                put(rt, chosen + 4u, need);
            }
            const u32 used = need + word(rt, kPoolState + 0x20u);
            const u32 peak = word(rt, kPoolState + 0x24u);
            put(rt, kPoolState + 0x14u, previous);
            put(rt, kPoolState + 0x20u, used);
            if (peak < used) put(rt, kPoolState + 0x24u, used);
            return chosen + 8u;
        }
        if (word(rt, kPoolState + 0x14u) != block) {
            previous = block;
            block = word(rt, previous);
            size = word(rt, block + 4u);
            continue;
        }
        u32 units = word(rt, kPoolState + 0x18u);
        if (!(need < units)) units = need;
        const u32 memory = call_set(rt, ctx, 0x08B2B4D8u, {0x10u, units << 3});
        put(rt, grow_slot, memory);
        if (memory == 0u) return 0u;
        const u32 growth = word(rt, kPoolState + 0x18u);
        u32 vector_end = word(rt, kPoolState + 0x04u);
        const u32 capacity = word(rt, kPoolState + 0x08u);
        put(rt, kPoolState + 0x18u, growth + (growth >> 1));
        if (vector_end == capacity) {
            call_set(rt, ctx, 0x08BB13D4u, {kPoolState, vector_end, grow_slot});
        } else {
            if (vector_end != 0u) {
                put(rt, vector_end, memory);
                vector_end = word(rt, kPoolState + 0x04u);
            }
            put(rt, kPoolState + 0x04u, vector_end + 4u);
        }
        put(rt, kPoolState + 0x1Cu, units + word(rt, kPoolState + 0x1Cu));
        put(rt, memory + 4u, units);
        const u32 total = units + word(rt, kPoolState + 0x20u);
        put(rt, kPoolState + 0x20u, total);
        // The address-ordered ring insert, merged with the neighbours that touch it (same shape as func_08BB6964).
        u32 at = word(rt, kPoolState + 0x14u);
        for (;;) {
            const bool below = at < memory;
            const u32 next = word(rt, at);
            if (below && memory < next) break;
            if (at < next) {
                at = next;
                continue;
            }
            if (below || memory < next) break;
            at = next;
        }
        put(rt, kPoolState + 0x20u, total - word(rt, memory + 4u));
        const u32 fresh_size = word(rt, memory + 4u);
        const u32 after = word(rt, at);
        if (memory + (fresh_size << 3) != after) {
            put(rt, memory, after);
        } else {
            const u32 after_size = word(rt, after + 4u);
            const u32 after_next = word(rt, after);
            put(rt, memory + 4u, fresh_size + after_size);
            put(rt, memory, after_next);
        }
        const u32 at_size = word(rt, at + 4u);
        if (memory != at + (at_size << 3)) {
            put(rt, at, memory);
        } else {
            const u32 merged = word(rt, memory + 4u);
            const u32 merged_next = word(rt, memory);
            put(rt, at + 4u, at_size + merged);
            put(rt, at, merged_next);
        }
        put(rt, kPoolState + 0x14u, at);
        previous = word(rt, kPoolState + 0x14u);
        if (previous == 0u) return 0u;
        block = word(rt, previous);
        size = word(rt, block + 4u);
    }
}

// The chunk's records are `unit` bytes apart; the last one's first word is 0 and each earlier one points at the next.
void link_chunks(Runtime &rt, u32 block, u32 bytes, u32 unit) {
    const u32 quotient = (bytes - unit) / unit;
    const u32 last = block + static_cast<u32>(static_cast<s32>(unit) * static_cast<s32>(quotient));
    put(rt, last, 0u);
    u32 at = last;
    while (at != block) {
        const u32 previous = at - unit;
        put(rt, previous, at);
        at = previous;
    }
}

// +0x1C counts up, +0x20 keeps the largest count seen.
void bump_counters(Runtime &rt, u32 owner) {
    const u32 count = word(rt, owner + 0x1Cu) + 1u;
    put(rt, owner + 0x1Cu, count);
    if (word(rt, owner + 0x20u) < count) put(rt, owner + 0x20u, count);
}

// The returned record: zeroed, +0xC = a1, *a0 = it, and its +0x10 counter cleared then bumped to 1.
void finish_record(Runtime &rt, u32 out, u32 argument, u32 record) {
    put(rt, record + 0x10u, 0u);
    put(rt, record + 0x0Cu, argument);
    put(rt, record + 0x00u, 0u);
    put(rt, record + 0x04u, 0u);
    put(rt, record + 0x08u, 0u);
    put(rt, out, record);
    put(rt, record + 0x10u, word(rt, record + 0x10u) + 1u);
}

// Pops the record's free list (when not empty), counts the handout, and fills the record's block list with a fresh
// chunk (bytes `bytes`, record stride `unit`) when empty; `grow_slot` / `block_slot` are the two stack words of the
// site's original (the block vector call and the returned block).
void grow_record_chunk(Runtime &rt, AllegrexContext &ctx, u32 owner, u32 bytes, u32 unit, u32 grow_slot,
                       u32 block_slot) {
    ensure_pool_state(rt, ctx);
    u32 block = pool_alloc(rt, ctx, bytes, grow_slot);
    put(rt, block_slot, block);
    if (block != 0u) {
        u32 end = word(rt, owner + 0x04u);
        const u32 capacity = word(rt, owner + 0x08u);
        if (end == capacity) {
            call_set(rt, ctx, 0x08BB3B64u, {owner, end, block_slot});
        } else {
            if (end != 0u) {
                put(rt, end, block);
                end = word(rt, owner + 0x04u);
            }
            put(rt, owner + 0x04u, end + 4u);
        }
        block = word(rt, block_slot);
        const u32 growth = word(rt, owner + 0x14u);
        put(rt, owner + 0x0Cu, block);
        put(rt, owner + 0x18u, word(rt, owner + 0x18u) + growth);
        put(rt, owner + 0x14u, growth + (growth >> 1));
        link_chunks(rt, block, bytes, unit);
    }
}

// 0x08BB515C (a0 = out, a1 = the record's +0xC value): returns the class record in *a0 (v0 = a0).
void func_08BB515C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x50u);
    const u32 sp = frame.at(0u);
    const u32 out = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 holder = call_set(rt, ctx, 0x08BB1F48u, {});
    put(rt, sp + 0x00u, 0x14u);
    u32 record = word(rt, holder + 0x30u);
    if (record != 0u && word(rt, record + 0x10u) == 0x14u) {
        if (word(rt, record + 0x0Cu) != 0u) {
            const u32 block = word(rt, record + 0x0Cu);
            put(rt, record + 0x0Cu, word(rt, block));
            bump_counters(rt, record);
            finish_record(rt, out, argument, block);
            ctx.gpr[3] = 1u;
            ctx.gpr[2] = out;
            return;
        }
        grow_record_chunk(rt, ctx, record, word(rt, record + 0x14u) * 0x14u, 0x14u, sp + 0x04u, sp + 0x0Cu);
        const u32 block = word(rt, record + 0x0Cu);
        if (block != 0u) put(rt, record + 0x0Cu, word(rt, block));
        bump_counters(rt, record);
        finish_record(rt, out, argument, block);
        ctx.gpr[3] = 1u;
        ctx.gpr[2] = out;
        return;
    }

    // The holder's map lookup: func_08BB1D0C(map, map_end, &slot, 0x08BB1B40) answers the slot it found or made.
    const u32 found = call_set(rt, ctx, 0x08BB1D0Cu,
                               {word(rt, holder + 0x24u), word(rt, holder + 0x28u), sp + 0x00u, 0x08BB1B40u});
    const u32 sub = holder + 0x24u;
    if (word(rt, holder + 0x28u) != found) {
        record = word(rt, found);
        if (word(rt, record + 0x10u) == word(rt, sp + 0x00u)) {
            put(rt, holder + 0x30u, record);
            if (word(rt, record + 0x0Cu) != 0u) {
                const u32 block = word(rt, record + 0x0Cu);
                put(rt, record + 0x0Cu, word(rt, block));
                bump_counters(rt, record);
                finish_record(rt, out, argument, block);
                ctx.gpr[3] = 1u;
                ctx.gpr[2] = out;
                return;
            }
            const u32 unit = ((word(rt, record + 0x10u) - 1u) & ~3u) + 4u;
            grow_record_chunk(rt, ctx, record, unit * word(rt, record + 0x14u), unit, sp + 0x0Cu, sp + 0x08u);
            const u32 block = word(rt, record + 0x0Cu);
            if (block != 0u) put(rt, record + 0x0Cu, word(rt, block));
            bump_counters(rt, record);
            finish_record(rt, out, argument, block);
            ctx.gpr[3] = 1u;
            ctx.gpr[2] = out;
            return;
        }
    }

    // The holder's own chunk at +0xC: pop it, or grow one of ((+0x10 - 1) & ~3) + 4 byte records; it becomes the class
    // record and is registered through func_08BB3AE4(sub, key, &record).
    u32 block = word(rt, holder + 0x0Cu);
    if (block != 0u) {
        put(rt, holder + 0x0Cu, word(rt, block));
    } else {
        const u32 unit = ((word(rt, holder + 0x10u) - 1u) & ~3u) + 4u;
        grow_record_chunk(rt, ctx, holder, unit * word(rt, holder + 0x14u), unit, sp + 0x08u, sp + 0x0Cu);
        block = word(rt, holder + 0x0Cu);
        if (block != 0u) put(rt, holder + 0x0Cu, word(rt, block));
    }
    bump_counters(rt, holder);
    put(rt, sp + 0x04u, block);
    if (block == 0u) {
        finish_record(rt, out, argument, 0u);
        ctx.gpr[3] = 1u;
        ctx.gpr[2] = out;
        return;
    }
    put(rt, block + 0x14u, word(rt, holder + 0x38u));
    put(rt, block + 0x20u, 0u);
    put(rt, block + 0x10u, word(rt, sp + 0x00u));
    put(rt, block + 0x00u, 0u);
    put(rt, block + 0x04u, 0u);
    put(rt, block + 0x08u, 0u);
    put(rt, block + 0x0Cu, 0u);
    put(rt, block + 0x18u, 0u);
    put(rt, block + 0x1Cu, 0u);  // the callee's delay slot
    const u32 slot = call_set(rt, ctx, 0x08BB3AE4u, {sub, found, sp + 0x04u});
    put(rt, holder + 0x34u, word(rt, word(rt, sub)));
    record = word(rt, slot);
    put(rt, holder + 0x30u, record);

    if (word(rt, record + 0x0Cu) != 0u) {
        const u32 first = word(rt, record + 0x0Cu);
        put(rt, record + 0x0Cu, word(rt, first));
        bump_counters(rt, record);
        finish_record(rt, out, argument, first);
        ctx.gpr[3] = 1u;
        ctx.gpr[2] = out;
        return;
    }
    const u32 unit = ((word(rt, record + 0x10u) - 1u) & ~3u) + 4u;
    grow_record_chunk(rt, ctx, record, unit * word(rt, record + 0x14u), unit, sp + 0x0Cu, sp + 0x08u);
    const u32 first = word(rt, record + 0x0Cu);
    if (first != 0u) put(rt, record + 0x0Cu, word(rt, first));
    bump_counters(rt, record);
    finish_record(rt, out, argument, first);
    ctx.gpr[3] = 1u;
    ctx.gpr[2] = out;
}

} // namespace
} // namespace new_batch_main_318
} // namespace gt::game

#define NEW318(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_318::name, gt::ReturnKind::kind)
NEW318(0x08BB515Cu, func_08BB515C, Word);

// ---- from main-session batch 333 (draft af28808d41a13b178f2b799504b3203fbddb06c2) ----
// Main-session batch 333: a state-machine method written from `tools.disasm` (structured C, not an emitter draft).
//
// 0x08BD8780 is a virtual method of the 0x16C-byte state object built by func_0890A188 (its slot at +0x30 is this
// function; the object's own vtable is 0x08CC5588). `this` at +0 holds a vtable and +4 holds a state word the method
// dispatches on: 0 processes one step, 0xF5 advances a prepared frame and 0x144 retries it; any other value returns.
// The body is dominated by the standard library's refcounted strings (COW rep 12 bytes before the data, empty rep
// 0x08D75298) and shared objects (use count at +4, weak count at +8, virtual slots 8 and 0xC), plus the object's
// shared_ptr members at 0x20, 0x40, 0x44, 0x140, 0x148, 0x150, 0x15C, 0x164 and 0x168. The recurring blocks are
// modelled with the helpers below (single-threaded ll/sc == plain load/store; the harness never preempts inside one).
//
// DRAFT: not gate-verified. Branches reached only through the game's own states are transcribed from the asm but
// were not exercised yet; the `call` delay-slot results are captured before the call that follows them, as the asm does.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_333 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call whose v0 stays in the context like the original's (a callee that writes no v0 hands the previous one on).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const u32 result = call_guest(rt, ctx, target, arguments);
    ctx.gpr[2] = result;
    return result;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v1 / v0 hold the table and the slot target like the original.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments);
}

// One reference-count step of a shared object (`ll/sc` increment of the use count at `address`, single-threaded here).
// Leaves v1 = the address and v0 = the new count, as the emitted loop leaves them.
u32 count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    const u32 next = old + 1u;
    ctx.gpr[3] = address;
    ctx.gpr[2] = next;
    put(rt, address, next);
    return next;
}

// The `ll/sc` decrement: leaves a0 = the old value, v1 = the address, v0 = 1 (the successful `sc`); true when the old
// value was 1, i.e. the count reached zero.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// A shared object's release: the use count goes down; at zero the virtual slot 8 runs, then the weak count goes down
// and at zero slot 0xC runs (a0 = the object for both). A null control block does nothing.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (count_down(rt, ctx, object + 4u)) {
        (void)call_virtual(rt, ctx, object, 8u, {object});
        if (count_down(rt, ctx, object + 8u)) (void)call_virtual(rt, ctx, object, 0xCu, {object});
    }
}

// The inlined shared_ptr copy assignment: the object word is stored unconditionally, the control word only when it
// changes. `pre_ref` reproduces the assignment whose first use-count increment sits before the self-assignment test
// (the object's +0x140 / +0x148 members); the other one increments after it.
void assign_shared(Runtime &rt, AllegrexContext &ctx, u32 object_address, u32 control_address, u32 new_object,
                   u32 new_control, bool pre_ref) {
    const u32 old_control = word(rt, control_address);
    put(rt, object_address, new_object);
    if (pre_ref && new_control != 0u) (void)count_up(rt, ctx, new_control + 4u);
    if (new_control == old_control) return;
    if (new_control != 0u) (void)count_up(rt, ctx, new_control + 4u);
    if (old_control != 0u) release_shared(rt, ctx, old_control);
    put(rt, control_address, new_control);
}

// func_08BD7828: dst = a shared_ptr copy of {object, control} with the use count incremented.
void copy_construct(Runtime &rt, AllegrexContext &ctx, u32 dst, u32 object, u32 control) {
    put(rt, dst + 4u, control);
    if (control != 0u) (void)count_up(rt, ctx, control + 4u);
    put(rt, dst, object);
}

// The release of a COW string cell: nothing when data - 0xC is the shared empty rep `empty`, otherwise the reference
// count at data - 4 goes down and, when it is no longer positive, the rep is destroyed by `dispose`(data - 0xC, flag).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag, u32 empty, u32 dispose) {
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;
    if (data - 0xCu == empty) return;
    const u32 references = call_guest(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    ctx.gpr[2] = references;
    ctx.gpr[4] = data - 0xCu;
    ctx.gpr[5] = flag;
    if (static_cast<std::int32_t>(references) <= 0) (void)call(rt, ctx, dispose, {data - 0xCu, flag});
}

// The shared_ptr the object at +0x40 reports: *(this->0x40) = this->0x140 with the standard assignment copy step.
void store_output_shared(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 holder = word(rt, self + 0x40u);
    assign_shared(rt, ctx, holder, holder + 4u, word(rt, self + 0x140u), word(rt, self + 0x144u), false);
}

// 0x08BD8780 (a0 = the state object): one dispatch step of a 0x16C-byte state machine. It copies the object's
// {+0x20, +0x24} shared_ptr into a local, calls the object's virtual slot 3 with the local, then dispatches on the
// state word at +4: 0 runs the next step (a flag at +0x158 and a string/shared pair decide whether it schedules a
// callback or reports a shared object), 0xF5 advances a prepared frame through the graphics library, 0x144 retries a
// callback, anything else returns. Every exit releases the local copy's control block.
} // namespace
} // namespace new_batch_main_333
} // namespace gt::game

#define MAIN333(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_333::name, gt::ReturnKind::kind)

// ---- from main-session batch 340 (draft 5328deaac51fb8e8493c8916d1a5f3f51b9632e6) ----
// New batch main 340: functions of the main session drafted from `tools.disasm` (structured C, no emitter bodies).
// 0x0893F088 is the engine / gearbox torque model one step of the car update calls (its caller func_0895C394 in batch 123
// takes f0 as the engine torque). It was never verified: the routes reach it only through that drivetrain step and the
// synthetic generator needs a0's +8 / +0xC to be pointers (see the shapes line 0x0893F088), so the draft is written to be
// comparable by synthetic cases (the shapes file lays out a0's +8 / +0xC as pointers). Reading aids used: Ghidra's
// pseudo-C (never pasted) cross-checked against the asm, branch-likely nullification included.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_340 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original's before the jal (a0-a3 in order, then f12-f15).
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline constexpr float bits(u32 value) { return std::bit_cast<float>(value); }

// 0x0893F088 (a0 = car): the engine torque and rev model for one step. settings = car+8 (per-axle final drive +0x5FC,
// gear ratios +0x58 of the drivetrain, throttle +0x534, engine-brake band +0x538, launch band +0x530, band limit +0x57C,
// clutch byte +0x5F8, an enable byte +0xD, engine speed +0x590, clutch torque +0x5C4, rev-model gate +0x5EC, dash speed
// +0x778, dash value +0x77C, state byte +0x780 and shift state +0x781); state = car+0xC (idle rpm half +0x23E, mode byte
// +0x282); drivetrain = state+0x270 (driven axle byte +2, model byte +0x12, gear ratios +0x58). dt = func_0895549C(car).
// The torque is the launch-clutch model (curves 0x08CDDF9C / 0x08CDDF48 over the crawl speed), func_0893ECC4(car, ratio),
// the clutch curve 0x08CDDF3C and the engine curve 0x08CDE010 / 0x08CDDFCC, scaled by func_089491A0(car, pedal). Returns
// f0 = torque (f26) + hold (f22). Ghidra reads the flow the same way; the `|` stores are the flag byte +0x780.
} // namespace
} // namespace new_batch_main_340
} // namespace gt::game

// func_0893F088 returns f0 (torque + hold); the routes reach it only through func_0895C394, so the synthetic gate is its
// first comparison.

