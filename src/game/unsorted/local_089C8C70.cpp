// Functions that share the helpers of this file.
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 slot, u32 allocator) {
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    const u32 chars = word(game, slot);
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, rep);
}

void lookup_or_create(Game &game, u32 self, u32 first, u32 third) {
    constexpr u32 kLockAddress = &g_entries_mutex;
    constexpr u32 kLanguageIndex = &g_language_setting;
    constexpr u32 kKeyFormat = text_08CA6664;
    GT_FRAME(0xE0u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    const u32 map = self + 0x48u;
    const u32 header = self + 0x4Cu;

    gt_libc_page_heap_heap_lock(game, kLockAddress);
    const u32 language = get_language_code(game, word(game, kLanguageIndex));
    gt_libc_snprintf(game, sp(0x28u), 0x80u, kKeyFormat, word(game, first), language, word(game, third));
    String_from_text(game, sp(0x10u), sp(0x28u), sp(4u));
    const u32 found = find_by_key(game, map, sp(0x10u));
    release_string(game, sp(0x10u), sp(2u));

    if (header == found) {
        Class_08CCFA50_new_object(game, sp(0x14u));
        const u32 object = word(game, sp(0x14u));
        if (object == 0u) (void)gt_core_null_object_check(game);
        func_089F0AF4(game, object, sp(0x28u));
        String_from_text(game, sp(0xCu), sp(0x28u), sp(3u));
        const u32 point = find_lower_bound(game, map, sp(0xCu));

        u32 node = point;
        bool existing = false;
        if (point != header) {
            const u32 length = word(game, word(game, sp(0xCu)) - 0xCu);
            const u32 point_length = word(game, word(game, point + 0x10u) - 0xCu);
            put(game, sp(0x18u), length);
            put(game, sp(0x1Cu), point_length);
            const u32 shorter = point_length < length ? point_length : length;
            s32 order = static_cast<s32>(length - point_length);
            const s32 compared = static_cast<s32>(
                gt_libc_memcmp(game, word(game, sp(0xCu)), word(game, point + 0x10u), shorter));
            if (compared != 0) order = compared;
            existing = order >= 0;
        }
        if (!existing) {
            Class_08CCFA50_new_object(game, sp(8u));
            String_copy(game, sp(0x20u), sp(0xCu));
            func_089F09EC(game, sp(0x24u), sp(8u));
            const u32 inserted = insert_with_hint_2(game, map, point, sp(0x20u));
            gt_core_holder_destroy(game, sp(0x24u));
            release_string(game, sp(0x20u), sp(1u));
            gt_core_holder_destroy(game, sp(8u));
            node = inserted;
        }
        if (node + 0x14u != sp(0x14u)) (void)gt_core_holder_reset(game, node + 0x14u, word(game, sp(0x14u)));
        release_string(game, sp(0xCu), sp(0u));
        gt_core_holder_destroy(game, sp(0x14u));
    }
    gt_libc_page_heap_heap_unlock(game, kLockAddress);
}

} // namespace

GT_FUNCTION(0x089C8C70u, lookup_or_create_entry, Void, (Game &game, Ptr<Object_089C8C70> self, Ptr<u32> first, Ptr<u32> third)) {
    lookup_or_create(game, self, first, third);
}

} // namespace gt::game
