// Structured rewrites of functions from 08806C44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08806C44 {

using namespace gt::game::structured;

// Rebuilds the ten-entry 0x18-byte table from a holder's seven members and inserts the record (id pair, score, flags, two
// words) into the copy of the key's table, then replaces the string in *output with the index of the inserted entry.
void func_08806C44(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const s32 kind = static_cast<s32>(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), output);
    if (kind >= 7) {
        // A member of the holder: a null one is reported, then used anyway, as the original does.
        auto member = [&](u32 offset) {
            const u32 object = word(rt, holder + offset);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DA8u});
            return object;
        };
        auto ask = [&](u32 object, u32 slot) { return call_virtual(rt, ctx, object, slot, {object}); };
        const u32 score = ask(member(0u), 0x3Cu);
        const u32 id_low = ask(member(4u), 0x50u);
        const u32 id_high = given(ctx);
        put(rt, frame.at(0x1Cu), ask(member(8u), 0x3Cu));
        put(rt, frame.at(0x18u), ask(member(0xCu), 0x3Cu));
        put(rt, frame.at(0x14u), ask(member(0x10u), 0x3Cu));
        put(rt, frame.at(0x10u), ask(member(0x14u), 0x3Cu));
        const u32 extra_low = ask(member(0x18u), 0x40u);
        const u32 extra_high = given(ctx);
        call(rt, ctx, 0x08A57854u, {frame.at(4u), key});

        u32 object = word(rt, frame.at(4u));
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DD8u});
        u32 table = word(rt, object + 0x1Cu);
        if (table == 0u) {
            object = word(rt, object + 0x18u);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DBCu});
            table = word(rt, object + 0xCu);
        }
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});

        // The last entry equal to (id_low, id_high) and the first one whose word +8 is above score.
        s32 match = 9;
        s32 position = 10;
        for (s32 i = 0; i != 10; ++i) {
            const u32 entry = table + 0x18u * static_cast<u32>(i);
            const bool earlier = i < position;
            if (word(rt, entry) == id_low && word(rt, entry + 4u) == id_high) match = i;
            if (earlier && static_cast<s32>(score) < static_cast<s32>(word(rt, entry + 8u))) position = i;
        }
        s32 shown = -1;
        if (!(match < position)) {
            if (position < match) {
                s32 at = match;
                do {
                    const u32 from = table + 0x18u * static_cast<u32>(at - 1);
                    const u32 to = table + 0x18u * static_cast<u32>(at);
                    const u32 w0 = word(rt, from);
                    const u32 w1 = word(rt, from + 4u);
                    const u32 w4 = word(rt, from + 0x10u);
                    const u32 w5 = word(rt, from + 0x14u);
                    const u32 w2 = word(rt, from + 8u);
                    const u32 b0 = u8_at(rt, from + 0xCu);
                    const u32 b1 = u8_at(rt, from + 0xDu);
                    const u32 b2 = u8_at(rt, from + 0xEu);
                    const u32 b3 = u8_at(rt, from + 0xFu);
                    --at;
                    put(rt, to + 8u, w2);
                    put(rt, to, w0);
                    put(rt, to + 4u, w1);
                    put8(rt, to + 0xCu, b0);
                    put8(rt, to + 0xDu, b1);
                    put8(rt, to + 0xEu, b2);
                    put8(rt, to + 0xFu, b3);
                    put(rt, to + 0x10u, w4);
                    put(rt, to + 0x14u, w5);
                } while (position < at);
            }
            const u32 entry = table + 0x18u * static_cast<u32>(position);
            put(rt, entry + 0x10u, extra_low);
            put(rt, entry + 0x14u, extra_high);
            put(rt, entry + 8u, score);
            put(rt, entry, id_low);
            put(rt, entry + 4u, id_high);
            put8(rt, entry + 0xCu, word(rt, frame.at(0x1Cu)));
            put8(rt, entry + 0xDu, word(rt, frame.at(0x18u)));
            put8(rt, entry + 0xEu, word(rt, frame.at(0x14u)));
            put8(rt, entry + 0xFu, word(rt, frame.at(0x10u)));
            shown = position;
        }
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), static_cast<u32>(shown)});
        const u32 target = word(rt, frame.at(0x20u));
        const u32 text = word(rt, frame.at(0u));
        if (target != frame.at(0u)) call(rt, ctx, guest::holder_reset, {target, text});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
}

