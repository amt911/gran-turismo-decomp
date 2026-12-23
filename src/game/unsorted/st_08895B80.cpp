// Structured rewrites of functions from 08895B80 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08895B80 {

using namespace gt::game::structured;

// Initialises `self` from `source` (a0, a1) and a second value (a2): clears the two parts of the record at self+0x1C and the
// fields of the block at self+0x28, whose two pointers go to source+0x20. Returns self+0x28.
void func_08895B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = word(rt, self + 0x1Cu);
    put(rt, self + 4u, value);
    put(rt, self, source);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    call(rt, ctx, 0x0892B440u, {record});
    call(rt, ctx, 0x0892B440u, {record + 0x20u});
    put(rt, record + 0x40u, 0u);
    put(rt, self + 0x24u, 0u);
    put8(rt, self + 0x18u, 0u);
    put(rt, self + 0x28u, source + 0x20u);
    put(rt, self + 0x2Cu, source + 0x20u);
    put(rt, self + 0x34u, 0u);
    put8(rt, self + 0x30u, 0u);
    give(ctx, self + 0x28u);
}

// Gives the object (a0) a new 0x44-byte record at +0x1C, builds the static pair at 0x08D75EE0 on the first use and links it at
// +0x20, then resets the other fields. Returns the word at +0x28.
void func_08895D88(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 record = call(rt, ctx, 0x08B62344u, {0x44u});
    call(rt, ctx, 0x0892B440u, {record});
    call(rt, ctx, 0x0892B440u, {record + 0x20u});
    put(rt, record + 0x40u, 0u);
    put(rt, object + 0x1Cu, record);
    const u32 guard = 0x08D75ED8u;
    const u32 pair = 0x08D75EE0u;
    if (s8_at(rt, guard) == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            put(rt, pair, 0x08CC1F30u);
            give(ctx, 0x08CC1F30u);
            call(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    const u32 list = object + 0x28u;
    put(rt, object + 0x20u, pair);
    call(rt, ctx, 0x08B1C920u, {list});
    const u32 head = word(rt, object + 0x28u);
    put(rt, object + 0x14u, 0u);
    put(rt, object + 4u, 0u);
    put(rt, object, 0u);
    put(rt, object + 8u, 0u);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x24u, 0u);
    put8(rt, object + 0x18u, 0u);
    put(rt, list + 4u, head);
    put(rt, list + 0xCu, 0u);
    put8(rt, list + 8u, 0u);
    give(ctx, head);
}

// Passes `value` (a1) on for the object (a0). With the byte at +0xF0 clear, to 0x0892B440 when virtual +0x24 returns zero. With
// it set, counts at +0xF4 and, by the state at +0xEC, waits for the part at +0xB4 before going on.
void func_0889608C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    bool finish = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (u8_at(rt, object + 0xF0u) == 0u) {
            if (call_virtual(rt, ctx, object, 0x24u, {object, value}) != 0u) return;
        } else {
            const u32 count = word(rt, object + 0xF4u) + 1u;
            const u32 state = word(rt, object + 0xECu);
            put(rt, object + 0xF4u, count);
            give(ctx, count);
            if (state == 0u) {
                if (call(rt, ctx, 0x08895A88u, {object + 0xB4u, value}) != 0u) return;
                finish = true;
            } else {
                give(ctx, 1u);
                if (state != 1u) return;
                if (call(rt, ctx, 0x08895544u, {object + 0xB4u, value}) != 0u) return;
                put8(rt, object + 0xF1u, state);
                put8(rt, object + 0xF0u, 0u);
            }
        }
    }
    if (finish) {
        const u32 count = word(rt, object + 0xF4u);
        put8(rt, object + 0xF0u, 0u);
        tail_call(ctx, 0x08894E8Cu, {object + 0xB4u, count});
        return;
    }
    tail_call(ctx, 0x0892B440u, {value});
}

// Converts `source` (a2) with 0x0894D934 for `owner` (a0), hands the result and a local buffer to virtual +0xC of `object` (a1),
// then gives the buffer to 0x0894D9A0. Returns what the virtual call returned.
void func_08898744(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 converted = call(rt, ctx, 0x0894D934u, {owner, source, source});
    const u32 result = call_virtual(rt, ctx, object, 0xCu, {object, converted, frame.at(0u)});
    call(rt, ctx, 0x0894D9A0u, {owner, source, frame.at(0u)});
    give(ctx, result);
}

