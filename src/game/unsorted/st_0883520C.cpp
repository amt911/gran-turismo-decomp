// Structured rewrites of functions from 0883520C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883520C {

using namespace gt::game::structured;

// Tail-calls 0x088351BC with a0 = 1, a1 = 0xFFFF (v0 holds 1 when the callee starts).
void func_0883520C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 1u);
    tail_call(ctx, 0x088351BCu, {1u, 0xFFFFu});
}

// Tail-calls 0x088357A0 with a0 = the word at 0x08CE2BA8 (v0 holds the address 0x08CE0000).
void func_08835928(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x088357A0u, {word(rt, 0x08CE2BA8u)});
}

// Tail-calls 0x088359E8 with a0 = 1, a1 = 0xFFFF (v0 holds 1 when the callee starts).
void func_08835A94(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 1u);
    tail_call(ctx, 0x088359E8u, {1u, 0xFFFFu});
}

// Tail-calls 0x08836544 with a0 = the word at 0x08CE2BC4 (v0 holds the address 0x08CE0000).
void func_08836838(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x08836544u, {word(rt, 0x08CE2BC4u)});
}

// Dispatches on a0: 1..7 (a0 - 1 unsigned below 7) calls 0x08B18A08 with a0 - 1, 8..15 calls 0x08B18A18 with a0 - 8,
// anything else calls 0x08B18A28 with no argument. v0 is that call's result, or the word at 0x08CDC60C when it is zero.
void func_088374A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = selector - 1u;
    const u32 second = selector - 8u;
    if (first < 7u) {
        call(rt, ctx, 0x08B18A08u, {first});
    } else if (second < 8u) {
        call(rt, ctx, 0x08B18A18u, {second});
    } else {
        call(rt, ctx, 0x08B18A28u);
    }
    if (given(ctx) == 0u) give(ctx, word(rt, 0x08CDC60Cu));
}

// Tail-calls 0x08837518 with a0 = 1, a1 = 0xFFFF (v0 holds 1 when the callee starts).
void func_08837568(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 1u);
    tail_call(ctx, 0x08837518u, {1u, 0xFFFFu});
}

// Tail-calls 0x08837BEC with a0 = the word at 0x08CE2BF8 (v0 holds the address 0x08CE0000).
void func_08837DA4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x08837BECu, {word(rt, 0x08CE2BF8u)});
}

