// ---- from main-session batch 289 (draft a85be5f7d8e766fcdeab20ac0ca3768eac413336) ----
// Main-session batch 289: functions the gate could not run with useful inputs, drafted from `tools.disasm` as
// structured C. 0x08C65724 is libstdc++ locale code (the facet at 0x08D77494 formatter); 0x08AAEE04 is the engine's
// own declaration collector (the MDeclModule/MDeclValue/MDumpModule type names it throws). Role words describe the
// access shape where no evidence names a field. The third candidate, 0x08C5E4B0, is a ~400-instruction two-range
// iterator scanner whose state flow could not be transcribed with confidence and is left for a later batch.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
// sp_loads lists the `lw $s0, off($sp)` in 0x08AAEE04; each is a stack local the C++ reads through `fp + off`.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_289 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The empty std::string representation the locale code compares against.
constexpr u32 kEmptyString = 0x08D77498u;
// The byte the string code writes after the last character (the value-initialized CharT).
constexpr u32 kStringTerminator = 0x08CDBE28u;

// 0x08C65724 (a1 = handle: word +0 an object, byte +4 a flag; a2 = ios_base; a3 = fill character, sign-extended;
// t0 = pointer to the digit string): runs the locale facet 0x08D77494 over the digits into two temporary strings and
// returns {v0 = the handle's word, v1 = its flag (or 1 when the object's virtual slot 0x30 disagrees with the width)}.
// a0 is dead on entry. The facet has 0x44 bytes and is created lazily through the table at ios_base + 0x6C.

// 0x08AAEE04 (a0 = the caller's output handle, returned untouched; a1 = a module object; a2 = a flag container):
// collects the module's declarations (the map at +0x28 into the vector at +0x3C when that is empty, then sorted),
// wraps each one plus the module itself in 0x20/0x18-byte declaration values (vtables 0x08CD5E30 / 0x08CD5E80 /
// 0x08CD5E58) and appends them to the holder built at fp + 0x3C. The names thrown on a null declaration are the
// engine's own type names ("MDeclValue", "MDumpModule", "MDeclModule", at 0x08CB39CC / 0x08CB39D8 / 0x08CB39A4).

} // namespace
} // namespace new_batch_main_289
} // namespace gt::game

#define MAIN289(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_289::name, gt::ReturnKind::kind)

// ---- from main-session batch 290 (draft 663ffb0a1a049a1fbb976cc13e8354bc5a44e89f) ----
// New batch main-290 (draft, unverified): big functions the gate could not run with useful inputs, written as structured C
// from tools.disasm. 0x08C5EB14 is left out: its control flow is one loop body entered from a dozen places (each a
// different "next entry / virtual +0x24" flavour sharing 0xEC7C / 0xED58 / 0xEE00 / 0xEF54 / 0xEFCC), so no structured
// body reproduces it without guessing which block belongs to which state; it is skipped rather than drafted.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_290 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// 0x088B5670 (out = a0, object = a1, f12 = distance travelled): advances along the object's rail. It clears out's flags bit 0
// (an `ins` of zero), gives up when the virtual at vtable +0x18 does not accept mode 6, fills the buffer at sp+8 with
// 0x088C50B8 and picks an entry index with 0x088C50D4 (from the half at out+0x70 and the object's period at vtable +0x14,
// `travel` as its first float argument); 0x088C50C4 resolves the entry before it (chosen - 1, wrapped to count - 1) and the
// chosen one. The word at the before entry +0 picks the position: 0 walks from its x/z along the chosen entry's x/z (atan2 of
// the segment), otherwise the arc of the before entry's angle +0x24 and radius +0x18, whose angle delta is wrapped by pi and
// whose point is placed from the cosine and sine of the rotated angle, scaled by the radius. The heading is then wrapped
// into (-pi, pi] and stored at +0x10. Then it asks the object's virtual +0x1C for a holder, walks the entries from the chosen
// index (wrapping at the count) while their byte +0 is 0 storing their x at +0x14 and -z at +0x1C, and runs the two segment
// checks (modes 9/2 into +0x20 and 8/1 into +0x24). v0 = 0 when the object or the holder answers 0, the old half when the
// chosen index did not change, and the last callee's otherwise.

} // namespace
} // namespace new_batch_main_290
} // namespace gt::game

#define NEW290(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_290::name, gt::ReturnKind::kind)

// ---- from main-session batch 291 (draft 51b1c851c3ff74129d18d3f604597eed54042b3d) ----
// Main-session batch 291: three 1,720-byte functions, hand-written from `tools.disasm` (structured C, no register
// emitter). They were never comparable before because their arguments are chained through a struct, a pool node and a
// pair of objects: the input shapes they need are in `shapes_main291` (see config/synth_shapes.txt for the format).
//   * func_08A3BE8C — a script method that appends one map per music track to a value array (config/symbol_addrs.txt
//     names it MMusic::getMusics; the func_ name stays until the naming pass).
//   * func_08ADEBA0 — takes a block out of one of the pool's intrusive lists, initialises a 0xF8-byte object on it and
//     links the object into the usage list.
//   * func_088ADD60 — a two-object contact test: box and radius filters, then an 8x8 sweep over both objects' 0x28-byte
//     sub-records, remembering the closest hit in the receiver (+0x3C8..+0x3F4, +0x439..+0x43D).
// Before registering: the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace new_batch_main_291 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` — the callee starts with v0 = its own address.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_indirect(rt, ctx, ctx.gpr[2], arguments);
}
// The `addiu v0, zero, -1` func_08ADEBA0 stores as a byte / halfword (no 0xFF immediate appears in its words).
constexpr u32 kByteMinusOne = 0xFFu;
constexpr u32 kHalfMinusOne = 0xFFFFu;
// `ext v0, s4, 16, 8` (an ext instruction, so no 0xFF immediate exists in the words).
constexpr u32 kByteField = 0xFFu;
// The 0x08A5xxxx value library's string temporary at `slot`: the block header sits 0xC bytes before the text, the
// reference count 4 before it. The shared empty block is left alone; an exhausted count goes to func_08B8542C.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(rt, slot);
    const u32 block = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (block == empty) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    (void)call(rt, ctx, release, {block, frame_base});
}