// First-use setup of the static table 0x08CE2918 (three functions built by the guard 0x08B6441C / 0x08B64494), then for each
// non-zero entry of the table registers it on the object at *this, and finishes with 0x08809738, 0x08809730 and a tail call 0x08809980.
void func_08809650(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 guard = 0x08CE2910u;
    const u32 table = 0x08CE2918u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 flag = u8_at(rt, guard);
        if (flag == 0u) {
            const u32 acquired = call(rt, ctx, 0x08B6441Cu, {guard});
            if (acquired != 0u) {
                put(rt, table, call(rt, ctx, 0x0880DB48u));
                put(rt, table + 4u, call(rt, ctx, 0x08809AECu));
                put(rt, table + 8u, call(rt, ctx, 0x0880B5CCu));
                call(rt, ctx, 0x08B64494u, {guard});
            }
        }
        if (word(rt, table) != 0u) {
            u32 cursor = table;
            for (;;) {
                const u32 object = word(rt, self);
                if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98110u});
                const u32 entry = word(rt, cursor);
                call(rt, ctx, 0x08A7CC30u, {object, entry});
                if (word(rt, cursor + 4u) == 0u) break;
                cursor += 4u;
            }
        }
        call(rt, ctx, 0x08809738u, {self});
        call(rt, ctx, 0x08809730u, {self});
    }
    tail_call(ctx, 0x08809980u, {self});
}

// With level > 0 builds the holder 0x0880B8F8 at sp+4, checks it (0x08C9848C) and calls 0x0880C0AC on its +0xE8 member with ref,
// releases the holder and sets the flag to 1 (else 0); then 0x08A85B1C(out, flag), copies sp to out if out != sp (0x08A5BAD8) and releases sp.
void func_0880C134(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 level = static_cast<s32>(argument(ctx, 2));
    const u32 ref = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    u32 flag = 0u;
    if (level > 0) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, 0x0880B8F8u, {holder});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9848Cu});
        call(rt, ctx, 0x0880C0ACu, {word(rt, object + 0xE8u), ref});
        call(rt, ctx, guest::holder_destroy, {holder});
        flag = 1u;
    }
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), flag});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// With level > 0 builds the holder 0x0880B8F8 at sp+4, calls *ref's virtual slots 0xD8 and 0xDC (0x08C98418 null check), then
// 0x0880BA98 on the holder object's +0xE8 with the slot 0xDC result, releases the holder and flags 1 (else 0); then 0x08A85B1C(out, flag),
// copies sp to out if out != sp and releases sp.
void func_0880C1DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 level = static_cast<s32>(argument(ctx, 2));
    const u32 ref = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    u32 flag = 0u;
    if (level > 0) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, 0x0880B8F8u, {holder});
        u32 object = word(rt, ref);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98418u});
        call_virtual(rt, ctx, object, 0xD8u, {object});
        object = word(rt, ref);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98418u});
        const u32 answer = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
        const u32 target = word(rt, holder);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08C9848Cu});
        call(rt, ctx, 0x0880BA98u, {word(rt, target + 0xE8u), answer});
        call(rt, ctx, guest::holder_destroy, {holder});
        flag = 1u;
    }
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), flag});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// With count > 0 builds the holder 0x0880B8F8 at sp+8, calls the virtual slot 0xC of args[0] and args[1] into the strings at sp+0xC
// and sp+0x10, calls slot 0x54 of args[2] (float result), then 0x0880BB94 on the holder object's +0xE8 with the two strings and that
// float, releases the strings and the holder and sets the flag 1 (else 0); then 0x08A85B1C(out, flag), copies sp+4 to out if out != sp+4
// and releases sp+4.
void func_0880C9B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = static_cast<s32>(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 p0 = frame.at(0u), p1 = frame.at(1u), p4 = frame.at(4u), p8 = frame.at(8u), pC = frame.at(0xCu), p10 = frame.at(0x10u);
    const u32 empty = 0x08D74FD0u;
    u32 flag = 0u;
    if (count > 0) {
        call(rt, ctx, 0x0880B8F8u, {p8});
        const u32 first = word(rt, args);
        if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08C98418u});
        call_virtual(rt, ctx, first, 0xCu, {pC, first});
        const u32 second = word(rt, args + 4u);
        if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08C98418u});
        call_virtual(rt, ctx, second, 0xCu, {p10, second});
        const u32 third = word(rt, args + 8u);
        if (third == 0u) call(rt, ctx, guest::null_object_check, {0x08C98418u});
        const float scale = call_float(rt, ctx, word(rt, word(rt, third) + 0x54u), {third});
        const u32 unit = word(rt, p8);
        if (unit == 0u) call(rt, ctx, guest::null_object_check, {0x08C9848Cu});
        call(rt, ctx, 0x0880BB94u, {word(rt, unit + 0xE8u), pC, p10}, {scale});
        // Release the string cells: nothing for the shared empty cell 0x08D74FD0 + 0xC.
        const u32 data_b = word(rt, p10);
        const u32 header_b = data_b - 0xCu;
        if (header_b != empty && static_cast<s32>(call(rt, ctx, 0x08B60804u, {data_b - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header_b, p1});
        }
        const u32 data_a = word(rt, pC);
        const u32 header_a = data_a - 0xCu;
        if (header_a != empty && static_cast<s32>(call(rt, ctx, 0x08B60804u, {data_a - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header_a, p0});
        }
        call(rt, ctx, guest::holder_destroy, {p8});
        flag = 1u;
    }
    call(rt, ctx, guest::new_integer_object, {p4, flag});
    if (out != p4) call(rt, ctx, guest::holder_reset, {out, word(rt, p4)});
    call(rt, ctx, guest::holder_destroy, {p4});
}

