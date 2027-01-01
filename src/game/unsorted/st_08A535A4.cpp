// Structured rewrites of functions from 08A535A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Shared body of the two identical constructors 0x08A582D0 and 0x08A58394.
static u32 construct_owner_holder_r236(Game &game, u32 self, u32 owner) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    SlotObject_construct(game, self);
    put(game, self, methods_of_stRecord);
    func_08A52A98(game, self + 0x14u, owner);
    const u32 object = word(game, owner);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x120u, {object}).v0;
    const u32 block = allocate_memory(game, 0x18u, 4u);
    Class_08CD2100_construct(game, block, 0u, answer, 0u, 0u);
    local_0.f0 = block;
    result = gt_core_holder_copy_2(game, self + 0x18u, &local_0);
    put(game, self + 0x1Cu, 0u);
    return result;
}

// Returns *(self+0x54) unchanged when it is not negative. Otherwise builds a value from
// (key, third, count, extra), wraps it in a 0x18-byte node (vtable 0x08CD1F48) and inserts it into
// the map at self+0x38 under `key`, or copies its payload into the entry already there.
GT_FUNCTION(0x08A535A4u, define_member, Void, (Game &game, Ptr<Object_0881B068> self, Ptr<u32> key, Ptr<u32> third, u32 count, u32 extra)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08A5BAB8_1, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const u32 flag = word(game, self + 0x54u);
    if (signed_of(flag) >= 0) return;
    GT_LOCAL(Object_08A5BAD8, value, 0x10u);
    GT_LOCAL(Object_08A5BAB8, handle, 0x14u);
    func_08A52A98(game, &value.core, third);
    if (signed_of(count) >= 0) {
        const Ptr<stArray> block = allocate_memory(game, 0x44u, 4u);
        stArray_construct(game, block, &value.core, count);
        local_8 = block;
        Holder_copy_6(game, address_of(local_C), address_of(local_8));
        if (address_of(value) != address_of(local_C))
            gt_core_holder_reset(game, &value, local_C);
        gt_core_holder_destroy(game, &local_C);
    }
    const Ptr<Object_08C1D0C8> node = allocate_memory(game, 0x18u, 4u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(node));
    node->method_table = methods_08CD1F48;
    func_08A52A98(game, address_of(node->core_holder), &value.core);
    node->extra = extra;
    node->f14 = 0xFFFFFFFFu;
    const Ptr<Object_089BA6E8_2> map = address_of(self->member_map);
    const u32 map_end = self + 0x3Cu;
    local_4.f0 = node;
    gt_core_holder_copy_2(game, &handle, &local_4);
    const Ptr<Object_08B5F174> entry = find_structure_member_for_define(game, map, key);
    const Ptr<Object_08A535A4_holder> holder = handle.core_holder;
    if (map_end != entry) {
        const Ptr<u32> slot = entry + 0x14u;
        GT_LOCAL(u32, copy, 0x18u);
        func_08A590CC(game, address_of(copy), slot);
        const Ptr<Object_08A535A4_target> target = handle.core_holder;
        Ptr<Object_08A535A4_source> source = copy;
        if (target == 0u) {
            gt_core_null_object_check(game);
            source = copy;
        }
        if (source == 0u) gt_core_null_object_check(game);
        const u32 payload = source->f14;
        target->payload = payload;
        if (slot != address_of(handle)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), handle.core_holder);
        gt_core_holder_destroy(game, &copy);
    } else {
        if (holder == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089BA6E8_2> payload = map->member_list.key;
        holder->payload = payload;
        const Ptr<Object_08B5F174> lower = lower_bound_structure_member(game, map, key);
        Ptr<Object_08B5F174> result = lower;
        bool missing = map_end == lower;
        if (!missing) {
            const Ptr<Object_08838DA8_1> found = lower->entry.f0;
            missing = *key < found;
        }
        if (missing) {
            GT_LOCAL(Object_08A5BAB8, empty, 0u);
            GT_LOCAL(u32, inserted, 0x1Cu);
            GT_LOCAL(u32, text, 0x20u);
            gt_core_holder_copy_2(game, &empty, &g_empty_holder);
            Symbol_copy(game, &inserted, key);
            func_08A590CC(game, address_of(text), address_of(empty));
            result = insert_structure_member_with_hint(game, map, lower, address_of(inserted));
            gt_core_holder_destroy(game, &text);
            Symbol_release(game, &inserted);
            gt_core_holder_destroy(game, &empty.core_holder);
        }
        const Ptr<u32> slot = result + 0x14u;
        if (slot != address_of(handle)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), handle.core_holder);
    }
    gt_core_holder_destroy(game, &handle.core_holder);
    gt_core_holder_destroy(game, &value.core);
}

