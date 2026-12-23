// Structured rewrites of functions from 089264E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089264E8 {

using namespace gt::game::structured;

// Runs 0x08926488 on the object (argument 1 passed on, third argument 1) and then clears its field +0x2C.
void func_089264E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08926488u, {object, argument(ctx, 1), 1u});
    put(rt, object + 0x2Cu, 0u);
}

// Makes entry `index` of the table at +0x1F70 current while the flag byte +0x1FCF is clear: the old one is kept at +0x1FB4, the
// objects of 0x08927120 get their +0x14 method and, for index 0, their +0x18 method run. Returns 1 when it did so.
void func_08927148(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (u8_at(rt, self + 0x1FCFu) != 0u) {
        give(ctx, self + index * 4u);
        return;
    }
    const u32 previous = word(rt, self + 0x1FA4u);
    const u32 next = word(rt, self + index * 4u + 0x1F70u);
    put(rt, self + 0x1FB4u, previous);
    put(rt, self + 0x1FA4u, next);
    give(ctx, next);
    const u32 object = call(rt, ctx, 0x08927120u, {self, index});
    call_virtual(rt, ctx, object, 0x14u, {object});
    put(rt, self + 0x1FACu, 0u);
    put(rt, self + 0x1FA8u, index);
    if (index == 0u) {
        const u32 second = call(rt, ctx, 0x08927120u, {self});
        call_virtual(rt, ctx, second, 0x18u, {second, 0u});
    }
    put(rt, self + 0x1FB8u, index);
    put(rt, self + 0x1FC8u, 0u);
    put8(rt, self + 0x1FC5u, 1u);
    give(ctx, 1u);
}

// Runs the +0x10 method of the 13 objects in the table at +0x1F70, then makes the first one current and sets +0x1FB0 to -1.
void func_08927278(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    for (u32 index = 0u; index != 13u; ++index) {
        const u32 object = word(rt, self + 0x1F70u + index * 4u);
        call_virtual(rt, ctx, object, 0x10u, {object});
    }
    const u32 first = word(rt, self + 0x1F70u);
    put(rt, self + 0x1FB0u, 0xFFFFFFFFu);
    put(rt, self + 0x1FA4u, first);
    give(ctx, 0xFFFFFFFFu);
}

// Forwards `value` to the +0x20 method of the object 0x08927120 answers for `self`.
void func_08927758(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 object = 0u;
    u32 method = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08927120u, {self, value});
        method = word(rt, word(rt, object) + 0x20u);
    }
    tail_call(ctx, method, {object, value});
}

// Revalidates the selection at +0x1FB0 (argument 1 is what it indexes into) unless 0x089273B4 answers nonzero: an accepted, changed
// value goes to 0x08927440; otherwise it is clamped to the count and, outside modes 4, 12, 10 and states 2, 8, 9, entry 4 is chosen.
void func_089277E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    u32 next_function = 0x08927148u;
    u32 next_argument = 4u;
    {
        GuestFrame frame(ctx, 0x10u);
        const s32 index = s32_at(rt, self + 0x1FB0u);
        if (call(rt, ctx, 0x089273B4u, {self, source}) != 0u) return;
        if (index >= 0 && call(rt, ctx, 0x088E1ADCu, {source, static_cast<u32>(index)}) == 0u) {
            const u32 current = word(rt, self + 0x1FB0u);
            if (static_cast<u32>(index) == current) return;
            next_function = 0x08927440u;
            next_argument = current;
        } else {
            if (index >= signed_of(call(rt, ctx, 0x088DA168u, {source}))) {
                const u32 count = call(rt, ctx, 0x088DA168u, {source});
                put(rt, self + 0x1FB0u, count - 1u);
            }
            const u32 mode = word(rt, self + 0x1FB8u);
            if (mode == 4u) {
                give(ctx, 0xCu);
                return;
            }
            if (mode == 0xCu || mode == 0xAu) {
                give(ctx, 0xAu);
                return;
            }
            give(ctx, 0xAu);
            if (call(rt, ctx, 0x089277BCu, {self}) == 2u) return;
            if (call(rt, ctx, 0x089277BCu, {self}) == 8u) return;
            if (call(rt, ctx, 0x089277BCu, {self}) == 9u) return;
        }
    }
    tail_call(ctx, next_function, {self, next_argument});
}

