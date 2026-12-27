// Functions from 088B0000 on, in address order.
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088B0520u, func_088B0520, Void, (Game &game, u32 container)) {
    constexpr u32 kEmptyStringRep = 0x08D75298u;
    Frame frame(game, 0x40u);
    const u32 mutex = container + 0x20u;
    const u32 end = container + 0xCu;

    func_08B34888(game, mutex);
    for (;;) {
        const u32 first = func_088AFB3C(game, container);
        if (first == end) break;
        const u32 node = func_08B5F444(game, first, end);

        const u32 holder = word(game, node + 0x18u);
        if (holder != 0u) {
            const u32 count = word(game, holder + 8u);
            put(game, holder + 8u, count - 1u);
            if (count == 1u) {
                const u32 table = word(game, holder);
                call_pointer(game, word(game, table + 0xCu), {holder});
            }
        }

        const u32 characters = word(game, node + 0x10u);
        const u32 rep = characters - 0xCu;
        if (rep != kEmptyStringRep) {
            if (static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) {
                func_08B93554(game, rep);
            }
        }
        gt_libc_free(game, node);
        put(game, container + 0x1Cu, word(game, container + 0x1Cu) - 1u);
    }
    func_08B34B24(game, mutex);
}

// Processes a wall entry's state: loads its source list, updates handles and
// reference-counted blocks, then walks entries until a request is submitted.
GT_FUNCTION(0x088B0C18u, func_088B0C18, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 state_address = self + 0x4u;
    func_08BAF680(game, frame.at(0x10u), self);
    (void)call_virtual(game, self, 0xCu, {self, 0u});

    const u32 state = word(game, self + 0x4u);
    u32 result = 0xDFu;
    bool run_loop = false;
    bool query = false;
    u32 index = 0u;
    if (state == 0u) {
        u32 source = word(game, self + 0x38u);
        bool loaded = call_virtual(game, source, 8u, {source}).v0 != 0u;
        if (loaded) {
            source = word(game, self + 0x38u);
            const u32 count = call_virtual(game, source, 0xCu, {source}).v0;
            const u32 last = count - 1u;
            const u32 object = word(game, self + 0x38u);
            put(game, self + 0x64u, last);
            loaded = call_virtual(game, object, 0x10u, {object, last}).v0 != 0u;
        }
        if (loaded) {
            source = word(game, self + 0x38u);
            const u32 name = call_virtual(game, source, 8u, {source}).v0;
            source = word(game, self + 0x38u);
            const u32 data = call_virtual(game, source, 0x10u, {source, word(game, self + 0x64u)}).v0;
            func_088B0638(game, frame.at(0x8u), name, data);

            const u32 handle = word(game, frame.at(0x8u));
            u32 block = word(game, frame.at(0xCu));
            put(game, self + 0x50u, handle);
            if (block != word(game, self + 0x54u)) {
                if (block != 0u) retain_block(game, block);
                const u32 previous = word(game, self + 0x54u);
                if (previous != 0u) release_block(game, previous);
                put(game, self + 0x54u, block);
                block = word(game, frame.at(0xCu));
            }
            if (block != 0u) release_block(game, block);

            if (word(game, self + 0x50u) != 0u) {
                const u32 object = word(game, self + 0x38u);
                (void)call_virtual(game, object, 0x30u, {object, self + 0x50u});
                const u32 pending = word(game, self + 0x4Cu);
                put(game, self + 0x48u, 0u);
                put(game, self + 0x4Cu, 0u);
                if (pending != 0u) release_block(game, pending);
            }
            result = word(game, self + 0x48u);
            if (word(game, self + 0x48u) != 0u) {
                source = word(game, self + 0x38u);
                const u32 first = call_virtual(game, source, 8u, {source}).v0;
                source = word(game, self + 0x38u);
                const u32 second = call_virtual(game, source, 0x10u, {source, word(game, self + 0x64u)}).v0;
                func_088B0818(game, first, second, self + 0x48u);
                query = true;
            }
        } else {
            query = true;
        }
        if (query) {
            result = word(game, self + 0x48u);
            if (word(game, self + 0x48u) != 0u) {
                source = word(game, self + 0x38u);
                (void)call_virtual(game, source, 0x30u, {source, self + 0x48u});
                put(game, self + 0x64u, 0u);
                index = 0u;
                run_loop = true;
            }
        }
    } else if (state == 0xDFu) {
        const u32 status = func_088AFBA4(game, self);
        put(game, self + 0x60u, status);
        func_08AC0618(game, self);
        run_loop = true;
    }

    if (run_loop) {
        bool at_status = state == 0xDFu;
        bool submitted = false;
        for (;;) {
            if (at_status) {
                if (word(game, self + 0x60u) != 2u) break;
                index = word(game, self + 0x64u) + 1u;
                put(game, self + 0x64u, index);
            }
            const u32 source = word(game, self + 0x38u);
            const u32 count = call_virtual(game, source, 0xCu, {source}).v0;
            if (!(static_cast<s32>(index) < static_cast<s32>(count))) break;

            const u32 first_entry = word(game, self + 0x48u);
            const u32 first_block = word(game, first_entry + 0xCu);
            put(game, first_entry + 0x8u, 0u);
            if (first_block != 0u) {
                release_block(game, first_block);
                put(game, first_entry + 0xCu, 0u);
            }

            const u32 second_entry = word(game, self + 0x48u);
            const u32 second_block = word(game, second_entry + 0x14u);
            put(game, second_entry + 0x10u, 0u);
            if (second_block != 0u) {
                release_block(game, second_block);
                put(game, second_entry + 0x14u, 0u);
            }

            const u32 object = word(game, self + 0x38u);
            const u32 label = call_virtual(game, object, 0x10u, {object, word(game, self + 0x64u)}).v0;
            func_088B0AA0(game, frame.at(0x4u), label);
            (void)func_08B957D8(game, self + 0x58u, frame.at(0x4u));
            const u32 text = word(game, frame.at(0x4u));
            const u32 rep = text - 0xCu;
            if (rep != 0x08D75298u) {
                const s32 left = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
                if (left <= 0) func_08B93554(game, rep);
            }
            const u32 current = word(game, self + 0x58u);
            if (word(game, current - 0xCu) != 0u) {
                put(game, state_address, 0xDFu);
                result = func_08AC0764(game, self, 0u, current, 1u, 0u, frame.at(0x10u));
                submitted = true;
                break;
            }
            at_status = true;
        }
        if (!submitted) {
            const u32 flag = (word(game, self + 0x60u) ^ 1u) != 0u ? 1u : 0u;
            u32 entry = word(game, self + 0x48u);
            put(game, entry + 0x18u, (word(game, entry + 0x18u) & ~2u) | (flag << 1));
            entry = word(game, self + 0x48u);
            (void)call_virtual(game, entry, 8u, {entry});
            entry = word(game, self + 0x48u);
            const u32 flags = word(game, entry + 0x18u) | 1u;
            put(game, entry + 0x18u, flags);
            result = flags;
        }
    }

    const u32 held = word(game, frame.at(0x14u));
    if (held == 0u) return result;
    if (!count_down(game, held + 4u)) return 1u;
    (void)call_virtual(game, held, 8u, {held});
    if (!count_down(game, held + 8u)) return 1u;
    return call_virtual(game, held, 0xCu, {held}).v0;
}

