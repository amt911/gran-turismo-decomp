// Structured rewrites of functions from 08B8D750 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B8.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Searches the string held at `holder` from `position` for the set [set, set + count) through 0x08B8D5D8; returns the offset found,
// or -1 when the range starts past the end or nothing matched a non-empty set.
GT_FUNCTION(0x08B8D750u, func_08B8D750, Word, (Game &game, Ptr<Object_08B8D750> holder, u32 set, u32 position, u32 count)) {
    Frame frame(game, 0x10u);
    const u32 data = holder->f0;
    const u32 length = word(game, data - 0xCu);
    const u32 end = data + length;
    if (length < position + count) {
        return 0xFFFFFFFFu;
    }
    const u32 found = func_08B8D5D8(game, data + position, end, set, count + set, 0x08B8D5C4u);
    u32 offset = found - data;
    if (found == end && count != 0u) offset = 0xFFFFFFFFu;
    return offset;
}

// Releases a {value, object} slot: the object's first virtual takes the value and both words are cleared, then 0x08B64654 gets the
// slot. A null slot does nothing.
GT_FUNCTION(0x08B8DA64u, func_08B8DA64, Void, (Game &game, Ptr<u32>, Ptr<Object_08B8DA64_1> slot)) {
    {
        Frame frame(game, 0x10u);
        if (slot == 0u) return;
        const u32 object = slot->f4;
        if (object != 0u) {
            call_virtual(game, object, 0u, {object, slot->f0});
            slot->f4 = 0u;
            slot->f0 = 0u;
        }
    }
    func_08B64654(game, slot);
}

// Forwards to the virtual function at +0x30 of the object.
GT_FUNCTION(0x08B8E500u, func_08B8E500, Word, (Game &game, Ptr<Object_08B8E500> object)) {
    const Ptr<Object_08B8E500_vtable> vtable = object->f0;
    low_word_before(game, vtable);
    return call_address(game, vtable->f30, {object}).v0;
}

// Calls the virtual function at +0x18 of the object in the second argument, if any, with the object first.
GT_FUNCTION(0x08B8E65Cu, func_08B8E65C, Void, (Game &game, Ptr<u32>, Ptr<Object_08B8E65C_1> object)) {
    if (object == 0u) return;
    const Ptr<Object_08B8E65C_vtable> vtable = object->f0;
    call_address(game, vtable->f18, {object, object});
}

