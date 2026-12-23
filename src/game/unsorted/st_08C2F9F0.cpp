// Structured rewrites of functions from 08C2F9F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C2F9F0 {

using namespace gt::game::structured;

namespace {

// Empties the list behind `sentinel`: each node's holder (at +8) is destroyed and the 0xC-byte node freed; the walk of 08C35220.
static void destroy_nodes_445(Runtime &rt, AllegrexContext &ctx, u32 sentinel) {
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, sentinel);
    while (node != sentinel) {
        const u32 next = word(rt, node);
        call(rt, ctx, guest::holder_destroy, {node + 8u});
        call(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        node = next;
    }
}
// Puts the low 16 bits `value` in a 2-byte stack buffer (low byte first when the flag at object + 0x1C is zero, else high
// byte first) and hands it to the object's virtual slot 0x108 as (buffer, 2).
static void write_halfword_445(Runtime &rt, AllegrexContext &ctx, u32 object, s32 value) {
    const u32 flag = word(rt, object + 0x1Cu);
    GuestFrame frame(ctx, 0x20u);
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 byte = flag == 0u ? i : 1u - i;
        put8(rt, frame.at(i), static_cast<u32>(value >> (byte * 8u)));
    }
    call_virtual(rt, ctx, object, 0x108u, {object, frame.at(0u), 2u, flag});
}

} // namespace

// Destroys every node of the list whose sentinel is the argument.
void func_08C2F9F0(Runtime &rt, AllegrexContext &ctx) {
    destroy_nodes_445(rt, ctx, argument(ctx, 0));
}

// Makes a counted string from the characters [begin, end) and returns its character pointer; an empty range gives the shared
// empty text.
void func_08C308D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 length = end - begin;
    GuestFrame frame(ctx, 0x20u);
    u32 text = 0x08D74FDCu;
    if (begin != end) {
        const u32 block = call(rt, ctx, 0x08B8543Cu, {length, 0u});
        text = block + 0xCu;
        if (length == 1u) {
            put8(rt, text, u8_at(rt, begin));
        } else {
            call(rt, ctx, guest::memcpy, {text, begin, length});
        }
        const u32 terminator = u8_at(rt, 0x08CB7430u);
        put(rt, block, length);
        put(rt, block + 8u, 0u);
        put8(rt, text + length, terminator);
    }
    give(ctx, text);
}

// Calls 0x08B88F44(destination, source) for each word in [first, end), skipping the call while destination is null; returns
// the destination after the last word.
void func_08C30DAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    for (u32 source = first; source != end; source += 4u) {
        if (destination != 0u) call(rt, ctx, 0x08B88F44u, {destination, source});
        destination += 4u;
    }
    give(ctx, destination);
}

// Calls 0x08B855E0(element, extra) for each 4-byte element in [begin, end).
void func_08C30ED8(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    for (u32 element = begin; element != end; element += 4u) call(rt, ctx, 0x08B855E0u, {element, extra});
}

// Map lookup by string: `map` has its head node at +4 and the root at +8, nodes hold the key text at +0x10. Returns the node
// whose key equals *key_ref or orders after it (the lower bound) only if the key does not order before it, else the head.
void func_08C316C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = argument(ctx, 0);
    const u32 key_ref = argument(ctx, 1);
    const u32 head = map + 4u;
    GuestFrame frame(ctx, 0x30u);
    u32 found = head;
    u32 node = word(rt, map + 8u);
    if (node != 0u) {
        const u32 key = word(rt, key_ref);
        do {
            const u32 text = word(rt, node + 0x10u);
            const u32 node_length = word(rt, text - 0xCu);
            const u32 key_length = word(rt, key - 0xCu);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            const u32 compared = call(rt, ctx, guest::memcmp, {text, key, shorter});
            const s32 order = signed_of(compared != 0u ? compared : node_length - key_length);
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                found = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    if (found != head) {
        const u32 key = word(rt, key_ref);
        const u32 key_length = word(rt, key - 0xCu);
        const u32 text = word(rt, found + 0x10u);
        const u32 node_length = word(rt, text - 0xCu);
        const u32 shorter = node_length < key_length ? node_length : key_length;
        const u32 compared = call(rt, ctx, guest::memcmp, {key, word(rt, found + 0x10u), shorter});
        const s32 order = signed_of(compared != 0u ? compared : key_length - node_length);
        if (order < 0) found = head;
    }
    give(ctx, found);
}

// Turns `source` into a pair with 0x08C31444 and passes it on to 0x08C318F8 for `object` (the second argument).
void func_08C31920(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u64 pair = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        pair = call_wide(rt, ctx, 0x08C31444u, {source});
    }
    // The second argument register is whatever 0x08C31444 left in it.
    tail_call(ctx, 0x08C318F8u, {object, argument(ctx, 1), static_cast<u32>(pair), static_cast<u32>(pair >> 32)});
}