// When 0x089277BC answers 5 for the object, goes on to 0x08920018; otherwise to the +0x30 method of the object from 0x089277B4.
void func_08927904(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 next_function = 0x08920018u;
    u32 receiver = self;
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x089277BCu, {self}) != 5u) {
            receiver = call(rt, ctx, 0x089277B4u, {self});
            next_function = word(rt, word(rt, receiver) + 0x30u);
            give(ctx, next_function);
        }
    }
    tail_call(ctx, next_function, {receiver});
}

// Forwards `value` to 0x08926AB8 on the object 0x089277B4 answers for `self`.
void func_089279B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x089277B4u, {self, value});
    }
    tail_call(ctx, 0x08926AB8u, {object, value});
}

// If the screen's +0x2C query allows, walks `list` and toggles byte +0x1FCE when an entry qualifies (or the start type is 7 and
// 0x089273B4 agrees). Then, when the +0xC query for 0x80 answers, advances the 0..2 counter at +0x1FC0 and returns it.
void func_08927F9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 screen = call(rt, ctx, 0x089273D8u, {self, list});
    if (call_virtual(rt, ctx, screen, 0x2Cu, {screen, 2u}) != 0u) {
        bool found = false;
        u32 index = 0u;
        u32 count = call(rt, ctx, 0x088D9F80u, {list});
        while (signed_of(index) < signed_of(count)) {
            const u32 entry = index++;
            if (call(rt, ctx, 0x088DD0E4u, {list, entry}) != 0u) {
                if (call(rt, ctx, 0x088E1B90u, {list, entry}) != 0u) found = true;
                count = call(rt, ctx, 0x088D9F80u, {list});
            } else {
                count = call(rt, ctx, 0x088D9F80u, {list, entry});
            }
        }
        const bool start_agrees =
            call(rt, ctx, guest::start_type, {list + 4u, index}) == 7u && call(rt, ctx, 0x089273B4u, {self}) != 0u;
        if (start_agrees || found) put8(rt, self + 0x1FCEu, u8_at(rt, self + 0x1FCEu) ^ 1u);
    }
    const u32 object = call(rt, ctx, 0x089273D8u, {self});
    if (call_virtual(rt, ctx, object, 0xCu, {object, 0x80u}) == 0u) return;
    const u32 counter = word(rt, self + 0x1FC0u) + 1u;
    put(rt, self + 0x1FC0u, counter);
    if (signed_of(counter) >= 3) put(rt, self + 0x1FC0u, 0u);
    give(ctx, counter);
}

// Sets the mode (+0x1FB8) to argument 1 and applies it. Modes 0 and 3 depend on 0x089273B4; other modes go to 0x08927148,
// except mode 5 with a zero answer, which selects entry 3 and records mode 3.
void func_089281E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    u32 next_function = 0x08927148u;
    u32 next_argument = mode;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x1FB8u, mode);
        if (mode == 0u || mode == 3u) {
            if (call(rt, ctx, 0x089273B4u, {self, mode}) != 0u) {
                const u32 pair = self + 0x2184u;
                call(rt, ctx, 0x089274C8u, {self, pair});
                next_function = 0x08927BE4u;
                next_argument = pair;
            } else if (mode != 0u) {
                next_argument = 3u;
            } else {
                next_function = 0x089274C8u;
                next_argument = self + 0x2194u;
            }
        } else {
            const u32 answer = call(rt, ctx, 0x089273B4u, {self, mode});
            give(ctx, 5u);
            if (answer == 0u && mode == 5u) {
                call(rt, ctx, 0x08927148u, {self, 3u});
                put(rt, self + 0x1FB8u, 3u);
                return;
            }
        }
    }
    if (next_function == 0x08927BE4u) {
        tail_call(ctx, next_function, {self, next_argument, 1u, 0u});
    } else {
        tail_call(ctx, next_function, {self, next_argument});
    }
}

