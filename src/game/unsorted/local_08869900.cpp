// Functions that share the helpers of this file.
#include "gt/globals/08CD7.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"


namespace gt::game {

using namespace structured;

namespace {

} // namespace

// Constructor of `self`: builds the sub-objects at +0x28, +0x74, +0x80, +0x90 and +0x1B0, sets the vtable word at +0x1A0,
// reserves 8 words in the emptied vector at +0x1A4 and sets the byte at +0x1C4. Returns 1.
GT_FUNCTION(0x08869900u, Class_08CD70F8_construct, Word, (Game &game, Ptr<Object_08869900> self)) {
    GT_FRAME(0x10u);
    VisibleRegisters visible(game);
    visible.set(0u, self);
    LightMutex_create(game, address_of(self->mutex));
    init_list_and_lock(game, self + 0x28u);
    construct_clear_header_holder(game, self + 0x74u);
    construct_contact_world(game, self + 0x80u, 0u, 0u, 0u);
    construct_screen_component(game, self + 0x90u);
    self->method_table = methods_08CD70F8;
    const Ptr<Object_08B8EA8C> words = address_of(self->f1A4);
    words->begin = 0u;
    words->end = 0u;
    words->f8 = 0u;
    reserve_word_capacity(game, words, 8u);
    func_0886A658(game, address_of(self->f1B0));
    self->f1C4 = 1u;
    return 1u;
}

// Translates the open `flags` into the system's ones and opens `path` with permissions 0644.
GT_FUNCTION(0x08B7748Cu, open_path_translate_flags, Word, (Game &game, u32 path, u32 flags)) {
    GT_SHARED_FRAME(0x30u);
    // The variadic tail is spilled into the frame.
    for (u32 n = 2u; n < 8u; ++n) put(game, frame.at(0x10u + 4u * n), later_argument(game, n));
    u32 mode = 0u;
    switch (flags & 3u) {
    case 0u: mode = 1u; break;
    case 1u: mode = 2u; break;
    case 2u: mode = 3u; break;
    default: break;
    }
    if ((flags & 8u) != 0u) mode |= 0x100u;
    const u32 with_bit_9 = mode | (flags & 0x200u);
    mode |= flags & 0xE00u;
    const u32 with_bit_2 = mode | 4u;
    if ((flags & 0x4000u) != 0u) mode = with_bit_2;
    return platform::open(game, path, mode, 0x1A4);
}

// Heap build over the 8-byte records [start, end): sifts each record from index (count - 2) / 2 down to 0. Under 16 bytes does nothing.
GT_FUNCTION(0x08BDB740u, make_heap_int64, Void, (Game &game, Ptr<Object_08BDB740> start, Ptr<Object_08BDB740_1> end)) {
    u32 spare = later_argument(game, 3u);
    const s32 length = signed_of(end - start);
    GT_FRAME(0x20u);
    if (length < 0x10) return;
    const s32 count = length >> 3;
    const s32 top = (count - 2) / 2;
    u32 record = start + static_cast<u32>(top) * 8u;
    for (s32 index = top; index >= 0; --index) {
        const u32 low = Ptr<Object_08BDB740>(record)->low;
        const u32 high = Ptr<Object_08BDB740>(record)->high;
        adjust_heap_int64(game, pointer_cast<Object_08BDB598>(start), static_cast<u32>(index), count, spare, low, high);
        spare = 0u;
        record -= 8u;
    }
}

// Heap sort of the 8-byte records [start, end): the top goes to the end and adjust_heap_int64 sifts the displaced record into the smaller heap.
GT_FUNCTION(0x08BDB9ECu, sort_heap_int64, Void, (Game &game, Ptr<Object_08BDB740> start, Ptr<Object_08BDB740_1> end)) {
    u32 spare = later_argument(game, 3u);
    const u32 length = end - start;
    GT_FRAME(0x20u);
    if (signed_of(length) < 0x10) return;
    u32 record = end;
    s32 left = signed_of(length);
    do {
        record -= 8u;
        left -= 8;
        const u32 first = start->low;
        const u32 second = start->high;
        const u32 low = Ptr<Object_08BDB740_1>(record)->low;
        const u32 high = Ptr<Object_08BDB740_1>(record)->high;
        Ptr<Object_08BDB740_1>(record)->low = first;
        Ptr<Object_08BDB740_1>(record)->high = second;
        adjust_heap_int64(game, pointer_cast<Object_08BDB598>(start), 0u, left >> 3, spare, low, high);
        spare = 0u;
    } while (left >= 0x10);
}

// Heap sort of the 8-byte pairs in [first, last): the top goes to the end and sift_down_heap_wide_key sifts the displaced pair into the smaller heap.
GT_FUNCTION(0x08C3E450u, sort_heap_wide_key, Void, (Game &game, Ptr<Object_08AD6A00> first, u32 last)) {
    GT_FRAME(0x20u);
    s32 bytes = signed_of(last - first);
    while (bytes >= 16) {
        last -= 8u;
        const u32 top_low = first->key_low;
        const u32 top_high = first->key_high;
        const u32 low = Ptr<Object_08AD6A00_1>(last)->f0;
        const u32 high = Ptr<Object_08AD6A00_1>(last)->f4;
        Ptr<Object_08AD6A00_1>(last)->f0 = top_low;
        bytes -= 8;
        Ptr<Object_08AD6A00_1>(last)->f4 = top_high;
        // The fourth argument is never set here: it goes on as the previous call left it.
        sift_down_heap_wide_key(game, first, 0u, static_cast<u32>(bytes >> 3), later_argument(game, 3u), low, high);
    }
}

} // namespace gt::game
