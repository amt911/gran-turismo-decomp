// Structured rewrites of functions from 089264E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Runs 0x08926488 on the object (argument 1 passed on, third argument 1) and then clears its field +0x2C.
GT_FUNCTION(0x089264E8u, func_089264E8, Word, (Game &game, Ptr<Object_089264E8> object, Ptr<Object_08926488_1> a1)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = func_08926488(game, pointer_cast<Object_08926488>(object), a1, 1u);
    object->f2C = 0u;
    return result;
}

// Makes entry `index` of the table at +0x1F70 current while the flag byte +0x1FCF is clear: the old one is kept at +0x1FB4, the
// objects of 0x08927120 get their +0x14 method and, for index 0, their +0x18 method run. Returns 1 when it did so.
GT_FUNCTION(0x08927148u, func_08927148, Word, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08927148_1> index)) {
    Frame frame(game, 0x10u);
    if (self->f1FCF != 0u) {
        return self + index * 4u;
    }
    const Ptr<Object_0891FC34_3> previous = self->f1FA4;
    const Ptr<Object_0891FC34_3> next = self->f1F70[index];
    self->f1FB4 = previous;
    self->f1FA4 = next;
    const u32 object = func_08927120(game, self);
    call_virtual(game, object, 0x14u, {object});
    self->f1FAC = 0u;
    self->f1FA8 = index;
    if (index == 0u) {
        const u32 second = func_08927120(game, self);
        call_virtual(game, second, 0x18u, {second, 0u});
    }
    self->f1FB8 = index;
    self->f1FC8 = 0u;
    self->f1FC5 = 1u;
    return 1u;
}

// Runs the +0x10 method of the 13 objects in the table at +0x1F70, then makes the first one current and sets +0x1FB0 to -1.
GT_FUNCTION(0x08927278u, func_08927278, Void, (Game &game, Ptr<Object_08927278> self)) {
    Frame frame(game, 0x20u);
    for (u32 index = 0u; index != 13u; ++index) {
        const u32 object = self->f1F70[index];
        call_virtual(game, object, 0x10u, {object});
    }
    const u32 first = self->f1F70[0u];
    self->f1FB0 = 0xFFFFFFFFu;
    self->f1FA4 = first;
}

// Forwards `value` to the +0x20 method of the object 0x08927120 answers for `self`.
GT_FUNCTION(0x08927758u, func_08927758, Word, (Game &game, Ptr<Object_0891FC34_3> self, u32 value)) {
    Ptr<Object_08927758_object> object = 0u;
    u32 method = 0u;
    {
        Frame frame(game, 0x10u);
        object = func_08927120(game, self);
        method = object->f0->f20;
    }
    return call_address(game, method, {object, value}).v0;
}

// Revalidates the selection at +0x1FB0 (argument 1 is what it indexes into) unless 0x089273B4 answers nonzero: an accepted, changed
// value goes to 0x08927440; otherwise it is clamped to the count and, outside modes 4, 12, 10 and states 2, 8, 9, entry 4 is chosen.
GT_FUNCTION(0x089277E8u, func_089277E8, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08865F04_2> source)) {
    u32 next_function = 0x08927148u;
    u32 next_argument = 4u;
    {
        Frame frame(game, 0x10u);
        const s32 index = signed_of(self->f1FB0);
        if (func_089273B4(game, self) != 0u) return;
        if (index >= 0 && func_088E1ADC(game, source, static_cast<u32>(index)) == 0u) {
            const u32 current = self->f1FB0;
            if (static_cast<u32>(index) == current) return;
            next_function = 0x08927440u;
            next_argument = current;
        } else {
            if (index >= signed_of(func_088DA168(game, source))) {
                const u32 count = func_088DA168(game, source);
                self->f1FB0 = count - 1u;
            }
            const Ptr<Object_08927148_1> mode = self->f1FB8;
            if (mode == 4u) {
                return;
            }
            if (mode == 0xCu || mode == 0xAu) {
                return;
            }
            if (func_089277BC(game, self) == 2u) return;
            if (func_089277BC(game, self) == 8u) return;
            if (func_089277BC(game, self) == 9u) return;
        }
    }
    call_address(game, next_function, {self, next_argument});
}

// When 0x089277BC answers 5 for the object, goes on to 0x08920018; otherwise to the +0x30 method of the object from 0x089277B4.
GT_FUNCTION(0x08927904u, func_08927904, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    u32 next_function = 0x08920018u;
    Ptr<Object_0891FC34_3> receiver = self;
    {
        Frame frame(game, 0x10u);
        if (func_089277BC(game, self) != 5u) {
            receiver = func_089277B4(game, self);
            next_function = receiver->f0->f30;
            low_word_before(game, next_function);
        }
    }
    return call_pointer(game, next_function, {receiver}).v0;
}

// Forwards `value` to 0x08926AB8 on the object 0x089277B4 answers for `self`.
GT_FUNCTION(0x089279B4u, func_089279B4, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08926AB8_1> value)) {
    Ptr<Object_08926AB8> object = 0u;
    {
        Frame frame(game, 0x10u);
        object = func_089277B4(game, self);
    }
    func_08926AB8(game, object, value);
}