// Returns the value at +4 of the entry when the name at +0 equals argument 1, else 0.
void func_08929D98(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 value = 0u;
    if (call(rt, ctx, guest::strcmp, {word(rt, entry), argument(ctx, 1)}) == 0u) value = word(rt, entry + 4u);
    give(ctx, value);
}

// Static set-up / tear-down of the globals at 0x08CF2900..0x08CF2910: argument 1 must be 0xFFFF; argument 0 is 1 to construct,
// 0 to destroy (which also frees the block held at 0x08CF2900).
void func_08929F14(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (mode != 1u && mode != 0u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    if (mode == 1u) {
        call(rt, ctx, 0x08929C64u, {0x08CF2910u});
        call(rt, ctx, 0x08929D88u, {0x08CF290Cu});
        call(rt, ctx, 0x0892A7D0u, {0x08CF2900u});
    } else {
        call(rt, ctx, 0x08BDD878u, {word(rt, 0x08CF2900u), word(rt, 0x08CF2904u), frame.at(0u)});
        const u32 block = word(rt, 0x08CF2900u);
        give(ctx, block);
        if (block != 0u) call(rt, ctx, guest::free, {block});
        call(rt, ctx, 0x08929DF0u, {0x08CF290Cu});
        call(rt, ctx, 0x08929CB0u, {0x08CF2910u});
    }
}

// Looks the name (argument 0, or the default at 0x08CA1AB4) up in the list at 0x08D76A14 (next +0, entry +4). Without a match, a
// list of exactly one node answers its entry's value; otherwise 0.
void func_08929FD8(Runtime &rt, AllegrexContext &ctx) {
    u32 name = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (name == 0u) name = 0x08CA1AB4u;
    u32 first = 0u;
    u32 visited = 0u;
    for (u32 node = word(rt, 0x08D76A14u); node != 0u; node = word(rt, node)) {
        ++visited;
        const u32 value = call(rt, ctx, 0x08929D98u, {word(rt, node + 4u), name});
        if (visited == 1u) first = node;
        if (value != 0u) {
            give(ctx, value);
            return;
        }
    }
    give(ctx, visited == 1u ? word(rt, word(rt, first + 4u) + 4u) : 0u);
}

} // namespace st_089264E8
} // namespace gt::game

GT_DECOMP(0x089264E8u, gt::game::st_089264E8::func_089264E8, gt::ReturnKind::Word);
GT_DECOMP(0x08927148u, gt::game::st_089264E8::func_08927148, gt::ReturnKind::Word);
GT_DECOMP(0x08927278u, gt::game::st_089264E8::func_08927278, gt::ReturnKind::Word);
GT_DECOMP(0x08927758u, gt::game::st_089264E8::func_08927758, gt::ReturnKind::Word);
GT_DECOMP(0x089277E8u, gt::game::st_089264E8::func_089277E8, gt::ReturnKind::Word);
GT_DECOMP(0x08927904u, gt::game::st_089264E8::func_08927904, gt::ReturnKind::Word);
GT_DECOMP(0x089279B4u, gt::game::st_089264E8::func_089279B4, gt::ReturnKind::Word);
GT_DECOMP(0x08927F9Cu, gt::game::st_089264E8::func_08927F9C, gt::ReturnKind::Word);
GT_DECOMP(0x089281E4u, gt::game::st_089264E8::func_089281E4, gt::ReturnKind::Word);
GT_DECOMP(0x08929D98u, gt::game::st_089264E8::func_08929D98, gt::ReturnKind::Word);
GT_DECOMP(0x08929F14u, gt::game::st_089264E8::func_08929F14, gt::ReturnKind::Word);
GT_DECOMP(0x08929FD8u, gt::game::st_089264E8::func_08929FD8, gt::ReturnKind::Word);
