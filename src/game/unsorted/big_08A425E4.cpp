// 0x08A425E4 (out = a0, node = a1, name = a2, depth = a3): the serializer of an Adhoc DOM node into an XML-like string; written
// by hand from `tools/disasm` as structured C (the draft had one earlier repair: the a2/a3 spill slots are re-read).
// Verified by the synthetic gate with the hand-built corpus config/synth_corpus/08A425E4.txt (DOM nodes with children,
// attributes, values and nested nodes). Not reached by any case: the `child == 0` / `value == 0` / `found == 0` /
// null-array reports (0x08A5BB7C is a stub in this build and the original then dereferences null: it faults).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A425E4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// --- shared helpers ------------------------------------------------------------------------------------------------------
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the caller's registers as after the original's `jal`.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with its argument registers set the way the original sets them before the `jal` (a0-a3, t0-t3 in order).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The same with float arguments ($f12, $f13, ...) for a callee that reads them.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call, the `lw v1, 0(object); lw v0, slot(v1); jalr v0` shape: v1 = the vtable, v0 = the function, then the call.
inline u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// Four floats copied as words (the asm's four `lwc1` / `swc1` pairs).
inline void copy4(Runtime &rt, u32 to, u32 from) {
    for (u32 i = 0u; i < 4u; ++i) put(rt, to + 4u * i, word(rt, from + 4u * i));
}
// Allegrex `ins`: `size` bits of `value` (from bit 0) into `target` at `position`.
inline u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (target & ~mask) | ((value << position) & mask);
}
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
inline s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// s0-s7 and $fp are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// $f20 / $f21, which func_0888329C saves and restores.

// --- 0x08A425E4 ----------------------------------------------------------------------------------------------------------
// The empty game string: its rep sits at 0x08D74FD0, its data pointer 0xC bytes in.
constexpr u32 kEmptyStringRep = 0x08D74FD0u;

// Releases a game string holder: nothing for the empty string; otherwise the use count at data-4 goes down and, when it
// reached zero, the allocation at data-0xC is freed (func_08B8542C with a nothrow tag somewhere on the frame).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 tag) {
    const u32 data = word(rt, holder);
    if (data == kEmptyStringRep + 0xCu) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, tag});
}

// The `lw v1, 0(child); lw v0, 0xC(v1); jalr v0` shape that answers a child's name into `out_slot`: a0 = the answer's slot,
// a1 = the child.
u32 call_name(Runtime &rt, AllegrexContext &ctx, u32 child, u32 out_slot) {
    ctx.gpr[3] = word(rt, child);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
    return call_set(rt, ctx, ctx.gpr[2], {out_slot, child});
}

