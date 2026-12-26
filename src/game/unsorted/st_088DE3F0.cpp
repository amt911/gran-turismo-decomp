// Structured rewrites of functions from 088DE3F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Runs the 0x2F8-byte entry at word(object + 0xC0) + index for object's index, driving the object's handlers and
// callbacks; returns 1 when the entry's body ran (the +4 word was 1), 0 otherwise.
GT_FUNCTION(0x088DE3F0u, func_088DE3F0, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x30u);
    u32 ran = 0u;
    if (func_088DE24C(game, object, 0u, 0u) != 0u) {
        const u32 entry = word(game, object + 0xC0u) + index * 0x2F8u;
        if (word(game, entry + 0x4u) == 1u) {
            const u32 flag = word(game, entry + 0x1Cu) != 0u ? 1u : 0u;
            const u32 extra = word(game, entry + 0xCu);
            const u32 kept = func_088F8D58(game, word(game, object + 0x14Cu), index);
            if (func_088DA0BC(game, object) != 0u) {
                const u32 handler = word(game, object + 0x148u);
                call_virtual(game, handler, 0x40u, {handler, index, flag, kept});
            }
            const u32 first_handler = word(game, object + 0x134u);
            if (first_handler != 0u) call_virtual(game, first_handler, 0x14u, {first_handler, index, flag, extra, kept});
            const u32 second_handler = word(game, object + 0x5CCu);
            if (second_handler != 0u) call_virtual(game, second_handler, 0x18u, {second_handler, index});
            if (func_088E85E8(game, entry) != 0u) {
                const u32 handler = word(game, object + 0x148u);
                call_virtual(game, handler, 0x38u, {handler, index});
            }
            const u32 handler = word(game, object + 0x148u);
            call_virtual(game, handler, 0x28u, {handler, index});
            const u32 third_handler = word(game, object + 0x14Cu);
            call_virtual(game, third_handler, 0xCu, {third_handler, index});
            func_088E82AC(game, entry);
            const u32 callback = word(game, object + 0x11Cu);
            if (callback != 0u) {
                const u32 argument_value = word(game, object + 0x128u);
                put(game, frame.at(0x0u), word(game, entry));
                put(game, frame.at(0x8u), argument_value);
                put(game, frame.at(0x4u), word(game, entry + 0x1Cu));
                put(game, frame.at(0xCu), word(game, entry + 0xCu));
                call_pointer(game, callback, {index, frame.at(0u), argument_value});
            }
            func_088DB3CC(game, object, index);
            const u32 gate = word(game, object + 0x640u);
            if (gate != 0u && word(game, entry + 0x1Cu) == 0u) func_088E46BC(game, gate, index);
            func_088E8A84(game, entry, 0u);
            func_088E7F1C(game, entry);
            func_088DC180(game, word(game, object + 0x130u), index, 0u, 0xFFFFFFFFu);
            ran = 1u;
        }
        func_088D9BBC(game, object, 0u, 0u);
    }
    return ran;
}

// When 0x088D9E58(self) answers zero, runs 0x088DC48C(self) if byte +0x20 is set; otherwise runs 0x088DE740(self) if
// byte +0x21 is set. Then calls 0x088D9E58(self) again and returns its answer.
GT_FUNCTION(0x088DE874u, func_088DE874, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 first = func_088D9E58(game, self);
    if (first == 0u) {
        if (u8_at(game, self + 0x20u) != 0u) func_088DC48C(game, self);
    } else {
        if (u8_at(game, self + 0x21u) != 0u) func_088DE740(game, self);
    }
    return func_088D9E58(game, self);
}

// When 0x088D9E58(self) is non-zero, returns byte +0x5B8 of self, clearing byte +0x25 when it is zero; returns 0 when
// the gate says no.
GT_FUNCTION(0x088DF394u, func_088DF394, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 gate = func_088D9E58(game, self);
    if (gate == 0u) return gate;
    const u32 value = u8_at(game, self + 0x5B8u);
    if (value == 0u) put8(game, self + 0x25u, 0u);
    return value;
}

// Sets self up for a key: 0x088D4824(self + 4, arg1), 0x088DF790(self), 0x088D5028(self + 4, *(self + 0x130) + 0x5C),
// then checks 0x088D4C9C(self + 4) (returning 0 early on 0x088DC1F0 == 0 or 0x088E4EF8 == 0), drives the handler at
// self + 0x148, updates self's state, sets up the race-type objects and returns 0x088DC32C(self, flag, 1).
GT_FUNCTION(0x088DFB68u, func_088DFB68, Word, (Game &game, u32 self, u32 arg1, u32 key, u32, u32 a4)) {
    const u32 flag = a4 & 0xFFu;
    const u32 inner = self + 4u;
    Frame frame(game, 0x20u);
    func_088D4824(game, inner, arg1);
    func_088DF790(game, self);
    func_088D5028(game, inner, word(game, self + 0x130u) + 0x5Cu);
    const u32 ok = RaceParameter_online_on(game, inner);
    if (ok != 0u) {
        if (func_088DC1F0(game, self) == 0u) {
            return 0u;
        }
        if (func_088E4EF8(game, word(game, self + 0x640u), inner, key) == 0u) {
            const u32 handler = word(game, self + 0x148u);
            const u32 named = word(game, self + 0x640u);
            const u32 answer = call_virtual(game, handler, 0x70u, {handler}).v0;
            func_088E49D0(game, named, answer);
            put(game, self + 0x640u, 0u);
            return 0u;
        }
    }
    const u32 handler = word(game, self + 0x148u);
    if (handler != 0u) {
        const u32 named = word(game, self + 0x640u) != 0u ? 1u : 0u;
        if (named != 0u) {
            if (key == 0u) {
                key = 0xFFFFFFFFu;
            } else {
                key = word(game, key + 0x7Cu);
                if (signed_of(key) <= 0) key = 0xFFFFFFFFu;
            }
            const u32 answer = call_virtual(game, handler, 0x10u, {handler}).v0;
            func_088E43D0(game, word(game, self + 0x640u), answer, key);
        }
        const u32 again = word(game, self + 0x148u);
        call_virtual(game, again, 0xCu, {again, named});
        const u32 last = word(game, self + 0x148u);
        const u32 current = word(game, self + 0x640u);
        call_virtual(game, last, 0x80u, {last, current != 0u ? 1u : 0u});
    }
    put8(game, self + 0x5B5u, ok == 0u ? 1u : 0u);
    func_088DC784(game, self, 1u);
    func_088D776C(game, self, 1u);
    const u32 layout = RaceParameter_course_layout_no(game, inner);
    func_088FD974(game, layout);
    if (RaceParameter_race_type(game, inner) == 2u) {
        const u32 object = word(game, self + 0x62Cu);
        put(game, self + 0x628u, object);
        func_088CEF14(game, object, self, inner, word(game, self + 0x134u), word(game, self + 0x14u));
        func_088CEF38(game, word(game, self + 0x628u), 0u);
        const u32 value = RaceParameter_endless(game, inner);
        func_088CEF58(game, word(game, self + 0x628u), value);
    }
    if (RaceParameter_race_type(game, inner) == 4u) {
        const u32 object = word(game, self + 0x634u);
        put(game, self + 0x630u, object);
        func_088E7790(game, object, self, inner, word(game, self + 0x134u), word(game, self + 0x14u));
        func_088E77A4(game, word(game, self + 0x630u), 0u);
    }
    return func_088DC32C(game, self, flag, 1u);
}

} // namespace gt::game