GT_FUNCTION(0x088B11D4u, func_088B11D4, Void, (Game &game, u32 self)) {
    const u32 aligned = word(game, self + 0x18u) & ~3u;
    put(game, self, 0x08CC2F78u);
    put(game, self + 0x18u, aligned);
    put(game, self + 0x28u, 0u);
    for (const u32 offset : {4u, 8u, 0xCu, 0x10u, 0x14u, 0x1Cu, 0x20u, 0x24u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x088B1214u, func_088B1214, Void, (Game &game, u32 self)) {
    const u32 aligned = word(game, self + 0x18u) & ~3u;
    put(game, self, 0x08CC2F78u);
    put(game, self + 0x18u, aligned);
    put(game, self + 0x28u, 0u);
    for (const u32 offset : {4u, 8u, 0xCu, 0x10u, 0x14u, 0x1Cu, 0x20u, 0x24u}) put(game, self + offset, 0u);
}

// 088B1254: constructor of a two-part record. a0 = the object, a1 and a2 = two sources; each source's word at +4 is a
// counted pointer (its count at +4 is bumped). v0 ends as the vtable word 0x08D752A4.
GT_FUNCTION(0x088B1254u, func_088B1254, Word, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    func_08AC0640(game, self);
    put(game, self + 0x30u, 0x088B0C18u);
    put(game, self + 0x00u, 0x08CC2FC0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, word(game, first));
    const u32 first_ref = word(game, first + 4u);
    put(game, self + 0x3Cu, first_ref);
    if (first_ref != 0u) {
        put(game, first_ref + 4u, word(game, first_ref + 4u) + 1u);
    }
    put(game, self + 0x48u, word(game, second));
    const u32 second_ref = word(game, second + 4u);
    put(game, self + 0x4Cu, second_ref);
    if (second_ref != 0u) {
        put(game, second_ref + 4u, word(game, second_ref + 4u) + 1u);
    }
    put(game, self + 0x58u, 0x08D752A4u);
    put(game, self + 0x5Cu, 0u);
    put(game, self + 0x50u, 0u);
    put(game, self + 0x54u, 0u);
    return 0x08D752A4u;
}

GT_FUNCTION(0x088B1330u, func_088B1330, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088B1338u, func_088B1338, Void, (Game &)) {
}

GT_FUNCTION(0x088B1340u, func_088B1340, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x088B1348u, func_088B1348, Word, (Game &game, u32 a0)) {
    return func_088B18A8(game, a0);
}

// func_088B1350(_, a, b) -> a new 8-byte object (func_08B62344) constructed by func_088B3834(object, a, b).
GT_FUNCTION(0x088B1350u, func_088B1350, Word, (Game &game, u32, u32 a, u32 b)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 8u));
    (void)func_088B3834(game, object, a, b);
    return object;
}

GT_FUNCTION(0x088B13A4u, func_088B13A4, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 handler = word(game, word(game, object) + 4u);
    call_address(game, handler, {object});
}

GT_FUNCTION(0x088B13C4u, func_088B13C4, Word, (Game &game)) {
    return func_088B18B8(game);
}