// 0x08A425E4 (out = a0, node = a1, name = a2, depth = a3): serializes `node` into the game string at `out` (v0 = out). The
// name is a game string: when its rep's first word is zero (an empty name) the node is a container and only its children are
// written, each through `name = child->slot 0xC`, func_08A4101C(node, name) and func_08A42370(found, name, depth + 1).
// With a name, `depth` spaces of indentation are built at the frame +0x54 and moved into the holder at +0x48 (only when
// depth > 0), then "<" + name, then every attribute of func_08A41554(node): " " + name, "=\"", its value
// (func_08A40FB0(node, name)->+0x44) and "\""; then, if the node's own value (+0x44) or its children (func_08A416BC) are
// not empty, ">", the value, and one recursive write per child (with "\n" after the value and the indentation before the
// closing tag when there are children) followed by "</" + name + ">\n"; when both are empty, " />\n" instead. Every
// temporary string is released through its use count, and the "HObject" / "MDomNodeList" / "MDomNode" / "HArray" checks are
// func_08A5BB7C calls (a `jr ra` stub in this build, so the code continues with the null pointer, as the original does).
void func_08A425E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 node = ctx.gpr[5];
    const u32 name = ctx.gpr[6];
    const u32 depth = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0xE0u);
    put(rt, out, kEmptyStringRep + 0xCu);
    put(rt, frame.at(0xA0u), name);   // the original spills a2 / a3 to the frame at entry
    put(rt, frame.at(0xA4u), depth);
    // The child/attribute list at `holder` (its words +0x14 / +0x18 bound the pointer array); a null holder is reported and
    // then read as one, as the original does.
    const auto array = [&](u32 holder) -> u32 {
        if (word(rt, holder) == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADBF4u});
        return word(rt, holder);
    };
    const auto count = [&](u32 holder) -> u32 {
        const u32 list = array(holder);
        return (word(rt, list + 0x18u) - word(rt, list + 0x14u)) >> 2;
    };
    const auto element = [&](u32 holder, u32 i) -> u32 { return word(rt, word(rt, array(holder) + 0x14u) + 4u * i); };
    if (word(rt, word(rt, name) - 0xCu) == 0u) {
        // A container: its children are written in order, each through the list the shared node holds under its name.
        const u32 children = frame.at(0x4Cu);
        (void)call_set(rt, ctx, 0x08A416BCu, {children, node});
        const u32 names = frame.at(0x48u);
        const u32 shared = frame.at(0x40u);
        const u32 fragment = frame.at(0x44u);
        for (u32 i = 0u; i < count(children); ++i) {
            const u32 child = element(children, i);
            if (child == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADB98u});
            (void)call_name(rt, ctx, child, names);
            (void)call_set(rt, ctx, 0x08A4101Cu, {shared, node, names});
            const u32 found = word(rt, shared);
            if (found == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADBCCu});
            (void)call_set(rt, ctx, 0x08A42370u, {fragment, found, names, word(rt, frame.at(0xA4u)) + 1u});
            (void)call_set(rt, ctx, 0x08B89054u, {out, fragment});
            release_string(rt, ctx, fragment, frame.at(0xEu));
            (void)call_set(rt, ctx, 0x08A5B9ECu, {shared});
            release_string(rt, ctx, names, frame.at(0xDu));
        }
        (void)call_set(rt, ctx, 0x08A5B9ECu, {children});
        ctx.gpr[2] = out;
        return;
    }
    // The indentation: depth spaces, built in the 0x40-byte buffer at +0x54 and moved into the holder at +0x48.
    const u32 indent = frame.at(0x48u);
    put(rt, indent, kEmptyStringRep + 0xCu);
    if (static_cast<s32>(depth) > 0) {
        const u32 spaces = frame.at(0x54u);
        (void)call_set(rt, ctx, 0x08B36018u, {spaces, 0x20u, 0x40u});
        put8(rt, spaces + word(rt, frame.at(0xA4u)), 0u);
        (void)call_set(rt, ctx, 0x08B85EB8u, {frame.at(0x3Cu), spaces, frame.at(0xFu)});
        (void)call_set(rt, ctx, 0x08B855E0u, {indent, frame.at(0x3Cu)});
        release_string(rt, ctx, frame.at(0x3Cu), frame.at(0xCu));
    }
    (void)call_set(rt, ctx, 0x08B89054u, {out, indent});
    // The opening tag.
    const u32 opening = frame.at(0x38u);
    (void)call_set(rt, ctx, 0x08BEEED0u, {opening, 0x08CADD08u, word(rt, frame.at(0xA0u))});
    (void)call_set(rt, ctx, 0x08B89054u, {out, opening});
    release_string(rt, ctx, opening, frame.at(0xBu));
    // The attributes: name, "=\"", value, "\"".
    const u32 attrs = frame.at(0x4Cu);
    (void)call_set(rt, ctx, 0x08A41554u, {attrs, node});
    for (u32 i = 0u; i < count(attrs); ++i) {
        const u32 attribute = element(attrs, i);
        if (attribute == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADB98u});
        (void)call_name(rt, ctx, attribute, frame.at(0x54u));
        (void)call_set(rt, ctx, 0x08BEEED0u, {frame.at(0x30u), 0x08CADD0Cu, frame.at(0x54u)});
        (void)call_set(rt, ctx, 0x08B88F44u, {frame.at(0x34u), frame.at(0x30u)});
        (void)call_set(rt, ctx, 0x08BEED1Cu, {frame.at(0x34u), 0x08CADD10u, 2u});
        (void)call_set(rt, ctx, 0x08B89054u, {out, frame.at(0x34u)});
        release_string(rt, ctx, frame.at(0x34u), frame.at(0xAu));
        release_string(rt, ctx, frame.at(0x30u), frame.at(9u));
        (void)call_set(rt, ctx, 0x08A40FB0u, {frame.at(0x28u), node, frame.at(0x54u)});
        const u32 value = word(rt, frame.at(0x28u));
        if (value == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADBFCu});
        (void)call_set(rt, ctx, 0x08B88F44u, {frame.at(0x2Cu), value + 0x44u});
        (void)call_set(rt, ctx, 0x08B89054u, {out, frame.at(0x2Cu)});
        release_string(rt, ctx, frame.at(0x2Cu), frame.at(8u));
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x28u)});
        (void)call_set(rt, ctx, 0x08BEED1Cu, {out, 0x08CADD14u, 1u});
        release_string(rt, ctx, frame.at(0x54u), frame.at(7u));
    }
    // The value and the children decide whether the tag opens or closes itself.
    const u32 kids = frame.at(0x50u);
    const u32 member = node + 0x44u;
    (void)call_set(rt, ctx, 0x08A416BCu, {kids, node});
    (void)call_set(rt, ctx, 0x08B88F44u, {frame.at(0x24u), member});
    bool content = word(rt, word(rt, frame.at(0x24u)) - 0xCu) != 0u;
    if (!content) content = count(kids) != 0u;
    release_string(rt, ctx, frame.at(0x24u), frame.at(6u));
    if (!content) {
        (void)call_set(rt, ctx, 0x08BEED1Cu, {out, 0x08CADD28u, 4u});
    } else {
        (void)call_set(rt, ctx, 0x08BEED1Cu, {out, 0x08CADD18u, 1u});
        (void)call_set(rt, ctx, 0x08B88F44u, {frame.at(0x20u), member});
        (void)call_set(rt, ctx, 0x08B89054u, {out, frame.at(0x20u)});
        release_string(rt, ctx, frame.at(0x20u), frame.at(5u));
        if (count(kids) != 0u) (void)call_set(rt, ctx, 0x08BEED1Cu, {out, 0x08CADD1Cu, 1u});
        for (u32 i = 0u; i < count(kids); ++i) {
            const u32 child = element(kids, i);
            if (child == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADB98u});
            (void)call_name(rt, ctx, child, frame.at(0x54u));
            (void)call_set(rt, ctx, 0x08A4101Cu, {frame.at(0x18u), node, frame.at(0x54u)});
            const u32 found = word(rt, frame.at(0x18u));
            if (found == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADBCCu});
            (void)call_set(rt, ctx, 0x08A42370u, {frame.at(0x1Cu), found, frame.at(0x54u), word(rt, frame.at(0xA4u)) + 1u});
            (void)call_set(rt, ctx, 0x08B89054u, {out, frame.at(0x1Cu)});
            release_string(rt, ctx, frame.at(0x1Cu), frame.at(4u));
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
            release_string(rt, ctx, frame.at(0x54u), frame.at(3u));
        }
        if (count(kids) != 0u) (void)call_set(rt, ctx, 0x08B89054u, {out, indent});
        (void)call_set(rt, ctx, 0x08BEEED0u, {frame.at(0x10u), 0x08CADD20u, word(rt, frame.at(0xA0u))});
        (void)call_set(rt, ctx, 0x08B88F44u, {frame.at(0x14u), frame.at(0x10u)});
        (void)call_set(rt, ctx, 0x08BEED1Cu, {frame.at(0x14u), 0x08CADD24u, 2u});
        (void)call_set(rt, ctx, 0x08B89054u, {out, frame.at(0x14u)});
        release_string(rt, ctx, frame.at(0x14u), frame.at(2u));
        release_string(rt, ctx, frame.at(0x10u), frame.at(1u));
    }
    (void)call_set(rt, ctx, 0x08A5B9ECu, {kids});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {attrs});
    release_string(rt, ctx, indent, frame.at(0u));
    ctx.gpr[2] = out;
}

} // namespace
} // namespace big_08A425E4
} // namespace gt::game

#define BIG11(address, name, kind) GT_DECOMP(address, gt::game::big_08A425E4::name, gt::ReturnKind::kind)
BIG11(0x08A425E4u, func_08A425E4, Word);
