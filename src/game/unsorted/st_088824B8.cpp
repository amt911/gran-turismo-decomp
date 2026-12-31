// Structured rewrites of functions from 088824B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// clear_count_and_set_float(self, value): calls 0x0888244C(word(self + 0xC), word(self + 8)), then stores the float value
// at +0x16F8 of the object word(self + 0xC).
GT_FUNCTION(0x088824B8u, clear_count_and_set_float, Void, (Game &game, Ptr<Object_0887E1B0> self, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_10, 0x10u);
    local_10 = bits_of(value);
    clear_count_when_ready(game, pointer_cast<Object_0888244C>(self->f0.target), self->f0.source);
    const Ptr<Object_0888244C> object = pointer_cast<Object_0888244C>(self->f0.target);
    object->f16F8 = float_of(local_10);
}

// func_08884FE4(self): stores 1.0f at self+0x170 and returns it in f0.
GT_FUNCTION(0x08884FE4u, func_08884FE4, Void, (Game &game, Ptr<Object_088737EC> self)) {
    put_float(game, self + 0x170u, 1.0f);
}

// get_nested_byte_word_pair(self): returns the pair {u8 at (word(word(self+0xC)+0x40)->+0x30)+0x13, word at that +0x14}, or {0, 0} when either word is null.
GT_FUNCTION(0x088854A8u, get_nested_byte_word_pair, DoubleWord, (Game &game, Ptr<Object_088854A8> self)) {
    u32 low = 0u;
    u32 high = 0u;
    const Ptr<Object_088854A8_holder> holder = self->fC->f40;
    if (holder != 0u) {
        const Ptr<Object_088854A8_object> object = holder->f30;
        high = object->high;
        low = object->low;
    }
    return pair(low, high);
}

// func_08886E88(): returns the constant 60.0f in f0.
GT_FUNCTION(0x08886E88u, func_08886E88, Float, (Game &)) {
    return 60.0f;
}

// func_08886FCC(self): returns 4 when the byte at self+0xC is zero, else 1.
GT_FUNCTION(0x08886FCCu, func_08886FCC, Word, (Game &game, Ptr<Object_08886E88> self)) {
    const u32 flag = self->fC;
    return flag == 0u ? 4u : 1u;
}

// append_list_node(holder, node): appends node to the list at word(holder) (tail at +4, head at +0, count at +8),
// clears node+4, returns node+4 (0 when node is null) and the new count in v1.
GT_FUNCTION(0x08889D4Cu, append_list_node, Word, (Game &game, Ptr<Object_08889BB4> self, Ptr<Object_08889D4C_1> node)) {
    const Ptr<Object_08BBB988> list = pointer_cast<Object_08BBB988>(self->f0);
    const Ptr<Object_08889D4C_1> tail = word(game, list + 4u);
    if (tail != 0u) {
        put(game, list + 4u, node);
        tail->next = node;
    } else {
        put(game, list + 4u, node);
        list->head = node;
    }
    const Ptr<u32> link = node == 0u ? 0u : node + 4u;
    *link = 0u;
    list->first_list.f4 += 1u;
    return link;
}

// Tail-calls 0x0888A0F4(node + 8, first, node, second) with the node that `self` points to first.
GT_FUNCTION(0x0888A23Cu, func_0888A23C, Word, (Game &game, Ptr<Object_0888A23C> self, u32 first, u32, u32 second)) {
    const Ptr<Object_08867D0C_1> node = self->node;
    return dispatch_object_to_handler(game, address_of(node->f8), first, node, second);
}

// Class_08CC1B78_post_message_twenty_seven(self): builds a 0x18-byte record in the frame (0x1B, 0, 0, 0, byte 0) and calls 0x088936A4(word(self+0x18), record).
GT_FUNCTION(0x0888B29Cu, Class_08CC1B78_post_message_twenty_seven, Word, (Game &game, Ptr<Object_0888B1F8> self)) {
    GT_FRAME(0xB0u);
    put(game, frame.at(0u), 0x1Bu);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    put8(game, frame.at(0x14u), 0u);
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
}

} // namespace gt::game