// 0x088B13CC (a0 = object, a1 = a byte): builds the block {0x08CC3020, 7, byte a1} on the frame and calls the virtual
// at +0x30 of the object's vtable (word(a0)) with (that object, the object's +4 word, the block).
GT_FUNCTION(0x088B13CCu, func_088B13CC, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, self);
    put8(game, frame.at(8u), static_cast<u8>(value));
    put(game, frame.at(4u), 7u);
    put(game, frame.at(0u), 0x08CC3020u);
    const u32 target = word(game, word(game, object) + 0x30u);
    return call_pointer(game, target, {object, word(game, self + 4u), frame.at(0u)}).v0;
}

// 0x088B1418 (a0 = a holder): three words of a record on the stack (0x08CC3040, 6, -1) and the virtual at +0x30 of
// *(*a0) with a0 = *a0, a1 = a0[1], a2 = the record and a3 = *(*a0).
GT_FUNCTION(0x088B1418u, func_088B1418, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    const u32 inner = word(game, object);
    const u32 second = word(game, object + 4u);
    put(game, sp, 0x08CC3040u);
    put(game, sp + 4u, 6u);
    put(game, sp + 8u, 0xFFFFFFFFu);
    const u32 self = word(game, inner);
    return call_pointer(game, word(game, self + 0x30u), {inner, second, sp, self}).v0;
}

// Messages (send_message): func_088B1468 (0x08CC3090, kind 1), func_088B14B4 (0x08CC3080, kind 2).
GT_FUNCTION(0x088B1468u, func_088B1468, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put8(game, frame.at(8u), static_cast<u8>(a1));
    put(game, frame.at(4u), 1u);
    put(game, frame.at(0u), 0x08CC3090u);
    const u32 target = word(game, self);
    return call_pointer(game, word(game, word(game, target) + 0x30u), {target, word(game, self + 0x4u), frame.at(0u)}).v0;
}

GT_FUNCTION(0x088B14B4u, func_088B14B4, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put8(game, frame.at(8u), static_cast<u8>(a1));
    put(game, frame.at(4u), 2u);
    put(game, frame.at(0u), 0x08CC3080u);
    const u32 target = word(game, self);
    return call_pointer(game, word(game, word(game, target) + 0x30u), {target, word(game, self + 0x4u), frame.at(0u)}).v0;
}

// func_088B1500(this, a, b, c) -> the target's (+0x0) virtual +0x30(+0x4, the message {0x08CC3070, 3, b, c}).
GT_FUNCTION(0x088B1500u, func_088B1500, Void, (Game &game, u32 self, u32, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    const u32 message = frame.at(0u);
    put(game, message + 8u, a2);
    put(game, message + 12u, a3);
    put(game, message + 4u, 3u);
    put(game, message, 0x08CC3070u);
    const u32 target = word(game, self);
    call_pointer(game, word(game, word(game, target) + 48u), {target, word(game, self + 4u), message});
}

// 0x088B160C: the same with the block {0x08CC3050, 5, word a1}.
GT_FUNCTION(0x088B160Cu, func_088B160C, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, self);
    put(game, frame.at(8u), value);
    put(game, frame.at(4u), 5u);
    put(game, frame.at(0u), 0x08CC3050u);
    const u32 target = word(game, word(game, object) + 0x30u);
    return call_pointer(game, target, {object, word(game, self + 4u), frame.at(0u)}).v0;
}

// func_088B16D4(this) -> the word at +0x2E0 of the object at +0x4.
GT_FUNCTION(0x088B16D4u, func_088B16D4, Word, (Game &game, u32 a0)) {
    return word(game, word(game, a0 + 0x4u) + 0x2E0u);
}

GT_FUNCTION(0x088B17A0u, func_088B17A0, Void, (Game &)) {
}

GT_FUNCTION(0x088B1888u, func_088B1888, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_088B3D20(game, a0) + 0x49u;
}

GT_FUNCTION(0x088B18A8u, func_088B18A8, Word, (Game &game, u32 a0)) {
    return func_088B1888(game, a0);
}

GT_FUNCTION(0x088B18B0u, func_088B18B0, Word, (Game &game)) {
    return func_088B4390(game);
}

GT_FUNCTION(0x088B18B8u, func_088B18B8, Word, (Game &game)) {
    return func_088B18B0(game);
}

GT_FUNCTION(0x088B1930u, func_088B1930, Void, (Game &)) {
}

GT_FUNCTION(0x088B1994u, func_088B1994, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    return func_088B16E0(game, word(game, self + 0x00000004u), a1, a2);
}

// func_088B199C(this) -> the +0x324 of +0x4.
GT_FUNCTION(0x088B199Cu, func_088B199C, Word, (Game &game, u32 a0)) {
    return word(game, word(game, a0 + 4u) + 804u);
}

GT_FUNCTION(0x088B19A8u, func_088B19A8, Word, (Game &game, u32 self, u32 a1, u32 a2, float f0)) {
    return func_088B17A8(game, word(game, self + 0x00000004u), a1, a2, f0);
}

GT_FUNCTION(0x088B19B0u, func_088B19B0, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 4u);
    put(game, inner + 764u, value);
    return word(game, self + 4u);
}

// Virtual call on the second argument, with the two arguments swapped.
GT_FUNCTION(0x088B19BCu, func_088B19BC, Word, (Game &game, u32 other, u32 self)) {
    const u32 vtable = word(game, self);
    low_word_before(game, vtable);
    return call_address(game, word(game, vtable + 0x34u), {self, other}).v0;
}

// Field 0x8u of the object at +0x4.
GT_FUNCTION(0x088B19D4u, func_088B19D4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0x8u);
}

