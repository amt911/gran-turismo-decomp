// Structured rewrites of functions from 08A3C544 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A3C544 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the reference-counted text at `text` (its header is 0xC bytes before it); the shared empty string is
// never counted. v0 is the empty string's header address when nothing was called.
static void release_text_r65(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    give(ctx, kEmptyString);
    if (header == kEmptyString) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Map assignment under the lock at self + 0x4C: stores `value` in the node of the string `key` in the tree at self + 0xC,
// inserting a node when the key is not there.
void func_08A9CB38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, guest::heap_lock, {self + 0x4Cu});
    const u32 node = call(rt, ctx, 0x08C2FB58u, {self + 0xCu, key});
    if (self + 0x10u != node) {  // the lower bound is not the end node
        const u32 text = word(rt, key);
        const u32 length = word(rt, text - 0xCu);
        const u32 node_text = word(rt, node + 0x10u);
        const u32 node_length = word(rt, node_text - 0xCu);
        const u32 shorter = node_length < length ? node_length : length;
        s32 order = signed_of(call(rt, ctx, guest::memcmp, {text, node_text, shorter}));
        if (order == 0) order = signed_of(length - node_length);
        if (order >= 0) {
            put(rt, node + 0x14u, value);
            call(rt, ctx, guest::heap_unlock, {self + 0x4Cu});
            return;
        }
    }
    const u32 holder = frame.at(0xCu);
    call(rt, ctx, 0x08B88F44u, {holder, key});
    put(rt, frame.at(0x10u), 0u);
    const u32 fresh = call(rt, ctx, 0x08C2FED8u, {self + 0xCu, node, holder});
    const u32 data = word(rt, holder);
    release_text_r65(rt, ctx, data, frame.at(0u));
    put(rt, fresh + 0x14u, value);
    call(rt, ctx, guest::heap_unlock, {self + 0x4Cu});
}

// Initialises the object self (a0): takes the global lock at 0x08D69170, reads the record through 0x08ACB910(self, frame),
// and on success sets frame+0x30 = 1 and calls 0x08ACBC78(self, frame). Returns 1, or 0 when the record is not ready.
void func_08ACBFF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    if (call(rt, ctx, 0x08B319A4u, {0x08D69170u}) != 0u) {
        call(rt, ctx, 0x08ACB910u, {self, frame.at(0u)});
        if (given(ctx) != 0u) {
            put(rt, frame.at(0x30u), 1u);
            call(rt, ctx, 0x08ACBC78u, {self, frame.at(0u)});
            give(ctx, 1u);
            return;
        }
        give(ctx, 0u);
        return;
    }
    if (call(rt, ctx, 0x08B327ACu, {0x08D69170u, 1u}) == 0u) give(ctx, 0u);
}

// While the word at the list node's +0x4 has its +0x8 negative, calls 0x08AE6DCC on it and reloads the node.
void func_08AE6E4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (;;) {
        const u32 node = word(rt, self + 0x4u);
        if (static_cast<s32>(word(rt, node + 0x8u)) < 0) give(ctx, 0u);
        else if (node == 0u) give(ctx, 0u);
        else {
            call(rt, ctx, 0x08AE6DCCu, {node});
            continue;
        }
        break;
    }
}

