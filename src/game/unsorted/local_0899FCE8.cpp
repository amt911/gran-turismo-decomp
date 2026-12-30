// Functions that share the helpers of this file.
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

// `count > 0`: a scratch pair (frame +0 / +4) is built (0x089AB370), 0x...(query)(frame +0, a1) fills frame +0 with a handle, the
// object at its address (0x08A5BB7C reports a null one) is given `receive(object, [frame + 4])`, and both frame slots are released
// with 0x08A5B9EC. a0 is unused; a1 / a2 / a3 = key, count, extra word.
void query_and_receive(Game &game, u32 key, u32 count, u32 extra, u32 query, u32 klass, u32 receive) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (static_cast<s32>(count) <= 0) return;
    mRenderContext_holder_from(game, &local_4, extra);
    call_address(game, query, {address_of(local_0), key});
    const u32 object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    call_address(game, receive, {object, local_4});
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &local_4);
}

// Destructor tail of the first kind: set the vtable, release the object at +0x10 unless it is the one 0x08B5C274 names, call the
// virtual at +4 of the object at +8, destroy the member at +0xC (0x08B61BC8), then continue into 0x08B5C280(self).
u32 release_members_then_base(Game &game, u32 self) {
    {
        GT_FRAME(0x10u);
        put(game, self, methods_08CDB7F0);
        const u32 held = word(game, self + 0x10u);
        const u32 shared = func_08B5C274(game);
        if (held != shared) {
            const u32 current = word(game, self + 0x10u);
            if (current != 0u) operator_delete_array(game, current);
        }
        const u32 owner = word(game, self + 8u);
        if (owner != 0u) call_pointer(game, word(game, word(game, owner) + 4u), {owner});
        func_08B61BC8(game, self + 0xCu);
    }
    return func_08B5C280(game, self);
}

// A destructor of an object that owns a reference-counted buffer at `self + 4` (the body starts 0xC in front of the pointer, the
// shared empty body is `empty`): set the first vtable, drop one reference (0x08B60804(buffer - 4, -1)), release the body through
// `release(body, frame)` when the count was not positive, set the second vtable, run 0x08B64654(self).
void release_counted_buffer_then_base(Game &game, u32 self, u32 vtable_before, u32 empty, u32 release) {
    GT_FRAME(0x20u);
    const u32 buffer = word(game, self + 4u);
    const u32 body = buffer - 0xCu;
    put(game, self, vtable_before);
    if (body != empty) {
        const u32 references = exchange_and_add(game, buffer - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) call_address(game, release, {body, frame.at(0u)});
    }
    put(game, self, methods_08CBFF70);
    operator_delete(game, self);
}

// `count == 1`: `first(frame +0, a1)` and `second(frame +4, a3)` fill two scratch slots, the object at frame +0 (0x08A5BB7C reports
// a null one) is given `receive(object, [frame + 4])`, and frame +4 then +0 are released with 0x08A5B9EC.
u32 fill_pair_and_receive(Game &game, u32 key, u32 count, u32 extra, u32 first, u32 second, u32 klass, u32 receive) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    low_word_before(game, 1u);
    if (count != 1u) return 1u;
    call_address(game, first, {address_of(local_0), key});
    call_pointer(game, second, {address_of(local_4), extra});
    const u32 object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    call_address(game, receive, {object, local_4});
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

// Copy-constructs `count` 0x10-byte records at a0 from the one at a2 (0x08B9432C(dest, source), then the words at +4, +8, +0xC);
// null slots are skipped.
void construct_records(Game &game, u32 dest, u32 count, u32 source) {
    GT_FRAME(0x20u);
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            copy_construct_string(game, dest, source);
            const u32 second = word(game, source + 4u);
            const u32 third = word(game, source + 8u);
            const u32 fourth = word(game, source + 0xCu);
            put(game, dest + 4u, second);
            put(game, dest + 8u, third);
            put(game, dest + 0xCu, fourth);
        }
        dest += 0x10u;
    } while (count != done);
}

// Walks the list whose head is the word at 0x08D4067C (node: next at +4; a node whose next has a negative word at +8 ends it) and
// stores into a0[] every node whose flag bit 1 (+0x8B) is clear and whose half at `half_offset` (a2 != 0), or else whose byte
// at +0xE9 is not positive and half at `half_offset`, equals a1; v0 = how many.
u32 collect_matching(Game &game, u32 out, u32 wanted, u32 use_half, u32 half_offset) {
    const u32 head = g_record_chain_head;
    u32 node = static_cast<s32>(word(game, head + 8u)) < 0 ? 0u : head;
    u32 found = 0u;
    while (node != 0u) {
        if ((u8_at(game, node + 0x8Bu) & 2u) == 0u) {
            bool skip = false;
            u32 value;
            if (use_half != 0u) {
                value = sext(u16_at(game, node + half_offset), 16u);
            } else {
                value = sext(u8_at(game, node + 0xE9u), 8u);
                if (static_cast<s32>(value) > 0) skip = true;
                else value = sext(u16_at(game, node + half_offset), 16u);
            }
            if (!skip && value == wanted) {
                put(game, out, node);
                ++found;
                out += 4u;
            }
        }
        u32 next = word(game, node + 4u);
        if (static_cast<s32>(word(game, next + 8u)) < 0) next = 0u;
        node = next;
    }
    return found;
}

} // namespace

