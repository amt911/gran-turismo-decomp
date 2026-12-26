// Functions from 08A88000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A88004u, func_08A88004, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBBF20u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A88014u, func_08A88014, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBBF20u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A88024u, func_08A88024, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBBF20u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A88060u, func_08A88060, Void, (Game &game, u32 self, u32 out, u32, u32 a3)) {
    char op = '+';
    const u32 object = word(game, a3);
    const float mine = float_at(game, self + 0x14u);
    Frame frame(game, 0x30u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
    const float result = op == '*' ? hot::psp_mul(mine, other) : op == '+' ? mine + other : mine - other;
    (void)adhoc_new_float_object(game, frame.at(0u), result);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A880E0u, func_08A880E0, Void, (Game &game, u32 self, u32 out, u32, u32 a3)) {
    char op = '-';
    const u32 object = word(game, a3);
    const float mine = float_at(game, self + 0x14u);
    Frame frame(game, 0x30u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
    const float result = op == '*' ? hot::psp_mul(mine, other) : op == '+' ? mine + other : mine - other;
    (void)adhoc_new_float_object(game, frame.at(0u), result);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// Float value operators (float_value_op): func_08A88160 (product), func_08A88060 (sum), func_08A880E0
// (difference).
GT_FUNCTION(0x08A88160u, func_08A88160, Void, (Game &game, u32 self, u32 out, u32, u32 a3)) {
    char op = '*';
    const u32 object = word(game, a3);
    const float mine = float_at(game, self + 0x14u);
    Frame frame(game, 0x30u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
    const float result = op == '*' ? hot::psp_mul(mine, other) : op == '+' ? mine + other : mine - other;
    (void)adhoc_new_float_object(game, frame.at(0u), result);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A881E0(this, out, _, holder): out = a float value (func_08A87EEC) of this +0x14 over what the held
// object's virtual +0x54 returns (asked twice).
GT_FUNCTION(0x08A881E0u, func_08A881E0, Void, (Game &game, u32 self, u32 out, u32, u32 holder)) {
    Frame frame(game, 0x40u);
    u32 object = word(game, holder);
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)call_address(game, word(game, word(game, object) + 0x54u), {object});
    object = word(game, holder);
    const float mine = float_at(game, self + 0x14u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
    (void)adhoc_new_float_object(game, frame.at(0u), mine / other);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A8836C(this, holder *out, _, holder): out = a float value (func_08A87EEC) of func_08B67720(this's
// +0x14, the held object's virtual +0x54).
GT_FUNCTION(0x08A8836Cu, func_08A8836C, Void, (Game &game, u32 self, u32 out, u32, u32 a3)) {
    const u32 held = word(game, a3);
    const float mine = float_at(game, self + 20u);
    Frame frame(game, 0x30u);
    if (held == 0u) (void)gt_core_null_object_check(game);
    const float theirs = call_pointer(game, word(game, word(game, held) + 84u), {held}).f0;
    (void)adhoc_new_float_object(game, frame.at(0u), func_08B67720(game, mine, theirs));
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A883F8u, func_08A883F8, Void, (Game &game, u32 self, u32 out, u32, u32 a3)) {
    char mode = '=';
    const u32 object = word(game, a3);
    const float mine = float_at(game, self + 0x14u);
    Frame frame(game, 0x30u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
    const bool flag = mode == '=' ? mine == other : mode == 'g' ? mine < other : other < mine;
    (void)adhoc_new_bool_object(game, frame.at(0u), flag ? 1u : 0u);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A88488(this, holder *out, _, holder): out = a bool value (func_08A97A6C): whether this's float +0x14
// differs from the held object's virtual +0x54 (true for NaN).
GT_FUNCTION(0x08A88488u, func_08A88488, Void, (Game &game, u32 self, u32 out, u32, u32 a3)) {
    const u32 object = word(game, a3);
    const float mine = float_at(game, self + 0x14u);
    Frame frame(game, 0x30u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
    (void)adhoc_new_bool_object(game, frame.at(0u), mine == other ? 0u : 1u);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// Float comparisons (float_compare_value): func_08A88518 (other < mine), func_08A883F8 (equal).
GT_FUNCTION(0x08A88518u, func_08A88518, Void, (Game &game, u32 self, u32 out, u32, u32 a3)) {
    char mode = 'l';
    const u32 object = word(game, a3);
    const float mine = float_at(game, self + 0x14u);
    Frame frame(game, 0x30u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
    const bool flag = mode == '=' ? mine == other : mode == 'g' ? mine < other : other < mine;
    (void)adhoc_new_bool_object(game, frame.at(0u), flag ? 1u : 0u);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// Float comparisons (float_compare_value): func_08A88638 (mine < other).
GT_FUNCTION(0x08A88638u, func_08A88638, Void, (Game &game, u32 self, u32 out, u32, u32 a3)) {
    char mode = 'g';
    const u32 object = word(game, a3);
    const float mine = float_at(game, self + 0x14u);
    Frame frame(game, 0x30u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
    const bool flag = mode == '=' ? mine == other : mode == 'g' ? mine < other : other < mine;
    (void)adhoc_new_bool_object(game, frame.at(0u), flag ? 1u : 0u);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A88758u, func_08A88758, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 value = call_pointer(game, word(game, word(game, self) + 0x30u), {self}).v0;
    adhoc_new_bool_object(game, slot, (value ^ 1u) & 0xFFu);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// func_08A887AC(self, target): func_08A87EEC(temp, -self->+0x14 as a float) builds a value object that goes to target.
GT_FUNCTION(0x08A887ACu, func_08A887AC, Word, (Game &game, u32 a0, u32 target)) {
    const float value = -float_at(game, a0 + 0x14u);
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    adhoc_new_float_object(game, temporary, value);
    {
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// Assigns a temporary made with 0.0f to the a0 object, then releases it.
GT_FUNCTION(0x08A889A0u, func_08A889A0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    adhoc_new_float_object(game, frame.at(0x0u), 0.0f);
    if (self != frame.at(0x0u)) {
        gt_core_holder_reset(game, self, word(game, frame.at(0x0u)));
    }
    gt_core_holder_destroy(game, frame.at(0x0u));
}

GT_FUNCTION(0x08A88C04u, func_08A88C04, Word, (Game &game)) {
    return word(game, 0x08CFF574u);
}

GT_FUNCTION(0x08A88C10u, func_08A88C10, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF574u, answer);
    return result;
}

GT_FUNCTION(0x08A88C34u, func_08A88C34, Word, (Game &game)) {
    put(game, 0x08CFF574u, 0u);
    return ((0x08CFF574u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A88C40u, func_08A88C40, Word, (Game &game)) {
    return func_08A88C04(game);
}

// Copies a buffer through a 4 KiB ring, flushing through the virtual at +0x120 each time it fills; returns the length.
GT_FUNCTION(0x08A88C48u, func_08A88C48, Word, (Game &game, u32 self, u32 source, u32 length)) {
    Frame frame(game, 0x20u);
    u32 done = 0u;
    if (length != 0u) {
        do {
            const u32 position = word(game, self + 0x140u);
            u32 chunk = length - done;
            const u32 buffer = word(game, self + 0x138u);
            if (!(chunk + position < 0x1000u)) chunk = 0x1000u - position;
            gt_libc_memcpy(game, buffer + position, source + done, chunk);
            const u32 filled = chunk + word(game, self + 0x140u);
            done += chunk;
            put(game, self + 0x140u, filled);
            if (!(filled < 0x1000u)) {
                const u32 table = word(game, self);
                const u32 flush = word(game, table + 0x120u);
                low_word_before(game, table); call_address(game, flush, {self});
            }
        } while (done < length);
    }
    return done;
}

// func_08A88D50(this): when bit 1 of +0x18 is set: func_08B0C508(this + 0x20, &{+0x138, +0x140}) when
// +0x140 is set, then clears +0x13C / +0x140.
GT_FUNCTION(0x08A88D50u, func_08A88D50, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    answer = word(game, self + 0x18u) & 2u;
    if (answer == 0u) return;
    if (const u32 handle = word(game, self + 0x140u); handle != 0u) {
        Frame frame(game, 0x20u);
        put(game, frame.at(4u), handle);
        put(game, frame.at(0u), word(game, self + 0x138u));
        func_08B0C508(game, self + 0x20u, frame.at(0u));
    }
    put(game, self + 0x13Cu, 0u);
    put(game, self + 0x140u, 0u);
}

GT_FUNCTION(0x08A88DE8u, func_08A88DE8, Word, (Game &game, u32 a0)) {
    return func_08A88DA4(game, a0);
}

GT_FUNCTION(0x08A88DF0u, func_08A88DF0, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF560u, 0x08CB19E4u, 0x148u, 0x08A88C10u, 0x08A89744u, 0x08A88C34u);
    }
    return 0xFFFFu;
}

// Reads `size` bytes through the object's 0x1000-byte buffer; returns the number copied.
GT_FUNCTION(0x08A88E4Cu, func_08A88E4C, Word, (Game &game, u32 self, u32 destination, u32 size)) {
    Frame frame(game, 0x30u);
    u32 total = 0u;
    if (size != 0u) {
        u32 position = word(game, self + 0x140u);
        do {
            u32 filled = word(game, self + 0x13Cu);
            const u32 wanted = size - total;
            u32 chunk;
            for (;;) {
                if (!(position < filled)) {
                    const u32 buffer = word(game, self + 0x138u);
                    put(game, frame.at(4u), 0x1000u);
                    put(game, frame.at(0u), buffer);
                    filled = func_08B0C650(game, self + 0x20u, frame.at(0u));
                    put(game, self + 0x13Cu, filled);
                    position = 0u;
                    put(game, self + 0x140u, 0u);
                }
                chunk = filled < position + wanted ? filled - position : wanted;
                if (chunk != 0u) break;
                if (filled < 0x1000u) {
                    put(game, self + 0x14u, 1u);
                    return total;
                }
            }
            gt_libc_memcpy(game, destination + total, word(game, self + 0x138u) + position, chunk);
            position = word(game, self + 0x140u);
            total += chunk;
            position += chunk;
            put(game, self + 0x140u, position);
        } while (total < size);
    }
    return total;
}

GT_FUNCTION(0x08A88FC4u, func_08A88FC4, Word, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x10u);
    const u32 record = word(game, arg);
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A88C40(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, word(game, arg));
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A89030u, func_08A89030, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A88C40(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A890DCu, func_08A890DC, Void, (Game &game, u32 out, u32 source)) {
    func_08A71E10(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A89030(game, out, source);
}

GT_FUNCTION(0x08A8911Cu, func_08A8911C, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A71E10(game, self, 0x08CF6ED8u);
    }
    return func_08A89030(game, self, argument_value);
}

GT_FUNCTION(0x08A8915Cu, func_08A8915C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A71E20(game, a0, a1);
}

GT_FUNCTION(0x08A89164u, func_08A89164, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A71E20(game, a0, a1);
}

GT_FUNCTION(0x08A8916Cu, func_08A8916C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A71E10(game, a0, a1);
}

GT_FUNCTION(0x08A89174u, func_08A89174, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A71E10(game, a0, a1);
}

// func_08A8917C(this, const string *path, flags) -> whether the file opened: virtual +0x11C first; an empty
// path fails; func_08B0C99C(+0x20, path, write, write ? 5 : 0) (write from flags bits 1-2), a failure
// leaving +0x14 = 2; a writer also gets func_08B0C5C0(+0x20, 2, 0, 0); then +0x18 = flags, +0x14 = 0 and
// the path kept (+0x1C).
GT_FUNCTION(0x08A8917Cu, func_08A8917C, Word, (Game &game, u32 self, u32 path, u32 flags)) {
    Frame frame(game, 0x20u);
    (void)call_address(game, word(game, word(game, self) + 0x11Cu), {self, path, flags});
    const u32 text = word(game, path);
    if (word(game, text - 12u) == 0u) return 0u;
    const bool writing = (flags & 6u) != 0u;
    const u32 create = (flags & 2u) != 0u ? 5u : 0u;
    if (static_cast<s32>(func_08B0C99C(game, self + 32u, text, writing ? 1u : 0u, create)) < 0) {
        put(game, self + 20u, 2u);
        return 0u;
    }
    if (writing) (void)func_08B0C5C0(game, self + 32u, 2u, 0u, 0u);
    put(game, self + 24u, flags);
    put(game, self + 20u, 0u);
    (void)func_08B855E0(game, self + 28u, path);
    return 1u;
}

GT_FUNCTION(0x08A894C8u, func_08A894C8, Void, (Game &game, u32 self, u32 a1)) {
    const u32 x = false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(a1))) : a1;
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 328u, 4u);
    (void)func_08A89448(game, object, x);
    put(game, frame.at(0u), object);
    func_08A71E10(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A89528u, func_08A89528, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        u32 out = a0;
        u32 slot = frame.at(0x0u);
        func_08A894C8(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A895CCu, func_08A895CC, Word, (Game &game, u32 self, u32 arg)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08A719F0(game, self);
    put(game, self, 0x08CCF110u);
    put(game, self + 0x1Cu, 0x08D74FDCu);
    result = func_08B0CC04(game, self + 0x20u);
    put(game, self + 0x138u, arg);
    put(game, self + 0x13Cu, 0u);
    put(game, self + 0x140u, 0u);
    put8(game, self + 0x144u, 0u);
    if (arg == 0u) {
        const u32 answer = static_cast<u32>(func_08B6461C(game, 0x1000u)); result = answer;
        put8(game, self + 0x144u, 1u);
        put(game, self + 0x138u, answer);
    }
    return result;
}

// Mode 2: builds a text from two argument objects; otherwise returns a default text.
GT_FUNCTION(0x08A89750u, adhoc_init_28564C_open, Word, (Game &game, u32 out, u32 a1, u32 mode, u32 args)) {
    Frame frame(game, 0x40u);
    if (mode != 2u) {
        adhoc_new_bool_object(game, frame.at(4u), 0u);
        if (out != frame.at(4u)) gt_core_holder_reset(game, out, word(game, frame.at(4u)));
        return gt_core_holder_destroy(game, frame.at(4u));
    }
    func_08A890DC(game, frame.at(0xCu), a1);
    const u32 owner = word(game, frame.at(0xCu));
    if (owner == 0u) gt_core_null_object_check(game);
    u32 object = word(game, args);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0xCu), {frame.at(8u), object});
    object = word(game, args + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
    const u32 found = func_08A8917C(game, owner, frame.at(8u), value);
    adhoc_new_bool_object(game, frame.at(0x10u), found);
    if (out != frame.at(0x10u)) gt_core_holder_reset(game, out, word(game, frame.at(0x10u)));
    gt_core_holder_destroy(game, frame.at(0x10u));
    const u32 data = word(game, frame.at(8u));
    if (data - 0xCu != 0x08D74FD0u) {
        if (s32(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, data - 0xCu);
    }
    return gt_core_holder_destroy(game, frame.at(0xCu));
}

GT_FUNCTION(0x08A898C8u, func_08A898C8, Word, (Game &game)) {
    return word(game, 0x08CFF590u);
}

GT_FUNCTION(0x08A898D4u, func_08A898D4, Word, (Game &game)) {
    return func_08A898C8(game);
}

GT_FUNCTION(0x08A898DCu, func_08A898DC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF590u, answer);
    return result;
}

GT_FUNCTION(0x08A89900u, func_08A89900, Word, (Game &game)) {
    put(game, 0x08CFF590u, 0u);
    return ((0x08CFF590u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A8990Cu, func_08A8990C, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF57Cu, 0x08CB1AA4u, 0x18u, 0x08A898DCu, 0x08A89C90u, 0x08A89900u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A89968u, func_08A89968, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A898D4(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08A899D4u, func_08A899D4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A899DCu, func_08A899DC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A899E4u, func_08A899E4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A899ECu, func_08A899EC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A899F4u, func_08A899F4, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A898D4(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A89AE0u, func_08A89AE0, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = 0x08CF6ED8u;
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, kTableArgument);
    }
    return func_08A899F4(game, self, argument_value);
}

GT_FUNCTION(0x08A89B20u, func_08A89B20, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B88F44(game, self, a1 + 0x14u);
    return self;
}

GT_FUNCTION(0x08A89B4Cu, func_08A89B4C, Word, (Game &game, u32 self, u32 a1)) {
    u32 argument1 = a1 + 0x14u;
    Frame frame(game, 0x10u);
    func_08B88F44(game, self, argument1);
    return self;
}

// Assigns to a0 a string built from what the object in *a1 returns (virtual slot 0xC).
GT_FUNCTION(0x08A89C9Cu, func_08A89C9C, Void, (Game &game, u32 out, u32 holder)) {
    Frame frame(game, 0x30u);
    const u32 object = word(game, holder);
    if (object == 0) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0xCu), {frame.at(4u), object});
    func_08A6D2D4(game, frame.at(8u), frame.at(4u));
    if (out != frame.at(8u)) gt_core_holder_reset(game, out, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    const u32 text = word(game, frame.at(4u));
    const u32 representation = text - 0xCu;
    if (representation != 0x08D74FD0u) {
        const u32 references = func_08B60804(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) func_08B8542C(game, representation);
    }
}

GT_FUNCTION(0x08A89D64u, func_08A89D64, Void, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        {
            func_08A76ACC(game, self);
            put(game, self, 0x08CB7218u);
        }
    }
    func_08B88F44(game, self + 0x14u, argument_value);
}

GT_FUNCTION(0x08A89DA8u, func_08A89DA8, Void, (Game &game, u32 self, u32 second)) {
    Frame frame(game, 0x20u);
    const u32 allocated = func_08A5BC20(game, 0x18u, 4u);
    func_08A89D64(game, allocated, second);
    put(game, frame.at(0u), allocated);
    func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A89F54u, func_08A89F54, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B855E0(game, a0 + 20u, a1);
}

// func_089C1368 with other constants:
GT_FUNCTION(0x08A89F5Cu, func_08A89F5C, Word, (Game &game, u32, u32 a1, u32, u32 source)) {
    Frame frame(game, 0x30u);
    func_08A89AA0(game, frame.at(8u), a1);
    const u32 first = word(game, frame.at(8u));
    if (first == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, source);  // read after the first assert, as the original does
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0xCu), {frame.at(4u), object});
    func_08A89F54(game, first, frame.at(4u));
    // The release is written out: a1 (-1 set before the branch, sp from the `bgtz` delay slot) is still live at the
    // final destroy on the two paths that skip the free.
    const u32 data = word(game, frame.at(4u));
    const u32 storage = data - 0xCu;
    if (storage == 0x08D74FD0u) {
        return gt_core_holder_destroy(game, frame.at(8u));
    } else if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) {
        return gt_core_holder_destroy(game, frame.at(8u));
    } else {
        func_08B8542C(game, storage);
        return gt_core_holder_destroy(game, frame.at(8u));
    }
}

GT_FUNCTION(0x08A8A16Cu, func_08A8A16C, Word, (Game &game)) {
    return word(game, 0x08CFF5ACu);
}

GT_FUNCTION(0x08A8A178u, func_08A8A178, Word, (Game &game)) {
    return func_08A8A16C(game);
}

GT_FUNCTION(0x08A8A180u, func_08A8A180, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF5ACu, answer);
    return result;
}

GT_FUNCTION(0x08A8A1A4u, func_08A8A1A4, Word, (Game &game)) {
    put(game, 0x08CFF5ACu, 0u);
    return ((0x08CFF5ACu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A8A1B0u, func_08A8A1B0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08A8A1B8u, func_08A8A1B8, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF598u, 0x08CB1B78u, 0x20u, 0x08A8A180u, 0x08A8A7E8u, 0x08A8A1A4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A8A2DCu, func_08A8A2DC, Void, (Game &game, u32 self, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 32u, 4u);
    (void)func_08A8A278(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A5D190(game, self, frame.at(0u));
}

// func_08A8A4E0(this, x) -> the virtual +0x74 of the object at +0x18 (object, this + 0x1C, x).
GT_FUNCTION(0x08A8A4E0u, func_08A8A4E0, Word, (Game &game, u32 self, u32 x)) {
    u32 answer = 0u;
    const u32 object = word(game, self + 0x18u);
    if (object == 0u) {
        Frame frame(game, 0x10u);
        gt_core_null_object_check(game);
    }
    low_word_before(game, word(game, object)); answer = word(game, object);
    low_word_before(game, answer);
    return call_address(game, word(game, answer + 0x74u), {object, self + 0x1Cu, x}).v0;
}

GT_FUNCTION(0x08A8A540u, func_08A8A540, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D190(game, a0, a1);
}

GT_FUNCTION(0x08A8A548u, func_08A8A548, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D190(game, a0, a1);
}

GT_FUNCTION(0x08A8A550u, func_08A8A550, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D1A0(game, a0, a1);
}

GT_FUNCTION(0x08A8A558u, func_08A8A558, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D1A0(game, a0, a1);
}

GT_FUNCTION(0x08A8A560u, func_08A8A560, Void, (Game &game, u32 out, u32 source)) {
    func_08A5D190(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A8A3B8(game, out, source);
}

GT_FUNCTION(0x08A8A5A0u, func_08A8A5A0, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = 0x08CF6ED8u;
    {
        Frame frame(game, 0x10u);
        func_08A5D190(game, self, kTableArgument);
    }
    return func_08A8A3B8(game, self, argument_value);
}

// 0x08A8A5E0 (a0 = self, a1, a2): allocate 0x20, constructor 0x08A8A278 with a1 and a2, consumer 0x08A5D190.
GT_FUNCTION(0x08A8A5E0u, func_08A8A5E0, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 block = func_08A5BC20(game, 0x20u, 4u);
    func_08A8A278(game, block, a1, a2);
    put(game, sp, block);
    return func_08A5D190(game, self, sp);
}

GT_FUNCTION(0x08A8A6D0u, func_08A8A6D0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD3438u);
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 0x1Cu);
        (void)gt_core_holder_destroy(game, self + 0x18u);
        func_08A5D354(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A8A7F4u, func_08A8A7F4, Word, (Game &game)) {
    return word(game, 0x08CFF5C8u);
}

GT_FUNCTION(0x08A8A800u, func_08A8A800, Word, (Game &game)) {
    return func_08A8A7F4(game);
}

GT_FUNCTION(0x08A8A808u, func_08A8A808, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF5C8u, answer);
    return result;
}

GT_FUNCTION(0x08A8A82Cu, func_08A8A82C, Word, (Game &game)) {
    put(game, 0x08CFF5C8u, 0u);
    return ((0x08CFF5C8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A8A838u, func_08A8A838, Word, (Game &game, u32 self, u32, u32 second, u32 third)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self + 0x18u, second);
    put(game, self + 0x1Cu, third);
    put(game, self, 0x08CD3300u);
    return 0x08CD3300u;
}

// Calls 0x08A76ACC with the caller's a0-a3 (the object is a0); then the object gets the vtable 0x08CD3300 and the words a2 (+0x18) and a3 (+0x1C).
GT_FUNCTION(0x08A8A888u, func_08A8A888, Void, (Game &game, u32 object, u32, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, object);
    put(game, object + 0x18u, first);
    put(game, object + 0x1Cu, second);
    put(game, object, 0x08CD3300u);
}

GT_FUNCTION(0x08A8A8D8u, func_08A8A8D8, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    func_08A782D8(game, self, source);
    const u32 first = word(game, source + 0x18u);
    const u32 second = word(game, source + 0x1Cu);
    put(game, self + 0x18u, first);
    put(game, self + 0x1Cu, second);
    put(game, self, 0x08CD3300u);
    return first;
}

GT_FUNCTION(0x08A8A924u, func_08A8A924, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    func_08A782D8(game, self, source);
    const u32 first = word(game, source + 0x18u);
    const u32 second = word(game, source + 0x1Cu);
    put(game, self + 0x18u, first);
    put(game, self + 0x1Cu, second);
    put(game, self, 0x08CD3300u);
    return first;
}

// 0x08A8A970 (a0 = destination, a1 = source): copies +0x18 and +0x1C of the source to the destination unless they are
// the same record; v0 = the destination.
GT_FUNCTION(0x08A8A970u, func_08A8A970, Word, (Game &game, u32 dst, u32 src)) {
    Frame frame(game, 0x10u);
    if (dst != src) {
        func_08A781D4(game, dst, src);
        const u32 first = word(game, src + 0x18u);
        const u32 second = word(game, src + 0x1Cu);
        put(game, dst + 0x18u, first);
        put(game, dst + 0x1Cu, second);
    }
    return dst;
}

GT_FUNCTION(0x08A8A9BCu, func_08A8A9BC, Void, (Game &game, u32 a0, u32, u32 a2, u32 a3)) {
    put(game, a0 + 0x18u, a2);
    put(game, a0 + 0x1Cu, a3);
}

GT_FUNCTION(0x08A8A9C8u, func_08A8A9C8, Void, (Game &)) {
}

GT_FUNCTION(0x08A8A9D0u, func_08A8A9D0, DoubleWord, (Game &game, u32 a0)) {
    return pair(word(game, a0 + 0x18u), word(game, a0 + 0x1Cu));
}

GT_FUNCTION(0x08A8AA48u, func_08A8AA48, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 raw = func_08B71DC8(game, word(game, self + 0x18u), word(game, self + 0x1Cu));
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(raw)));
}

GT_FUNCTION(0x08A8AA6Cu, func_08A8AA6C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 raw = func_08B71DC8(game, word(game, self + 0x18u), word(game, self + 0x1Cu));
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(raw)));
}

GT_FUNCTION(0x08A8AA90u, func_08A8AA90, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return func_08B71DC8(game, word(game, self + 24u), word(game, self + 28u));
}

GT_FUNCTION(0x08A8AAB0u, func_08A8AAB0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return static_cast<u32>(func_08B6F300(game, word(game, self + 24u), word(game, self + 28u)));
}

GT_FUNCTION(0x08A8AAD0u, func_08A8AAD0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 raw = func_08B6F110(game, word(game, self + 0x18u), word(game, self + 0x1Cu));
    return raw & 0xFFu;
}

GT_FUNCTION(0x08A8AAF4u, func_08A8AAF4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 raw = func_08B6F110(game, word(game, self + 0x18u), word(game, self + 0x1Cu));
    return raw & 0xFFFFu;
}

GT_FUNCTION(0x08A8AB18u, func_08A8AB18, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return func_08B6F110(game, word(game, self + 24u), word(game, self + 28u));
}

GT_FUNCTION(0x08A8AB38u, func_08A8AB38, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return static_cast<u32>(func_08B6F1B8(game, word(game, self + 24u), word(game, self + 28u)));
}

GT_FUNCTION(0x08A8AB78u, func_08A8AB78, DoubleWord, (Game &game, u32 a0)) {
    return pair(word(game, a0 + 0x18u), word(game, a0 + 0x1Cu));
}

GT_FUNCTION(0x08A8AB84u, func_08A8AB84, Word, (Game &game, u32 self, u32 index)) {
    u32 kept_v1 = 0u;
    u32 count;
    {
        Frame frame(game, 0x10u);
        count = call_pointer(game, word(game, word(game, self) + 0xD8u), {self, index}).v0;
    }
    kept_v1 = index < count ? self + 24u + index : 0u;
    return kept_v1;
}

GT_FUNCTION(0x08A8AC90u, func_08A8AC90, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF5B4u, 0x08CB1BF0u, 0x20u, 0x08A8A808u, 0x08A8BEF4u, 0x08A8A82Cu);
    }
    return 0xFFFFu;
}

// Formats the two words at a1+0x18 and builds the string a0 from the text.
GT_FUNCTION(0x08A8ACECu, func_08A8ACEC, Word, (Game &game, u32 out, u32 source, u32, u32 extra, u32, u32, u32, u32)) {
    Frame frame(game, 0x60u);
    const u32 text = frame.at(1u);
    const u32 first = word(game, source + 0x18u);
    const u32 second = word(game, source + 0x1Cu);
    gt_libc_snprintf(game, text, 0x40u, 0x08CB1C48u, extra, first, second);
    func_08B85EB8(game, out, text, frame.at(0u));
    return out;
}

GT_FUNCTION(0x08A8AD48u, func_08A8AD48, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A8AD50u, func_08A8AD50, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A8AD58u, func_08A8AD58, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A8AD60u, func_08A8AD60, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A8ADC0u, func_08A8ADC0, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A8A800(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08AA2244(game, made, source);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

// 0x08A8B028 (a0 = self, a2, a3): as 0x08A830F0 with constructor 0x08A8A888.
GT_FUNCTION(0x08A8B028u, func_08A8B028, Word, (Game &game, u32 self, u32, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 block = func_08A5BC20(game, 0x20u, 4u);
    func_08A8A888(game, block, 4u, a2, a3);
    put(game, sp, block);
    return func_08A76AB4(game, self, sp);
}

// 0x08A8B098(slot, a1, word(a1 + 0x18), word(a1 + 0x1C)) fills the frame slot, 0x08A76ABC(self, slot) builds self from
// it, the slot is released and self is returned.
GT_FUNCTION(0x08A8B180u, func_08A8B180, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    func_08A8B098(game, slot, source, word(game, source + 0x18u), word(game, source + 0x1Cu));
    func_08A76ABC(game, self, slot);
    gt_core_holder_destroy(game, slot);
    return self;
}

GT_FUNCTION(0x08A8B1C8u, func_08A8B1C8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD3300u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A8B1D8u, func_08A8B1D8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD3300u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A8B1E8u, func_08A8B1E8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD3300u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// 0x08A8B858: the same up to the compare, but its answer is a signed status: slti (answer < 0) then xori 1 -> answer >= 0,
// and that byte goes to 0x08A97A6C instead of the 0x08A8B098 predicate.
GT_FUNCTION(0x08A8B858u, func_08A8B858, Word, (Game &game, u32 a0, u32 destination, u32, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 first = word(game, a0 + 0x18u);
    const u32 second = word(game, a0 + 0x1Cu);
    const u32 callable = word(game, a3);
    if (callable == 0u) gt_core_null_object_check(game);
    const u32 vtable = word(game, callable);
    const u32 slot = word(game, vtable + 0x58u);
    low_word_before(game, vtable);
    const GuestResult both = call_address(game, slot, {callable, slot});
    const u32 answer = both.v0;
    const u32 left_v1 = both.v1;
    const u32 compared = func_08B71B30(game, first, second, answer, left_v1);
    adhoc_new_bool_object(game, frame.at(0u), static_cast<u32>(static_cast<s32>(compared) >= 0));
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A8BA3Cu, func_08A8BA3C, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 value = call_pointer(game, word(game, word(game, self) + 0x30u), {self}).v0;
    adhoc_new_bool_object(game, slot, (value ^ 1u) & 0xFFu);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A8BA90u, func_08A8BA90, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    func_08A8B098(game, slot, out, word(game, self + 0x18u), word(game, self + 0x1Cu) ^ 0x80000000u);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// 0x08A8B098(slot, a1, word(self + 0x18), word(self + 0x1C)) fills the frame slot; then out is rebuilt from the slot
// (unless it is the slot) and the slot released.
GT_FUNCTION(0x08A8BAE4u, func_08A8BAE4, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    func_08A8B098(game, slot, out, word(game, self + 0x18u), word(game, self + 0x1Cu));
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// 0x08A8B098(slot, a1, 0, 0) fills the frame slot; then out is rebuilt from the slot (unless it is the slot) and the
// slot released.
GT_FUNCTION(0x08A8BD1Cu, func_08A8BD1C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    func_08A8B098(game, slot, 0u, 0u, 0u);
    if (self != slot) gt_core_holder_reset(game, self, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

GT_FUNCTION(0x08A8BF84u, func_08A8BF84, Word, (Game &game)) {
    return word(game, 0x08CFF5E4u);
}

GT_FUNCTION(0x08A8BF90u, func_08A8BF90, Word, (Game &game)) {
    return func_08A8BF84(game);
}

GT_FUNCTION(0x08A8BF98u, func_08A8BF98, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF5E4u, answer);
    return result;
}

GT_FUNCTION(0x08A8BFBCu, func_08A8BFBC, Word, (Game &game)) {
    put(game, 0x08CFF5E4u, 0u);
    return ((0x08CFF5E4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A8BFC8u, func_08A8BFC8, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x08A8BFD0u, func_08A8BFD0, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x08A8BFD8u, func_08A8BFD8, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x08A8BFE0u, func_08A8BFE0, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x08A8BFE8u, func_08A8BFE8, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 80u);
    return word(game, kept_v1 + 28u);
}

GT_FUNCTION(0x08A8BFF4u, func_08A8BFF4, Void, (Game &)) {
}

GT_FUNCTION(0x08A8BFFCu, func_08A8BFFC, Void, (Game &)) {
}

} // namespace gt::game
