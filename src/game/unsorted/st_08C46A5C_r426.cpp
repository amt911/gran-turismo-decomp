// Structured rewrites of functions from 08C46A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B5.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Erases the 4-byte element at found from the list whose end pointer is at value + 4: memmoves [found + 4, end) down over found when
// needed, shrinks the end by 4 and returns found.
GT_FUNCTION(0x08C47150u, erase_word_at, Void, (Game &game, Ptr<Object_089AFA10_2> value, Ptr<Object_08C47150_1> found)) {
    const Ptr<Object_089AFA10_2> list = value;
    const Ptr<Object_08C47150_1> element = found;
    GT_FRAME(0x10u);
    const Ptr<u8> next = address_of(element->f4);
    const Ptr<Object_08C46F94_1> end = list->end;
    if (end != next) gt_libc_memmove(game, address_of(element->f0), next, end - next);
    list->end = list->end - 4u;
}

// Same list erase step as 08C47150: moves [answer + 4, end) over answer when the end pointer at member + 4 differs, shrinks the end
// by 4 and returns answer.
GT_FUNCTION(0x08C471ACu, erase_word_and_return_position, Word, (Game &game, Ptr<Object_08C471AC> member, Ptr<Object_08C471AC_1> answer)) {
    const Ptr<Object_08C471AC> list = member;
    const Ptr<Object_08C471AC_1> element = answer;
    GT_FRAME(0x10u);
    const Ptr<u8> next = address_of(element->f4);
    const u32 end = list->end;
    if (end != next) gt_libc_memmove(game, address_of(element->f0), next, end - next);
    list->end -= 4u;
    return element;
}

// Finds the string `*key_ref` in the tree of the map (header at map+4, root at map+8; node string at +0x10, children at +8 and
// +0xC). Returns the node with that string or the last one not below it; the header when the key is below it or there is none.
GT_FUNCTION(0x08C4E950u, find_node_by_string_2, Word, (Game &game, Ptr<Object_08C4E950> value, Ptr<Object_08C4E950_1> key_pointer)) {
    const Ptr<Object_08C4E950> map = value;
    const Ptr<Object_08C4E950_1> key_ref = key_pointer;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08B5F174> header = address_of(map->header);
    Ptr<Object_08B5F174> found = header;
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(map->header.parent.root);
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = key_ref->key;
        do {
            const u32 node_length = word(game, node->entry.f0 - 0xCu);
            const u32 key_length = word(game, key - 0xCu);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            local_4 = node_length;
            local_0 = key_length;
            s32 order = signed_of(node_length - key_length);
            const u32 compared = gt_libc_memcmp(game, node->entry.f0, key, shorter);
            if (compared != 0u) order = signed_of(compared);
            if (order < 0) {
                node = node->rightmost.f0;
            } else {
                found = node;
                node = node->leftmost.leftmost;
            }
        } while (node != 0u);
    }
    Ptr<Object_08B5F174> result = header;
    if (found != header) {
        const Ptr<Object_08838DA8_1> key = key_ref->key;
        const u32 key_length = word(game, key - 0xCu);
        const u32 node_length = word(game, found->entry.f0 - 0xCu);
        const u32 shorter = node_length < key_length ? node_length : key_length;
        local_0 = key_length;
        local_4 = node_length;
        s32 order = signed_of(key_length - node_length);
        const u32 compared = gt_libc_memcmp(game, key, found->entry.f0, shorter);
        if (compared != 0u) order = signed_of(compared);
        if (order >= 0) result = found;
    }
    return result;
}

} // namespace gt::game