// --- 0x08A3BE8C ------------------------------------------------------------------------------------------------
// (out, script, count, holder): the MMusic object the script names is converted to a string (the virtual call through
// holder's slot 0xC) and looked up (func_08A3A9D0); its slot 0x14 is the track table. For every track func_08ABCAA4
// answers the track count and func_08A98C1C builds an array of that size; each track becomes a map (func_08A813F4) with
// the key "index" from func_08A85B1C and five string keys from func_08ABCB0C / 08ABCB44 / 08ABC8F4 / 08ABCAD4 /
// 08ABCB7C ("" for a null answer), stored through the map's vtable slot 0xA0, then into the array (func_08A5BAD8) and
// destroyed. Nothing when count <= 0.
void func_08A3BE8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 script = ctx.gpr[5];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0xD0u);
    if (static_cast<s32>(ctx.gpr[6]) <= 0) return;
    constexpr u32 kEmpty = 0x08D74FD0u;      // the shared empty string block
    constexpr u32 kRelease = 0x08B8542Cu;
    constexpr u32 kMapMissing = 0x08CAD674u;
    const u32 held = word(rt, holder);
    if (held == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CAD518u});
    (void)call_virtual(rt, ctx, held, 0xCu, {frame.at(0x78u), held});
    const u32 name = word(rt, frame.at(0x78u));
    (void)call(rt, ctx, 0x08A3A9D0u, {frame.at(0x74u), script});
    const u32 music = word(rt, frame.at(0x74u));
    if (music == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CAD544u});
    const u32 table = word(rt, music + 0x14u);
    (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x74u)});
    const u32 tracks = call(rt, ctx, 0x08ABCAA4u, {table, name});
    (void)call(rt, ctx, 0x08A98C1Cu, {frame.at(0x7Cu), tracks});
    // The map's key/value pair: the key at sp+slot and the value at sp+slot+4 are constructed by func_08B85EB8 and
    // func_08A6D2D4; the allocator byte each temporary carries sits at sp+scratch.
    const auto begin_entry = [&](u32 key, u32 slot, u32 scratch) {
        const u32 map = word(rt, frame.at(0x80u));
        if (map == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {kMapMissing});
        const u32 store = word(rt, word(rt, map) + 0xA0u);
        (void)call(rt, ctx, 0x08B85EB8u, {frame.at(slot), key, frame.at(scratch)});
        (void)call(rt, ctx, 0x08A6D2D4u, {frame.at(slot + 4u), frame.at(slot)});
        return std::pair<u32, u32>{map, store};
    };
    if (static_cast<s32>(tracks) > 0) {
        for (u32 track = 0u; track != tracks; ++track) {
            (void)call(rt, ctx, 0x08A813F4u, {frame.at(0x80u)});
            {
                const auto [map, store] = begin_entry(0x08CAD67Cu, 0x6Cu, 0x16u);
                (void)call(rt, ctx, 0x08A85B1Cu, {frame.at(0x68u), track});
                (void)call_indirect(rt, ctx, store, {map, frame.at(0x70u), frame.at(0x68u)});
                (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x68u)});
                (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x70u)});
                release_string(rt, ctx, frame.at(0x6Cu), kEmpty, kRelease, frame.at(0xBu));
            }
            struct Field {
                u32 getter, key, slot, scratch;
            };
            static constexpr Field kFields[] = {{0x08ABCB0Cu, 0x08CAD684u, 0x60u, 0x15u},
                                                {0x08ABCB44u, 0x08CAD68Cu, 0x50u, 0x13u},
                                                {0x08ABC8F4u, 0x08CAD694u, 0x40u, 0x11u},
                                                {0x08ABCAD4u, 0x08CAD69Cu, 0x30u, 0x0Fu},
                                                {0x08ABCB7Cu, 0x08CAD6A4u, 0x20u, 0x0Du}};
            for (const Field &field : kFields) {
                const u32 text = call(rt, ctx, field.getter, {table, name, track});
                const auto [map, store] = begin_entry(field.key, field.slot, field.scratch);
                const u32 value = field.slot - 8u;
                (void)call(rt, ctx, 0x08B85EB8u, {frame.at(value), text != 0u ? text : 0x08C8E7CCu,
                                                  frame.at(field.scratch - 1u)});
                (void)call(rt, ctx, 0x08A6D2D4u, {frame.at(value + 4u), frame.at(value)});
                (void)call_indirect(rt, ctx, store, {map, frame.at(field.slot + 4u), frame.at(value + 4u)});
                (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(value + 4u)});
                release_string(rt, ctx, frame.at(value), kEmpty, kRelease, frame.at(field.scratch - 0xBu));
                (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(field.slot + 4u)});
                release_string(rt, ctx, frame.at(field.slot), kEmpty, kRelease, frame.at(field.scratch - 0xCu));
            }
            const u32 element = word(rt, word(rt, frame.at(0x7Cu)) + 0x14u) + track * 4u;
            if (element != frame.at(0x80u)) (void)call(rt, ctx, 0x08A5BAD8u, {element, word(rt, frame.at(0x80u))});
            (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x80u)});
        }
    }
    if (out != frame.at(0x7Cu)) (void)call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x7Cu))});
    (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x7Cu)});
    release_string(rt, ctx, frame.at(0x78u), kEmpty, kRelease, frame.at(0u));
}

