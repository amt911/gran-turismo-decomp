// Functions that share the helpers of this file.
#include "gt/types/089B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The object in the holder; a null one is reported before it is used.
u32 held_object(Game &game, u32 holder) {
    const u32 found = word(game, holder);
    if (found == 0u) gt_core_null_object_check(game);
    return found;
}
// Gives the word vector (begin at +0, end at +4) the wanted size; `zero` is the cell for the value of new elements.
void resize_words(Game &game, u32 vector, u32 wanted, u32 zero) {
    const u32 begin = word(game, vector);
    const u32 end = word(game, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    put(game, zero, 0u);
    if (wanted < size) {
        erase_render_page_word_range(game, vector, begin + (wanted << 2), end);
    } else {
        fill_insert_words(game, vector, end, wanted - size, zero);
    }
}

} // namespace

// Starts a page: collects the arguments into a temporary word vector and hands it to the object made from `handle`.
// `holder` points to an object that lists them itself, or else to an array of `count` sources.
GT_FUNCTION(0x089B2324u, MRenderContext_startPage, Void, (Game &game, u32, u32 handle, u32 count, Ptr<Object_0880B184_2> holder)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_0880B184_2, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    if (signed_of(count) <= 0) return;
    const u32 vector = frame.at(0x1Cu);
    const u32 vector_end = frame.at(0x20u);
    const u32 vector_capacity = frame.at(0x24u);
    put(game, vector, 0u);
    put(game, vector_end, 0u);
    put(game, vector_capacity, 0u);
    const u32 first = held_object(game, holder);
    const u32 kind = call_virtual(game, first, 0x78u, {first}).v0;
    GT_LOCAL(u32, cell, 0xCu);
    if (kind != 0u) {
        const u32 second = held_object(game, holder);
        const u32 wanted = call_virtual(game, second, 0x7Cu, {second}).v0;
        resize_words(game, vector, wanted, address_of(local_8));
        for (u32 index = 0u; index != wanted; ++index) {
            const Ptr<u32> slot = word(game, vector) + (index << 2);
            const Ptr<Object_089B2324_current> current = held_object(game, holder);
            const u32 method = current->f0->f84;
            call_pointer(game, method, {address_of(local_14), current, index});
            mRootWindow_holder_from(game, address_of(local_18), &local_14);
            *slot = local_18;
            gt_core_holder_destroy(game, &local_18);
            gt_core_holder_destroy(game, &local_14.f0);
        }
    } else {
        resize_words(game, vector, count, address_of(local_4));
        Ptr<Object_0880B184_2> source = holder;
        for (u32 index = 0u; index != count; ++index) {
            const Ptr<u32> slot = word(game, vector) + (index << 2);
            mRootWindow_holder_from(game, address_of(local_10), source);
            *slot = local_10;
            gt_core_holder_destroy(game, &local_10);
            ++source;
        }
    }
    mRenderContext_holder_from(game, &cell, handle);
    const Ptr<Object_08809BB0_1> target = cell;
    if (target == 0u) gt_core_null_object_check(game);
    replace_pages(game, target, vector);
    gt_core_holder_destroy(game, &cell);
    const u32 begin = word(game, vector);
    func_08BF8B48(game, begin, word(game, vector_end));
    const u32 block = word(game, vector);
    if (block != 0u) free_memory(game, block);
}

} // namespace gt::game
