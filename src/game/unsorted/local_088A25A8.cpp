// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0896.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Draws the list item index of self with a state chosen from forced (low byte of a2) and object, calls set_entry_type with
// record (t0) passed as the extra argument, then calls relink_entry_pair and tail-calls set_record_value.
GT_FUNCTION(0x088A25A8u, Class_08CC2800_update_list_item_entry, Word, (Game &game, Ptr<Object_08891080_2> self, u32 index, u32 forced, Ptr<Object_088A25A8_3> object, u32 first, u32 second)) {
    GT_FRAME(0x20u);
    const u32 forced_byte = forced & 0xFFu;
    u32 state = 0u;
    Ptr<Object_08940218_1> extra = 0u;
    if (forced_byte != 0u) {
        state = 4u;
        if (object != 0u) extra = func_088970D4(game, address_of(object->f20));
    } else if (object != 0u) {
        if (call_virtual(game, object, 0x60u, {object}).v0 != 0u) state = 2u;
        extra = func_088970D4(game, address_of(object->f20));
    }
    const s32 kind = self->slot_map[index];
    const Ptr<Object_088A6068_1> record = self->records + static_cast<u32>(kind) * 0x690u;
    const u32 drawn = set_entry_type(game, self->world, index, state, extra, record);
    if (self->is_initialized == 0u) return drawn;
    const Ptr<u8> updated = relink_entry_pair(game, self->record_map, index, first);
    if (second == 0u) return updated;
    frame.close();
    return set_record_value(game, self->record_map, first, second);
}

// Fills out[0..3] (two shared pointers, owner, request) from the request {size, name}: allocates size bytes under
// owner into out[0..1] (make_shared_pool_object), and when name != 0 creates the named text record into out[2..3] (make_shared_object).
GT_FUNCTION(0x08963814u, allocate_buffer_and_named_record, Void, (Game &game, Ptr<Object_08963814> out, u32 owner, Ptr<Object_08963814_2> request)) {
    constexpr u32 kControlVtable = methods_08CC2FA8;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 size = request->size;
    const u32 name = request->name;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    out->fC = 0u;
    if (size != 0u) {
        const Ptr<Object_08BE476C_1> pool = func_089624EC(game, owner);
        make_shared_pool_object(game, frame.at(0x10u), pool, size, 0x80u);
        const u32 pointer = word(game, frame.at(0x10u));
        const u32 holder = word(game, frame.at(0x14u));
        out->f0 = pointer;
        if (holder != out->f4) {
            retain_block(game, holder);
            release_block(game, out->f4);
            out->f4 = holder;
        }
        release_block(game, word(game, frame.at(0x14u)));
    }
    if (name == 0u) return;
    const Ptr<Object_08963814_holder_v2> holder = func_089624F4(game, owner);
    const Ptr<Object_089625E0> owner_base = holder->f0;
    if (owner_base == 0u) {
        local_0 = 0u;
        local_4 = 0u;
    } else {
        const u32 text = get_block_word(game, owner_base, name, 0x80u);
        const Ptr<Object_089625E0> base = holder->f0;
        const u32 weak = holder->f4;
        retain_block(game, weak);
        local_0 = text;
        retain_block(game, weak);
        retain_block(game, weak);
        const Ptr<Object_08963814_block> block = static_cast<u32>(operator_new(game, 0x18u));
        block->reference_count = 1u;
        block->f0 = kControlVtable;
        block->weak_reference_count = 1u;
        block->text = text;
        block->base = base;
        block->weak = weak;
        retain_block(game, weak);
        local_4 = block;
        release_block(game, weak);
        if (local_4 == 0u) free_block_4(game, base, text);
        release_block(game, weak);
        ignore_variadic_arguments(game, address_of(local_4), text, text);
        release_block(game, weak);
    }
    const Ptr<Object_089625E0> record_base = holder->f0;
    make_shared_object(game, frame.at(0x08u), address_of(local_0), name, record_base == 0u ? 0u : record_base + 8u);
    release_block(game, local_4);
    const u32 created_holder = word(game, frame.at(0x0Cu));
    out->f8 = word(game, frame.at(0x08u));
    if (created_holder != out->fC) {
        retain_block(game, created_holder);
        release_block(game, out->fC);
        out->fC = created_holder;
    }
    release_block(game, word(game, frame.at(0x0Cu)));
}

} // namespace gt::game