GT_FUNCTION(0x088B19E0u, func_088B19E0, Word, (Game &game, u32 self, u32 a1)) {
    return func_088B18C0(game, word(game, self + 0x00000004u), a1);
}

// Pointer arithmetic: func_088B19E8 (the object at +0x4, + 0x10), func_088970D4 (*this + 0x8C),
// func_089624F4 (this + 8).
GT_FUNCTION(0x088B19E8u, func_088B19E8, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x4u) + 0x10u;
}

GT_FUNCTION(0x088B19F4u, func_088B19F4, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0x4u);
    return u8_at(game, kept_v1 + 0x328u);
}

GT_FUNCTION(0x088B1A00u, func_088B1A00, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 4u);
    return u8_at(game, inner + 809u);
}

// func_088B1A0C(this) -> the word at +0x2F8 of the object at +0x4.
GT_FUNCTION(0x088B1A0Cu, func_088B1A0C, Word, (Game &game, u32 a0)) {
    return word(game, word(game, a0 + 0x4u) + 0x2F8u);
}

GT_FUNCTION(0x088B1A18u, func_088B1A18, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0x4u);
    return u8_at(game, kept_v1 + 0x32Au);
}

GT_FUNCTION(0x088B1A88u, func_088B1A88, Word, (Game &game, u32 self, u32 a1)) {
    return func_088B1A24(game, word(game, self + 0x00000004u), a1);
}

GT_FUNCTION(0x088B1B5Cu, func_088B1B5C, Word, (Game &game, u32 self)) {
    return func_088B1A90(game, word(game, self + 0x00000004u));
}

GT_FUNCTION(0x088B1B64u, func_088B1B64, Void, (Game &game, u32 self, u32 argument_value)) {
    // Calls the update of every item of the list at +0x2E4.
    Frame frame(game, 0x20u);
    u32 cursor = word(game, self + 0x2E4u);
    if (cursor == word(game, self + 0x2ECu)) return;
    do {
        const u32 item = word(game, cursor);
        cursor += 4u;
        const u32 owner = word(game, item + 0x14u);
        const u32 found = func_088B44A4(game, item);
        func_088DF13C(game, word(game, item + 0x10u), word(game, item + 0x14u));
        func_088B4108(game, argument_value, owner, found);
    } while (word(game, self + 0x2ECu) != cursor);
}

GT_FUNCTION(0x088B1C8Cu, func_088B1C8C, Word, (Game &game, u32 self, u32 a1)) {
    return func_088B1C04(game, word(game, self + 0x00000004u), a1);
}

// Forwards the member at +4, a1 and the object.
GT_FUNCTION(0x088B21A0u, func_088B21A0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 member = word(game, self + 0x4u);
    return func_088B1F60(game, member, self, a1);
}

GT_FUNCTION(0x088B21B4u, func_088B21B4, Void, (Game &game, u32 self, u32 index, u32 argument_value)) {
    // If the slot's bit is set, tail-calls on the slot's 0x400-byte record.
    if (static_cast<s32>(index) < 0) return;
    const u32 table = self + 0x2DC;
    const s32 count = static_cast<s32>(word(game, table + 0x4));
    if (!(static_cast<s32>(index) < count)) return;
    const u32 bits = word(game, self + 0x2F0);
    const u32 flags = word(game, bits + ((index >> 5) << 2));
    const u32 mask = 1u << (index & 0x1F);
    if ((flags & mask) == 0) return;
    func_088B4568(game, word(game, table) + (index << 10), argument_value);
}

GT_FUNCTION(0x088B2230u, func_088B2230, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    func_088B21B4(game, word(game, self + 0x00000004u), a1, a2);
}

GT_FUNCTION(0x088B2304u, func_088B2304, Word, (Game &game, u32 self)) {
    return func_088B2238(game, word(game, self + 0x00000004u));
}

// Destructor: frees the four buffers, destroys the 1 KiB element array backwards and frees the object.
GT_FUNCTION(0x088B230Cu, func_088B230C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        u32 buffer = word(game, self + 0x318u);
        put(game, self, 0x08CC30A0u);
        put(game, self + 4u, 0x08CC30B8u);
        if (buffer != 0u) func_08B61FC0(game, buffer);
        put(game, (self + 0x318u) + 4u, 0u);
        buffer = word(game, self + 0x310u);
        put(game, self + 0x318u, 0u);
        if (buffer != 0u) func_08B61FC0(game, buffer);
        put(game, (self + 0x310u) + 4u, 0u);
        buffer = word(game, self + 0x2F0u);
        put(game, self + 0x310u, 0u);
        if (buffer != 0u) func_08B61FC0(game, buffer);
        put(game, (self + 0x2F0u) + 4u, 0u);
        buffer = word(game, self + 0x2E4u);
        put(game, self + 0x2F0u, 0u);
        if (buffer != 0u) func_08B61FC0(game, buffer);
        put(game, (self + 0x2E4u) + 4u, 0u);
        const u32 array = self + 0x2DCu;
        const u32 elements = word(game, self + 0x2DCu);
        put(game, self + 0x2E4u, 0u);
        if (elements != 0u) {
            u32 element = elements + (word(game, elements - 4u) << 10);
            if (elements != element) {
                do {
                    element -= 0x400u;
                    call_address(game, word(game, word(game, element)), {element});
                } while (word(game, array) != element);
            }
            func_08B61FC0(game, element - 4u);
        }
        put(game, array + 4u, 0u);
        put(game, array, 0u);
        func_08AF20E8(game, self + 4u);
        put(game, self, 0x08CC31A0u);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x088B26B4u, func_088B26B4, Word, (Game &game, u32 self)) {
    return func_088B260C(game, word(game, self + 0x00000004u));
}