// a0 = an object, a1 = pointer to a holder word, a2 = a parameter. a0's virtual slot +0x10(a0, a2) gives an object whose
// +4 field is a container of 0x10-byte elements; per element the halfword at +0 becomes a string (0x08A85B1C) that the
// holder's slot 0x9C converts into a second holder (sp + 0x2C). Per 0x1C-byte sub-element of the element's +4 range that
// holder's slot 0x9C is called again (string from 0x088374A8 / 0x08B85EB8 / 0x08A6D2D4) and its answer's slot 0x3C
// supplies the bytes stored into the 2-byte entries of the sub-element's +4 and +0x10 ranges. v0 is the container's end.
void func_08837DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 argument_word = argument(ctx, 1);
    const u32 parameter = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    put(rt, frame.at(0x50u), argument_word);
    const u32 result = call_virtual(rt, ctx, self, 0x10u, {self, parameter});
    const u32 container = word(rt, result + 4u);
    put(rt, frame.at(0x4Cu), container);
    u32 element = word(rt, container);
    if (element == word(rt, container + 4u)) {
        give(ctx, element);
        return;
    }
    put(rt, frame.at(0x40u), element);
    for (;;) {
        const u32 sub_range = element + 4u;
        put(rt, frame.at(0x48u), sub_range);
        const u32 selector = u16_at(rt, element);
        const u32 holder = word(rt, word(rt, frame.at(0x50u)));
        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BA2Cu});
        const u32 holder_table = word(rt, holder);
        const u32 holder_slot = word(rt, holder_table + 0x9Cu);
        call(rt, ctx, guest::new_integer_object, {frame.at(0x28u), selector});
        call_pointer(rt, ctx, holder_slot, {frame.at(0x2Cu), holder, frame.at(0x28u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x28u)});
        u32 sub_holder = word(rt, frame.at(0x2Cu));
        u32 cursor = word(rt, sub_range);
        if (sub_holder != 0u && word(rt, element + 8u) != cursor) {
            put(rt, frame.at(0x44u), cursor);
            for (;;) {
                const u32 name = word(rt, cursor);
                if (sub_holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BA2Cu});
                const u32 sub_slot = word(rt, word(rt, sub_holder) + 0x9Cu);
                const u32 converted = call(rt, ctx, 0x088374A8u, {name});
                call(rt, ctx, 0x08B85EB8u, {frame.at(0x20u), converted, frame.at(0x05u)});
                call(rt, ctx, 0x08A6D2D4u, {frame.at(0x24u), frame.at(0x20u)});
                call_pointer(rt, ctx, sub_slot, {frame.at(0x30u), sub_holder, frame.at(0x24u)});
                call(rt, ctx, guest::holder_destroy, {frame.at(0x24u)});
                // Release the conversion text at sp + 0x20 (flag byte at sp + 2).
                const u32 text = word(rt, frame.at(0x20u));
                if (text - 0xCu != 0x08D74FD0u) {
                    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
                        call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0x02u)});
                    }
                }
                const u32 first_holder = word(rt, frame.at(0x30u));
                if (first_holder == 0u) {
                    call(rt, ctx, guest::holder_destroy, {frame.at(0x30u)});
                } else {
                    const u32 first_table = word(rt, first_holder);
                    const u32 first_slot = word(rt, first_table + 0x9Cu);
                    call(rt, ctx, 0x08B85EB8u, {frame.at(0x18u), 0x08C9BB38u, frame.at(0x04u)});
                    call(rt, ctx, 0x08A6D2D4u, {frame.at(0x1Cu), frame.at(0x18u)});
                    call_pointer(rt, ctx, first_slot, {frame.at(0x38u), first_holder, frame.at(0x1Cu)});
                    call(rt, ctx, guest::holder_destroy, {frame.at(0x1Cu)});
                    const u32 first_text = word(rt, frame.at(0x18u));
                    if (first_text - 0xCu != 0x08D74FD0u) {
                        if (signed_of(call(rt, ctx, 0x08B60804u, {first_text - 4u, 0xFFFFFFFFu})) <= 0) {
                            call(rt, ctx, 0x08B8542Cu, {first_text - 0xCu, frame.at(0x01u)});
                        }
                    }
                    u32 second_holder = word(rt, frame.at(0x38u));
                    if (second_holder != 0u && word(rt, cursor + 4u) != word(rt, cursor + 8u)) {
                        for (u32 entry = word(rt, cursor + 4u);;) {
                            if (second_holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BA2Cu});
                            const u32 slot = word(rt, word(rt, second_holder) + 0x9Cu);
                            call(rt, ctx, guest::new_integer_object, {frame.at(0x14u), u8_at(rt, entry + 1u)});
                            call_pointer(rt, ctx, slot, {frame.at(0x34u), second_holder, frame.at(0x14u)});
                            call(rt, ctx, guest::holder_destroy, {frame.at(0x14u)});
                            const u32 writer = word(rt, frame.at(0x34u));
                            if (writer != 0u) {
                                put8(rt, entry, call_virtual(rt, ctx, writer, 0x3Cu, {writer}));
                            }
                            call(rt, ctx, guest::holder_destroy, {frame.at(0x34u)});
                            entry += 2u;
                            if (word(rt, cursor + 8u) == entry) break;
                            second_holder = word(rt, frame.at(0x38u));
                        }
                    }
                    call(rt, ctx, guest::holder_destroy, {frame.at(0x38u)});
                    const u32 again = word(rt, frame.at(0x30u));
                    if (again == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BA2Cu});
                    const u32 again_table = word(rt, again);
                    const u32 again_slot = word(rt, again_table + 0x9Cu);
                    call(rt, ctx, 0x08B85EB8u, {frame.at(0x0Cu), 0x08C9BB40u, frame.at(0x03u)});
                    call(rt, ctx, 0x08A6D2D4u, {frame.at(0x10u), frame.at(0x0Cu)});
                    call_pointer(rt, ctx, again_slot, {frame.at(0x34u), again, frame.at(0x10u)});
                    call(rt, ctx, guest::holder_destroy, {frame.at(0x10u)});
                    const u32 again_text = word(rt, frame.at(0x0Cu));
                    if (again_text - 0xCu != 0x08D74FD0u) {
                        if (signed_of(call(rt, ctx, 0x08B60804u, {again_text - 4u, 0xFFFFFFFFu})) <= 0) {
                            call(rt, ctx, 0x08B8542Cu, {again_text - 0xCu, frame.at(0x00u)});
                        }
                    }
                    u32 last_holder = word(rt, frame.at(0x34u));
                    if (last_holder != 0u && word(rt, cursor + 0x14u) != word(rt, cursor + 0x10u)) {
                        for (u32 entry = word(rt, cursor + 0x10u);;) {
                            if (last_holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BA2Cu});
                            const u32 slot = word(rt, word(rt, last_holder) + 0x9Cu);
                            call(rt, ctx, guest::new_integer_object, {frame.at(0x08u), u8_at(rt, entry + 1u)});
                            call_pointer(rt, ctx, slot, {frame.at(0x38u), last_holder, frame.at(0x08u)});
                            call(rt, ctx, guest::holder_destroy, {frame.at(0x08u)});
                            const u32 writer = word(rt, frame.at(0x38u));
                            if (writer != 0u) {
                                put8(rt, entry, call_virtual(rt, ctx, writer, 0x3Cu, {writer}));
                            }
                            call(rt, ctx, guest::holder_destroy, {frame.at(0x38u)});
                            entry += 2u;
                            if (word(rt, cursor + 0x14u) == entry) break;
                            last_holder = word(rt, frame.at(0x34u));
                        }
                    }
                    call(rt, ctx, guest::holder_destroy, {frame.at(0x34u)});
                    call(rt, ctx, guest::holder_destroy, {frame.at(0x30u)});
                }
                const u32 range_end = word(rt, word(rt, frame.at(0x48u)) + 4u);
                const u32 next = word(rt, frame.at(0x44u)) + 0x1Cu;
                put(rt, frame.at(0x44u), next);
                if (range_end == next) break;
                sub_holder = word(rt, frame.at(0x2Cu));
                cursor = next;
            }
        }
        call(rt, ctx, guest::holder_destroy, {frame.at(0x2Cu)});
        const u32 end = word(rt, word(rt, frame.at(0x4Cu)) + 4u);
        element = word(rt, frame.at(0x40u)) + 0x10u;
        put(rt, frame.at(0x40u), element);
        give(ctx, end);
        if (element == end) return;
    }
}