// --- 0x08ADEBA0 ------------------------------------------------------------------------------------------------
// The pool's node lists: next link at +0, previous at +4, block size at +8 (a negative size marks the end of a walk).
// 0x08D40678 / 0x08D40688 are list sentinels, 0x08D4067C and 0x08D4068C head node pointers; 0x08D40674 + 0x18 is the
// list the node for an allocation is taken from, +0x134/+0x138 hold its size range per index, +0x28 the count.
u32 live_node(Runtime &rt, u32 node) { return static_cast<s32>(word(rt, node + 8u)) < 0 ? 0u : node; }
void unlink_node(Runtime &rt, u32 node) {
    const u32 next = word(rt, node);
    if (next == node) return;
    const u32 previous = word(rt, node + 4u);
    put(rt, next + 4u, previous);
    put(rt, node + 4u, node);
    put(rt, previous, next);
    put(rt, node, node);
}
void link_front(Runtime &rt, u32 sentinel, u32 node) {
    const u32 first = word(rt, sentinel);
    put(rt, node + 4u, sentinel);
    put(rt, first + 4u, node);
    put(rt, node, first);
    put(rt, word(rt, node + 4u), node);
}
// --- 0x088ADD60 ------------------------------------------------------------------------------------------------
// (kind, id, key, owner, flags, node). kind 3 or 4 keeps `node`, otherwise func_08ADC1CC decides whether the call is
// valid at all (its zero answer is -2, or an assert and -2). A zero node is asked from func_08ADC348. func_08ADD8D8
// fills the 0x20-byte record at sp from (id, node). flags bits: 16-23 pick the size range index, 0x20 sets/clears bit 6
// of the stored flags byte from the record's +0x18, bit 8 takes the stored "selector" from +0x10, bit 4 runs the
// duplicate counts against the record's +0xC limit (over the limit answers -3). The object then takes a node from the
// pool family (func_08AEB808 / func_08AEB82C guard it), is initialised, gets its four halfword ids either from
// func_08ADBD58(id) or -1, its name either 0x80 or func_08ADD800(id, node), and is linked into 0x08D40678. The node's
// block size is the answer; -1 when the pool has none.
void func_08ADEBA0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPool = 0x08D40674u;
    const u32 kind = ctx.gpr[4];
    const u32 id = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    u32 node_arg = ctx.gpr[9];
    u32 flags = ctx.gpr[8];
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), ctx.gpr[7]);
    if ((kind - 3u) >= 2u) {
        if (call(rt, ctx, 0x08ADC1CCu, {id}) == 0u) {
            if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
                (void)call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x316u, 0x08C9106Cu, id});
            }
            ctx.gpr[2] = 0xFFFFFFFEu;
            return;
        }
    }
    if (node_arg == 0u) node_arg = call(rt, ctx, 0x08ADC348u, {id, kind, key, word(rt, frame.at(0x20u))});
    (void)call(rt, ctx, 0x08ADD8D8u, {id, node_arg, frame.at(0u), word(rt, frame.at(0x20u))});
    const u32 info = word(rt, frame.at(0u));
    // fp: the record's index, clamped to 31 (`min fp, v1, 0x1F`); every path whose index stays negative reaches the
    // clamp through the `bltz` whose delay slot zeroes fp, so a negative index means 0.
    s32 index = static_cast<s32>((flags >> 16) & kByteField) - 1;
    if (index < 0) {
        bool resolved = false;
        if (static_cast<s32>(id) >= 0) {
            index = static_cast<s32>(call(rt, ctx, 0x08ADCD54u, {id}));
            resolved = index >= 0;
        }
        if (!resolved && (info & 2u) != 0u) index = static_cast<s32>(word(rt, frame.at(8u)));
    }
    const u32 index_value = index >= 0 ? static_cast<u32>(std::min(index, 31)) : 0u;
    // flags bit 6 follows the record's +0x18 word; the "selector" byte and the duplicate counts.
    if ((info & 0x20u) != 0u) {
        flags = word(rt, frame.at(0x18u)) == 0u ? (flags & ~0x40u) : (flags | 0x40u);
    }
    const u32 selector = (info & 8u) != 0u ? word(rt, frame.at(0x10u)) : 0u;
    if ((info & 4u) != 0u) {
        (void)call(rt, ctx, 0x08AEB808u);
        u32 count = 0u;
        if (static_cast<s32>(selector) >= 0x80) {
            for (u32 walk = live_node(rt, word(rt, 0x08D4067Cu)); walk != 0u; walk = live_node(rt, word(rt, walk + 4u)))
                if (rt.memory().load8(walk + 0x1Cu) == selector) ++count;
        } else if (static_cast<s32>(selector) > 0) {
            for (u32 walk = live_node(rt, word(rt, 0x08D4067Cu)); walk != 0u; walk = live_node(rt, word(rt, walk + 4u))) {
                const u32 at = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(walk + 0x12u))));
                if (at == id && rt.memory().load8(walk + 0x1Cu) == selector) ++count;
            }
        } else {
            for (u32 walk = live_node(rt, word(rt, 0x08D4067Cu)); walk != 0u; walk = live_node(rt, word(rt, walk + 4u))) {
                const u32 at = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(walk + 0x12u))));
                if (at == id && word(rt, walk + 0x14u) == key && word(rt, walk + 0x18u) == word(rt, frame.at(0x20u)))
                    ++count;
            }
        }
        (void)call(rt, ctx, 0x08AEB82Cu);
        put(rt, frame.at(0x24u), 0xFFFFFFFDu);
        if (count >= word(rt, frame.at(0xCu))) {
            // Over the limit: give back what was held (nothing on this path) and answer -3.
            if ((static_cast<s32>(id) >= 0)) (void)call(rt, ctx, 0x08ADC230u, {id});
            ctx.gpr[2] = word(rt, frame.at(0x24u));
            return;
        }
    }
    // Take a node of the pool family whose size lies in [low, high]; the last family entry takes the first live node of
    // 0x08D4068C instead.
    (void)call(rt, ctx, 0x08AEB808u);
    const u32 limits = kPool + 0x134u + index_value * 8u;
    const u32 low = word(rt, limits);
    const u32 high = word(rt, limits + 4u);
    u32 found = 0u;
    if (low == 0u && high == word(rt, kPool + 0x28u) - 1u) {
        found = live_node(rt, word(rt, kPool + 0x18u));
        if (found != 0u) unlink_node(rt, found);
    } else {
        for (u32 walk = live_node(rt, word(rt, kPool + 0x18u)); walk != 0u; walk = live_node(rt, word(rt, walk + 4u))) {
            const s32 size = static_cast<s32>(word(rt, walk + 8u));
            if (size >= static_cast<s32>(low) && static_cast<s32>(high) >= size) {
                found = walk;
                break;
            }
        }
    }
    (void)call(rt, ctx, 0x08AEB82Cu);
    if (found == 0u) {
        // No node: -1, with an assert first when the flag word asks for one.
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
            (void)call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90FE4u, 0x39Du, 0x08C9104Cu, id, key,
                                              word(rt, frame.at(0x20u))});
        }
        put(rt, frame.at(0x24u), 0xFFFFFFFFu);
        if (static_cast<s32>(id) >= 0) (void)call(rt, ctx, 0x08ADC230u, {id});
        ctx.gpr[2] = word(rt, frame.at(0x24u));
        return;
    }
    put(rt, found + 0x0Cu, 1u);
    rt.memory().store8(found + 0x11u, static_cast<std::uint8_t>(flags));
    put(rt, found + 0x14u, key);
    rt.memory().store8(found + 0x1Cu, static_cast<std::uint8_t>(selector));
    put(rt, found + 0x18u, word(rt, frame.at(0x20u)));
    rt.memory().store8(found + 0x1Du, static_cast<std::uint8_t>(kByteMinusOne));
    rt.memory().store16(found + 0x20u, static_cast<u16>(index_value));
    rt.memory().store16(found + 0x2Cu, 0x1000u);
    rt.memory().store8(found + 0x10u, static_cast<std::uint8_t>(kind));
    rt.memory().store16(found + 0x12u, static_cast<u16>(id));
    rt.memory().store16(found + 0x24u, 0x1000u);
    rt.memory().store16(found + 0x26u, 0x1000u);
    put(rt, found + 0x38u, 0u);
    rt.memory().store16(found + 0x2Au, 0x1000u);
    rt.memory().store16(found + 0x2Eu, 0x1000u);
    put(rt, found + 0x30u, 0u);
    put(rt, found + 0x34u, 0u);
    rt.memory().store8(found + 0xE9u, 0u);
    put(rt, found + 0x94u, node_arg);
    put(rt, found + 0x90u, word(rt, 0x08CDFBB4u + kind * 4u));
    for (u32 i = 0u; i != 3u; ++i) {
        rt.memory().store16(found + 0x3Cu + i * 0x1Au, 0u);
        rt.memory().store16(found + 0x3Eu + i * 0x1Au, 0u);
        rt.memory().store8(found + 0x8Au + i * 2u, 0u);
        rt.memory().store8(found + 0x8Bu + i * 2u, 0u);
    }
    const u32 ids = static_cast<s32>(id) >= 0 ? call(rt, ctx, 0x08ADBD58u, {id}) : 0u;
    for (u32 i = 0u; i != 4u; ++i) {
        rt.memory().store16(found + 0xA8u + i * 2u,
                                                              ids != 0u ? rt.memory().load16(ids + i * 2u)
                                                                        : static_cast<u16>(kHalfMinusOne));
    }
    rt.memory().store16(found + 0x22u, static_cast<u16>(kHalfMinusOne));
    put(rt, found + 0x98u, 0u);
    put(rt, found + 0x9Cu, 0u);
    put(rt, found + 0xA0u, 0u);
    put(rt, found + 0xA4u, 0u);
    for (u32 at = 0xB0u; at <= 0xD0u; at += 4u) put(rt, found + at, 0u);
    (void)call(rt, ctx, 0x08B36018u, {found + 0xD4u, 0x80u, 0x10u});
    rt.memory().store16(found + 0xEAu, static_cast<u16>(kHalfMinusOne));
    rt.memory().store8(found + 0xE4u, 0u);
    rt.memory().store8(found + 0xE5u, 0u);
    rt.memory().store8(found + 0xE6u, static_cast<std::uint8_t>(kByteMinusOne));
    rt.memory().store8(found + 0xE7u, static_cast<std::uint8_t>(kByteMinusOne));
    rt.memory().store8(found + 0xE8u, 0u);
    put(rt, found + 0xECu, 0u);
    put(rt, found + 0xF0u, 0u);
    if ((rt.memory().load8(found + 0x8Bu) & 1u) != 1u) {
        (void)call(rt, ctx, 0x08AEB808u);
        rt.memory().store8(found + 0x8Au, static_cast<std::uint8_t>(rt.memory().load8(found + 0x8Au) | 1u));
        rt.memory().store8(found + 0x8Bu, static_cast<std::uint8_t>(rt.memory().load8(found + 0x8Bu) | 1u));
        (void)call(rt, ctx, 0x08AEB82Cu);
    }
    if (word(rt, kPool + 0x2B4u) != 0u && static_cast<s32>(id) >= 0) {
        const u32 sub = word(rt, found + 0x94u);
        if (sub == 0u || rt.memory().load8(sub) == 0u) {
            rt.memory().store16(found + 0x28u, 0x80u);
        } else {
            rt.memory().store16(found + 0x28u, static_cast<u16>(call(rt, ctx, 0x08ADD800u, {id, sub})));
        }
    } else {
        rt.memory().store16(found + 0x28u, 0x80u);
    }
    (void)call(rt, ctx, 0x08ADDF88u, {found, 1u});
    (void)call(rt, ctx, 0x08AEB808u);
    unlink_node(rt, found);
    link_front(rt, 0x08D40678u, found);
    (void)call(rt, ctx, 0x08AEB82Cu);
    ctx.gpr[2] = word(rt, found + 8u);
}