// func_088B2714 with other constants:
GT_FUNCTION(0x088B26BCu, func_088B26BC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 member = word(game, self + 4u);
    put(game, self, 0x08CC30D0u);
    if (member != 0u) call_pointer(game, word(game, word(game, member) + 4u), {member});
    put(game, self + 4u, 0u);
    put(game, self, 0x08CC3138u);
    return 0x08CC3138u;
}

GT_FUNCTION(0x088B2714u, func_088B2714, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 member = word(game, self + 4u);
    put(game, self, 0x08CC30D0u);
    if (member != 0u) call_pointer(game, word(game, word(game, member) + 4u), {member});
    put(game, self + 4u, 0u);
    put(game, self, 0x08CC3138u);
    return 0x08CC3138u;
}

// func_088B21B4 with other constants:
GT_FUNCTION(0x088B2814u, func_088B2814, Void, (Game &game, u32 self, u32 index, u32 argument_value)) {
    // If the slot's bit is set, tail-calls on the slot's 0x400-byte record.
    if (static_cast<s32>(index) < 0) return;
    const u32 table = self + 0x2DC;
    const s32 count = static_cast<s32>(word(game, table + 0x4));
    if (!(static_cast<s32>(index) < count)) return;
    const u32 bits = word(game, self + 0x2F0);
    const u32 flags = word(game, bits + ((index >> 5) << 2));
    const u32 mask = 1u << (index & 0x1F);
    if ((flags & mask) == 0) return;
    func_088B4514(game, word(game, table) + (index << 10), argument_value);
}

GT_FUNCTION(0x088B2890u, func_088B2890, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    func_088B2814(game, word(game, self + 0x00000004u), a1, a2);
}

// The signed byte for an index whose bit is set in the bitmap, or -1.
GT_FUNCTION(0x088B2898u, func_088B2898, Word, (Game &game, u32 self, u32 index)) {
    const s32 signed_index = static_cast<s32>(index);
    const u32 inverse_words = (~index) >> 5;
    u32 shift = (inverse_words << 5) + 0x20u;
    u32 address = word(game, self + 0x2F0u);
    if (signed_index < 0) {
        address = address - (inverse_words << 2) - 4u;
    } else {
        address += (index >> 5) << 2;
        shift = index & 0x1Fu;
    }
    s32 result = -1;
    if ((word(game, address) & (1u << (shift & 0x1Fu))) != 0u && signed_index >= 0 &&
        signed_index < static_cast<s32>(word(game, self + 0x314u))) {
        const auto byte = static_cast<s8>(u8_at(game, word(game, self + 0x310u) + index));
        if (byte >= 0) result = byte;
    }
    return static_cast<u32>(result);
}

GT_FUNCTION(0x088B2924u, func_088B2924, Word, (Game &game, u32 self, u32 a1)) {
    return func_088B2898(game, word(game, self + 0x00000004u), a1);
}

// func_088B2994 with other constants:
GT_FUNCTION(0x088B292Cu, func_088B292C, Word, (Game &game, u32 self, u32 index)) {
    const u32 negated_words = ~index >> 5;
    u32 entry = word(game, self + 0x2F0u);
    u32 shift;
    if (static_cast<s32>(index) < 0) {
        entry = entry - (negated_words << 2) - 0x4u;
        shift = (negated_words << 5) + 0x20u;
    } else {
        entry += (index >> 5) << 2;
        shift = index & 0x1Fu;
    }
    const u32 present = word(game, entry) & (1u << (shift & 31u));
    u32 element = 0u;
    if (present != 0u) element = word(game, self + 0x2DCu) + (index << 10);
    return element;
}

// Address of element `index` (1 KiB each) when its presence bit is set, else 0.
GT_FUNCTION(0x088B2994u, func_088B2994, Word, (Game &game, u32 self, u32 index)) {
    const u32 negated_words = ~index >> 5;
    u32 entry = word(game, self + 0x2F0u);
    u32 shift;
    if (static_cast<s32>(index) < 0) {
        entry = entry - (negated_words << 2) - 0x4u;
        shift = (negated_words << 5) + 0x20u;
    } else {
        entry += (index >> 5) << 2;
        shift = index & 0x1Fu;
    }
    const u32 present = word(game, entry) & (1u << (shift & 31u));
    u32 element = 0u;
    if (present != 0u) element = word(game, self + 0x2DCu) + (index << 10);
    return element;
}

// func_088B29FC(self = a0): a forwarder: tail jump to func_088B2994(self[4]) (the load is in the delay slot).
GT_FUNCTION(0x088B29FCu, func_088B29FC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_088B2994(game, word(game, a0 + 4u), a1);
}

