// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void own_put_unaligned(Game &game, u32 address, u32 value) {
    for (u32 i = 0; i < 4u; ++i) {
        put8(game, address + i, (value >> (8u * i)) & 0xFFu);
    }
}

void copy_bytes(Game &game, u32 source, u32 destination, u32 count) {
    for (u32 i = 0; i < count; ++i) {
        put8(game, destination + i, u8_at(game, source + i));
    }
}

} // namespace

// Two unaligned copies of a 128-byte table and an 8-word pointer table, then a constructor and a tail call.
GT_FUNCTION(0x08A151FCu, create_menu_object_manager_2, Word, (Game &game, u32 arg0)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<mMenuGameObjectManager> obj = allocate_memory(game, 0x1B0u, 4u);
    mGameObjectManager_construct_2(game, pointer_cast<mGameObjectManager>(obj));
    obj->method_table = methods_of_mMenuGameObjectManager;
    const Ptr<Object_08A1A8C0> embedded_object = address_of(obj->embedded_object);
    Class_08CD0698_construct_2(game, embedded_object);
    RecursiveLock_reset(game, obj + 0xACu);
    RecursiveLock_reset(game, obj + 0xD8u);

    const Ptr<u8> text_buffer = obj + 0x10Du;
    put(game, obj + 0x104u, 0u);
    put(game, obj + 0x108u, 0u);
    put8(game, obj + 0x10Cu, 0u);
    copy_bytes(game, data_menu_object_manager_name, text_buffer, 0x80u);

    const Ptr<Object_08A151FC_table> table = &g_menu_object_manager_table;
    own_put_unaligned(game, obj + 0x18Du, table->f0);
    own_put_unaligned(game, obj + 0x191u, table->f4);
    own_put_unaligned(game, obj + 0x195u, table->f8);
    own_put_unaligned(game, obj + 0x199u, table->fC);
    own_put_unaligned(game, obj + 0x19Du, table->f10);
    own_put_unaligned(game, obj + 0x1A1u, table->f14);
    own_put_unaligned(game, obj + 0x1A5u, table->f18);
    own_put_unaligned(game, obj + 0x1A9u, table->f1C);
    gt_libc_memset(game, text_buffer, 0u, 0x80u);
    gt_libc_memset(game, obj + 0x18Du, 0u, 0x20u);
    libc_strncpy(game, text_buffer, text_08CA9A84, 0x80u);
    obj->embedded_object_pointer = embedded_object;

    put(game, sp, obj);  // delay slot of the call below
    return func_08A2A218(game, arg0, sp);
}

} // namespace gt::game