// (receiver, other): contact test. Rejects on the +0x10 axis (|difference| > 4.0), on the two box gaps at
// +0x4C/+0x50 against other's +0x54/+0x58 and their +0x5C/+0x60 half sizes, and on the distance between the
// +0x2C/+0x30 points against the +0x3C4 radii. The +0x14/+0x28 angles of both objects then rotate the +8/+0xC and
// +0x1C/+0x20 directions; each of other's eight 0x44-byte records holding a zero at +0x84 is swept against the
// receiver's eight 0x28-byte records at +0x280, and the nearest accepted sweep point is kept in the receiver:
// +0x3C8 the parameter, +0x3CC the inner index, +0x3D0 the outer one, +0x3F0/+0x3F4 the point, +0x439 the "found"
// byte, +0x43D / other's +0x43C or +0x43D the "reported" bytes from the stored index. Answers 1 when a hit was kept,
// 0 otherwise (including when the receiver already holds a closer one).
void func_088ADD60(Runtime &rt, AllegrexContext &ctx) {
    const u32 receiver = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x110u);
    const auto f = [&](u32 offset) { return float_at(rt, frame.at(offset)); };
    const auto fs = [&](u32 offset, float value) { put_float(rt, frame.at(offset), value); };
    const auto answer0 = [&]() {
        ctx.gpr[3] = 0u;
        ctx.gpr[2] = 0u;
    };
    if (4.0f < std::fabs(float_at(rt, receiver + 0x10u) - float_at(rt, other + 0x10u))) {
        answer0();
        return;
    }
    const float gap_x = float_at(rt, other + 0x54u) - float_at(rt, receiver + 0x4Cu);
    if (gap_x < 0.0f) {
        answer0();
        return;
    }
    const float gap_y = float_at(rt, other + 0x58u) - float_at(rt, receiver + 0x50u);
    if (gap_y < 0.0f) {
        answer0();
        return;
    }
    if ((float_at(rt, other + 0x5Cu) + float_at(rt, receiver + 0x5Cu)) < gap_x) {
        answer0();
        return;
    }
    if ((float_at(rt, other + 0x60u) + float_at(rt, receiver + 0x60u)) < gap_y) {
        answer0();
        return;
    }
    // The +0x2C/+0x30 gap vector and its squared length, then the +8/+0xC direction stepped towards it.
    fs(0x50u, float_at(rt, other + 0x2Cu));
    fs(0x54u, float_at(rt, other + 0x30u));
    (void)call_f(rt, ctx, 0x08B4AC30u, {frame.at(0x50u), frame.at(0x50u), receiver + 0x2Cu});
    const float span = call_f(rt, ctx, 0x08B4A708u, {frame.at(0x50u)}).f0;
    fs(0x58u, float_at(rt, other + 8u));
    fs(0x5Cu, float_at(rt, other + 0xCu));
    (void)call_f(rt, ctx, 0x08B4AC30u, {frame.at(0x58u), frame.at(0x58u), receiver + 8u});
    const float direction_x = f(0x58u);
    const float direction_y = f(0x5Cu);
    fs(0x60u, direction_x);
    fs(0x64u, direction_y);
    // -(direction . gap): only a positive magnitude is stepped.
    const float reach = psp_mul(-direction_x, f(0x50u)) - psp_mul(direction_y, f(0x54u));
    if (0.0f < reach) {
        if (span > reach) {
            const float step = reach / span;
            fs(0x48u, f(0x50u));
            fs(0x4Cu, f(0x54u));
            (void)call_f(rt, ctx, 0x08B4A560u, {frame.at(0x48u)}, {step});
            (void)call_f(rt, ctx, 0x08B4AC0Cu, {frame.at(0x60u), frame.at(0x60u), frame.at(0x48u)});
        } else {
            (void)call_f(rt, ctx, 0x08B4AC0Cu, {frame.at(0x60u), frame.at(0x60u), frame.at(0x50u)});
        }
    }
    const float distance = std::sqrt(call_f(rt, ctx, 0x08B4A708u, {frame.at(0x60u)}).f0);
    if ((float_at(rt, receiver + 0x3C4u) + float_at(rt, other + 0x3C4u)) < distance) {
        answer0();
        return;
    }
    // The +0x1C/+0x20 gap rotated by the two angle pairs of both objects.
    fs(0x68u, float_at(rt, other + 0x1Cu));
    fs(0x6Cu, float_at(rt, other + 0x20u));
    (void)call_f(rt, ctx, 0x08B4AC30u, {frame.at(0x68u), frame.at(0x68u), receiver + 0x1Cu});
    const float turn_x = float_at(rt, other + 0x14u) - float_at(rt, receiver + 0x14u);
    const float turn_y = float_at(rt, other + 0x28u) - float_at(rt, receiver + 0x28u);
    (void)call_f(rt, ctx, 0x08B67C24u, {frame.at(0x00u), frame.at(0x04u)}, {-float_at(rt, receiver + 0x14u)});
    (void)call_f(rt, ctx, 0x08B67C24u, {frame.at(0x08u), frame.at(0x0Cu)}, {-float_at(rt, receiver + 0x28u)});
    {
        const float v_x = f(0x58u), v_y = f(0x5Cu);
        const float d_x = f(0x68u), d_y = f(0x6Cu);
        const float s1 = f(0x00u), c1 = f(0x04u), s2 = f(0x08u), c2 = f(0x0Cu);
        fs(0x70u, psp_mul(v_x, c1) - psp_mul(v_y, s1));
        fs(0x74u, psp_mul(v_x, s1) + psp_mul(v_y, c1));
        fs(0x78u, psp_mul(d_x, c2) - psp_mul(d_y, s2));
        fs(0x7Cu, psp_mul(d_x, s2) + psp_mul(d_y, c2));
    }
    (void)call_f(rt, ctx, 0x08B67C24u, {frame.at(0x10u), frame.at(0x14u)}, {turn_x});
    (void)call_f(rt, ctx, 0x08B67C24u, {frame.at(0x18u), frame.at(0x1Cu)}, {turn_y});
    float best = 2.0f;             // f25: the parameter of the kept hit
    s32 best_outer = -1;           // fp
    u32 best_inner = 0u;           // sp+0xB0
    float best_x = 0.0f, best_y = 0.0f;   // f26 / f24
    for (u32 i = 0u; i != 8u; ++i) {
        if (word(rt, other + 0x84u + i * 0x44u) != 0u) continue;
        const u32 record = other + 0x280u + i * 0x28u;
        {
            const float x = float_at(rt, record + 4u);
            const float y = float_at(rt, record + 8u);
            const float s1 = f(0x14u), c1 = f(0x10u), s2 = f(0x1Cu), c2 = f(0x18u);
            fs(0x80u, psp_mul(x, s1) - psp_mul(y, c1));
            fs(0x84u, psp_mul(x, c1) + psp_mul(y, s1));
            fs(0x88u, psp_mul(x, s2) - psp_mul(y, c2));
            fs(0x8Cu, psp_mul(x, c2) + psp_mul(y, s2));
        }
        (void)call_f(rt, ctx, 0x08B4AC0Cu, {frame.at(0x80u), frame.at(0x80u), frame.at(0x70u)});
        (void)call_f(rt, ctx, 0x08B4AC0Cu, {frame.at(0x88u), frame.at(0x88u), frame.at(0x78u)});
        for (u32 j = 0u; j != 8u; ++j) {
            const u32 element = receiver + 0x280u + j * 0x28u;
            const float at_14 = float_at(rt, element + 0x14u);
            const float at_18 = float_at(rt, element + 0x18u);
            const float at_1c = float_at(rt, element + 0x1Cu);
            const float upper = at_1c + (psp_mul(f(0x88u), at_14) + psp_mul(f(0x8Cu), at_18));
            if (0.0f < upper) continue;
            const float lower = (psp_mul(f(0x80u), at_14) + psp_mul(f(0x84u), at_18)) + at_1c;
            if (lower < 0.0f) continue;
            // The element's +4/+8 and +0xC/+0x10 corners and the sweep point, all relative to sp+0x80.
            fs(0x40u, float_at(rt, element + 4u));
            fs(0x44u, float_at(rt, element + 8u));
            (void)call_f(rt, ctx, 0x08B4AC30u, {frame.at(0x40u), frame.at(0x40u), frame.at(0x80u)});
            fs(0x90u, f(0x40u));
            fs(0x94u, f(0x44u));
            fs(0x38u, float_at(rt, element + 0xCu));
            fs(0x3Cu, float_at(rt, element + 0x10u));
            (void)call_f(rt, ctx, 0x08B4AC30u, {frame.at(0x38u), frame.at(0x38u), frame.at(0x80u)});
            fs(0x98u, f(0x38u));
            fs(0x9Cu, f(0x3Cu));
            fs(0x30u, f(0x88u));
            fs(0x34u, f(0x8Cu));
            (void)call_f(rt, ctx, 0x08B4AC30u, {frame.at(0x30u), frame.at(0x30u), frame.at(0x80u)});
            fs(0xA0u, f(0x30u));
            fs(0xA4u, f(0x34u));
            const float side_a = call_f(rt, ctx, 0x08B4ABECu, {frame.at(0x90u), frame.at(0xA0u)}).f0;
            const float side_b = call_f(rt, ctx, 0x08B4ABECu, {frame.at(0x98u), frame.at(0xA0u)}).f0;
            if (side_a < 0.0f && side_b < 0.0f) continue;
            if (0.0f < side_a && 0.0f < side_b) continue;
            const float width = lower - upper;
            float step = 1.0f;
            if (width != 0.0f) step = lower / width;
            const float base = float_at(rt, receiver + 4u);
            const float top = float_at(rt, receiver + 0x18u);
            const float parameter = base + psp_mul(step, top - base);
            if (parameter < 0.0f) continue;
            if (1.0f < parameter) continue;
            if (!(parameter < best)) continue;
            fs(0x20u, f(0xA0u));
            fs(0x24u, f(0xA4u));
            (void)call_f(rt, ctx, 0x08B4A560u, {frame.at(0x20u)}, {step});
            fs(0x28u, f(0x80u));
            fs(0x2Cu, f(0x84u));
            (void)call_f(rt, ctx, 0x08B4AC0Cu, {frame.at(0x28u), frame.at(0x28u), frame.at(0x20u)});
            best = parameter;
            best_outer = static_cast<s32>(i);
            best_inner = j;
            best_x = f(0x28u);
            best_y = f(0x2Cu);
        }
    }
    if (best_outer < 0) {
        answer0();
        return;
    }
    if (rt.memory().load8(receiver + 0x439u) != 0u && float_at(rt, receiver + 0x3C8u) < best) {
        answer0();
        return;
    }
    put_float(rt, receiver + 0x3C8u, best);
    put(rt, receiver + 0x3CCu, best_inner);
    put(rt, receiver + 0x3D0u, static_cast<u32>(best_outer));
    put_float(rt, receiver + 0x3F0u, best_x);
    put_float(rt, receiver + 0x3F4u, best_y);
    rt.memory().store8(receiver + 0x439u, 1u);
    put(rt, receiver + 0x3D4u, other);
    if (best_inner < 3u) rt.memory().store8(receiver + 0x43Cu, 1u);
    else if (best_inner - 4u < 3u) rt.memory().store8(receiver + 0x43Du, 1u);
    if (word(rt, receiver + 0x3D0u) < 4u) rt.memory().store8(other + 0x43Cu, 1u);
    else rt.memory().store8(other + 0x43Du, 1u);
    ctx.gpr[3] = 1u;
    ctx.gpr[2] = 1u;
}

} // namespace
} // namespace new_batch_main_291
} // namespace gt::game