// Takes element `index` of the pool if it is free: constructs it, appends it to the list and marks it used.
GT_FUNCTION(0x088B2A04u, func_088B2A04, Word, (Game &game, u32 self, s32 index, u32 argument_value)) {
    Frame frame(game, 0x20u);
    const u32 pool = self + 0x2DCu;
    if (index < 0 || index >= static_cast<s32>(word(game, pool + 4u))) {
        return 0u;
    }
    const u32 bitmap = self + 0x2F0u;
    const u32 bits = word(game, self + 0x2F0u);
    const u32 number = static_cast<u32>(index);
    if ((word(game, bits + ((number >> 5) << 2)) & (1u << (number & 31u))) != 0u) {
        return 0u;
    }
    func_088B4080(game, self + 0x310u, 0u);
    const u32 element = word(game, pool) + (number << 10);
    func_088B4AE8(game, element, argument_value);
    const u32 end = word(game, self + 0x2ECu);
    put(game, end, element);
    put(game, self + 0x2ECu, end + 4u);
    const u32 slot = word(game, bitmap) + ((number >> 5) << 2);
    put(game, slot, word(game, slot) | (1u << (number & 31u)));
    return element;
}

GT_FUNCTION(0x088B2B44u, func_088B2B44, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    return func_088B2A04(game, word(game, self + 0x00000004u), a1, a2);
}

GT_FUNCTION(0x088B2B4Cu, func_088B2B4C, Void, (Game &game, u32 self, u32 index, u32 argument_value)) {
    // If the slot's bit is set, tail-calls on the slot's 0x400-byte record.
    if (static_cast<s32>(index) < 0) return;
    const u32 table = self + 0x2DC;
    const s32 count = static_cast<s32>(word(game, table + 0x4));
    if (!(static_cast<s32>(index) < count)) return;
    const u32 bits = word(game, self + 0x2F0);
    const u32 flags = word(game, bits + ((index >> 5) << 2));
    const u32 mask = 1u << (index & 0x1F);
    if ((flags & mask) == 0) return;
    func_088B4A70(game, word(game, table) + (index << 10), argument_value);
}

GT_FUNCTION(0x088B2BC8u, func_088B2BC8, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    func_088B2B4C(game, word(game, self + 0x00000004u), a1, a2);
}

// func_088B2994 with other constants:
GT_FUNCTION(0x088B2BD0u, func_088B2BD0, Word, (Game &game, u32 self, u32 index)) {
    const u32 negated_words = ~index >> 5;
    u32 entry = word(game, self + 0x2F0u);
    u32 shift;
    if (static_cast<s32>(index) < 0) {
        entry = entry - (negated_words << 2) - 0x4u;
        shift = (negated_words << 5) + 0x20u;
    } else {
        entry += (index >> 5) << 2;
        shift = index & 0x1Fu;
    }
    const u32 present = word(game, entry) & (1u << (shift & 31u));
    u32 element = 0u;
    if (present != 0u) element = word(game, self + 0x2DCu) + (index << 10);
    return element;
}

GT_FUNCTION(0x088B2C38u, func_088B2C38, Word, (Game &game, u32 self, u32 a1)) {
    return func_088B2BD0(game, word(game, self + 0x00000004u), a1);
}

GT_FUNCTION(0x088B2C40u, func_088B2C40, Word, (Game &game, u32 self, u32 a1)) {
    return func_088B2BD0(game, word(game, self + 0x00000004u), a1);
}

// Releases slot `index`: if its bit is set, tears the 1 KiB block down, links it into the free list and clears the bit.
GT_FUNCTION(0x088B2C48u, func_088B2C48, Void, (Game &game, u32 self, s32 index)) {
    Frame frame(game, 0x30u);
    if (index < 0) return;
    const u32 pool = self + 0x2DCu;
    if (!(index < static_cast<s32>(word(game, pool + 0x4u)))) {
        return;
    }
    const u32 used = self + 0x2F0u;
    // the index is not negative here, so the original's negative-index bit address is never taken
    const u32 slot = static_cast<u32>(index);
    const u32 bits = word(game, self + 0x2F0u) + ((slot >> 5u) << 2u);
    const u32 mask = 1u << (slot & 0x1Fu);
    if ((word(game, bits) & mask) == 0u) {
        return;
    }
    func_088B4080(game, self + 0x310u, 0u);
    const u32 offset = slot << 10u;
    const u32 list = self + 0x2E4u;
    func_088B4638(game);
    const u32 block = offset + word(game, pool);
    const u32 tail = word(game, self + 0x2ECu);
    const u32 head = word(game, self + 0x2E4u);
    put(game, frame.at(0x0u), block);
    const u32 end = func_08BB12AC(game, head, tail, frame.at(0x0u));
    put(game, self + 0x2ECu, end);
    const u32 size = word(game, list + 0x4u);
    if (end != word(game, self + 0x2E4u) + (size << 2u)) put(game, end, 0u);
    const u32 target = word(game, used) + ((slot >> 5u) << 2u);
    const u32 keep = ~(1u << (slot & 0x1Fu));
    put(game, target, word(game, target) & keep);
}

GT_FUNCTION(0x088B2DA8u, func_088B2DA8, Void, (Game &game, u32 self, u32 a1)) {
    func_088B2C48(game, word(game, self + 0x00000004u), a1);
}

