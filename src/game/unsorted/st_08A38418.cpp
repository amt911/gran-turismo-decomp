// Structured rewrites of functions from 08A38418 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A38418 {

using namespace gt::game::structured;

// (self, holder, count, object): a positive count asks the object's entry (virtual +0x3C) and stores the answer in the holder's
// element (+0x14); otherwise the element's word at +0x9D8 goes into a new integer object that `self` receives.
void func_08A38418(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (count > 0) {
        call(rt, ctx, 0x08A85940u, {frame.at(0xCu), object});
        const u32 entry = word(rt, frame.at(0xCu));
        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD294u});
        const u32 answer = call_virtual(rt, ctx, entry, 0x3Cu, {entry});
        call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
        call(rt, ctx, 0x08A38038u, {frame.at(0x8u), holder});
        const u32 element = word(rt, frame.at(0x8u));
        if (element == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD29Cu});
        call(rt, ctx, 0x08B1ED7Cu, {element + 0x14u, answer});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x8u)});
    } else {
        call(rt, ctx, 0x08A38038u, {frame.at(0x4u), holder});
        const u32 element = word(rt, frame.at(0x4u));
        if (element == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD29Cu});
        const u32 value = word(rt, element + 0x9D8u);
        put(rt, frame.at(0x10u), value);
        call(rt, ctx, guest::holder_destroy, {frame.at(0x4u)});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), word(rt, frame.at(0x10u))});
        if (self != frame.at(0u)) call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(0u))});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
}

// (object, data, selector): offers the data to 0x08A4EE1C. If taken and flag 0x4000 of +0x58 is set, offers the converted
// character 0x2E three times and returns 1; otherwise keeps the data's 6 bytes at +0x90 and returns 0.
void func_08A4F3CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 data = argument(ctx, 1);
    const u32 selector = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 accepted = call(rt, ctx, 0x08A4EE1Cu, {object, data, selector});
    if (accepted != 0u && (word(rt, object + 0x58u) & 0x4000u) != 0u) {
        const u64 converted = call_wide(rt, ctx, 0x08A4F5C0u, {0x2Eu});
        const u32 characters = static_cast<u32>(converted);
        put16(rt, frame.at(0x14u), static_cast<u32>(converted >> 32));
        const u32 last = u16_at(rt, frame.at(0x14u));
        put(rt, frame.at(0u), characters);
        put(rt, frame.at(0x10u), characters);
        put16(rt, frame.at(0x4u), last);
        call(rt, ctx, 0x08A4EE1Cu, {object, frame.at(0u), selector});
        call(rt, ctx, 0x08A4EE1Cu, {object, frame.at(0u), selector});
        call(rt, ctx, 0x08A4EE1Cu, {object, frame.at(0u), selector});
        give(ctx, 1u);
        return;
    }
    put(rt, object + 0x90u, unaligned_word(rt, data));
    put16(rt, object + 0x94u, u16_at(rt, data + 4u));
    give(ctx, 0u);
}

} // namespace st_08A38418
} // namespace gt::game

GT_DECOMP(0x08A38418u, gt::game::st_08A38418::func_08A38418, gt::ReturnKind::Word);
GT_DECOMP(0x08A4F3CCu, gt::game::st_08A38418::func_08A4F3CC, gt::ReturnKind::Word);