GT_FUNCTION(0x0899FCE8u, MScaleBar_openPopup, Void, (Game &game, u32, u32 key, u32 count, u32 extra)) {
    query_and_receive(game, key, count, extra, 0x0899DD60u, text_08CA496C, 0x0899FCC8u);
}

GT_FUNCTION(0x089A7C00u, MRootTransition_pageOut, Void, (Game &game, u32, u32 key, u32 count, u32 extra)) {
    query_and_receive(game, key, count, extra, 0x089A6B34u, text_08CA4F8C, 0x089A7A38u);
}

GT_FUNCTION(0x089A7E7Cu, MRootTransition_syncIn, Void, (Game &game, u32, u32 key, u32 count, u32 extra)) {
    query_and_receive(game, key, count, extra, 0x089A6B34u, text_08CA4F8C, 0x089A7E14u);
}

GT_FUNCTION(0x089A7EFCu, MRootTransition_syncOut, Void, (Game &game, u32, u32 key, u32 count, u32 extra)) {
    query_and_receive(game, key, count, extra, 0x089A6B34u, text_08CA4F8C, 0x089A7C80u);
}

GT_FUNCTION(0x089A8144u, MRootTransition_pageIn, Void, (Game &game, u32, u32 key, u32 count, u32 extra)) {
    query_and_receive(game, key, count, extra, 0x089A6B34u, text_08CA4F8C, 0x089A7F7Cu);
}

GT_FUNCTION(0x089AB9FCu, func_089AB9FC, Word, (Game &game, u32, u32 key, u32 count, u32 extra)) {
    return fill_pair_and_receive(game, key, count, extra, 0x089AB370u, 0x08969244u, text_08CA50C4, 0x089AB114u);
}

GT_FUNCTION(0x089B7988u, MOptionMenu_openPopup, Void, (Game &game, u32, u32 key, u32 count, u32 extra)) {
    query_and_receive(game, key, count, extra, 0x089B6204u, text_08CA5920, 0x089B796Cu);
}

GT_FUNCTION(0x089CF2B0u, MListBox_leaveDragMode, Word, (Game &game, u32, u32 key, u32 count, u32 extra)) {
    return fill_pair_and_receive(game, key, count, extra, 0x089CD62Cu, 0x089AB370u, text_08CA69B8, 0x089CF190u);
}

GT_FUNCTION(0x089E6FA0u, MIconBox_leaveDragMode, Word, (Game &game, u32, u32 key, u32 count, u32 extra)) {
    return fill_pair_and_receive(game, key, count, extra, 0x089E5E50u, 0x089AB370u, text_08CA7A10, 0x089E6EECu);
}

GT_FUNCTION(0x08ADE328u, collect_matching_nodes, Word, (Game &game, Ptr<u32> out, u32 wanted, u32 use_half)) {
    return collect_matching(game, out, wanted, use_half, 0x12u);
}

GT_FUNCTION(0x08ADE4ACu, collect_matching_nodes_2, Word, (Game &game, Ptr<u32> out, u32 wanted, u32 use_half)) {
    return collect_matching(game, out, wanted, use_half, 0x20u);
}

GT_FUNCTION(0x08BBE850u, construct_string_record_copies, Void, (Game &game, Ptr<Object_088B0AA0> dest, u32 count, Ptr<Object_08BBE850_2> source)) {
    construct_records(game, dest, count, source);
}

GT_FUNCTION(0x08BBEFC8u, construct_count_record_copies, Void, (Game &game, Ptr<Object_088B0AA0> dest, u32 count, Ptr<Object_08BBE850_2> source)) {
    construct_records(game, dest, count, source);
}

GT_FUNCTION(0x08BC3A40u, Class_08CC4F50_destroy_and_free, Void, (Game &game, Ptr<Object_08BBE3D0> self)) {
    release_counted_buffer_then_base(game, self, methods_08CC4F50, &g_empty_string_rep, 0x08C74884u);
}

GT_FUNCTION(0x08BC3BC0u, Class_08CC4F08_destroy_and_free, Void, (Game &game, Ptr<Object_08BBDC2C> self)) {
    release_counted_buffer_then_base(game, self, methods_08CC4F08, data_shared_empty_cell, 0x08B93554u);
}

GT_FUNCTION(0x08C5A09Cu, func_08C5A09C, Word, (Game &game, Ptr<Object_08B610C0> self)) {
    return release_members_then_base(game, self);
}

GT_FUNCTION(0x08C5A130u, Timepunct_destroy, Word, (Game &game, Ptr<Object_08B610C0> self)) {
    return release_members_then_base(game, self);
}

} // namespace gt::game