// 0x088B2DB0 (a0 = an owner, a1 = an index, a2 = a value): when the index is non-negative and below the count at +0x2E0 and
// bit (index & 31) of the owner's table at +0x2F0 is set, 0x088B4F3C(table at +0x2DC + index * 0x400, value) runs and its
// answer is v0, else 0.
GT_FUNCTION(0x088B2DB0u, func_088B2DB0, Word, (Game &game, u32 self, s32 index, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 table = self + 0x2DCu;
    if (index < 0 || !(index < static_cast<s32>(word(game, table + 4u)))) {
        return 0u;
    }
    const u32 bits = word(game, self + 0x2F0u) + (static_cast<u32>(index) >> 5) * 4u;
    if ((word(game, bits) & (1u << (static_cast<u32>(index) & 31u))) == 0u) {
        return 0u;
    }
    return func_088B4F3C(game, word(game, table) + (static_cast<u32>(index) << 10), value);
}

// func_088B2E4C(this) -> func_088B2DB0(the object at +0x4).
GT_FUNCTION(0x088B2E4Cu, func_088B2E4C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 object = word(game, a0 + 0x4u);
    Frame frame(game, 0x10u);
    return func_088B2DB0(game, object, a1, a2);
}

// --- 0x088B2E68: constructor of a fixed-capacity pool (a0 this, a1 capacity, a2 owner) ---------------------------------
// Two vtables at +0/+4, zero at +8; the block at +0x2DC holds the capacity at +4 and a 4 + capacity*0x400 byte array of
// 0x400-byte items built with 0x088B4DB4 at +0; +0x2E4 holds a capacity-word array (0x08B6461C), +0x2F0 a
// ((capacity+31)>>5)-word bit array. The words at +0x2F8..+0x330 are then set (flags 1, 0x10000, 0x1330E, the mode byte 2
// at +0x329, the owner at +0x324), 0x088B3FC4(this+0x310, capacity) runs, 0x08BB0C58(this+0x2CC, +0x2DC, sp+4) and
// 0x08BB0C78(+0x2E4, +0x2E4 + capacity*4, sp) register the ranges, +0x2EC mirrors +0x2E4 and 0x08B36018 clears the bit
// array (v0 is its answer).
GT_FUNCTION(0x088B2E68u, func_088B2E68, Word, (Game &game, u32 self, u32 capacity, u32 owner)) {
    Frame frame(game, 0x30u);
    const u32 block = self + 0x2DCu;
    put(game, self, 0x08CC30A0u);
    put(game, self + 4u, 0x08CC30B8u);
    put(game, self + 8u, 0u);
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    if (capacity != 0u) {
        put(game, block + 4u, capacity);
        const u32 storage = static_cast<u32>(func_08B6461C(game, (capacity << 10) + 4u));
        put(game, storage, capacity);
        const u32 items = storage + 4u;
        u32 item = items;
        for (u32 built = 0u; built != capacity; ++built) {
            func_088B4DB4(game, item);
            item += 0x400u;
        }
        put(game, block, items);
    }
    const u32 words_base = self + 0x2E4u;
    put(game, words_base, 0u);
    put(game, words_base + 4u, 0u);
    if (capacity != 0u) {
        put(game, words_base + 4u, capacity);
        put(game, words_base, static_cast<u32>(func_08B6461C(game, capacity << 2)));
    }
    const u32 bits_base = self + 0x2F0u;
    put(game, bits_base, 0u);
    put(game, bits_base + 4u, 0u);
    if (capacity != 0u) {
        put(game, bits_base + 4u, capacity);
        put(game, bits_base, static_cast<u32>(func_08B6461C(game, ((capacity + 0x1Fu) >> 5) << 2)));
    }
    put(game, self + 0x2FCu, 1u);
    put(game, self + 0x304u, 0x10000u);
    put(game, self + 0x30Cu, 0u);
    put(game, self + 0x300u, 0u);
    put(game, self + 0x308u, 0x1330Eu);
    put(game, self + 0x2F8u, 0u);
    func_088B3FC4(game, self + 0x310u, capacity);
    put8(game, self + 0x329u, 2u);
    put(game, self + 0x324u, owner);
    put8(game, self + 0x328u, 0u);
    put(game, self + 0x32Cu, 0u);
    put(game, self + 0x330u, 0u);
    put(game, frame.at(4u), 0u);
    func_08BB0C58(game, self + 0x2CCu, block, frame.at(4u));
    put(game, frame.at(0u), 0u);
    const u32 count = word(game, words_base + 4u);
    const u32 words = word(game, words_base);
    func_08BB0C78(game, words, words + (count << 2), frame.at(0u));
    put(game, self + 0x2ECu, word(game, words_base));
    const u32 result = gt_libc_memset(game, word(game, bits_base), 0u, ((word(game, bits_base + 4u) + 0x1Fu) >> 5) << 2);
    put8(game, self + 0x32Au, 0u);
    return result;
}

// 0x088B301C
GT_FUNCTION(0x088B301Cu, func_088B301C, Word, (Game &game, u32 self, u32 count, u32 extra)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const u32 elements = self + 0x2DCu;
    const u32 pointers = self + 0x2E4u;
    const u32 bits = self + 0x2F0u;
    put(game, self, 0x08CC30A0u);
    put(game, self + 4u, 0x08CC30B8u);
    put(game, self + 8u, 0u);
    put(game, elements, 0u);
    put(game, elements + 4u, 0u);
    if (count != 0u) {
        put(game, elements + 4u, count);
        const u32 block = static_cast<u32>(func_08B6461C(game, (count << 10) + 4u));
        put(game, block, count);
        for (u32 index = 0u; index != count; ++index) func_088B4DB4(game, block + 4u + index * 0x400u);
        put(game, elements, block + 4u);
    }
    put(game, pointers, 0u);
    put(game, pointers + 4u, 0u);
    if (count != 0u) {
        put(game, pointers + 4u, count);
        put(game, pointers, static_cast<u32>(func_08B6461C(game, count << 2)));
    }
    put(game, bits, 0u);
    put(game, bits + 4u, 0u);
    if (count != 0u) {
        put(game, bits + 4u, count);
        put(game, bits, static_cast<u32>(func_08B6461C(game, ((count + 0x1Fu) >> 5) << 2)));
    }
    put(game, self + 0x2FCu, 1u);
    put(game, self + 0x304u, 0x10000u);
    put(game, self + 0x30Cu, 0u);
    put(game, self + 0x300u, 0u);
    put(game, self + 0x308u, 0x0001330Eu);
    put(game, self + 0x2F8u, 0u);
    func_088B3FC4(game, self + 0x310u, count);
    put8(game, self + 0x329u, 2u);
    put(game, self + 0x324u, extra);
    put8(game, self + 0x328u, 0u);
    put(game, self + 0x32Cu, 0u);
    put(game, self + 0x330u, 0u);
    put(game, frame.at(0x4u), 0u);
    func_08BB0C58(game, self + 0x2CCu, elements, frame.at(0x4u));
    const u32 first = word(game, pointers);
    put(game, frame.at(0x0u), 0u);
    func_08BB0C78(game, first, first + (word(game, pointers + 4u) << 2), frame.at(0x0u));
    put(game, self + 0x2ECu, word(game, pointers));
    result = gt_libc_memset(game, word(game, bits), 0u, ((word(game, bits + 4u) + 0x1Fu) >> 5) << 2);
    put8(game, self + 0x32Au, 0u);
    return result;
}

// func_088B31D0(this = a0): the destructor: vtables 0x08CC30A0 then 0x08CC30B8 at +0/+4, the blocks at +0x318,
// +0x310, +0x2F0 and +0x2E4 released through 0x08B61FC0 (their +4 words cleared), then the vector at +0x2DC: its
// count at -4 gives the end, each 0x400-byte element from the last down to the first goes through its virtual 0,
// and the block at (first element - 4) is released; +0x2DC/+0x2E0 cleared, 0x08AF20E8(+4) runs, vtable 0x08CC31A0.
GT_FUNCTION(0x088B31D0u, func_088B31D0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC30A0u);
    put(game, self + 4u, 0x08CC30B8u);
    u32 member = word(game, self + 0x318u);
    if (member != 0u) (void)func_08B61FC0(game, member);
    put(game, self + 0x31Cu, 0u);
    member = word(game, self + 0x310u);
    put(game, self + 0x318u, 0u);
    if (member != 0u) (void)func_08B61FC0(game, member);
    put(game, self + 0x314u, 0u);
    member = word(game, self + 0x2F0u);
    put(game, self + 0x310u, 0u);
    if (member != 0u) (void)func_08B61FC0(game, member);
    put(game, self + 0x2F4u, 0u);
    member = word(game, self + 0x2E4u);
    put(game, self + 0x2F0u, 0u);
    if (member != 0u) (void)func_08B61FC0(game, member);
    put(game, self + 0x2E8u, 0u);
    const u32 start = word(game, self + 0x2DCu);
    put(game, self + 0x2E4u, 0u);
    if (start != 0u) {
        const u32 end = start + (word(game, start - 4u) << 10);
        u32 block = end;
        if (start != end) {
            u32 element = end - 0x400u;
            for (;;) {
                call_pointer(game, word(game, word(game, element)), {element});
                if (word(game, self + 0x2DCu) == element) break;
                element -= 0x400u;
            }
            block = element;
        }
        func_08B61FC0(game, block - 4u);
    }
    put(game, self + 0x2E0u, 0u);
    put(game, self + 0x2DCu, 0u);
    func_08AF20E8(game, self + 4u);
    put(game, self, 0x08CC31A0u);
    return 0x08CC31A0u; // asm: lui/addiu $v0 = 0x08CC31A0 is the last write to v0 on every path
}