// If the screen's +0x2C query allows, walks `list` and toggles byte +0x1FCE when an entry qualifies (or the start type is 7 and
// 0x089273B4 agrees). Then, when the +0xC query for 0x80 answers, advances the 0..2 counter at +0x1FC0 and returns it.
GT_FUNCTION(0x08927F9Cu, func_08927F9C, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08865F04_2> list)) {
    Frame frame(game, 0x20u);
    const u32 screen = func_089273D8(game, self);
    if (call_virtual(game, screen, 0x2Cu, {screen, 2u}).v0 != 0u) {
        bool found = false;
        u32 index = 0u;
        u32 count = func_088D9F80(game, list);
        while (signed_of(index) < signed_of(count)) {
            const u32 entry = index++;
            if (func_088DD0E4(game, list, entry) != 0u) {
                if (func_088E1B90(game, list, entry) != 0u) found = true;
                count = func_088D9F80(game, list);
            } else {
                count = func_088D9F80(game, list);
            }
        }
        const bool start_agrees =
            RaceParameter_start_type(game, list + 4u) == 7u && func_089273B4(game, self) != 0u;
        if (start_agrees || found) self->f1FCE = self->f1FCE ^ 1u;
    }
    const u32 object = func_089273D8(game, self);
    if (call_virtual(game, object, 0xCu, {object, 0x80u}).v0 == 0u) return;
    const u32 counter = self->f1FC0 + 1u;
    self->f1FC0 = counter;
    if (signed_of(counter) >= 3) self->f1FC0 = 0u;
}

// Sets the mode (+0x1FB8) to argument 1 and applies it. Modes 0 and 3 depend on 0x089273B4; other modes go to 0x08927148,
// except mode 5 with a zero answer, which selects entry 3 and records mode 3.
GT_FUNCTION(0x089281E4u, func_089281E4, Word, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08927148_1> mode)) {
    u32 result = 0u;
    u32 next_function = 0x08927148u;
    Ptr<Object_08927148_1> next_argument = mode;
    {
        Frame frame(game, 0x10u);
        self->f1FB8 = mode;
        if (mode == 0u || mode == 3u) {
            if (func_089273B4(game, self) != 0u) {
                const Ptr<Object_08927148_1> pair = address_of(self->f2184[0u]);
                func_089274C8(game, self, pair);
                next_function = 0x08927BE4u;
                next_argument = pair;
            } else if (mode != 0u) {
                next_argument = 3u;
            } else {
                next_function = 0x089274C8u;
                next_argument = address_of(self->f2184[1u]);
            }
        } else {
            const u32 answer = func_089273B4(game, self);
            if (answer == 0u && mode == 5u) {
                result = func_08927148(game, self, 3u);
                self->f1FB8 = 3u;
                return result;
            }
        }
    }
    if (next_function == 0x08927BE4u) {
        return call_address(game, next_function, {self, next_argument, 1u, 0u}).v0;
    } else {
        return call_address(game, next_function, {self, next_argument}).v0;
    }
}

// Returns the value at +4 of the entry when the name at +0 equals argument 1, else 0.
GT_FUNCTION(0x08929D98u, func_08929D98, Word, (Game &game, Ptr<Object_08929D98> entry, Ptr<u8> a1)) {
    Frame frame(game, 0x10u);
    u32 value = 0u;
    if (gt_libc_strcmp(game, entry->f0, a1) == 0u) value = entry->f4;
    return value;
}

// Static set-up / tear-down of the globals at 0x08CF2900..0x08CF2910: argument 1 must be 0xFFFF; argument 0 is 1 to construct,
// 0 to destroy (which also frees the block held at 0x08CF2900).
GT_FUNCTION(0x08929F14u, func_08929F14, Void, (Game &game, u32 mode, u32 priority)) {
    Frame frame(game, 0x20u);
    if (mode != 1u && mode != 0u) {
        return;
    }
    if (priority != 0xFFFFu) return;
    if (mode == 1u) {
        func_08929C64(game, 0x08CF2910u);
        func_08929D88(game, 0x08CF290Cu);
        func_0892A7D0(game, 0x08CF2900u);
    } else {
        func_08BDD878(game, word(game, 0x08CF2900u), word(game, 0x08CF2904u));
        const u32 block = word(game, 0x08CF2900u);
        if (block != 0u) gt_libc_free(game, block);
        func_08929DF0(game, 0x08CF290Cu);
        func_08929CB0(game, 0x08CF2910u);
    }
}

// Looks the name (argument 0, or the default at 0x08CA1AB4) up in the list at 0x08D76A14 (next +0, entry +4). Without a match, a
// list of exactly one node answers its entry's value; otherwise 0.
GT_FUNCTION(0x08929FD8u, func_08929FD8, Word, (Game &game, Ptr<u8> name)) {
    Frame frame(game, 0x20u);
    if (name == 0u) name = 0x08CA1AB4u;
    Ptr<Object_08929FD8_first> first = 0u;
    u32 visited = 0u;
    for (Ptr<Object_08929FD8_first> node = word(game, 0x08D76A14u); node != 0u; node = node->f0) {
        ++visited;
        const u32 value = func_08929D98(game, node->f4, name);
        if (visited == 1u) first = node;
        if (value != 0u) {
            return value;
        }
    }
    return visited == 1u ? u32(first->f4->f4) : 0u;
}

} // namespace gt::game