// Sends requests built on the stack for `self` (a0): one through the object at +0x3C (value a1 is stored in the object at +0x38),
// then, if there is a listener at +0x40, a larger one with a3 and the four words of the item *a2 points to.
void func_08898918(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 reference = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 record = frame.at(0u);
    if (word(rt, self + 0x3Cu) != 0u) {
        const u32 target = word(rt, self + 0x38u);
        if (target != 0u) {
            put(rt, target + 0x10u, value);
            const u32 first = call(rt, ctx, 0x088CBFD4u, {self, value, reference, extra});
            call(rt, ctx, 0x088CB44Cu, {first, word(rt, self + 0x38u)});
            const u32 second = call(rt, ctx, 0x088CA548u);
            call(rt, ctx, 0x088C97C4u, {second, word(rt, self + 0x38u)});
            const u32 subject = word(rt, self + 0x38u);
            for (u32 offset = 0u; offset < 0x14u; offset += 4u) put(rt, record + offset, 0u);
            call(rt, ctx, 0x088C4D5Cu, {subject, record});
            if (reference != 0u) {
                const u32 item = word(rt, reference);
                if (item != 0u) put(rt, record + 4u, word(rt, item + 4u));
            }
            const u32 holder = word(rt, self + 0x3Cu);
            call_virtual(rt, ctx, holder, 0xCu, {holder, record});
        }
    }
    const u32 listener = word(rt, self + 0x40u);
    give(ctx, listener);
    if (listener == 0u) return;
    const u32 enabled = call(rt, ctx, 0x088B1330u);
    give(ctx, 1u);
    if (enabled != 0u) {
        const u32 object = call(rt, ctx, 0x088B1330u);
        const u32 table = word(rt, object);
        const u32 target = word(rt, self + 0x38u);
        const u32 method = word(rt, table + 0x10u);
        call_pointer(rt, ctx, method, {object, target != 0u ? target + 8u : 0u});
        give(ctx, 1u);
    }
    put(rt, record + 0x10u, 1u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, record + offset, 0u);
    for (u32 offset = 0x14u; offset < 0x24u; offset += 4u) put(rt, record + offset, 0u);
    const u32 target = word(rt, self + 0x38u);
    const u32 holder = word(rt, self + 0x3Cu);
    put(rt, record + 0xCu, extra);
    put(rt, record, holder);
    put(rt, record + 4u, target != 0u ? target + 8u : 0u);
    put(rt, record + 8u, target != 0u ? target + 0xCu : 0u);
    if (reference != 0u) {
        const u32 item = word(rt, reference);
        if (item != 0u) {
            for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, record + 0x14u + offset, word(rt, item + 8u + offset));
        }
    }
    const u32 receiver = word(rt, self + 0x40u);
    call_virtual(rt, ctx, receiver, 8u, {receiver, record});
}

// Refreshes `self` (a0): asks the object at +0x40 about its four entries, then updates the 4x2 cells of self and, for each of
// its four attribute slots of type 1, hands the attribute to the object at +0x40.
void func_08898AB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x088B1330u, {self}) != 0u) {
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 object = word(rt, self + 0x40u);
            if (call_virtual(rt, ctx, object, 0x1Cu, {object, i}) != 0u) {
                call(rt, ctx, 0x08898744u, {word(rt, self + 0x34u), word(rt, self + 0x40u), i});
            }
        }
    }
    const u32 object = word(rt, self + 0x40u);
    call_virtual(rt, ctx, object, 0x18u, {object});
    for (u32 row = 0u; row < 4u; ++row) {
        for (u32 column = 0u; column < 2u; ++column) {
            const u32 cell = call(rt, ctx, 0x088F8CC0u, {self, row, column});
            if (cell != 0u) call(rt, ctx, 0x08898EB0u, {cell});
        }
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 entry = call(rt, ctx, 0x088F8D58u, {self, index});
        if (entry == 0u) continue;
        const u32 handler = entry + 0x20u;
        if (call(rt, ctx, guest::type, {handler}) != 1u) continue;
        const u32 found = call(rt, ctx, 0x0889854Cu, {self, index});
        const u32 receiver = word(rt, self + 0x40u);
        const u32 attribute = call(rt, ctx, 0x088970E0u, {handler});
        call(rt, ctx, 0x088984E4u, {receiver, index, attribute, found});
    }
}