GT_FUNCTION(0x088B3D20u, func_088B3D20, Word, (Game &, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = ((a0 + 0x1Fu) >> 5) << 2;
    return a0 + kept_v1 + 6u;
}

// 0x088B3D38 (a0 = a source, a1 = a destination sink): func_08BB15E4(sink, frame) with the source's count at +4
// stored at the frame first; each of that many entries (the word at +0 plus the index) goes through
// func_08BB1610(sink, entry); then func_088BA424(sink, word at +8, ((word at +0xC + 0x1F) >> 5) << 2),
// func_08BB1610(sink, +0x12) and func_08BB163C(that answer, +0x13). v0 = the last answer.
GT_FUNCTION(0x088B3D38u, func_088B3D38, Void, (Game &game, u32 self, u32 sink)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), word(game, self + 4u));  // the delay slot of the call below
    func_08BB15E4(game, sink, frame.at(0u));
    // the count is read again after each call
    for (u32 index = 0u; index < word(game, self + 4u); ++index) func_08BB1610(game, sink, word(game, self) + index);
    const u32 span = word(game, self + 0xCu);
    func_088BA424(game, sink, word(game, self + 8u), ((span + 0x1Fu) >> 5) << 2);
    const u32 record = func_08BB1610(game, sink, self + 0x12u);
    func_08BB163C(game, record, self + 0x13u);
}

} // namespace gt::game
