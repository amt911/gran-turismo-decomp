// Structured rewrites of functions from 0889C2C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a 0xBA0-byte object into the shared pointer at out, from host, block_a, block_b, a flag byte and user, then
// creates its named sub-objects (kinds 4/5, 6/7, 10 and, if host's virtual +0xFC says so, 3).
// When the control block cannot be allocated, the new object is destroyed first.
GT_FUNCTION(0x0889C2C0u, create_object_and_load_resources, Void, (Game &game, Ptr<Object_08899E34> out, u32 host, Ptr<Object_0889C2C0_2> block_a, Ptr<Object_0889C2C0_2> block_b, u32 option, Ptr<Object_0889C2C0_5> user)) {
    const u32 flag = option & 0xFFu;
    GT_FRAME(0x80u);
    GT_LOCAL(Object_0890A78C_5, local_4, 4u);
    GT_LOCAL(Object_08BAC9EC_7, local_C, 0xCu);
    GT_LOCAL(Object_0890A78C_5, local_14, 0x14u);
    GT_LOCAL(u8, buffer, 0x24u);
    const Ptr<Object_088737EC> object = static_cast<u32>(operator_new(game, 0xBA0u));
    construct_object_from_counted_blocks(game, object, block_a, block_b);
    out->f0 = object;
    const Ptr<Object_08BACAE8> control = static_cast<u32>(operator_new(game, 0x10u));
    control->f4 = 1u;
    control->method_table = pointer_cast<Object_08BACAE8_0>(methods_08CC23B8);
    control->f8 = 1u;
    control->sub_object = object;
    out->shared_pointer = control;
    if (control == 0u && object != 0u) {
        const Ptr<Object_08AF8590> entry = object->second_node.f8[0u];
        if (entry != 0u) {
            const Ptr<Object_0889A5BC_nested> owner = object->nested_owner;
            if (owner != 0u) {
                const Ptr<Object_0889A5BC_inner> other = owner->inner;
                if (other != 0u && entry->group == other->f48) entry->group = 0u;
            }
        }
        for (const u32 offset : {0xB74u, 0xB68u, 0xB58u, 0xB4Cu, 0xB40u, 0xB30u, 0xB20u}) {
            put(game, object + offset, methods_08CC1730);
            func_08AF20E8(game, object + offset);
        }
        object->fB14.method_table = methods_08CC22B0;
        func_08AF86DC(game, address_of(object->fB14.method_table));
        object->fB0C.method_table = methods_08CC2288;
        func_08AF86DC(game, address_of(object->fB0C.method_table));
        func_08BAC238(game, object->list.begin, object->list.end);
        const u32 memory = object->list.begin;
        if (memory != 0u) gt_libc_free(game, memory);
        release_resources_2(game, address_of(object->second_node));
        release_block(game, word(game, object + 0x5Cu));
        for (u32 entry_offset = 0x48u; entry_offset >= 0x38u; entry_offset -= 0x10u) {
            release_resources_2(game, object + entry_offset);
        }
        release_resources_2(game, address_of(object->f28));
        for (const u32 offset : {0x24u, 0x1Cu, 0x14u, 0xCu, 4u}) release_block(game, word(game, object + offset));
        operator_delete(game, object);
    }
    ignore_variadic_arguments(game, out + 4u, object, object);

    const u32 name_owner = call_virtual(game, host, 0x104u, {host}).v0;
    format_value_by_index(game, flag == 0u ? 4u : 5u, 0u, name_owner, address_of(buffer), 0x20u);
    Ptr<Object_088737EC> made = out->f0;
    Ptr<Object_08BACAE8> block = out->shared_pointer;
    put(game, frame.at(0x1Cu), made);
    put(game, frame.at(0x20u), block);
    retain_block(game, block);
    start_cached_resource_load(game, made + 0x20u, block_a, address_of(buffer), text_08CA08BC, 0u, user, frame.at(0x1Cu));
    release_block(game, word(game, frame.at(0x20u)));

    format_value_by_index(game, flag == 0u ? 6u : 7u, 0u, name_owner, address_of(buffer), 0x20u);
    made = out->f0;
    block = out->shared_pointer;
    local_14.f0 = made;
    local_14.body = block;
    retain_block(game, block);
    start_resource_load(game, made + 0x28u, block_a, address_of(buffer), 0u, user, &local_14);
    release_block(game, local_14.body);

    format_value_by_index(game, 0xAu, 0u, name_owner, address_of(buffer), 0x20u);
    const u32 target = out->f0 + 0x58u;
    local_C.f0 = 0u;
    local_C.f4 = 0u;
    queue_load_job_with_callback(game, target, block_a, address_of(buffer), text_08CA08C4, user, 0x08BAC228u, 0x10u, &local_C);
    release_block(game, local_C.f4);

    if (call_virtual(game, host, 0xFCu, {host}).v0 == 0u) return;
    format_value_by_index(game, 3u, 0u, name_owner, address_of(buffer), 0x20u);
    made = out->f0;
    block = out->shared_pointer;
    local_4.body = block;
    local_4.f0 = made;
    retain_block(game, block);
    start_resource_load(game, made + 0x60u, block_b, address_of(buffer), 0u, user, &local_4);
    release_block(game, local_4.body);
}

} // namespace gt::game
