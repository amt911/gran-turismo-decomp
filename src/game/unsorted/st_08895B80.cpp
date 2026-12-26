// Structured rewrites of functions from 08895B80 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08895B80 {

using namespace gt::game::structured;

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

} // namespace st_08895B80
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08895B80;

// Initialises `self` from `source` (a0, a1) and a second value (a2): clears the two parts of the record at self+0x1C and the
// fields of the block at self+0x28, whose two pointers go to source+0x20. Returns self+0x28.
GT_FUNCTION(0x08895B80u, func_08895B80, Void, (Game &game, u32 self, u32 source, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 record = word(game, self + 0x1Cu);
    put(game, self + 4u, value);
    put(game, self, source);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    func_0892B440(game, record);
    func_0892B440(game, record + 0x20u);
    put(game, record + 0x40u, 0u);
    put(game, self + 0x24u, 0u);
    put8(game, self + 0x18u, 0u);
    put(game, self + 0x28u, source + 0x20u);
    put(game, self + 0x2Cu, source + 0x20u);
    put(game, self + 0x34u, 0u);
    put8(game, self + 0x30u, 0u);
}

// Gives the object (a0) a new 0x44-byte record at +0x1C, builds the static pair at 0x08D75EE0 on the first use and links it at
// +0x20, then resets the other fields. Returns the word at +0x28.
GT_FUNCTION(0x08895D88u, func_08895D88, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 record = static_cast<u32>(func_08B62344(game, 0x44u));
    func_0892B440(game, record);
    func_0892B440(game, record + 0x20u);
    put(game, record + 0x40u, 0u);
    put(game, object + 0x1Cu, record);
    const u32 guard = 0x08D75ED8u;
    const u32 pair = 0x08D75EE0u;
    if (s8_at(game, guard) == 0) {
        if (static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
            put(game, pair, 0x08CC1F30u);
            func_08B64494(game, guard);
        }
    }
    const u32 list = object + 0x28u;
    put(game, object + 0x20u, pair);
    func_08B1C920(game, list);
    const u32 head = word(game, object + 0x28u);
    put(game, object + 0x14u, 0u);
    put(game, object + 4u, 0u);
    put(game, object, 0u);
    put(game, object + 8u, 0u);
    put(game, object + 0xCu, 0u);
    put(game, object + 0x24u, 0u);
    put8(game, object + 0x18u, 0u);
    put(game, list + 4u, head);
    put(game, list + 0xCu, 0u);
    put8(game, list + 8u, 0u);
}

// Passes `value` (a1) on for the object (a0). With the byte at +0xF0 clear, to 0x0892B440 when virtual +0x24 returns zero. With
// it set, counts at +0xF4 and, by the state at +0xEC, waits for the part at +0xB4 before going on.
GT_FUNCTION(0x0889608Cu, func_0889608C, Void, (Game &game, u32 object, u32 value)) {
    bool finish = false;
    {
        Frame frame(game, 0x10u);
        if (u8_at(game, object + 0xF0u) == 0u) {
            if (call_virtual(game, object, 0x24u, {object, value}).v0 != 0u) return;
        } else {
            const u32 count = word(game, object + 0xF4u) + 1u;
            const u32 state = word(game, object + 0xECu);
            put(game, object + 0xF4u, count);
            if (state == 0u) {
                if (func_08895A88(game, object + 0xB4u, value) != 0u) return;
                finish = true;
            } else {
                if (state != 1u) return;
                if (func_08895544(game, object + 0xB4u, value) != 0u) return;
                put8(game, object + 0xF1u, state);
                put8(game, object + 0xF0u, 0u);
            }
        }
    }
    if (finish) {
        const u32 count = word(game, object + 0xF4u);
        put8(game, object + 0xF0u, 0u);
        func_08894E8C(game, object + 0xB4u, count);
        return;
    }
    func_0892B440(game, value);
}

// Converts `source` (a2) with 0x0894D934 for `owner` (a0), hands the result and a local buffer to virtual +0xC of `object` (a1),
// then gives the buffer to 0x0894D9A0. Returns what the virtual call returned.
GT_FUNCTION(0x08898744u, func_08898744, Word, (Game &game, u32 owner, u32 object, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 converted = func_0894D934(game, owner, source);
    const u32 result = call_virtual(game, object, 0xCu, {object, converted, frame.at(0u)}).v0;
    func_0894D9A0(game, owner, source, frame.at(0u));
    return result;
}

// Sends requests built on the stack for `self` (a0): one through the object at +0x3C (value a1 is stored in the object at +0x38),
// then, if there is a listener at +0x40, a larger one with a3 and the four words of the item *a2 points to.
GT_FUNCTION(0x08898918u, func_08898918, Word, (Game &game, u32 self, u32 value, u32 reference, u32 extra)) {
    Frame frame(game, 0x40u);
    const u32 record = frame.at(0u);
    if (word(game, self + 0x3Cu) != 0u) {
        const u32 target = word(game, self + 0x38u);
        if (target != 0u) {
            put(game, target + 0x10u, value);
            const u32 first = func_088CBFD4(game);
            func_088CB44C(game, first, word(game, self + 0x38u));
            const u32 second = func_088CA548(game);
            func_088C97C4(game, second, word(game, self + 0x38u));
            const u32 subject = word(game, self + 0x38u);
            for (u32 offset = 0u; offset < 0x14u; offset += 4u) put(game, record + offset, 0u);
            func_088C4D5C(game, subject, record);
            if (reference != 0u) {
                const u32 item = word(game, reference);
                if (item != 0u) put(game, record + 4u, word(game, item + 4u));
            }
            const u32 holder = word(game, self + 0x3Cu);
            call_virtual(game, holder, 0xCu, {holder, record});
        }
    }
    const u32 listener = word(game, self + 0x40u);
    if (listener == 0u) return listener;
    const u32 enabled = func_088B1330(game);
    if (enabled != 0u) {
        const u32 object = func_088B1330(game);
        const u32 table = word(game, object);
        const u32 target = word(game, self + 0x38u);
        const u32 method = word(game, table + 0x10u);
        call_pointer(game, method, {object, target != 0u ? target + 8u : 0u});
    }
    put(game, record + 0x10u, 1u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, record + offset, 0u);
    for (u32 offset = 0x14u; offset < 0x24u; offset += 4u) put(game, record + offset, 0u);
    const u32 target = word(game, self + 0x38u);
    const u32 holder = word(game, self + 0x3Cu);
    put(game, record + 0xCu, extra);
    put(game, record, holder);
    put(game, record + 4u, target != 0u ? target + 8u : 0u);
    put(game, record + 8u, target != 0u ? target + 0xCu : 0u);
    if (reference != 0u) {
        const u32 item = word(game, reference);
        if (item != 0u) {
            for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, record + 0x14u + offset, word(game, item + 8u + offset));
        }
    }
    const u32 receiver = word(game, self + 0x40u);
    return call_virtual(game, receiver, 8u, {receiver, record}).v0;
}

// Sends the entry `key` (a1) of `self` (a0) to the object at +0x40 as a four-word record, then, when 0x088F8AA4 counts
// something for the key, hands it the type 1 attribute.
GT_FUNCTION(0x08898C10u, func_08898C10, Word, (Game &game, u32 self, u32 key)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const u32 object = word(game, self + 0x40u);
    if (object != 0u) {
        const u32 converted = func_08898744(game, word(game, self + 0x34u), object, key);
        put(game, frame.at(8u), 0xFFFFFFFFu);
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0u);
        put(game, frame.at(0xCu), 0u);
        const u32 first = func_0894CF58(game, word(game, self + 0x34u), key);
        put(game, frame.at(0u), first);
        const u32 second = func_0894CFB8(game, word(game, self + 0x34u), key);
        const u32 receiver = word(game, self + 0x40u);
        put(game, frame.at(4u), second);
        put(game, frame.at(0xCu), converted);
        put(game, frame.at(8u), key);
        call_virtual(game, receiver, 0x10u, {receiver, key, frame.at(0u), receiver});
    }
    const s32 count = signed_of(func_088F8AA4(game, self, key));
    const u32 listener = word(game, self + 0x40u);
    if (listener == 0u || count <= 0) return listener;
    const u32 entry = func_088F8D58(game, self, key);
    if (entry == 0u) return entry;
    const u32 handler = entry + 0x20u;
    if ((result = CarDriverParameter_type(game, handler)) != 1u) return result;
    const u32 attribute = func_088970E0(game, handler);
    const u32 found = func_0889854C(game, self, key);
    return func_088984E4(game, word(game, self + 0x40u), key, attribute, found);
}