// With count > 0 builds the holder 0x0880B8F8 at sp+8, calls the virtual slot 0xC of objects[0] and objects[1] into the strings at
// sp+0xC and sp+0x10, calls slot 0x54 of objects[2] (float result), then 0x0880BAD8 on the holder object's +0xE8 with the two
// strings and that float, releases the strings and the holder and sets the flag 1 (else 0); then 0x08A85B1C(out, flag), copies sp+4
// to out if out != sp+4 and releases sp+4.
void func_0880CB68(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = static_cast<s32>(argument(ctx, 2));
    const u32 objects = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 p0 = frame.at(0u), p1 = frame.at(1u), p4 = frame.at(4u), p8 = frame.at(8u), pC = frame.at(0xCu), p10 = frame.at(0x10u);
    const u32 empty = 0x08D74FD0u;
    u32 flag = 0u;
    if (count > 0) {
        call(rt, ctx, 0x0880B8F8u, {p8});
        const u32 object0 = word(rt, objects);
        if (object0 == 0u) call(rt, ctx, guest::null_object_check, {0x08C98418u});
        call_virtual(rt, ctx, object0, 0xCu, {pC, object0});
        const u32 object1 = word(rt, objects + 4u);
        if (object1 == 0u) call(rt, ctx, guest::null_object_check, {0x08C98418u});
        call_virtual(rt, ctx, object1, 0xCu, {p10, object1});
        const u32 object2 = word(rt, objects + 8u);
        if (object2 == 0u) call(rt, ctx, guest::null_object_check, {0x08C98418u});
        const float scale = call_float(rt, ctx, word(rt, word(rt, object2) + 0x54u), {object2});
        const u32 buffer_object = word(rt, p8);
        if (buffer_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9848Cu});
        call(rt, ctx, 0x0880BAD8u, {word(rt, buffer_object + 0xE8u), pC, p10}, {scale});
        // Release the string cells: nothing for the shared empty cell 0x08D74FD0 + 0xC.
        const u32 data_b = word(rt, p10);
        const u32 header_b = data_b - 0xCu;
        if (header_b != empty && static_cast<s32>(call(rt, ctx, 0x08B60804u, {data_b - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header_b, p1});
        }
        const u32 data_a = word(rt, pC);
        const u32 header_a = data_a - 0xCu;
        if (header_a != empty && static_cast<s32>(call(rt, ctx, 0x08B60804u, {data_a - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header_a, p0});
        }
        call(rt, ctx, guest::holder_destroy, {p8});
        flag = 1u;
    }
    call(rt, ctx, guest::new_integer_object, {p4, flag});
    if (out != p4) call(rt, ctx, guest::holder_reset, {out, word(rt, p4)});
    call(rt, ctx, guest::holder_destroy, {p4});
}

} // namespace st_08806C44
} // namespace gt::game

GT_DECOMP(0x08806C44u, gt::game::st_08806C44::func_08806C44, gt::ReturnKind::Void);
GT_DECOMP(0x08809650u, gt::game::st_08806C44::func_08809650, gt::ReturnKind::Word);
GT_DECOMP(0x0880C134u, gt::game::st_08806C44::func_0880C134, gt::ReturnKind::Word);
GT_DECOMP(0x0880C1DCu, gt::game::st_08806C44::func_0880C1DC, gt::ReturnKind::Word);
GT_DECOMP(0x0880C9B8u, gt::game::st_08806C44::func_0880C9B8, gt::ReturnKind::Word);
GT_DECOMP(0x0880CB68u, gt::game::st_08806C44::func_0880CB68, gt::ReturnKind::Word);
