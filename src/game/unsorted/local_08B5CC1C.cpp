// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases the arrays and function table of a resource object, freeing each holder through exchange_and_add.
// Returns the object's function table when it survives, or 0 when it was already null.
u32 release_buffers(Game &game, u32 object) {
    GT_FRAME(0x10u);
    const OnException nothing_leaves([&] { func_08B6459C(game); });
    const auto release_holder_at = [&](u32 holder) {
        if (exchange_and_add(game, holder + 4u, 0xFFFFFFFFu) == 1u) lose_exceptions(game, [&] { call_virtual(game, holder, 4u, {holder}); });
    };
    u32 array = word(game, object + 4u);
    if (array != 0u) {
        u32 count = word(game, object + 8u);
        u32 index = 0u;
        if (count != 0u) {
            for (;;) {
                const u32 holder = word(game, array + 4u * index);
                if (holder != 0u) {
                    release_holder_at(holder);
                    array = word(game, object + 4u);
                    count = word(game, object + 8u);
                }
                ++index;
                if (!(index < count)) break;
            }
        }
        if (array != 0u) operator_delete_array(game, array);
        array = word(game, object + 0xCu);
    } else {
        array = word(game, object + 0xCu);
    }
    u32 table;
    if (array == 0u) {
        table = word(game, object + 0x10u);
    } else {
        u32 count = word(game, object + 8u);
        if (count == 0u) {
            operator_delete_array(game, array);
            table = word(game, object + 0x10u);
        } else {
            u32 index = 0u;
            for (;;) {
                const u32 holder = word(game, array + 4u * index);
                if (holder != 0u) {
                    release_holder_at(holder);
                    count = word(game, object + 8u);
                    array = word(game, object + 0xCu);
                }
                ++index;
                if (!(index < count)) break;
            }
            if (array != 0u) {
                operator_delete_array(game, array);
                table = word(game, object + 0x10u);
            } else {
                table = word(game, object + 0x10u);
                if (table == 0u) return 0u;
            }
        }
    }
    if (table == 0u) return 0u;
    u32 offset = 0u;
    for (;;) {
        const u32 pointer = word(game, table + offset);
        offset += 4u;
        if (pointer != 0u) {
            operator_delete_array(game, pointer);
            table = word(game, object + 0x10u);
        }
        if (offset == 0x18u) break;
    }
    if (table == 0u) return 0u;
    return table;
}

} // namespace

// Releases the buffers of the object at a0; when its function table survives, passes it to operator_delete_array.
GT_FUNCTION(0x08B5CC1Cu, release_buffers_and_table, Void, (Game &game, Ptr<Object_08B5CC1C> object)) {
    const u32 table = release_buffers(game, object);
    if (table != 0u) return operator_delete_array(game, table);
}

} // namespace gt::game