#define MAIN291(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_291::name, gt::ReturnKind::kind)
MAIN291(0x088ADD60u, func_088ADD60, Word);
MAIN291(0x08A3BE8Cu, func_08A3BE8C, Word);
MAIN291(0x08ADEBA0u, func_08ADEBA0, Word);

// ---- from main-session batch 292 (draft b5b029a6e61f956f9d94d7c92a4442a6c0aa987d) ----
// New batch main 292 (draft, unverified): functions too large / too float-heavy for the hot batches, written by hand from
// `tools.disasm` with Ghidra's pseudocode as a reading aid only. Structured C: named typed locals, `G[n]` nowhere (arguments
// read from ctx once), every guest call through call_guest with the argument registers the callee reads.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_292 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The s16 sprite extents scale by 0x3F22E8BA (0.6363636) before the object's +0x20 / +0x24 factors.
constexpr float kTexelScale = 0.6363636f;

// $f20-$f31 are callee-saved: saved at entry and put back on every return.
struct SavedFloats {
    AllegrexContext &ctx;
    float saved[12];
    explicit SavedFloats(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 12u; ++i) saved[i] = c.fpr[20u + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0; i < 12u; ++i) ctx.fpr[20u + i] = saved[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;
};

// 0x08A4E6F4 (a0 = sprite list object, a1 = a flag byte, a2 = a flag byte): updates a run of sprite entries, drawing the
// ones that survive the scroll/box tests. Two entry kinds: type 2 is textured (through the object at +0xA4) and any other
// goes through the sprite-table object at +0x78; both draw a shadow pass, a four-quad outline pass and the sprite.
// Scroll: +0xA0 is a pending dip; when it is positive the entries shift the other way for one frame.
// 0x088DFF0C (a0 = race object, a2/a3 = the new "now" as a 64-bit value, t0 = the frame duration; a1 is unused): the
// race's per-frame update. Pass 1 counts the entries at +0xC0 (0x2F8 bytes each) into the three halfwords of the state at
// +0x130, then the state's "now" (+0x38/+0x3C) and "next" (+0x40/+0x44) marks are normalised. 0x088DAA84(self) picks the
// branch: while the byte at +0x1C is set the update runs against the marks and the +0x134 callback's vtable slots 0x40 /
// 0x48 / 0x4C / 0x54; otherwise it starts or advances the run (the helper at +0x620 counts the objects under +0xC0). Both
// branches end in the same tail: 0x088DFDA0(self, running), the +0x134 slot-0x54 release, and 0x088D9CCC(self), which
// when it answers 0 adds the frame duration to +0x98.
// 0x08AACE40 (a0 = container object, a1 = a mode byte): mode 0 empties the container's slots; any other mode fills them.
// The static record table at 0x08CDF80C holds 0xC-byte records {index, text1, text2}; a record's word at +0x10 is the next
// record's text1, and a zero there ends the run. For every record the container gets a new node {refcount 0, string
// text1, index} at self[index], and the map at self+0x68 gets two insertions (text1 -> node and text2 -> node). After the
// table, a node for the constant text 0x08CB3374 with index 0x1A replaces self+0x80 and is inserted under the same text.
// The nodes are refcounted: 0x08A69520(0xC) allocates one, 0x08A69798(slot, value) stores it and bumps the count,
// 0x08A69D68(slot) releases the slot's node, 0x08A69638(node) bumps and 0x08A69D3C(node) drops a count.
namespace {
constexpr u32 kRecordTable = 0x08CDF80Cu;
constexpr u32 kEmptyRep = 0x08D74FD0u;  // the shared empty string's rep, the one the string dtor test compares against
constexpr u32 kConstantText = 0x08CB3374u;

// An inlined std::map insertion: find `key` in the map ending at `end_marker` (0x08C34770), and when its hash (at
// slots.hash) and the string compare say it is absent, copy the key into `slots.copy` with the hash and a zero and let
// 0x08C34C58 make room; then store `value` at node+0x18. The compare's length scratch is slots.len_a/len_b.
struct MapSlots {
    u32 key;
    u32 copy;
    u32 hash;
    u32 release;
    u32 len_a;
    u32 len_b;
};
} // namespace

} // namespace
} // namespace new_batch_main_292
} // namespace gt::game

