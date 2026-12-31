// Structured rewrites of functions from 0883520C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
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
GT_FUNCTION(0x0883520Cu, mRaceFadeActor_enlist_at_start, Word, (Game &game)) {
    return mRaceFadeActor_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x088357A0 with a0 = the word at 0x08CE2BA8 (v0 holds the address 0x08CE0000).
GT_FUNCTION(0x08835928u, mRaceFadeActor_fill_class, Word, (Game &game)) {
    return mRaceFadeActor_register_members(game, g_mracefadeactor_class);
}

// Tail-calls 0x088359E8 with a0 = 1, a1 = 0xFFFF (v0 holds 1 when the callee starts).
GT_FUNCTION(0x08835A94u, mRaceSound_enlist_at_start, Void, (Game &game)) {
    mRaceSound_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08836544 with a0 = the word at 0x08CE2BC4 (v0 holds the address 0x08CE0000).
GT_FUNCTION(0x08836838u, mRaceSound_fill_class, Word, (Game &game)) {
    return mRaceSound_register_members(game, g_mracesound_class);
}

// Dispatches on a0: 1..7 (a0 - 1 unsigned below 7) calls 0x08B18A08 with a0 - 1, 8..15 calls 0x08B18A18 with a0 - 8,
// anything else calls 0x08B18A28 with no argument. v0 is that call's result, or the word at 0x08CDC60C when it is zero.
GT_FUNCTION(0x088374A8u, get_object_by_selector, Word, (Game &game, u32 selector)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    const u32 first = selector - 1u;
    const u32 second = selector - 8u;
    if (first < 7u) {
        answer = (result = func_08B18A08(game, first));
    } else if (second < 8u) {
        answer = (result = func_08B18A18(game, second));
    } else {
        answer = (result = func_08B18A28(game, selector));
    }
    if (answer == 0u) return g_object_selector_fallback;
    return result;
}

// Tail-calls 0x08837518 with a0 = 1, a1 = 0xFFFF (v0 holds 1 when the callee starts).
GT_FUNCTION(0x08837568u, mController_enlist_at_start, Word, (Game &game)) {
    return mController_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08837BEC with a0 = the word at 0x08CE2BF8 (v0 holds the address 0x08CE0000).
GT_FUNCTION(0x08837DA4u, mController_fill_class, Word, (Game &game)) {
    return mController_register_members(game, g_mcontroller_class);
}

// a0 = an object, a1 = pointer to a holder word, a2 = a parameter. a0's virtual slot +0x10(a0, a2) gives an object whose
// +4 field is a container of 0x10-byte elements; per element the halfword at +0 becomes a string (0x08A85B1C) that the
// holder's slot 0x9C converts into a second holder (sp + 0x2C). Per 0x1C-byte sub-element of the element's +4 range that
// holder's slot 0x9C is called again (string from 0x088374A8 / 0x08B85EB8 / 0x08A6D2D4) and its answer's slot 0x3C
// supplies the bytes stored into the 2-byte entries of the sub-element's +4 and +0x10 ranges. v0 is the container's end.
GT_FUNCTION(0x08837DB0u, apply_controller_config, Void, (Game &game, u32 self, u32 argument_word, u32 parameter)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    put(game, frame.at(0x50u), argument_word);
    const Ptr<Object_08837DB0_result> result = call_virtual(game, self, 0x10u, {self, parameter}).v0;
    const Ptr<Object_08837DB0_container> container = result->f4;
    put(game, frame.at(0x4Cu), container);
    Ptr<Object_08837DB0_element> element = container->first_element;
    if (element == container->end) {
        return;
    }
    put(game, frame.at(0x40u), element);
    for (;;) {
        const Ptr<Object_08837DB0_sub_range> sub_range = address_of(element->sub_range);
        put(game, frame.at(0x48u), sub_range);
        const u32 selector = element->selector;
        const Ptr<Object_08837DB0_holder> holder = word(game, word(game, frame.at(0x50u)));
        if (holder == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08837DB0_holder_table> holder_table = holder->holder_table;
        const u32 holder_slot = holder_table->holder_slot;
        adhoc_new_integer_object(game, address_of(local_28), selector);
        call_pointer(game, holder_slot, {address_of(local_2C), holder, address_of(local_28)});
        gt_core_holder_destroy(game, &local_28);
        Ptr<Object_08837DB0_sub_holder> sub_holder = local_2C;
        Ptr<Object_08837DB0_cursor> cursor = sub_range->cursor;
        if (sub_holder != 0u && element->cursor != cursor) {
            put(game, frame.at(0x44u), cursor);
            for (;;) {
                const u32 name = cursor->name;
                if (sub_holder == 0u) gt_core_null_object_check(game);
                const u32 sub_slot = sub_holder->table->f9C;
                const u32 converted = get_object_by_selector(game, name);
                String_from_text(game, pointer_cast<Object_08B85EB8>(&local_20), converted, frame.at(0x05u));
                StringObject_make(game, &local_24, &local_20);
                call_pointer(game, sub_slot, {address_of(local_30), sub_holder, address_of(local_24)});
                gt_core_holder_destroy(game, &local_24);
                // Release the conversion text at sp + 0x20 (flag byte at sp + 2).
                const u32 text = local_20;
                if (text - 0xCu != &g_empty_string_sentinel) {
                    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
                        String_free_block(game, text - 0xCu);
                    }
                }
                const Ptr<Object_08837DB0_first_holder> first_holder = local_30;
                if (first_holder == 0u) {
                    gt_core_holder_destroy(game, &local_30);
                } else {
                    const Ptr<Object_08837DB0_first_table> first_table = first_holder->first_table;
                    const u32 first_slot = first_table->first_slot;
                    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_18), text_08C9BB38, frame.at(0x04u));
                    StringObject_make(game, &local_1C, &local_18);
                    call_pointer(game, first_slot, {frame.at(0x38u), first_holder, address_of(local_1C)});
                    gt_core_holder_destroy(game, &local_1C);
                    const u32 first_text = local_18;
                    if (first_text - 0xCu != &g_empty_string_sentinel) {
                        if (signed_of(exchange_and_add(game, first_text - 4u, 0xFFFFFFFFu)) <= 0) {
                            String_free_block(game, first_text - 0xCu);
                        }
                    }
                    Ptr<Object_08837DB0_second_holder> second_holder = word(game, frame.at(0x38u));
                    if (second_holder != 0u && cursor->first_entry != cursor->f8) {
                        for (Ptr<Object_08837DB0_entry> entry = cursor->first_entry;;) {
                            if (second_holder == 0u) gt_core_null_object_check(game);
                            const u32 slot = second_holder->table->f9C;
                            adhoc_new_integer_object(game, address_of(local_14), entry->f1);
                            call_pointer(game, slot, {address_of(local_34), second_holder, address_of(local_14)});
                            gt_core_holder_destroy(game, &local_14);
                            const u32 writer = local_34;
                            if (writer != 0u) {
                                entry->f0 = call_virtual(game, writer, 0x3Cu, {writer}).v0;
                            }
                            gt_core_holder_destroy(game, &local_34);
                            ++entry;
                            if (cursor->f8 == entry) break;
                            second_holder = word(game, frame.at(0x38u));
                        }
                    }
                    gt_core_holder_destroy(game, frame.at(0x38u));
                    const Ptr<Object_08837DB0_again> again = local_30;
                    if (again == 0u) gt_core_null_object_check(game);
                    const Ptr<Object_08837DB0_again_table> again_table = again->table;
                    const u32 again_slot = again_table->again_slot;
                    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_C), text_08C9BB40, frame.at(0x03u));
                    StringObject_make(game, &local_10, &local_C);
                    call_pointer(game, again_slot, {address_of(local_34), again, address_of(local_10)});
                    gt_core_holder_destroy(game, &local_10);
                    const u32 again_text = local_C;
                    if (again_text - 0xCu != &g_empty_string_sentinel) {
                        if (signed_of(exchange_and_add(game, again_text - 4u, 0xFFFFFFFFu)) <= 0) {
                            String_free_block(game, again_text - 0xCu);
                        }
                    }
                    Ptr<Object_08837DB0_last_holder> last_holder = local_34;
                    if (last_holder != 0u && cursor->second_end != cursor->f10) {
                        for (Ptr<Object_08837DB0_entry_v2> entry = cursor->f10;;) {
                            if (last_holder == 0u) gt_core_null_object_check(game);
                            const u32 slot = last_holder->table->f9C;
                            adhoc_new_integer_object(game, address_of(local_8), entry->f1);
                            call_pointer(game, slot, {frame.at(0x38u), last_holder, address_of(local_8)});
                            gt_core_holder_destroy(game, &local_8);
                            const u32 writer = word(game, frame.at(0x38u));
                            if (writer != 0u) {
                                entry->f0 = call_virtual(game, writer, 0x3Cu, {writer}).v0;
                            }
                            gt_core_holder_destroy(game, frame.at(0x38u));
                            ++entry;
                            if (cursor->second_end == entry) break;
                            last_holder = local_34;
                        }
                    }
                    gt_core_holder_destroy(game, &local_34);
                    gt_core_holder_destroy(game, &local_30);
                }
                const u32 range_end = word(game, word(game, frame.at(0x48u)) + 4u);
                const Ptr<Object_08837DB0_cursor> next = word(game, frame.at(0x44u)) + 0x1Cu;
                put(game, frame.at(0x44u), next);
                if (range_end == next) break;
                sub_holder = local_2C;
                cursor = next;
            }
        }
        gt_core_holder_destroy(game, &local_2C);
        const u32 end = word(game, word(game, frame.at(0x4Cu)) + 4u);
        element = word(game, frame.at(0x40u)) + 0x10u;
        put(game, frame.at(0x40u), element);
        if (element == end) return;
    }
}