// (container, out, key, group, t0, t1, position, kind; on the stack two words and two more vectors): gets or creates the group's
// entry in *out, then finds or builds the element for the key in it and writes its three vectors. Returns the element or 0.
void func_08B01D1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 group = argument(ctx, 3);
    const u32 first_word = argument(ctx, 4);
    const u32 second_word = argument(ctx, 5);
    const u32 position = argument(ctx, 6);
    const u32 kind = argument(ctx, 7);
    GuestFrame frame(ctx, 0x40u);
    u32 entry = word(rt, out);
    const u32 first_vector = frame.at(0x48u);
    put(rt, frame.at(0u), key);
    const u32 second_vector = frame.at(0x4Cu);
    if (entry == 0u) {
        entry = call(rt, ctx, 0x08B01804u, {container, group, kind});
        put(rt, out, entry);
        if (entry != 0u) {
            if ((u16_at(rt, entry) & 1u) == 0u) {
                call(rt, ctx, 0x08B01154u, {entry, container});
                entry = word(rt, out);
            }
        } else {
            entry = call(rt, ctx, 0x08B01934u, {container, group, kind});
            put(rt, out, entry);
            if (entry == 0u) {
                give(ctx, 0u);
                return;
            }
            const u32 base = word(rt, container) + group * 240u;
            put16(rt, entry + 6u, u16_at(rt, base + 0xECu));
            const s32 entry_index = signed_of(word(rt, out) - word(rt, container + 0x44u)) >> 3;
            put16(rt, base + 0xECu, static_cast<u32>(entry_index));
            entry = word(rt, out);
        }
    }
    u32 element = call(rt, ctx, 0x08B011F0u,
                       {entry, container, word(rt, frame.at(0u)), first_word, second_word, word(rt, frame.at(0x40u)),
                        word(rt, frame.at(0x44u))});
    if (element == 0u) {
        element = call(rt, ctx, 0x08B01B2Cu,
                       {container, word(rt, frame.at(0u)), first_word, second_word, word(rt, frame.at(0x40u)),
                        word(rt, frame.at(0x44u))});
        if (element == 0u) {
            give(ctx, 0u);
            return;
        }
        // The new element goes at the head of the entry's chain.
        const u32 head_entry = word(rt, out);
        put16(rt, element + 0x52u, u16_at(rt, head_entry + 4u));
        const u32 pool = word(rt, container + 0x60u);
        const u32 offset = static_cast<u32>(signed_of(element - pool) >> 2);
        put16(rt, head_entry + 4u, static_cast<u32>(signed_of(offset) / 21));
    }
    put8(rt, element + 0x51u, 1u);
    for (u32 i = 0u; i < 3u; ++i) put(rt, element + i * 4u, word(rt, position + i * 4u));
    for (u32 i = 0u; i < 3u; ++i) put(rt, element + 0xCu + i * 4u, word(rt, first_vector + i * 4u));
    for (u32 i = 0u; i < 3u; ++i) put(rt, element + 0x18u + i * 4u, word(rt, second_vector + i * 4u));
    give(ctx, element);
}

// Forwards to 0x08B01D1C with eight register and four stack arguments; when group (a3) >= other group (t3) the two ends are
// passed swapped, with the side flipped (unless it is 2) and a vector built from the fourth stack word.
void func_08B01F0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 side = argument(ctx, 2);
    const u32 group = argument(ctx, 3);
    const u32 first_word = argument(ctx, 4);
    const u32 second_word = argument(ctx, 5);
    const u32 position = argument(ctx, 6);
    const u32 other_group = argument(ctx, 7);
    GuestFrame frame(ctx, 0x50u);
    const u32 other_first_word = word(rt, frame.at(0x50u));
    const u32 other_second_word = word(rt, frame.at(0x54u));
    const u32 other_position = word(rt, frame.at(0x58u));
    const u32 source = word(rt, frame.at(0x5Cu));
    if (signed_of(group) < signed_of(other_group)) {
        put(rt, frame.at(0u), other_first_word);
        put(rt, frame.at(4u), other_second_word);
        put(rt, frame.at(8u), other_position);
        put(rt, frame.at(0xCu), source);
        call(rt, ctx, 0x08B01D1Cu,
             {container, out, side, group, first_word, second_word, position, other_group});
    } else {
        const u32 converted = call(rt, ctx, 0x08C46D64u, {source});
        put(rt, frame.at(0x10u), converted);
        call(rt, ctx, 0x08BAE364u, {frame.at(0x14u), converted});
        const u32 swapped_side = side != 2u ? side ^ 1u : side;
        put(rt, frame.at(0u), first_word);
        put(rt, frame.at(4u), second_word);
        put(rt, frame.at(8u), position);
        put(rt, frame.at(0xCu), frame.at(0x14u));
        call(rt, ctx, 0x08B01D1Cu,
             {container, out, swapped_side, other_group, other_first_word, other_second_word, other_position, group});
    }
}

} // namespace st_08A3C544
} // namespace gt::game

GT_DECOMP(0x08A9CB38u, gt::game::st_08A3C544::func_08A9CB38, gt::ReturnKind::Word);
GT_DECOMP(0x08ACBFF0u, gt::game::st_08A3C544::func_08ACBFF0, gt::ReturnKind::Word);
GT_DECOMP(0x08AE6E4Cu, gt::game::st_08A3C544::func_08AE6E4C, gt::ReturnKind::Word);
GT_DECOMP(0x08B01D1Cu, gt::game::st_08A3C544::func_08B01D1C, gt::ReturnKind::Word);
GT_DECOMP(0x08B01F0Cu, gt::game::st_08A3C544::func_08B01F0C, gt::ReturnKind::Word);