// Passes `holder` to 0x08C32AD4(target, ...). When the held object's virtual slot 0xEC answers the word at 0x08CDF7C4, an
// empty string is passed instead, the object's slot 0xF4 then gets that string, and the string is destroyed.
void func_08C32FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 object = word(rt, holder);
    if (object == 0u) {
        give(ctx, 0u);
        call(rt, ctx, 0x08C32AD4u, {target, holder});
        return;
    }
    const u32 kind = call_virtual(rt, ctx, object, 0xECu, {object, holder, holder});
    const u32 text_kind = word(rt, 0x08CDF7C4u);
    if (kind != text_kind) {
        call(rt, ctx, 0x08C32AD4u, {target, holder, text_kind});
        return;
    }
    call(rt, ctx, 0x08A76AA0u, {frame.at(0u), holder, text_kind});
    call(rt, ctx, 0x08C32AD4u, {target, frame.at(0u)});
    object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B8u});
    call_virtual(rt, ctx, object, 0xF4u, {object, frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Insertion parent in the tree at `tree` (head at +4, root at +8) for `key` (text at +0, number at +4). Nodes order by the
// number at +0x14, then by the text at +0x10; returns the last node from which the walk went to +8, or the head.
void func_08C3483C(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 parent = tree + 4u;
    u32 node = word(rt, tree + 8u);
    if (node != 0u) {
        const u32 number = word(rt, key + 4u);
        do {
            const u32 node_number = word(rt, node + 0x14u);
            bool before = number < node_number;
            if (!before && !(node_number < number)) {
                const u32 key_text = word(rt, key);
                const u32 key_length = word(rt, key_text - 0xCu);
                const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
                const u32 shorter = node_length < key_length ? node_length : key_length;
                const u32 compared = call(rt, ctx, guest::memcmp, {key_text, word(rt, node + 0x10u), shorter});
                before = signed_of(compared != 0u ? compared : key_length - node_length) < 0;
            }
            if (before) {
                parent = node;
                node = word(rt, node + 8u);
            } else {
                node = word(rt, node + 0xCu);
            }
        } while (node != 0u);
    }
    give(ctx, parent);
}

// Destroys every node of the list whose sentinel is the argument.
void func_08C35220(Runtime &rt, AllegrexContext &ctx) {
    destroy_nodes_445(rt, ctx, argument(ctx, 0));
}

// Writes the signed 16-bit `value` through the object's virtual slot 0x108, in the byte order its flag at +0x1C picks.
void func_08C37B00(Runtime &rt, AllegrexContext &ctx) {
    write_halfword_445(rt, ctx, argument(ctx, 0), static_cast<s16>(argument(ctx, 1)));
}

// Writes the unsigned 16-bit `value` through the object's virtual slot 0x108, in the byte order its flag at +0x1C picks.
void func_08C37C64(Runtime &rt, AllegrexContext &ctx) {
    write_halfword_445(rt, ctx, argument(ctx, 0), static_cast<s32>(argument(ctx, 1) & 0xFFFFu));
}

} // namespace st_08C2F9F0
} // namespace gt::game

GT_DECOMP(0x08C2F9F0u, gt::game::st_08C2F9F0::func_08C2F9F0, gt::ReturnKind::Word);
GT_DECOMP(0x08C308D4u, gt::game::st_08C2F9F0::func_08C308D4, gt::ReturnKind::Word);
GT_DECOMP(0x08C30DACu, gt::game::st_08C2F9F0::func_08C30DAC, gt::ReturnKind::Word);
GT_DECOMP(0x08C30ED8u, gt::game::st_08C2F9F0::func_08C30ED8, gt::ReturnKind::Word);
GT_DECOMP(0x08C316C8u, gt::game::st_08C2F9F0::func_08C316C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C31920u, gt::game::st_08C2F9F0::func_08C31920, gt::ReturnKind::Word);
GT_DECOMP(0x08C32FCCu, gt::game::st_08C2F9F0::func_08C32FCC, gt::ReturnKind::Word);
GT_DECOMP(0x08C3483Cu, gt::game::st_08C2F9F0::func_08C3483C, gt::ReturnKind::Word);
GT_DECOMP(0x08C35220u, gt::game::st_08C2F9F0::func_08C35220, gt::ReturnKind::Word);
GT_DECOMP(0x08C37B00u, gt::game::st_08C2F9F0::func_08C37B00, gt::ReturnKind::Word);
GT_DECOMP(0x08C37C64u, gt::game::st_08C2F9F0::func_08C37C64, gt::ReturnKind::Word);