// a0 = value, a1 = pointer to a holder word. value = 0x08837498(a0, 0); the object *a1 (checked via 0x08A5BB7C with
// 0x08C9BA2C) converts an empty string (0x08A85B1C) through slot 0x9C into sp + 4, then 0x08837DB0(value, sp + 4, 0).
void func_088382DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = call(rt, ctx, 0x08837498u, {self, 0u});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BA2Cu});
    const u32 slot = word(rt, word(rt, object) + 0x9Cu);
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), 0u});
    call_pointer(rt, ctx, slot, {frame.at(4u), object, frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, 0x08837DB0u, {value, frame.at(4u), 0u});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// a0 = target holder word, a1 = key, a2 = mode, a3 = holder of five objects. Nothing when mode < 5. object0's slot 0x3C
// gives a selector, object1 and object3 convert strings (slot 0xC) into sp + 0xC and sp + 0x10, object2's slot 0x3C gives
// a second key, 0x08B35FD8(sp + 0x10, 0x08C9BB38) a flag, object4's slot 0x3C the wanted byte. 0x088378F0(sp + 8, key) and
// 0x08837498(temp, 0) give an owner whose slot 0x10(owner, second) gives a table of 0x10-byte entries {halfword, vector of
// 0x1C-byte records {name, bytes +4, bytes +0x10}}; for each entry with the selector and each record whose
// 0x088374A8(name) equals the string at sp + 0xC, the byte vector (at +0x10 if the flag, else +4) gets a 2-byte element
// {halfword from 0x08CDC610/0x08CDC614, wanted} appended when missing (inline or 0x08B8D028/0x08B8D1C8 when full).
// 0x08A85B1C(sp + 4, appended) is assigned to target (0x08A5BAD8) and destroyed, then both strings are released.
void func_08838990(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    if (signed_of(mode) < 5) return;
    const u32 object0 = word(rt, holder);
    if (object0 == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BA2Cu});
    const u32 selector = call_virtual(rt, ctx, object0, 0x3Cu, {object0});
    const u32 object1 = word(rt, holder + 4u);
    if (object1 == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BA2Cu});
    call_virtual(rt, ctx, object1, 0xCu, {frame.at(0x0Cu), object1});
    const u32 object2 = word(rt, holder + 8u);
    if (object2 == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BA2Cu});
    const u32 second = call_virtual(rt, ctx, object2, 0x3Cu, {object2});
    const u32 object3 = word(rt, holder + 0x0Cu);
    if (object3 == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BA2Cu});
    call_virtual(rt, ctx, object3, 0xCu, {frame.at(0x10u), object3});
    const u32 flag = call(rt, ctx, 0x08B35FD8u, {word(rt, frame.at(0x10u)), 0x08C9BB38u});
    const u32 object4 = word(rt, holder + 0x10u);
    if (object4 == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BA2Cu});
    const u32 wanted = call_virtual(rt, ctx, object4, 0x3Cu, {object4});
    call(rt, ctx, 0x088378F0u, {frame.at(0x08u), key});
    const u32 built = word(rt, frame.at(0x08u));
    if (built == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BAB4u});
    const u32 owner = call(rt, ctx, 0x08837498u, {built, 0u});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x08u)});
    const u32 found = call_virtual(rt, ctx, owner, 0x10u, {owner, second});
    const u32 table = word(rt, found + 4u);
    const u32 entries = word(rt, table);
    u32 entries_end = word(rt, table + 4u);
    u32 appended = 0u;
    if (entries != entries_end) {
        for (u32 entry = entries; entry != entries_end; entry += 0x10u) {
            if (u16_at(rt, entry) != selector) continue;
            const u32 list = entry + 4u;
            u32 records_end = word(rt, entry + 8u);
            for (u32 record = word(rt, list); record != records_end; record += 0x1Cu) {
                const u32 name = call(rt, ctx, 0x088374A8u, {word(rt, record)});
                if (call(rt, ctx, guest::strcmp, {name, word(rt, frame.at(0x0Cu))}) != 0u) continue;
                const u32 bytes = flag != 0u ? record + 0x10u : record + 4u;
                const u32 source = flag != 0u ? 0x08CDC610u : 0x08CDC614u;
                const u32 grow = flag != 0u ? 0x08B8D028u : 0x08B8D1C8u;
                bool found_byte = false;
                for (u32 at = word(rt, bytes); at != word(rt, bytes + 4u); at += 2u) {
                    if (u8_at(rt, at + 1u) == wanted) {
                        found_byte = true;
                        break;
                    }
                }
                if (!found_byte) {
                    put16(rt, frame.at(0x02u), u16_at(rt, source));
                    put8(rt, frame.at(0x03u), wanted);
                    u32 cursor = word(rt, bytes + 4u);
                    if (cursor != word(rt, bytes + 8u)) {
                        if (cursor != 0u) {
                            put8(rt, cursor, u8_at(rt, frame.at(0x02u)));
                            put8(rt, cursor + 1u, u8_at(rt, frame.at(0x03u)));
                            cursor = word(rt, bytes + 4u);
                        }
                        put(rt, bytes + 4u, cursor + 2u);
                    } else {
                        call(rt, ctx, grow, {bytes, cursor, frame.at(0x02u)});
                    }
                    appended = 1u;
                }
            }
            entries_end = word(rt, table + 4u);
        }
    }
    const u32 result = frame.at(4u);
    call(rt, ctx, guest::new_integer_object, {result, appended});
    if (target != result) call(rt, ctx, guest::holder_reset, {target, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    // Release the string at sp + 0x10 (flag byte at sp + 1).
    const u32 text2 = word(rt, frame.at(0x10u));
    if (text2 - 0xCu != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {text2 - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {text2 - 0xCu, frame.at(0x01u)});
        }
    }
    // Release the string at sp + 0xC (flag byte at sp + 0).
    const u32 text1 = word(rt, frame.at(0x0Cu));
    if (text1 - 0xCu != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {text1 - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {text1 - 0xCu, frame.at(0x00u)});
        }
    }
}