// Releases the two shared-pointer control blocks of the object, the one at +0xC and then the one at +4.
GT_FUNCTION(0x08B8ED98u, func_08B8ED98, Void, (Game &game, Ptr<Object_08B8ED98> self)) {
    u32 block;
    {
        Frame frame(game, 0x10u);
        release_block(game, self->fC);
        block = self->f4;
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const Ptr<Object_08B8ED98_vtable> vtable = Ptr<Object_08B8ED98_block>(block)->f0;
    call_address(game, vtable->fC, {block});
}

// Fills *out with a shared pointer {object, control block} to a new 0x48-byte object built from a2, a3 and t0; {0, 0} when
// 0x08B8F080 rejects a2. Returns out.
GT_FUNCTION(0x08B8F2B4u, func_08B8F2B4, Word, (Game &game, Ptr<Object_08B8EBC4> out, u32, u32 source, Ptr<Object_0889C2C0_2> second, Ptr<Object_0889C2C0_2> third)) {
    Frame frame(game, 0x30u);
    if (func_08B8F080(game, source) == 0u) {
        out->f0 = 0u;
        out->f4 = 0u;
        return out;
    }
    const Ptr<Object_0889DB2C> object = static_cast<u32>(func_08B62344(game, 0x48u));
    func_0889F1DC(game, object, source, second, third, 0u, 0u);
    put(game, frame.at(8u), object);
    const Ptr<Object_08B8EB80> block = static_cast<u32>(func_08B62344(game, 0x10u));
    block->f4 = 1u;
    block->f0 = 0x08CBF458u;
    block->f8 = 1u;
    block->fC = object;
    put(game, frame.at(0xCu), block);
    func_08B8E380(game, frame.at(0xCu), object, object, 1u);

    // A copy of the pointer, with its own reference, for 0x0889E258.
    const Ptr<Object_0889DD64> held = word(game, frame.at(8u));
    const u32 held_block = word(game, frame.at(0xCu));
    put(game, frame.at(0u), held);
    put(game, frame.at(4u), held_block);
    retain_block(game, held_block);
    func_0889E258(game, held, frame.at(0u));
    release_block(game, word(game, frame.at(4u)));

    const u32 result_block = word(game, frame.at(0xCu));
    const u32 result_object = word(game, frame.at(8u));
    out->f4 = result_block;
    out->f0 = result_object;
    if (result_block != 0u) {
        count_up(game, result_block + 4u);
        release_block(game, word(game, frame.at(0xCu)));
    }
    return out;
}

// Runs 0x08B8FE44 on the two words of the object with a stack buffer, then frees what the first word points to, if anything.
GT_FUNCTION(0x08B8FF64u, func_08B8FF64, Void, (Game &game, Ptr<Object_08B8FF64> self)) {
    Frame frame(game, 0x20u);
    func_08B8FE44(game, self->f0, self->f4, frame.at(0u));
    const Ptr<Object_088E884C_1> block = self->f0;
    if (block != 0u) gt_libc_free(game, block);
}

// Builds the two static type descriptors on first use and passes the object, its type id (virtual +8) and the descriptor to
// 0x08B93430. Returns 0 for a null object.
GT_FUNCTION(0x08B93734u, func_08B93734, Word, (Game &game, u32 self)) {
    u32 type;
    {
        Frame frame(game, 0x20u);
        if (self == 0u) {
            return 0u;
        }
        type = call_virtual(game, self, 8u, {self}).v0;
        if (s8_at(game, 0x08D75068u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75068u)) != 0u) {
            if (s8_at(game, 0x08D750F0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D750F0u)) != 0u) {
                put(game, 0x08D752B0u, 0x08CBF670u);
                put(game, 0x08D752ACu, 0x08D752B4u);
                put(game, 0x08D752A8u, 0u);
                func_08B64494(game, 0x08D750F0u);
            }
            put(game, 0x08D752C4u, 0x08D752A8u);
            func_08B64494(game, 0x08D75068u);
        }
        if (s8_at(game, 0x08D75060u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75060u)) != 0u) {
            put(game, 0x08D752C0u, 0x08CBF670u);
            put(game, 0x08D752BCu, 0x08D752C4u);
            put(game, 0x08D752B8u, 0u);
            func_08B64494(game, 0x08D75060u);
        }
    }
    return func_08B93430(game, self, type, 0x08D752B8u, 0u);
}

// Finds the byte `value` in the string held at `holder` from `position` on (0x08B79998); returns its offset, or -1.
GT_FUNCTION(0x08B93BCCu, func_08B93BCC, Word, (Game &game, Ptr<Object_08B93BCC> holder, u32 value, u32 position)) {
    Frame frame(game, 0x10u);
    const Ptr<u8> data = holder->f0;
    const u32 length = word(game, data - 0xCu);
    u32 offset = 0xFFFFFFFFu;
    if (position < length) {
        const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
        const u32 found = func_08B79998(game, address_of(data[position]), byte, length - position);
        if (found != 0u) offset = found - data;
    }
    return offset;
}

// Inserts a new 0x18-byte tree node with the key {word, byte} under `parent`, rebalances (0x08B5F2B8) and counts it; returns the
// node. It goes to the left when forced, when the parent is the header, or when its key is smaller (signed).
GT_FUNCTION(0x08B93F38u, func_08B93F38, Word, (Game &game, Ptr<Object_08B93F38> self, u32 force_left, Ptr<Object_08B93F38_2> parent, Ptr<Object_08B93F38_3> key)) {
    Frame frame(game, 0x20u);
    const u32 header = self + 4u;
    const bool left = force_left != 0u || parent == header || signed_of(key->f0) < parent->f10;
    const Ptr<Object_08B93F38_result> node = static_cast<u32>(gt_libc_malloc(game, 0x18u));
    const Ptr<Object_08B93F38_entry> entry = address_of(node->f10);
    if (entry != 0u) {
        const u32 tag = key->f4;
        const u32 value = key->f0;
        put(game, node + 0x10u, value);
        entry->f4 = tag;
    }
    func_08B5F2B8(game, left ? 1u : 0u, pointer_cast<Object_08B5F2B8_1>(node), pointer_cast<Object_08B5F2B8_1>(parent), header);
    self->f14 += 1u;
    return node;
}

} // namespace gt::game
