// Functions that share the helpers of this file.
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Checks entry count-1 of the owner's table for the object and updates bit 1 of the object's flag byte at +0x4F.
// Arguments: object, owner (table at +0x10), value, count. Returns the object's word +0, or 0 for a count of 0.
GT_FUNCTION(0x088F13A4u, func_088F13A4, Word, (Game &game, u32 self, u32 owner, u32 value, u32 count)) {
    Frame frame(game, 0x40u);
    func_088F1288(game, self);
    if (count == 0u) return 0u;
    const u32 index = count - 1u;
    const u32 table = word(game, owner + 0x10u);
    u32 kind = 0u;
    if (index < 8u) kind = u8_at(game, table + index * 8u + 0x24u);
    if (func_088EF910(game, word(game, owner + 0x18u)) == 0u) return word(game, self);
    const auto finish = [&](bool set) {
        const u32 flags = u8_at(game, self + 0x4Fu);
        put8(game, self + 0x4Fu, set ? flags | 2u : flags & ~2u);
        return word(game, self);
    };
    if (u8_at(game, table + 0x6Bu) == 0u) return finish(true);
    const u32 object = func_088DCD90(game, word(game, owner), value);
    if (object == 0u) return finish(false);
    const s32 total = static_cast<s32>(call_virtual(game, object, 0x8Cu, {object}).v0);
    s32 hits = 0;
    for (s32 i = 0; i < total; ++i) {
        if (call_virtual(game, object, 0x94u, {object, static_cast<u32>(i)}).v0 != 0u) ++hits;
    }
    if (total <= 0 || hits != total) return finish(true);
    const u32 second = word(game, owner + 4u);
    const float amount = call_virtual(game, second, 0x14u, {second}).f0;
    float level = float_at(game, self + 0x14u);
    if (level < amount * 0.5f) level += amount;
    if (call_virtual(game, second, 0x3Cu, {second, frame.at(0u)}).v0 != 0u && !(level < float_at(game, frame.at(0u)))) return finish(true);
    if ((u8_at(game, self + 0x4Fu) & 2u) != 0u && u8_at(game, self + 0x50u) == 0u) {
        const u32 result = func_088F10BC(game, kind, 0x64u);
        func_088F1098(game, self, result, 5u);
    }
    return finish(false);
}

// MMusic::getGroups(out, music): builds a list with one string holder for each group of the music object and copies its holder to `out`.
GT_FUNCTION(0x08A3C544u, MMusic_getGroups, Word, (Game &game, u32 out, u32 source_music)) {
    Frame frame(game, 0x60u);
    const u32 allocator = frame.at(1u), text = frame.at(4u), element_holder = frame.at(8u);
    const u32 music_holder = frame.at(0xCu), list_holder = frame.at(0x10u), saved_out = frame.at(0x20u);
    put(game, saved_out, out);
    func_08A3A9D0(game, music_holder, source_music);
    const u32 object = word(game, music_holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 source = word(game, object + 0x14u);
    gt_core_holder_destroy(game, music_holder);
    const u32 count = func_08ABCA48(game, source);
    func_08A98C1C(game, list_holder, count);
    u32 destination = word(game, saved_out);
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        do {
            const u32 vector = word(game, list_holder);
            const u32 element = word(game, vector + 0x14u) + (index << 2);
            const u32 item = func_08ABCA74(game, source, index);
            func_08B85EB8(game, text, item, allocator);
            func_08A6D2D4(game, element_holder, text);
            if (element != element_holder) gt_core_holder_reset(game, element, word(game, element_holder));
            gt_core_holder_destroy(game, element_holder);
            const u32 data = word(game, text);
            if (data - 0xCu != 0x08D74FD0u) {
                const u32 references = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
                if (static_cast<s32>(references) <= 0) func_08B8542C(game, data - 0xCu);
            }
            ++index;
        } while (count != index);
        destination = word(game, saved_out);
    }
    if (destination != list_holder) gt_core_holder_reset(game, destination, word(game, list_holder));
    return gt_core_holder_destroy(game, list_holder);
}

} // namespace gt::game
