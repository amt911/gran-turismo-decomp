// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08BA.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void retain(Game &game, u32 value) {
    if (value == 0u) return;
    put(game, value + 4u, word(game, value + 4u) + 1u);
}

void release(Game &game, u32 value) {
    if (value == 0u) return;
    const u32 count = word(game, value + 4u);
    put(game, value + 4u, count - 1u);
    if (count != 1u) return;
    {
        std::initializer_list<u32> arguments = {value};
        const u32 table = word(game, value);
        const u32 function = word(game, table + 0x08u);
        const GuestResult result = call_pointer(game, function, arguments, {});
    }
    const u32 weak = word(game, value + 8u);
    put(game, value + 8u, weak - 1u);
    if (weak == 1u) {
                        std::initializer_list<u32> arguments = {value};
                        const u32 table = word(game, value);
                        const u32 function = word(game, table + 0x0Cu);
                        const GuestResult result = call_pointer(game, function, arguments, {});
                    }
}

} // namespace

GT_FUNCTION(0x0889CA80u, create_object_and_queue_loads, Void, (Game &game, Ptr<Object_0889CA80> out, Ptr<Object_0889CA80_1> host, Ptr<Object_0889C2C0_2> block_a, Ptr<Object_0889C2C0_2> block_b, u32 flag_word, Ptr<Object_0889C2C0_5> user)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    GT_FRAME(0x80u);
    GT_LOCAL(Object_0890A78C_5, local_4, 4u);
    GT_LOCAL(Object_08BAC9EC_7, local_C, 0xCu);
    GT_LOCAL(Object_0890A78C_5, local_14, 0x14u);
    const u32 flag = flag_word & 0xFFu;
    GT_LOCAL(u8, buffer, 0x24u);
    const Ptr<Object_088737EC> object = static_cast<u32>(operator_new(game, 0xBA0u));
    construct_object_from_counted_blocks(game, object, block_a, block_b);
    out->f0 = object;
    const Ptr<Object_08BACAE8> control = static_cast<u32>(operator_new(game, 0x10u));
    control->f4 = 1u;
    control->method_table = pointer_cast<Object_08BACAE8_0>(methods_08CC23B8);
    control->f8 = 1u;
    control->sub_object = object;
    out->control = control;
    // control == 0 would run the half-built object's destructor (0x0889C358..0x0889C6DC): see the header.
    ignore_variadic_arguments(game, out + 4u, object, object);

    {
        std::initializer_list<u32> arguments = {host};
        const Ptr<Object_0889CA80_table> table = host->table;
        const u32 function = table->f104;
        const u32 result = call_pointer(game, function, arguments, {}).v0;
        answer = result;
    }
    const u32 name_owner = answer;
    auto name = [&](u32 kind) { format_value_by_index(game, kind, 0u, name_owner, address_of(buffer), 0x20u); };
    // a {object, control} pair_value at frame + at, control retained; returns the frame address of the pair_value
    auto pair_value = [&](u32 at) {
        const Ptr<Object_088737EC> obj = out->f0;
        const Ptr<Object_08BACAE8> ctl = out->control;
        put(game, frame.at(at), obj);
        put(game, frame.at(at + 4u), ctl);
        retain(game, ctl);
        return obj;
    };

    name(flag == 0u ? 4u : 5u);
    u32 obj = pair_value(0x1Cu);
    start_cached_resource_load(game, obj + 0x20u, block_a, address_of(buffer), text_08CA08BC, 0u, user, frame.at(0x1Cu));
    release(game, word(game, frame.at(0x20u)));

    name(flag == 0u ? 6u : 7u);
    obj = pair_value(0x14u);
    start_resource_load(game, obj + 0x28u, block_a, address_of(buffer), 0u, user, &local_14);
    release(game, local_14.body);

    name(0xAu);
    local_C.f0 = 0u;
    local_C.f4 = 0u;
    queue_load_job_with_callback(game, out->f0 + 0x58u, block_a, address_of(buffer), text_08CA08C4, user, 0x08BAC228u, 0x10u, &local_C);
    release(game, local_C.f4);

    {
        std::initializer_list<u32> arguments = {host};
        const Ptr<Object_0889CA80_table> table = host->table;
        const u32 function = table->fFC;
        const u32 result = call_pointer(game, function, arguments, {}).v0;
        answer_2 = result;
    }
    if (answer_2 == 0u) return;
    name(3u);
    obj = pair_value(4u);
    start_resource_load(game, obj + 0x60u, block_b, address_of(buffer), 0u, user, &local_4);
    release(game, local_4.body);
}

} // namespace gt::game
