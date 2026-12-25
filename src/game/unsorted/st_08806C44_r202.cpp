// Structured rewrites of functions from 08806C44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08806C44_r202 {

using namespace gt::game::structured;

// Rebuilds the ten-entry 0x18-byte table from a holder's seven members and inserts the record (id pair, score, flags, two
// words) into the copy of the key's table, then replaces the string in *output with the index of the inserted entry.
// Does nothing when kind (a2) is below 7. output = a0, key = a1, holder = a3.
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
        const u32 id_high = given_high(ctx);
        put(rt, frame.at(0x1Cu), ask(member(8u), 0x3Cu));
        put(rt, frame.at(0x18u), ask(member(0xCu), 0x3Cu));
        put(rt, frame.at(0x14u), ask(member(0x10u), 0x3Cu));
        put(rt, frame.at(0x10u), ask(member(0x14u), 0x3Cu));
        const u32 extra_low = ask(member(0x18u), 0x40u);
        const u32 extra_high = given_high(ctx);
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
        // Nothing is inserted when the last equal entry is ahead of the place for the new one.
        s32 shown = -1;
        if (match >= position) {
            for (s32 at = match; position < at; --at) {
                const u32 from = table + 0x18u * static_cast<u32>(at - 1);
                const u32 to = table + 0x18u * static_cast<u32>(at);
                const u32 w0 = word(rt, from);
                const u32 w1 = word(rt, from + 4u);
                const u32 w2 = word(rt, from + 8u);
                const u32 b0 = u8_at(rt, from + 0xCu);
                const u32 b1 = u8_at(rt, from + 0xDu);
                const u32 b2 = u8_at(rt, from + 0xEu);
                const u32 b3 = u8_at(rt, from + 0xFu);
                const u32 w4 = word(rt, from + 0x10u);
                const u32 w5 = word(rt, from + 0x14u);
                put(rt, to + 8u, w2);
                put(rt, to, w0);
                put(rt, to + 4u, w1);
                put8(rt, to + 0xCu, b0);
                put8(rt, to + 0xDu, b1);
                put8(rt, to + 0xEu, b2);
                put8(rt, to + 0xFu, b3);
                put(rt, to + 0x10u, w4);
                put(rt, to + 0x14u, w5);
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

} // namespace st_08806C44_r202
} // namespace gt::game

GT_DECOMP(0x08806C44u, gt::game::st_08806C44_r202::func_08806C44, gt::ReturnKind::Void);