// Constructor (self, owner): sets the vtable 0x08CB7730, initialises the member at +0x14 with `owner`, stores the result of the
// owner's virtual +0x120 in a 0x18-byte block built by 0x08A56018 and holds it through 0x08A5BAB8 at self+0x18.
GT_FUNCTION(0x08A582D0u, construct_owner_holder_from_virtual, Word, (Game &game, Ptr<Object_08A54104_1> self, u32 owner)) {
    return construct_owner_holder_r236(game, self, owner);
}

// Constructor variant (self, owner), identical to 08A582D0: vtable 0x08CB7730, member +0x14, and the owner's virtual +0x120
// answer wrapped in a 0x18-byte block held at self+0x18 with self+0x1C cleared.
GT_FUNCTION(0x08A58394u, stRecord_construct_2, Void, (Game &game, Ptr<Object_08A54104_1> self, u32 owner)) {
    construct_owner_holder_r236(game, self, owner);
}

// Deleting destructor of self: vtable 0x08CCB980, pops the frames of the vector at +0x24 (virtual +0xC then +0x4 each),
// 0x08A72B94(self+0x3C), destroys the holders at +0x54 and +0x4C, empties the vector (0x08C1FBC4) and frees its storage,
// releases the weak reference at +0x1C, runs the base destructor 0x08A780B0 and frees self (0x5C bytes).
GT_FUNCTION(0x08A63B5Cu, hThread_destroy_and_free, Void, (Game &game, Ptr<hThread> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_hThread;
    const Ptr<Object_08C22DDC> vector = address_of(self->f24);
    while (signed_of(vector->end - self->f24.begin) >> 2 != 0) {
        const u32 object = word(game, vector->end - 4u);
        call_virtual(game, object, 0xCu, {object, self});
        call_virtual(game, object, 4u, {object});
        vector->end -= 4u;
    }
    reset_and_free_entries(game, self->group);
    gt_core_holder_destroy(game, self + 0x54u);
    gt_core_holder_destroy(game, address_of(self->f4C));
    func_08C1FBC4(game, self->f24.begin, vector->end);
    const u32 data = self->f24.begin;
    if (data != 0u) free_memory(game, data);
    const u32 weak = self->f1C;
    if (weak != 0u) gt_core_object_release_weak(game, weak);
    SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

// Builds a description string in a local stream: fixed labels, 0x08A5D454(object) and the word at +4 of the object at
// +0x14, then 0x08B88F44(out, stream) writes it to `out`. Releases the temporary string and frees it when
// 0x08B60804(header - 4, -1) answers <= 0 via 0x08B8542C(inner, sp). Arguments: out, object. Returns out.
GT_FUNCTION(0x08A7531Cu, Class_08CD3AE8_build_object_description, Word, (Game &game, Ptr<Object_08A7531C> out, Ptr<Object_08A7531C_1> object)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    GT_LOCAL(u32, local, 4u);
    func_08AAB5DC(game, &local);
    append_c_string_3(game, address_of(local), text_08CB0D5C);
    const u32 name = func_08A5D454(game, pointer_cast<Object_08A5D454>(object));
    const u32 named = append_c_string_3(game, address_of(local), name);
    append_c_string_3(game, named, table_object_description_named_text);
    u32 stream = append_c_string_3(game, address_of(local), table_object_description_local_text);
    const u32 field = object->f14->f4;
    stream = append_c_string_3(game, stream, field);
    append_c_string_3(game, stream, text_08CB0D78);
    const Ptr<u32> finished = func_08AAB540(game, &local);
    String_copy(game, pointer_cast<Object_08B88F44>(out), finished);
    const u32 header = local;
    const u32 inner = header - 0xCu;
    if (inner != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, header - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, inner);
    }
    return out;
}

} // namespace gt::game