#define NEW292(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_292::name, gt::ReturnKind::kind)

// ---- from main-session batch 294 (draft 5c4b3904573e5ba73a715a911fcb20da03ceccfd) ----
// Main-session batch 294: functions the extra seeds emitted but the gate could not compare with useful inputs (the
// input shapes are as much of the work as the code). Structured C written from tools.disasm only, unverified until the
// synthetic gate runs: the shapes for the pointers each function dereferences are in
// /tmp/claude-1000/shapes_main294.txt (the same lines go into config/synth_shapes.txt).
//
// Written (2 of the 3 candidates): func_089823F8 (the 21-state driver) and func_08B67E04 (the soft-float
// arc-sine-shaped routine; it takes no pointer, so its shape line only says that). Left unwritten:
// 0x08C5C4B4 (495 instructions) — a variadic routine: it spills a3 / t0 / t3 into its frame at fp+0x24 / +0x28 /
// +0x2C and reads them back as arguments (08C5C588 sets bit 2 of the word *t3), builds a variable-size local array
// with `subu sp, sp, align16(4*t1 + 0x1E)` (its base stored at fp+0x30) and drives three iterator objects through
// their vtable slots +0x24 / +0x28 with -1 end sentinels. Reproducing that needs the frame layout and the alloca
// exactly (the spilled words are read as argument storage) and a reading of the iterator protocol that I could not
// make with confidence without a gate to check it — skipping it is cheaper than a draft the gate has to disprove.
//
// Conventions as in the other batch files: the delay slot of a `jal` runs BEFORE the call, the callee-saved registers
// are never written here (the original restores them), `$f20`-`$f23` are locals, and v0 / v1 / f0 are left as the
// original leaves them on every path (call_keep copies a callee's three results into the context, like the jal does).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_294 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// 0x08CF68E8 holds the frame clock object; its +0x20 is the frame length the states 0 and 20 scale by 96.
constexpr u32 kFrameClock = 0x08CF68E8u;
// The empty smart-pointer singleton the release path compares the handle's object against.
constexpr u32 kEmptyHandle = 0x08D74FD0u;