// Sends the entry `key` (a1) of `self` (a0) to the object at +0x40 as a four-word record, then, when 0x088F8AA4 counts
// something for the key, hands it the type 1 attribute.
void func_08898C10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, self + 0x40u);
    give(ctx, object);
    if (object != 0u) {
        const u32 converted = call(rt, ctx, 0x08898744u, {word(rt, self + 0x34u), object, key});
        put(rt, frame.at(8u), 0xFFFFFFFFu);
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        put(rt, frame.at(0xCu), 0u);
        give(ctx, 0xFFFFFFFFu);
        const u32 first = call(rt, ctx, 0x0894CF58u, {word(rt, self + 0x34u), key});
        put(rt, frame.at(0u), first);
        const u32 second = call(rt, ctx, 0x0894CFB8u, {word(rt, self + 0x34u), key});
        const u32 receiver = word(rt, self + 0x40u);
        put(rt, frame.at(4u), second);
        put(rt, frame.at(0xCu), converted);
        put(rt, frame.at(8u), key);
        call_virtual(rt, ctx, receiver, 0x10u, {receiver, key, frame.at(0u), receiver});
    }
    const s32 count = signed_of(call(rt, ctx, 0x088F8AA4u, {self, key}));
    const u32 listener = word(rt, self + 0x40u);
    give(ctx, listener);
    if (listener == 0u || count <= 0) return;
    const u32 entry = call(rt, ctx, 0x088F8D58u, {self, key});
    if (entry == 0u) return;
    const u32 handler = entry + 0x20u;
    if (call(rt, ctx, guest::type, {handler}) != 1u) return;
    const u32 attribute = call(rt, ctx, 0x088970E0u, {handler});
    const u32 found = call(rt, ctx, 0x0889854Cu, {self, key});
    call(rt, ctx, 0x088984E4u, {word(rt, self + 0x40u), key, attribute, found});
}

// Looks up an object from the word at +0xC of a0 and asks its virtual +0x78 for a word and a byte; when it answers non-zero,
// stores them in `output` (a2). Returns that answer, or 0.
void func_0889947C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 output = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x088F8D58u, {word(rt, self + 0xCu), second, output});
    u32 result = 0u;
    if (object != 0u) {
        result = call_virtual(rt, ctx, object, 0x78u, {object, frame.at(4u), frame.at(0u)});
        if (result != 0u) {
            call(rt, ctx, 0x089518F4u, {output, word(rt, frame.at(4u))});
            call(rt, ctx, 0x08951904u, {output, u8_at(rt, frame.at(0u))});
        }
    }
    give(ctx, result);
}

// Draws the widget of the object at +0xB84 of a0 with the graphics context a1: clips to a centred box at the top of the
// viewport, lets the widget draw itself, then restores the state and draws the left, right and bottom edges of the box.
void func_0889973C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 graphics = argument(ctx, 1);
    if (word(rt, self + 0xB84u) == 0u) {
        give(ctx, 0u);
        return;
    }
    GuestFrame frame(ctx, 0xE0u);
    const u32 viewport = frame.at(0u);
    const u32 saved_matrix = frame.at(0x10u);
    const u32 matrix = frame.at(0x50u);
    const u32 first_state = call(rt, ctx, 0x08AF2924u, {graphics});
    const u32 second_state = call(rt, ctx, 0x08AF2834u, {graphics});
    const u32 third_state = call(rt, ctx, 0x08AF2840u, {graphics});
    call(rt, ctx, 0x08AF284Cu, {graphics, 0u});
    call(rt, ctx, 0x08AF2858u, {graphics, 0u});
    call(rt, ctx, 0x08B56A00u, {1u});
    call(rt, ctx, 0x08B567F4u, {matrix});
    float scale = float_at(rt, matrix) * float_of(0x3FE38E39u);  // 16 / 9
    scale = scale / float_at(rt, matrix + 0x14u);
    const float margin_ratio = float_of(0x3DF5C28Fu);  // 0.12
    scale = scale * float_of(0x3EB33333u);             // 0.35
    call(rt, ctx, 0x08B551D0u, {viewport, viewport + 4u, viewport + 8u, viewport + 0xCu});
    const float full_width = static_cast<float>(s32_at(rt, viewport + 8u));
    const float full_height = static_cast<float>(s32_at(rt, viewport + 0xCu));
    const u32 x = word(rt, viewport), y = word(rt, viewport + 4u);
    const u32 width = x + static_cast<u32>(gt::trunc_word(psp_mul(scale, full_width)));
    u32 left = x + static_cast<u32>(gt::trunc_word(psp_mul(scale * -0.5f + 0.5f, full_width)));
    const u32 height = y + static_cast<u32>(gt::trunc_word(full_height * margin_ratio));
    const u32 top = y;
    give(ctx, 0u);
    call(rt, ctx, 0x08B58A54u, {left, top, width, height});
    call(rt, ctx, 0x08B58978u, {left, top, width, height});
    u32 bottom = top + height;
    const u32 right = left + width;
    call(rt, ctx, 0x08B562E0u, {}, {(margin_ratio / scale) * 2.5f, 2.5f, 1.0f});
    call(rt, ctx, 0x08B540E0u, {}, {float_of(0x3DAC0831u)});  // 0.084
    call(rt, ctx, 0x08B56A00u, {0u});
    call(rt, ctx, 0x08B587F8u, {1u});
    call(rt, ctx, 0x08B567F4u, {saved_matrix});
    call(rt, ctx, 0x08B56510u);
    call(rt, ctx, 0x08B562E0u, {}, {1.0f, 1.0f, -1.0f});
    call(rt, ctx, 0x08B566BCu, {saved_matrix});
    call(rt, ctx, 0x08AF2930u, {graphics, 2u});
    call(rt, ctx, 0x08B58218u, {4u});
    const u32 widget = word(rt, self + 0xB84u);
    call_virtual(rt, ctx, widget, 0u, {widget, graphics});
    call(rt, ctx, 0x08B587F8u, {0u});
    call(rt, ctx, 0x08B58874u, {0x70u});
    call(rt, ctx, 0x08B58A74u, {1u});
    call(rt, ctx, 0x08B581BCu, {}, {0.0f});
    call(rt, ctx, 0x08B58218u, {4u});
    call(rt, ctx, 0x08B581BCu, {}, {1.0f});
    call(rt, ctx, 0x08B540E0u, {}, {1.0f});
    call(rt, ctx, 0x08B58A54u,
         {word(rt, viewport), word(rt, viewport + 4u), word(rt, viewport + 8u), word(rt, viewport + 0xCu)});
    call(rt, ctx, 0x08B58978u,
         {word(rt, viewport), word(rt, viewport + 4u), word(rt, viewport + 8u), word(rt, viewport + 0xCu)});
    call(rt, ctx, 0x08AFBF3Cu);
    call(rt, ctx, 0x08B54FB8u, {2u});
    call(rt, ctx, 0x08B5A838u, {}, {0.0f, 0.0f, 0.0f, 1.0f});
    call(rt, ctx, 0x08B5547Cu, {left, bottom, left, top});
    call(rt, ctx, 0x08B5547Cu, {right - 1u, bottom, right - 1u, top});
    bottom -= 1u;
    call(rt, ctx, 0x08B5547Cu, {left, bottom, right, bottom});
    call(rt, ctx, 0x08AF2930u, {graphics, first_state});
    call(rt, ctx, 0x08AF284Cu, {graphics, second_state});
    call(rt, ctx, 0x08AF2858u, {graphics, third_state});
    call(rt, ctx, 0x08AF2864u, {graphics});
}

