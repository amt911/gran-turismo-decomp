// Functions that share the helpers of this file.
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 holder, u32 tag) {
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    const u32 data = word(game, holder);
    if (data == kEmptyStringRep + 0xCu) return;
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, data - 0xCu);
}

u32 call_name(Game &game, u32 child, u32 out_slot) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    kept_v1 = word(game, child);
    answer = word(game, kept_v1 + 0xCu);
    return call_pointer(game, answer, {out_slot, child}).v0;
}

} // namespace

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
GT_FUNCTION(0x08A425E4u, func_08A425E4, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A40FB0_1> node, Ptr<u32> name, u32 depth)) {
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    Frame frame(game, 0xE0u);
    *out = kEmptyStringRep + 0xCu;
    put(game, frame.at(0xA0u), name);   // the original spills a2 / a3 to the frame at entry
    put(game, frame.at(0xA4u), depth);
    // The child/attribute list at `holder` (its words +0x14 / +0x18 bound the pointer array); a null holder is reported and
    // then read as one, as the original does.
    const auto array = [&](Ptr<u32> holder) -> u32 {
        if (*holder == 0u) (void)gt_core_null_object_check(game);
        return *holder;
    };
    const auto count = [&](Ptr<u32> holder) -> u32 {
        const Ptr<Object_08A425E4_list> list = array(holder);
        return (list->f18 - list->f14) >> 2;
    };
    const auto element = [&](Ptr<u32> holder, u32 i) -> u32 { return word(game, word(game, array(holder) + 0x14u) + 4u * i); };
    if (word(game, *name - 0xCu) == 0u) {
        // A container: its children are written in order, each through the list the shared node holds under its name.
        const u32 children = frame.at(0x4Cu);
        func_08A416BC(game, children, node);
        const u32 names = frame.at(0x48u);
        const u32 shared = frame.at(0x40u);
        const u32 fragment = frame.at(0x44u);
        for (u32 i = 0u; i < count(children); ++i) {
            const u32 child = element(children, i);
            if (child == 0u) (void)gt_core_null_object_check(game);
            call_name(game, child, names);
            func_08A4101C(game, shared, node, names);
            const Ptr<Object_08A40BF8> found = word(game, shared);
            if (found == 0u) (void)gt_core_null_object_check(game);
            func_08A42370(game, fragment, found, names, word(game, frame.at(0xA4u)) + 1u);
            func_08B89054(game, pointer_cast<Object_08B89054>(out), fragment);
            release_string(game, fragment, frame.at(0xEu));
            gt_core_holder_destroy(game, shared);
            release_string(game, names, frame.at(0xDu));
        }
        gt_core_holder_destroy(game, children);
        return;
    }
    // The indentation: depth spaces, built in the 0x40-byte buffer at +0x54 and moved into the holder at +0x48.
    const u32 indent = frame.at(0x48u);
    put(game, indent, kEmptyStringRep + 0xCu);
    if (static_cast<s32>(depth) > 0) {
        const u32 spaces = frame.at(0x54u);
        gt_libc_memset(game, spaces, 0x20u, 0x40u);
        put8(game, spaces + word(game, frame.at(0xA4u)), 0u);
        func_08B85EB8(game, frame.at(0x3Cu), spaces, frame.at(0xFu));
        func_08B855E0(game, indent, frame.at(0x3Cu));
        release_string(game, frame.at(0x3Cu), frame.at(0xCu));
    }
    func_08B89054(game, pointer_cast<Object_08B89054>(out), indent);
    // The opening tag.
    const u32 opening = frame.at(0x38u);
    func_08BEEED0(game, opening, 0x08CADD08u, word(game, frame.at(0xA0u)));
    func_08B89054(game, pointer_cast<Object_08B89054>(out), opening);
    release_string(game, opening, frame.at(0xBu));
    // The attributes: name, "=\"", value, "\"".
    const u32 attrs = frame.at(0x4Cu);
    func_08A41554(game, attrs, node);
    for (u32 i = 0u; i < count(attrs); ++i) {
        const u32 attribute = element(attrs, i);
        if (attribute == 0u) (void)gt_core_null_object_check(game);
        call_name(game, attribute, frame.at(0x54u));
        func_08BEEED0(game, frame.at(0x30u), 0x08CADD0Cu, frame.at(0x54u));
        func_08B88F44(game, frame.at(0x34u), frame.at(0x30u));
        func_08BEED1C(game, frame.at(0x34u), 0x08CADD10u, 2u);
        func_08B89054(game, pointer_cast<Object_08B89054>(out), frame.at(0x34u));
        release_string(game, frame.at(0x34u), frame.at(0xAu));
        release_string(game, frame.at(0x30u), frame.at(9u));
        func_08A40FB0(game, frame.at(0x28u), node, frame.at(0x54u));
        const Ptr<Object_08A425E4_value> value = word(game, frame.at(0x28u));
        if (value == 0u) (void)gt_core_null_object_check(game);
        func_08B88F44(game, frame.at(0x2Cu), address_of(value->f44));
        func_08B89054(game, pointer_cast<Object_08B89054>(out), frame.at(0x2Cu));
        release_string(game, frame.at(0x2Cu), frame.at(8u));
        gt_core_holder_destroy(game, frame.at(0x28u));
        func_08BEED1C(game, pointer_cast<Object_08BEED1C>(out), 0x08CADD14u, 1u);
        release_string(game, frame.at(0x54u), frame.at(7u));
    }
    // The value and the children decide whether the tag opens or closes itself.
    const u32 kids = frame.at(0x50u);
    const Ptr<Object_08808608> member = address_of(node->f44);
    func_08A416BC(game, kids, node);
    func_08B88F44(game, frame.at(0x24u), member);
    bool content = word(game, word(game, frame.at(0x24u)) - 0xCu) != 0u;
    if (!content) content = count(kids) != 0u;
    release_string(game, frame.at(0x24u), frame.at(6u));
    if (!content) {
        func_08BEED1C(game, pointer_cast<Object_08BEED1C>(out), 0x08CADD28u, 4u);
    } else {
        func_08BEED1C(game, pointer_cast<Object_08BEED1C>(out), 0x08CADD18u, 1u);
        func_08B88F44(game, frame.at(0x20u), member);
        func_08B89054(game, pointer_cast<Object_08B89054>(out), frame.at(0x20u));
        release_string(game, frame.at(0x20u), frame.at(5u));
        if (count(kids) != 0u) (void)func_08BEED1C(game, pointer_cast<Object_08BEED1C>(out), 0x08CADD1Cu, 1u);
        for (u32 i = 0u; i < count(kids); ++i) {
            const u32 child = element(kids, i);
            if (child == 0u) (void)gt_core_null_object_check(game);
            call_name(game, child, frame.at(0x54u));
            func_08A4101C(game, frame.at(0x18u), node, frame.at(0x54u));
            const Ptr<Object_08A40BF8> found = word(game, frame.at(0x18u));
            if (found == 0u) (void)gt_core_null_object_check(game);
            func_08A42370(game, frame.at(0x1Cu), found, frame.at(0x54u), word(game, frame.at(0xA4u)) + 1u);
            func_08B89054(game, pointer_cast<Object_08B89054>(out), frame.at(0x1Cu));
            release_string(game, frame.at(0x1Cu), frame.at(4u));
            gt_core_holder_destroy(game, frame.at(0x18u));
            release_string(game, frame.at(0x54u), frame.at(3u));
        }
        if (count(kids) != 0u) (void)func_08B89054(game, pointer_cast<Object_08B89054>(out), indent);
        func_08BEEED0(game, frame.at(0x10u), 0x08CADD20u, word(game, frame.at(0xA0u)));
        func_08B88F44(game, frame.at(0x14u), frame.at(0x10u));
        func_08BEED1C(game, frame.at(0x14u), 0x08CADD24u, 2u);
        func_08B89054(game, pointer_cast<Object_08B89054>(out), frame.at(0x14u));
        release_string(game, frame.at(0x14u), frame.at(2u));
        release_string(game, frame.at(0x10u), frame.at(1u));
    }
    gt_core_holder_destroy(game, kids);
    gt_core_holder_destroy(game, attrs);
    release_string(game, indent, frame.at(0u));
}

} // namespace gt::game
