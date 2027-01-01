// Structured rewrites of functions from 08BBA268 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BBA268 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters start at `text` (the rep is 0xC bytes before, its count 4 before).
// The shared empty rep is left alone; a count answered as <= 0 frees the rep with `free_rep`(rep, scratch).
static void release_string_434(Runtime &rt, AllegrexContext &ctx, u32 text, u32 empty_rep, u32 free_rep, u32 scratch) {
    const u32 rep = text - 0xCu;
    if (rep == empty_rep) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, free_rep, {rep, scratch});
}

// Destroys the next node of the link member at self+8 (virtual slot 0, given the member's first word) and clears the
// link, then leaves the base vtable 0x08CBF518 in the object.
static void unlink_next_434(Runtime &rt, AllegrexContext &ctx, u32 self, u32 vtable) {
    put(rt, self, vtable);
    const u32 next = word(rt, self + 0xCu);
    if (next != 0u) {
        call_virtual(rt, ctx, next, 0u, {next, word(rt, self + 8u)});
        put(rt, self + 0xCu, 0u);
        put(rt, self + 8u, 0u);
    }
    put(rt, self, methods_08CBF518);
    give(ctx, methods_08CBF518);
}

// Tears down the members at +0x10 and +4 (each emptied by its own routine, then its buffer freed) and sets the base
// vtable 0x08CC4040. `scratch` is two bytes of the caller's frame.
static void destroy_members_434(Runtime &rt, AllegrexContext &ctx, u32 self, u32 scratch) {
    const u32 list_begin = word(rt, self + 0x10u);
    const u32 list_end = word(rt, self + 0x14u);
    put(rt, self, methods_08CC40C0);
    give(ctx, methods_08CC40C0);
    call(rt, ctx, 0x08BBB838u, {list_begin, list_end, scratch + 1u});
    const u32 buffer_10 = word(rt, self + 0x10u);
    give(ctx, buffer_10);
    if (buffer_10 != 0u) call(rt, ctx, guest::free, {buffer_10});
    call(rt, ctx, 0x08BBBA34u, {word(rt, self + 4u), word(rt, self + 8u), scratch});
    const u32 buffer_4 = word(rt, self + 4u);
    give(ctx, buffer_4);
    if (buffer_4 != 0u) call(rt, ctx, guest::free, {buffer_4});
    put(rt, self, methods_08CC4040);
    give(ctx, methods_08CC4040);
}

} // namespace

} // namespace st_08BBA268
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BBA268;