// Tail-calls 0x08838DCC with a0 = 1, a1 = 0xFFFF (v0 holds 1 when the callee starts).
void func_08838E1C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 1u);
    tail_call(ctx, 0x08838DCCu, {1u, 0xFFFFu});
}

// Tail-calls 0x08839D78 with a0 = the word at 0x08CE2C14 (v0 holds the address 0x08CE0000).
void func_08839FD0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x08839D78u, {word(rt, 0x08CE2C14u)});
}

} // namespace st_0883520C
} // namespace gt::game

GT_DECOMP(0x0883520Cu, gt::game::st_0883520C::func_0883520C, gt::ReturnKind::Word);
GT_DECOMP(0x08835928u, gt::game::st_0883520C::func_08835928, gt::ReturnKind::Word);
GT_DECOMP(0x08835A94u, gt::game::st_0883520C::func_08835A94, gt::ReturnKind::Word);
GT_DECOMP(0x08836838u, gt::game::st_0883520C::func_08836838, gt::ReturnKind::Word);
GT_DECOMP(0x088374A8u, gt::game::st_0883520C::func_088374A8, gt::ReturnKind::Word);
GT_DECOMP(0x08837568u, gt::game::st_0883520C::func_08837568, gt::ReturnKind::Word);
GT_DECOMP(0x08837DA4u, gt::game::st_0883520C::func_08837DA4, gt::ReturnKind::Word);
GT_DECOMP(0x08837DB0u, gt::game::st_0883520C::func_08837DB0, gt::ReturnKind::Word);
GT_DECOMP(0x088382DCu, gt::game::st_0883520C::func_088382DC, gt::ReturnKind::Word);
GT_DECOMP(0x08838990u, gt::game::st_0883520C::func_08838990, gt::ReturnKind::Word);
GT_DECOMP(0x08838E1Cu, gt::game::st_0883520C::func_08838E1C, gt::ReturnKind::Word);
GT_DECOMP(0x08839FD0u, gt::game::st_0883520C::func_08839FD0, gt::ReturnKind::Word);
