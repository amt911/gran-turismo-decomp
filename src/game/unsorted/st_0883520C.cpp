// Structured rewrites of functions from 0883520C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0883.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x088351BC with a0 = 1, a1 = 0xFFFF (v0 holds 1 when the callee starts).
GT_FUNCTION(0x0883520Cu, func_0883520C, Word, (Game &game)) {
    return func_088351BC(game, 1u, 0xFFFFu);
}

// Tail-calls 0x088357A0 with a0 = the word at 0x08CE2BA8 (v0 holds the address 0x08CE0000).
GT_FUNCTION(0x08835928u, func_08835928, Word, (Game &game)) {
    return func_088357A0(game, word(game, 0x08CE2BA8u));
}

// Tail-calls 0x088359E8 with a0 = 1, a1 = 0xFFFF (v0 holds 1 when the callee starts).
GT_FUNCTION(0x08835A94u, func_08835A94, Void, (Game &game)) {
    func_088359E8(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08836544 with a0 = the word at 0x08CE2BC4 (v0 holds the address 0x08CE0000).
GT_FUNCTION(0x08836838u, func_08836838, Word, (Game &game)) {
    return func_08836544(game, word(game, 0x08CE2BC4u));
}

// Dispatches on a0: 1..7 (a0 - 1 unsigned below 7) calls 0x08B18A08 with a0 - 1, 8..15 calls 0x08B18A18 with a0 - 8,
// anything else calls 0x08B18A28 with no argument. v0 is that call's result, or the word at 0x08CDC60C when it is zero.
GT_FUNCTION(0x088374A8u, func_088374A8, Word, (Game &game, u32 selector)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    const u32 first = selector - 1u;
    const u32 second = selector - 8u;
    if (first < 7u) {
        answer = (result = func_08B18A08(game, first));
    } else if (second < 8u) {
        answer = (result = func_08B18A18(game, second));
    } else {
        answer = (result = func_08B18A28(game, selector));
    }
    if (answer == 0u) return word(game, 0x08CDC60Cu);
    return result;
}

// Tail-calls 0x08837518 with a0 = 1, a1 = 0xFFFF (v0 holds 1 when the callee starts).
GT_FUNCTION(0x08837568u, func_08837568, Word, (Game &game)) {
    return func_08837518(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08837BEC with a0 = the word at 0x08CE2BF8 (v0 holds the address 0x08CE0000).
GT_FUNCTION(0x08837DA4u, func_08837DA4, Word, (Game &game)) {
    return func_08837BEC(game, word(game, 0x08CE2BF8u));
}

// a0 = an object, a1 = pointer to a holder word, a2 = a parameter. a0's virtual slot +0x10(a0, a2) gives an object whose
// +4 field is a container of 0x10-byte elements; per element the halfword at +0 becomes a string (0x08A85B1C) that the
// holder's slot 0x9C converts into a second holder (sp + 0x2C). Per 0x1C-byte sub-element of the element's +4 range that
// holder's slot 0x9C is called again (string from 0x088374A8 / 0x08B85EB8 / 0x08A6D2D4) and its answer's slot 0x3C
// supplies the bytes stored into the 2-byte entries of the sub-element's +4 and +0x10 ranges. v0 is the container's end.
GT_FUNCTION(0x08837DB0u, func_08837DB0, Void, (Game &game, u32 self, u32 argument_word, u32 parameter)) {
    Frame frame(game, 0x90u);
    put(game, frame.at(0x50u), argument_word);
    const u32 result = call_virtual(game, self, 0x10u, {self, parameter}).v0;
    const u32 container = word(game, result + 4u);
    put(game, frame.at(0x4Cu), container);
    u32 element = word(game, container);
    if (element == word(game, container + 4u)) {
        return;
    }
    put(game, frame.at(0x40u), element);
    for (;;) {
        const u32 sub_range = element + 4u;
        put(game, frame.at(0x48u), sub_range);
        const u32 selector = u16_at(game, element);
        const u32 holder = word(game, word(game, frame.at(0x50u)));
        if (holder == 0u) gt_core_null_object_check(game);
        const u32 holder_table = word(game, holder);
        const u32 holder_slot = word(game, holder_table + 0x9Cu);
        adhoc_new_integer_object(game, frame.at(0x28u), selector);
        call_pointer(game, holder_slot, {frame.at(0x2Cu), holder, frame.at(0x28u)});
        gt_core_holder_destroy(game, frame.at(0x28u));
        u32 sub_holder = word(game, frame.at(0x2Cu));
        u32 cursor = word(game, sub_range);
        if (sub_holder != 0u && word(game, element + 8u) != cursor) {
            put(game, frame.at(0x44u), cursor);
            for (;;) {
                const u32 name = word(game, cursor);
                if (sub_holder == 0u) gt_core_null_object_check(game);
                const u32 sub_slot = word(game, word(game, sub_holder) + 0x9Cu);
                const u32 converted = func_088374A8(game, name);
                func_08B85EB8(game, frame.at(0x20u), converted, frame.at(0x05u));
                func_08A6D2D4(game, frame.at(0x24u), frame.at(0x20u));
                call_pointer(game, sub_slot, {frame.at(0x30u), sub_holder, frame.at(0x24u)});
                gt_core_holder_destroy(game, frame.at(0x24u));
                // Release the conversion text at sp + 0x20 (flag byte at sp + 2).
                const u32 text = word(game, frame.at(0x20u));
                if (text - 0xCu != 0x08D74FD0u) {
                    if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
                        func_08B8542C(game, text - 0xCu);
                    }
                }
                const u32 first_holder = word(game, frame.at(0x30u));
                if (first_holder == 0u) {
                    gt_core_holder_destroy(game, frame.at(0x30u));
                } else {
                    const u32 first_table = word(game, first_holder);
                    const u32 first_slot = word(game, first_table + 0x9Cu);
                    func_08B85EB8(game, frame.at(0x18u), 0x08C9BB38u, frame.at(0x04u));
                    func_08A6D2D4(game, frame.at(0x1Cu), frame.at(0x18u));
                    call_pointer(game, first_slot, {frame.at(0x38u), first_holder, frame.at(0x1Cu)});
                    gt_core_holder_destroy(game, frame.at(0x1Cu));
                    const u32 first_text = word(game, frame.at(0x18u));
                    if (first_text - 0xCu != 0x08D74FD0u) {
                        if (signed_of(func_08B60804(game, first_text - 4u, 0xFFFFFFFFu)) <= 0) {
                            func_08B8542C(game, first_text - 0xCu);
                        }
                    }
                    u32 second_holder = word(game, frame.at(0x38u));
                    if (second_holder != 0u && word(game, cursor + 4u) != word(game, cursor + 8u)) {
                        for (u32 entry = word(game, cursor + 4u);;) {
                            if (second_holder == 0u) gt_core_null_object_check(game);
                            const u32 slot = word(game, word(game, second_holder) + 0x9Cu);
                            adhoc_new_integer_object(game, frame.at(0x14u), u8_at(game, entry + 1u));
                            call_pointer(game, slot, {frame.at(0x34u), second_holder, frame.at(0x14u)});
                            gt_core_holder_destroy(game, frame.at(0x14u));
                            const u32 writer = word(game, frame.at(0x34u));
                            if (writer != 0u) {
                                put8(game, entry, call_virtual(game, writer, 0x3Cu, {writer}).v0);
                            }
                            gt_core_holder_destroy(game, frame.at(0x34u));
                            entry += 2u;
                            if (word(game, cursor + 8u) == entry) break;
                            second_holder = word(game, frame.at(0x38u));
                        }
                    }
                    gt_core_holder_destroy(game, frame.at(0x38u));
                    const u32 again = word(game, frame.at(0x30u));
                    if (again == 0u) gt_core_null_object_check(game);
                    const u32 again_table = word(game, again);
                    const u32 again_slot = word(game, again_table + 0x9Cu);
                    func_08B85EB8(game, frame.at(0x0Cu), 0x08C9BB40u, frame.at(0x03u));
                    func_08A6D2D4(game, frame.at(0x10u), frame.at(0x0Cu));
                    call_pointer(game, again_slot, {frame.at(0x34u), again, frame.at(0x10u)});
                    gt_core_holder_destroy(game, frame.at(0x10u));
                    const u32 again_text = word(game, frame.at(0x0Cu));
                    if (again_text - 0xCu != 0x08D74FD0u) {
                        if (signed_of(func_08B60804(game, again_text - 4u, 0xFFFFFFFFu)) <= 0) {
                            func_08B8542C(game, again_text - 0xCu);
                        }
                    }
                    u32 last_holder = word(game, frame.at(0x34u));
                    if (last_holder != 0u && word(game, cursor + 0x14u) != word(game, cursor + 0x10u)) {
                        for (u32 entry = word(game, cursor + 0x10u);;) {
                            if (last_holder == 0u) gt_core_null_object_check(game);
                            const u32 slot = word(game, word(game, last_holder) + 0x9Cu);
                            adhoc_new_integer_object(game, frame.at(0x08u), u8_at(game, entry + 1u));
                            call_pointer(game, slot, {frame.at(0x38u), last_holder, frame.at(0x08u)});
                            gt_core_holder_destroy(game, frame.at(0x08u));
                            const u32 writer = word(game, frame.at(0x38u));
                            if (writer != 0u) {
                                put8(game, entry, call_virtual(game, writer, 0x3Cu, {writer}).v0);
                            }
                            gt_core_holder_destroy(game, frame.at(0x38u));
                            entry += 2u;
                            if (word(game, cursor + 0x14u) == entry) break;
                            last_holder = word(game, frame.at(0x34u));
                        }
                    }
                    gt_core_holder_destroy(game, frame.at(0x34u));
                    gt_core_holder_destroy(game, frame.at(0x30u));
                }
                const u32 range_end = word(game, word(game, frame.at(0x48u)) + 4u);
                const u32 next = word(game, frame.at(0x44u)) + 0x1Cu;
                put(game, frame.at(0x44u), next);
                if (range_end == next) break;
                sub_holder = word(game, frame.at(0x2Cu));
                cursor = next;
            }
        }
        gt_core_holder_destroy(game, frame.at(0x2Cu));
        const u32 end = word(game, word(game, frame.at(0x4Cu)) + 4u);
        element = word(game, frame.at(0x40u)) + 0x10u;
        put(game, frame.at(0x40u), element);
        if (element == end) return;
    }
}

// a0 = value, a1 = pointer to a holder word. value = 0x08837498(a0, 0); the object *a1 (checked via 0x08A5BB7C with
// 0x08C9BA2C) converts an empty string (0x08A85B1C) through slot 0x9C into sp + 4, then 0x08837DB0(value, sp + 4, 0).
GT_FUNCTION(0x088382DCu, func_088382DC, Word, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x30u);
    const u32 value = func_08837498(game, self, 0u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 slot = word(game, word(game, object) + 0x9Cu);
    adhoc_new_integer_object(game, frame.at(0u), 0u);
    call_pointer(game, slot, {frame.at(4u), object, frame.at(0u)});
    gt_core_holder_destroy(game, frame.at(0u));
    func_08837DB0(game, value, frame.at(4u), 0u);
    return gt_core_holder_destroy(game, frame.at(4u));
}

// a0 = target holder word, a1 = key, a2 = mode, a3 = holder of five objects. Nothing when mode < 5. object0's slot 0x3C
// gives a selector, object1 and object3 convert strings (slot 0xC) into sp + 0xC and sp + 0x10, object2's slot 0x3C gives
// a second key, 0x08B35FD8(sp + 0x10, 0x08C9BB38) a flag, object4's slot 0x3C the wanted byte. 0x088378F0(sp + 8, key) and
// 0x08837498(temp, 0) give an owner whose slot 0x10(owner, second) gives a table of 0x10-byte entries {halfword, vector of
// 0x1C-byte records {name, bytes +4, bytes +0x10}}; for each entry with the selector and each record whose
// 0x088374A8(name) equals the string at sp + 0xC, the byte vector (at +0x10 if the flag, else +4) gets a 2-byte element
// {halfword from 0x08CDC610/0x08CDC614, wanted} appended when missing (inline or 0x08B8D028/0x08B8D1C8 when full).
// 0x08A85B1C(sp + 4, appended) is assigned to target (0x08A5BAD8) and destroyed, then both strings are released.
GT_FUNCTION(0x08838990u, MController_declare, Void, (Game &game, u32 target, u32 key, u32 mode, u32 holder)) {
    Frame frame(game, 0x50u);
    if (signed_of(mode) < 5) return;
    const u32 object0 = word(game, holder);
    if (object0 == 0u) gt_core_null_object_check(game);
    const u32 selector = call_virtual(game, object0, 0x3Cu, {object0}).v0;
    const u32 object1 = word(game, holder + 4u);
    if (object1 == 0u) gt_core_null_object_check(game);
    call_virtual(game, object1, 0xCu, {frame.at(0x0Cu), object1});
    const u32 object2 = word(game, holder + 8u);
    if (object2 == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, object2, 0x3Cu, {object2}).v0;
    const u32 object3 = word(game, holder + 0x0Cu);
    if (object3 == 0u) gt_core_null_object_check(game);
    call_virtual(game, object3, 0xCu, {frame.at(0x10u), object3});
    const u32 flag = gt_libc_strcmp(game, word(game, frame.at(0x10u)), 0x08C9BB38u);
    const u32 object4 = word(game, holder + 0x10u);
    if (object4 == 0u) gt_core_null_object_check(game);
    const u32 wanted = call_virtual(game, object4, 0x3Cu, {object4}).v0;
    func_088378F0(game, frame.at(0x08u), key);
    const u32 built = word(game, frame.at(0x08u));
    if (built == 0u) gt_core_null_object_check(game);
    const u32 owner = func_08837498(game, built, 0u);
    gt_core_holder_destroy(game, frame.at(0x08u));
    const u32 found = call_virtual(game, owner, 0x10u, {owner, second}).v0;
    const u32 table = word(game, found + 4u);
    const u32 entries = word(game, table);
    u32 entries_end = word(game, table + 4u);
    u32 appended = 0u;
    if (entries != entries_end) {
        for (u32 entry = entries; entry != entries_end; entry += 0x10u) {
            if (u16_at(game, entry) != selector) continue;
            const u32 list = entry + 4u;
            u32 records_end = word(game, entry + 8u);
            for (u32 record = word(game, list); record != records_end; record += 0x1Cu) {
                const u32 name = func_088374A8(game, word(game, record));
                if (gt_libc_strcmp(game, name, word(game, frame.at(0x0Cu))) != 0u) continue;
                const u32 bytes = flag != 0u ? record + 0x10u : record + 4u;
                const u32 source = flag != 0u ? 0x08CDC610u : 0x08CDC614u;
                const u32 grow = flag != 0u ? 0x08B8D028u : 0x08B8D1C8u;
                bool found_byte = false;
                for (u32 at = word(game, bytes); at != word(game, bytes + 4u); at += 2u) {
                    if (u8_at(game, at + 1u) == wanted) {
                        found_byte = true;
                        break;
                    }
                }
                if (!found_byte) {
                    put16(game, frame.at(0x02u), u16_at(game, source));
                    put8(game, frame.at(0x03u), wanted);
                    u32 cursor = word(game, bytes + 4u);
                    if (cursor != word(game, bytes + 8u)) {
                        if (cursor != 0u) {
                            put8(game, cursor, u8_at(game, frame.at(0x02u)));
                            put8(game, cursor + 1u, u8_at(game, frame.at(0x03u)));
                            cursor = word(game, bytes + 4u);
                        }
                        put(game, bytes + 4u, cursor + 2u);
                    } else {
                        call_address(game, grow, {bytes, cursor, frame.at(0x02u)});
                    }
                    appended = 1u;
                }
            }
            entries_end = word(game, table + 4u);
        }
    }
    const u32 result = frame.at(4u);
    adhoc_new_integer_object(game, result, appended);
    if (target != result) gt_core_holder_reset(game, target, word(game, result));
    gt_core_holder_destroy(game, result);
    // Release the string at sp + 0x10 (flag byte at sp + 1).
    const u32 text2 = word(game, frame.at(0x10u));
    if (text2 - 0xCu != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, text2 - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, text2 - 0xCu);
        }
    }
    // Release the string at sp + 0xC (flag byte at sp + 0).
    const u32 text1 = word(game, frame.at(0x0Cu));
    if (text1 - 0xCu != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, text1 - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, text1 - 0xCu);
        }
    }
}

// Tail-calls 0x08838DCC with a0 = 1, a1 = 0xFFFF (v0 holds 1 when the callee starts).
GT_FUNCTION(0x08838E1Cu, func_08838E1C, Word, (Game &game)) {
    return func_08838DCC(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08839D78 with a0 = the word at 0x08CE2C14 (v0 holds the address 0x08CE0000).
GT_FUNCTION(0x08839FD0u, func_08839FD0, Word, (Game &game)) {
    return func_08839D78(game, word(game, 0x08CE2C14u));
}

} // namespace gt::game