// Shape: reg:a0=struct:576 (the object runs to +0x23C; 0x1EC is the mode word the states compare with 2, 3, 4, 5).
//
// 0x089823F8 (a0 = self, a1 = context, f12 / f13 / f14 = floats): one frame of a 21-state driver over the sub-timers
// at +0x21C / +0x228 (word +0, float +4, float +8 each) and the timers at +0x214 / +0x218 / +0x23C. The state byte
// +0x206 indexes the jump table at 0x08C8BF38 (read from the ELF): 0 -> 0x08982468, 1 -> 0x089825E0,
// 2 -> 0x08982624, 3 -> 0x089826A8, 4 -> 0x08982718, 5 -> 0x08982790, 6 -> 0x089827CC, 7-9 -> 0x08982B3C,
// 10 -> 0x08982854, 11 -> 0x089828C8, 12 -> 0x08982928, 13-19 -> 0x08982B3C, 20 -> 0x08982A38; a state above 0x14
// (signed byte, compared unsigned) goes straight to the tail. f20 is the saved f14 (states 2 and 6), f21 the saved f12
// (state 0's timer) and f23 the saved f13 (the timer states 6 and 11 store).

// --- the soft-float double routines of 0x08B6xxxx-0x08B72xxx (evidence: hot_batch_112 and hot_batch_117 read the same
// four entry points as multiply / add / subtract / divide over (a0, a1) and (a2, a3), the answer in (v0, v1)) ---------