// Constructs `object`: allocates an 8-byte item, initialises it, attaches it through 0x08BB992C and sets the flag at
// +8. Returns the object.
GT_FUNCTION(0x08BBA268u, Class_08CC3C98_construct_with_new_item, Word, (Game &game, Ptr<Object_08B9BD70> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBA268_item> item = static_cast<u32>(operator_new(game, 8u));
    func_08BBA1DC(game);
    item->f4 = 0u;
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    func_08BB992C(game, object, item, 0u);
    object->f8 = 1u;
    return object;
}

// Destructor of a node with vtable 0x08CC3F38: destroys the next node of its link, then continues in 0x08B64654(self).
GT_FUNCTION(0x08BBA5F0u, Class_08CC3F38_destroy_and_free, Void, (Game &game, Ptr<Object_088F957C> self)) {
    {
        GT_FRAME(0x10u);
        unlink_next_434(game.rt, game.ctx, self, methods_08CC3F38);
    }
    operator_delete(game, self);
}

// Destructor of a node with vtable 0x08CC3F08: destroys the next node of its link, then continues in 0x08B64654(self).
GT_FUNCTION(0x08BBB070u, Class_08CC3F08_destroy_and_free, Void, (Game &game, Ptr<Object_088F95A8> self)) {
    {
        GT_FRAME(0x10u);
        unlink_next_434(game.rt, game.ctx, self, methods_08CC3F08);
    }
    operator_delete(game, self);
}

// Deleting destructor of the object `self`: releases its two members, then passes it to 0x08B64654.
GT_FUNCTION(0x08BBBD9Cu, Class_08CC40C0_destroy_and_free, Void, (Game &game, Ptr<Object_08BBB988> self)) {
    GT_FRAME(0x20u);
    destroy_members_434(game.rt, game.ctx, self, frame.at(0u));
    operator_delete(game, self);
}

// Drops one reference of `object` (second argument; count at +4, string at +0). When the count reaches -1 the string
// is released (empty rep 0x08D77498) and the object goes to 0x08B64654.
GT_FUNCTION(0x08BBD8CCu, Class_08CC4F20_release_counted_string, Void, (Game &game, u32, Ptr<Object_08BBD8CC_1> object)) {
    GT_FRAME(0x20u);
    const u32 references = object->reference_count - 1u;
    object->reference_count = references;
    if (references != 0xFFFFFFFFu) {
        return;
    }
    const u32 text = object->text;
    release_string_434(game.rt, game.ctx, text, &g_empty_string_rep, 0x08C74884u, frame.at(0u));
    operator_delete(game, object);
}

// Drops one reference of `object` (second argument; count at +4, string at +0). When the count reaches -1 the string
// is released (empty rep 0x08D75298) and the object goes to 0x08B64654.
GT_FUNCTION(0x08BBEB68u, Class_08CC4ED8_release_counted_string, Void, (Game &game, u32, Ptr<Object_08BBEB68_1> object)) {
    GT_FRAME(0x20u);
    const u32 references = object->reference_count - 1u;
    object->reference_count = references;
    if (references != 0xFFFFFFFFu) {
        return;
    }
    const u32 text = object->text;
    release_string_434(game.rt, game.ctx, text, data_shared_empty_cell, 0x08B93554u, frame.at(0u));
    operator_delete(game, object);
}

// Copies the 16-byte records [begin, end) to `out` (0x08B9432C, then the words +0xC, +4, +8); a null destination is
// skipped but still counted. Returns the end of the destination.
GT_FUNCTION(0x08BBEC68u, copy_construct_records_to, Word, (Game &game, Ptr<Object_088B0AA0> begin, u32 end, u32 out)) {
    GT_FRAME(0x20u);
    for (u32 source = begin; source != end; source += 0x10u, out += 0x10u) {
        if (out == 0u) continue;
        copy_construct_string(game, out, source);
        const u32 field_c = word(game, source + 0xCu);
        const u32 field_4 = word(game, source + 4u);
        const u32 field_8 = word(game, source + 8u);
        put(game, out + 0xCu, field_c);
        put(game, out + 4u, field_4);
        put(game, out + 8u, field_8);
    }
    return out;
}

// Destroys the 20-byte elements [first, last): the list at +4/+8 is emptied, its buffer freed, and the string at +0
// released.
GT_FUNCTION(0x08BBF734u, destroy_named_list_range_2, Void, (Game &game, Ptr<Object_08BBF734> first, u32 last)) {
    GT_FRAME(0x30u);
    for (Ptr<Object_08BBF734> element = first; element != last; ++element) {
        destroy_record_range_3(game, element->range_begin, element->range_end);
        const u32 buffer = element->range_begin;
        if (buffer != 0u) gt_libc_free(game, buffer);
        const u32 text = element->text;
        release_string_434(game.rt, game.ctx, text, data_shared_empty_cell, 0x08B93554u, frame.at(0u));
    }
}

// Fills `count` 20-byte elements from `source`: 0x08B9432C on the element, a fresh copy of the source's 16-byte
// records at +4 (begin), +8 (end), +0xC (capacity end), and the word at +0x10.
GT_FUNCTION(0x08BBF8CCu, construct_twenty_byte_copies, Void, (Game &game, u32 element, u32 count, Ptr<Object_08BBF8CC_2> source)) {
    GT_FRAME(0x30u);
    for (u32 index = 0u; index != count; ++index, element += 0x14u) {
        if (element == 0u) continue;
        copy_construct_string(game, element, address_of(source->string));
        const u32 source_end = source->string.capacity;
        const Ptr<Object_088B0AA0> source_begin = source->string.end;
        put(game, element + 8u, 0u);
        const s32 records = signed_of(source_end - source_begin) >> 4;
        put(game, element + 4u, 0u);
        put(game, element + 0xCu, 0u);
        u32 bytes = 0u;
        Ptr<Object_088B0AA0> buffer = 0u;
        if (records != 0) {
            bytes = static_cast<u32>(records) << 4;
            buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        put(game, element + 8u, buffer);
        put(game, element + 4u, buffer);
        put(game, element + 0xCu, buffer + bytes);
        const u32 copied_end =
            copy_construct_records_to(game, source->string.end, source->string.capacity, buffer);
        put(game, element + 8u, copied_end);
        const u32 field_10 = source->string.f10;
        put(game, element + 0x10u, field_10);
    }
}

} // namespace gt::game

