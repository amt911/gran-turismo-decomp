// Functions that share the helpers of this file.
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D4F.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Releases the loaded model's buffers, slot and +0x8; returns 0 when nothing is loaded.
GT_FUNCTION(0x088A8420u, release_loaded_model, Word, (Game &game, Ptr<Object_088A8420> self)) {
    if (self->loaded_model == 0u) return 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const u32 first = self->f14;
    const u32 second = self->f18;
    const u32 third = self->f1C;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    local_4 = first;
    local_C = third;
    local_8 = second;
    func_08BAC238(game, first, second);
    if (const u32 block = local_4; block != 0u) gt_libc_free(game, block);
    const s32 slot = self->slot;
    if (slot >= 0) {
        func_08B03A04(game, self->loaded_model, static_cast<u32>(slot));
        self->slot = 0xFFFFu;
        self->loaded_model = 0u;
        return 0xFFFFFFFFu;
    }
    self->loaded_model = 0u;
    return static_cast<u32>(slot);
}

// Releases the string at +0x78, sets the vtables +0 and +0x38, then calls mActor_destroy_2(self).
GT_FUNCTION(0x089D8D30u, mInterpolator_destroy_2, Word, (Game &game, Ptr<mInterpolator> self)) {
    const u32 text = self->attribute_name;
    self->method_table = methods_of_mInterpolator;
    self->method_table_2 = methods_08CBCFCC;
    GT_FRAME(0x20u);
    const u32 rep = text - 12u;
    if (rep != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, rep);
    return mActor_destroy_2(game, pointer_cast<mActor>(self));
}

// Initializes the header fields of self and constructs two 16-byte entries at +4 and +0x14.
GT_FUNCTION(0x08AD7D5Cu, Class_08CD6FC8_construct_2, Word, (Game &game, Ptr<Object_08AD7CC0> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CD6FC8;
    self->f2C = 0xC8u;
    self->f38 = 1.0f;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f30 = 0u;
    self->f34 = 1.0f;
    self->f3C = 0u;
    self->f40 = 0u;
    self->f44 = 0u;
    u32 result = 0u;
    for (u32 index = 0u; index < 2u; ++index) {
        result = reset_cd6fc8_subobject(game, address_of(self->records[index]));
        self->records[index].f0 = 0u;
    }
    return result;
}

// Calls Class_08CD7B68_construct_3(self), then initializes the object's vtable and fields; returns 0x08D4F8A8.
GT_FUNCTION(0x08B15C30u, Class_08CD9070_construct_3, Word, (Game &game, Ptr<Object_08B15934> self)) {
    GT_FRAME(0x10u);
    Class_08CD7B68_construct_3(game, pointer_cast<Object_08B0C23C>(self));
    self->f18 = 0x08B15FC0u;
    self->method_table = methods_08CD9070;
    self->f34 = &g_pair_table;
    self->f38 = 0x200u;
    self->f1C = 0u;
    return &g_pair_table;
}

// Moves a reference from *source_slot into *out, releasing the previous reference through its vtable.
GT_FUNCTION(0x08BC1240u, Class_08CC4EA8_assign_cloned_reference_2, Word, (Game &game, u32, Ptr<Object_08BC1240_1> out, Ptr<Object_08BC1240_2> source_slot)) {
    const u32 source = source_slot->source;
    GT_FRAME(0x10u);
    u32 value = 0u;
    if (source != 0u) value = call_virtual(game, source, 0xCu, {source, 0u}).v0;
    const u32 previous = out->previous;
    out->previous = value;
    if (previous != 0u) {
        frame.close();
        return call_slot(game, previous, 4u, {previous}).v0;
    }
    return previous;
}

} // namespace gt::game