// A double as those helpers take it: the low word in a0 (v0 out), the high word in a1 (v1 out). Every constant is read
// from the ELF's table, as the original's `lui`/`lw` pairs do.
struct Double {
    u32 low;
    u32 high;
};

// The ten coefficients both polynomials use (0x08CB6660 pS5, +8 pS4, +0x10 pS3, +0x18 pS2, +0x20 pS1, +0x28 pS0,
// +0x30 qS4, +0x38 qS3, +0x40 qS2, +0x48 qS1; 0x08CB6658 the 1.0, 0x08CB66B0 the 0.5): the instructions after each
// call are read below, including the `sub` for the coefficients whose table entry is positive and whose asin term is
// negative. p and q are then p/q's numerator and denominator in the |x| < 0.5 and 0.5 <= |x| < 1 branches.
struct Quotient {
    Double p;
    Double q;
};

// 0x08B67E04 (a0:a1 = a double, a1 its high word): double -> double, a soft-float routine shaped like the arc sine of
// the C library: |x| == 1 answers x*pio2_hi + x*pio2_lo (0x08CB6640 / 0x08CB6648), |x| > 1 answers (x*x)/(x*x), the
// tiny |x| < 2^-27 answers x itself when huge + x (huge = 1e300 at 0x08CB6650) is above 1.0, |x| < 0.5 and
// 0.5 <= |x| < 1 evaluate the same rational polynomial of t (t = x*x / t = (1 - |x|)*0.5) and differ in what follows:
// x + x*(p/q), or the two branches at 0x08B68160 (|x| > 0.975: pio2_hi - (2*(s + s*(p/q)) - pio2_lo)) and 0x08B68454
// (as written there); both end in 0x08B681D4, which subtracts the result from 0x08CB6640 / 0x08CB66C0 and negates it
// when the argument's sign bit was set (`bgtz $fp`, $fp = the entry a1). The constants live in .rodata and are read
// through word() like the original's loads. No argument is dereferenced: no synthetic shape is needed.

} // namespace
} // namespace new_batch_main_294
} // namespace gt::game

#define MAIN294(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_294::name, gt::ReturnKind::kind)

// ---- from main-session batch 296 (draft e27bcfcabe2fc8b3e4f0be2cfcc27bfacea912b4) ----
// Main-session batch 296: one 496-instruction object-builder, present twice in the binary, word for word identical
// (0x0889C2C0 and 0x0889CA80 = 0x0889C2C0 + 0x7C0; the two bodies are byte-identical, so every constant below,
// including the call targets, is the same for both). Written by hand from `tools.disasm`; no names — none has evidence.
//
// What it does (a0 = a two-word output block, a1 = the manager object, a2/a3 = two {pointer, counted block} pair
// structs, t0 = a byte flag, t1 = an owner object):
//   object = allocate(0xBA0); construct(object, a2, a3); a0[0] = object;
//   holder = allocate(0x10)  (an intrusive {vtable, 1, 1, object} wrapper); a0[1] = holder;
//   if the holder allocation answered 0 the whole destructor of `object` runs and the object is freed — the
//   original's own `sw`s into the null holder happen first (they land at guest 0x0..0xF), so the stores below are
//   kept unconditional; no real heap ever takes this path;
//   then four parts under the manager: its vtable slot 0x104 answers the count, 0x088A0DD4 formats a label for each
//   (types 4/5 and 6/7 picked by the flag, then 0xA and 3) and the manager builds the parts through
//   0x0890A188 / 0x0890A78C / 0x08BAC9EC. Three of them pass a copy of {a0[0], a0[1]} on the stack, retaining the
//   counted block, and release that copy afterwards; slot 0xFC answers whether the last part is built at all.
// The counted objects are released inline: one strong reference off +4, the last one disposes through vtable slot 2,
// then one weak reference off +8, and the last one deletes through slot 3 (src/core/refcount.cpp has the semantics;
// the ll/sc loops are plain read-modify-write here, as there). v0 at every exit is the asm's: the last call's result,
// the counter loop's 1, or the 0 that ends the function when the manager's slot 0xFC answers 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_296 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// The callee-saved registers s0-s7 and fp: the original saves them in its 0x80-byte frame and restores them at the
// end, so the decompiled body must leave the caller's values in them.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30u];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// 0x0889C2C0 = 0x0889CA80: the builder. Frame 0x80, locals at sp+0x04..sp+0x44; s7 keeps the byte flag, s6 the owner,
// s5 the manager, s4 a2's pair, fp a3's pair and s2 the object (later the manager's count).

// The same body again: 0x0889CA80 is a word-for-word copy of 0x0889C2C0 (checked against the ELF words).

} // namespace
} // namespace new_batch_main_296
} // namespace gt::game

#define MAIN296(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_296::name, gt::ReturnKind::kind)

