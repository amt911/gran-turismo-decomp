// Structured rewrites of functions from 08AC79B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC79B0 {

using namespace gt::game::structured;

} // namespace st_08AC79B0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AC79B0;

// a0 = holder of an object pointer, out = buffer, a3 passed through: with a null object returns 0x80001002,
// otherwise tail-calls 0x08ACA378(object, [holder+4], buffer, a3).
GT_FUNCTION(0x08ACA438u, get_held_entry_by_index, Word, (Game &game, Ptr<Object_08ACA438> holder, Ptr<Object_08ACA378_2> out)) {
    const Ptr<Object_08ACA378> object = holder->f0;
    if (object == 0u) {
        return 0x80001002u;
    }
    const u32 extra = holder->extra;
      // v0 still holds the object pointer
    return get_entry_by_index(game, object, extra, out);
}

// Takes the global lock at 0x08D69170 (0x08B319A4, else 0x08B327AC), reads the record of self (a0) through
// 0x08ACB910(self, frame), then sets frame+0x30 = 1 and calls 0x08ACBC78(self, frame). Returns 0 when either step fails.
GT_FUNCTION(0x08ACBFF0u, request_infrastructure_status, Word, (Game &game, Ptr<Object_08ACB910> self)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08ACB788_1, local_0, 0u);
    if (func_08B319A4(game) == 0u) {
        const u32 locked = Class_08CDA730_switch_network_mode(game, &g_network_manager, 1u);
        if (locked == 0u) return 0u;
    }
    if (initialize_record_from_global_table(game, self, pointer_cast<Object_08ACB910_1>(&local_0)) == 0u) {
        return 0u;
    }
    local_0.requests[3].f0 = 1u;
    return start_with_record_if_idle(game, self, &local_0);
}

// a0 = self, a1 = 8 name pointers: sizes every named resource, loads them (through a temporary area when memory allows)
// and creates one object per loaded name at self+0x74+4*i. Ends in the unlock tail call 0x08B34B24(self + 4).
GT_FUNCTION(0x08AD0C9Cu, Class_08CD6BF8_load_named_resources, Word, (Game &game, Ptr<Object_08AD097C> self, u32 names)) {
    u32 lock;
    {
        GT_FRAME(0x140u);
        const u32 pointers = frame.at(0x0u);
        const u32 sizes = frame.at(0x20u);
        const Ptr<Object_08AD0C9C_vtable> vtable = self->method_table;
        put(game, frame.at(0x100u), self + 4u);
        call_pointer(game, vtable->load_named_resources, {self, names});
        RecursiveLock_acquire(game, word(game, frame.at(0x100u)));
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            put(game, pointers + offset, 0u);
            put(game, sizes + offset, 0u);
        }

        u32 total = 0u;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            const Ptr<s8> name = word(game, names + offset);
            if (name == 0u) break;
            if (*name == 0) continue;
            get_file_status(game, frame.at(0x80u), name);
            for (u32 field = 0u; field != 0x3Cu; field += 4u)
                put(game, frame.at(0x40u) + field, word(game, frame.at(0x80u) + field));
            if (word(game, frame.at(0x40u)) != 0u) continue;
            const u32 size = (word(game, frame.at(0x50u)) + 0x7Fu) & ~0x7Fu;
            put(game, sizes + offset, size);
            total = total + size + 0x80u;
        }

        if (total != 0u) {
            const u32 saved = raise_thread_priority(game);
            const u32 available = get_available_memory_size(game);
            u32 reserve = 0u;
            if (total < available) {
                const u32 spare = (available - total) >> 1;
                if (spare != 0u) reserve = static_cast<u32>(gt_libc_malloc(game, spare));
            }
            for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
                const Ptr<s8> name = word(game, names + offset);
                if (name == 0u) break;
                if (*name == 0) continue;
                const u32 size = word(game, sizes + offset);
                if (size != 0u) {
                    const u32 pointer = allocate_rounded_to_64(game, size, 1u);
                    put(game, pointers + offset, pointer);
                }
            }
            gt_libc_free(game, reserve);
            func_08B2E0A4(game, saved);
        }

        u32 object = self;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u, object += 4u) {
            const Ptr<s8> name = word(game, names + offset);
            put(game, object + 0x74u, 0u);
            if (name == 0u) {
                break;
            }
            if (*name == 0) {
                continue;
            }
            const u32 size = word(game, sizes + offset);
            if (size == 0u) {
                continue;
            }
            build_file_record_with_empty_ranges(game, frame.at(0xC0u), name, word(game, pointers + offset), size, 1u);
            for (u32 field = 0u; field != 0x3Cu; field += 4u)
                put(game, frame.at(0x40u) + field, word(game, frame.at(0xC0u) + field));
            const Ptr<Object_0890153C> created = word(game, frame.at(0x60u));
            put(game, object + 0x74u, created);
            if (has_3sxt_tag(game, pointer_cast<Object_08AF6CE8>(created)) == 0u) continue;
            relocate_track_block(game, created, 0u);
            place_all_textures(game, created, 0xFFFFFFFFu);
        }
        lock = word(game, frame.at(0x100u));
    }
    return static_cast<u32>(RecursiveLock_release(game, lock));
}

// Looks up the entry at `index` in the 0x08D405FC table (word at +0x28 entries, base at +0x24, 0x58 bytes each);
// answers the entry when in range and bit 0 of its word +0xC is set, otherwise 0 (logging when `complain` is set).
GT_FUNCTION(0x08AD9E74u, get_active_entry, Word, (Game &game, u32 index, u32 complain)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AD9E74_table> table = pointer_cast<Object_08AD9E74_table>(&g_entry_system_state);
    if (signed_of(index) >= 0 && signed_of(table->count - 1u) >= signed_of(index)) {
        const Ptr<Object_08AD9E74_result> entry = table->entries + index * 0x58u;
        if ((entry->fC & 0x1u) != 0u) {
            return entry;
        }
    }
    if (complain != 0u && (g_log_flags->flags & 0x2u) != 0u) {
        log_formatted_message(game, g_log_target, text_08C90B68, 0x6Cu, text_08C90B74, complain, index);
    }
    return 0u;
}

} // namespace gt::game