// Looks up an object from the word at +0xC of a0 and asks its virtual +0x78 for a word and a byte; when it answers non-zero,
// stores them in `output` (a2). Returns that answer, or 0.
GT_FUNCTION(0x0889947Cu, func_0889947C, Word, (Game &game, u32 self, u32 second, u32 output)) {
    Frame frame(game, 0x20u);
    const u32 object = func_088F8D58(game, word(game, self + 0xCu), second);
    u32 result = 0u;
    if (object != 0u) {
        result = call_virtual(game, object, 0x78u, {object, frame.at(4u), frame.at(0u)}).v0;
        if (result != 0u) {
            func_089518F4(game, output, word(game, frame.at(4u)));
            func_08951904(game, output, u8_at(game, frame.at(0u)));
        }
    }
    return result;
}

// Resets the four 0xD4-byte slots of the object (a0) from +0x78, loads them with 0x0889B1FC, then sets up and draws each of them
// for the owner (a1).
GT_FUNCTION(0x0889B394u, func_0889B394, Void, (Game &game, u32 object, u32 owner)) {
    Frame frame(game, 0x20u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 slot = object + 0x78u + i * 0xD4u;
        put(game, slot + 0xCCu, 0xFFFFFFFFu);
        put8(game, slot + 0xD0u, 0u);
        put8(game, slot + 0xD1u, 0u);
    }
    func_0889B1FC(game, object, owner);
    const u32 source = word(game, object + 0x58u);
    const u32 handle = source != 0u ? word(game, source + 0x10u) : 0u;
    u32 slot = object + 0x70u;
    for (u32 index = 0u; index < 4u; ++index, slot += 0xD4u) {
        func_08B569A0(game);
        func_0889AB88(game, owner, index, handle);
        func_08899D84(game, owner, index);
        if ((index & 1u) != 0u) func_08B5606C(game, 180.0f);
        func_08B567F4(game, slot + 0x14u);
        const u32 tilted = u8_at(game, slot + 0xDAu);
        if (tilted != 0u) func_08B562E0(game, 1.0f, 1.0f, -1.0f);
        func_08B567F4(game, slot + 0x54u);
        func_08B56940(game);
    }
}

} // namespace gt::game

GT_DECOMP(0x08898AB4u, gt::game::st_08895B80::func_08898AB4, gt::ReturnKind::Word);