// Resets the four 0xD4-byte slots of the object (a0) from +0x78, loads them with 0x0889B1FC, then sets up and draws each of them
// for the owner (a1).
void func_0889B394(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 slot = object + 0x78u + i * 0xD4u;
        put(rt, slot + 0xCCu, 0xFFFFFFFFu);
        put8(rt, slot + 0xD0u, 0u);
        put8(rt, slot + 0xD1u, 0u);
    }
    call(rt, ctx, 0x0889B1FCu, {object, owner});
    const u32 source = word(rt, object + 0x58u);
    const u32 handle = source != 0u ? word(rt, source + 0x10u) : 0u;
    u32 slot = object + 0x70u;
    for (u32 index = 0u; index < 4u; ++index, slot += 0xD4u) {
        call(rt, ctx, 0x08B569A0u);
        call(rt, ctx, 0x0889AB88u, {owner, index, handle});
        call(rt, ctx, 0x08899D84u, {owner, index});
        give(ctx, index & 1u);
        if ((index & 1u) != 0u) call(rt, ctx, 0x08B5606Cu, {}, {180.0f});
        call(rt, ctx, 0x08B567F4u, {slot + 0x14u});
        const u32 tilted = u8_at(rt, slot + 0xDAu);
        give(ctx, tilted);
        if (tilted != 0u) call(rt, ctx, 0x08B562E0u, {}, {1.0f, 1.0f, -1.0f});
        call(rt, ctx, 0x08B567F4u, {slot + 0x54u});
        call(rt, ctx, 0x08B56940u);
    }
}

} // namespace st_08895B80
} // namespace gt::game

GT_DECOMP(0x08895B80u, gt::game::st_08895B80::func_08895B80, gt::ReturnKind::Word);
GT_DECOMP(0x08895D88u, gt::game::st_08895B80::func_08895D88, gt::ReturnKind::Word);
GT_DECOMP(0x0889608Cu, gt::game::st_08895B80::func_0889608C, gt::ReturnKind::Word);
GT_DECOMP(0x08898744u, gt::game::st_08895B80::func_08898744, gt::ReturnKind::Word);
GT_DECOMP(0x08898918u, gt::game::st_08895B80::func_08898918, gt::ReturnKind::Word);
GT_DECOMP(0x08898AB4u, gt::game::st_08895B80::func_08898AB4, gt::ReturnKind::Word);
GT_DECOMP(0x08898C10u, gt::game::st_08895B80::func_08898C10, gt::ReturnKind::Word);
GT_DECOMP(0x0889947Cu, gt::game::st_08895B80::func_0889947C, gt::ReturnKind::Word);
GT_DECOMP(0x0889973Cu, gt::game::st_08895B80::func_0889973C, gt::ReturnKind::Word);
GT_DECOMP(0x0889B394u, gt::game::st_08895B80::func_0889B394, gt::ReturnKind::Word);