// a0 = value, a1 = pointer to a holder word. value = 0x08837498(a0, 0); the object *a1 (checked via 0x08A5BB7C with
// 0x08C9BA2C) converts an empty string (0x08A85B1C) through slot 0x9C into sp + 4, then 0x08837DB0(value, sp + 4, 0).
GT_FUNCTION(0x088382DCu, mController_apply_controller_config_from_holder, Word, (Game &game, Ptr<mController> self, Ptr<Object_088382DC_1> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 value = func_08837498(game, self, 0u);
    const Ptr<Object_088382DC_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 slot = object->f0->f9C;
    adhoc_new_integer_object(game, address_of(local_0), 0u);
    call_pointer(game, slot, {address_of(local_4), object, address_of(local_0)});
    gt_core_holder_destroy(game, &local_0);
    apply_controller_config(game, value, address_of(local_4), 0u);
    return gt_core_holder_destroy(game, &local_4);
}

// a0 = target holder word, a1 = key, a2 = mode, a3 = holder of five objects. Nothing when mode < 5. object0's slot 0x3C
// gives a selector, object1 and object3 convert strings (slot 0xC) into sp + 0xC and sp + 0x10, object2's slot 0x3C gives
// a second key, 0x08B35FD8(sp + 0x10, 0x08C9BB38) a flag, object4's slot 0x3C the wanted byte. 0x088378F0(sp + 8, key) and
// 0x08837498(temp, 0) give an owner whose slot 0x10(owner, second) gives a table of 0x10-byte entries {halfword, vector of
// 0x1C-byte records {name, bytes +4, bytes +0x10}}; for each entry with the selector and each record whose
// 0x088374A8(name) equals the string at sp + 0xC, the byte vector (at +0x10 if the flag, else +4) gets a 2-byte element
// {halfword from 0x08CDC610/0x08CDC614, wanted} appended when missing (inline or 0x08B8D028/0x08B8D1C8 when full).
// 0x08A85B1C(sp + 4, appended) is assigned to target (0x08A5BAD8) and destroyed, then both strings are released.
GT_FUNCTION(0x08838990u, MController_declare, Void, (Game &game, u32 target, u32 key, u32 mode, Ptr<Object_08838990_3> holder)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (signed_of(mode) < 5) return;
    const u32 object0 = holder->object0;
    if (object0 == 0u) gt_core_null_object_check(game);
    const u32 selector = call_virtual(game, object0, 0x3Cu, {object0}).v0;
    const u32 object1 = holder->object1;
    if (object1 == 0u) gt_core_null_object_check(game);
    call_virtual(game, object1, 0xCu, {address_of(local_C), object1});
    const u32 object2 = holder->object2;
    if (object2 == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, object2, 0x3Cu, {object2}).v0;
    const u32 object3 = holder->object3;
    if (object3 == 0u) gt_core_null_object_check(game);
    call_virtual(game, object3, 0xCu, {frame.at(0x10u), object3});
    const u32 flag = gt_libc_strcmp(game, word(game, frame.at(0x10u)), text_08C9BB38);
    const u32 object4 = holder->object4;
    if (object4 == 0u) gt_core_null_object_check(game);
    const u32 wanted = call_virtual(game, object4, 0x3Cu, {object4}).v0;
    mController_holder_from_2(game, &local_8, key);
    const u32 built = local_8;
    if (built == 0u) gt_core_null_object_check(game);
    const u32 owner = func_08837498(game, built, 0u);
    gt_core_holder_destroy(game, &local_8);
    const Ptr<Object_08838990_found> found = call_virtual(game, owner, 0x10u, {owner, second}).v0;
    const Ptr<Object_08838990_table> table = found->table;
    const Ptr<Object_08838990_entries> entries = table->entries;
    u32 entries_end = table->entries_end;
    u32 appended = 0u;
    if (entries != entries_end) {
        for (Ptr<Object_08838990_entries> entry = entries; entry != entries_end; ++entry) {
            if (entry->selector != selector) continue;
            const Ptr<Object_08838990_list> list = address_of(entry->list);
            u32 records_end = entry->records_end;
            for (Ptr<Object_08838990_record> record = list->begin; record != records_end; ++record) {
                const Ptr<u8> name = get_object_by_selector(game, record->selector);
                if (gt_libc_strcmp(game, name, local_C) != 0u) continue;
                const Ptr<Object_08838990_bytes> bytes = flag != 0u ? address_of(record->f10) : address_of(record->default_bytes);
                const Ptr<u16> source = flag != 0u ? data_mcontroller_declare_true_source.address : data_mcontroller_declare_false_source.address;
                const u32 grow = flag != 0u ? 0x08B8D028u : 0x08B8D1C8u;
                bool found_byte = false;
                for (Ptr<Object_08838990_at_> at = bytes->begin; at != bytes->end; ++at) {
                    if (at->f1 == wanted) {
                        found_byte = true;
                        break;
                    }
                }
                if (!found_byte) {
                    put16(game, frame.at(0x02u), *source);
                    put8(game, frame.at(0x03u), wanted);
                    Ptr<Object_08838990_cursor> cursor = bytes->end;
                    if (cursor != bytes->cursor) {
                        if (cursor != 0u) {
                            cursor->f0 = u8_at(game, frame.at(0x02u));
                            cursor->f1 = u8_at(game, frame.at(0x03u));
                            cursor = bytes->end;
                        }
                        bytes->end = cursor + 2u;
                    } else {
                        call_address(game, grow, {bytes, cursor, frame.at(0x02u)});
                    }
                    appended = 1u;
                }
            }
            entries_end = table->entries_end;
        }
    }
    GT_LOCAL(u32, result, 4u);
    adhoc_new_integer_object(game, address_of(result), appended);
    if (target != address_of(result)) gt_core_holder_reset(game, target, result);
    gt_core_holder_destroy(game, &result);
    // Release the string at sp + 0x10 (flag byte at sp + 1).
    const u32 text2 = word(game, frame.at(0x10u));
    if (text2 - 0xCu != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, text2 - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, text2 - 0xCu);
        }
    }
    // Release the string at sp + 0xC (flag byte at sp + 0).
    const u32 text1 = local_C;
    if (text1 - 0xCu != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, text1 - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, text1 - 0xCu);
        }
    }
}

// Tail-calls 0x08838DCC with a0 = 1, a1 = 0xFFFF (v0 holds 1 when the callee starts).
GT_FUNCTION(0x08838E1Cu, mRaceSpec_enlist_at_start, Word, (Game &game)) {
    return mRaceSpec_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08839D78 with a0 = the word at 0x08CE2C14 (v0 holds the address 0x08CE0000).
GT_FUNCTION(0x08839FD0u, mRaceSpec_fill_class, Word, (Game &game)) {
    return mRaceSpec_register_members(game, g_mracespec_class);
}

} // namespace gt::game
