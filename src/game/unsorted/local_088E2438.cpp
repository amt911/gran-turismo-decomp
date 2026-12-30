// Functions that share the helpers of this file.
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 make(Game &game, u32 size, u32 constructor) {
    const u32 object = static_cast<u32>(operator_new(game, size));
    call_address(game, constructor, {object});
    return object;
}

void construct(Game &game, u32 self, u32 owner) {
    GT_FRAME(0x30u);
    const auto w = [&](u32 offset, u32 value) { put(game, self + offset, value); };
    const auto b = [&](u32 offset, u32 value) { put8(game, self + offset, value); };

    w(0x0u, owner);
    Class_08CC36F8_construct(game, self + 0x4u);
    Class_08CC36F8_construct(game, self + 0xCu);
    w(0x30u, 3u);
    w(0x80u, 0u);
    w(0x88u, 0u);
    w(0x84u, 0u);
    w(0x8Cu, 0u);
    w(0x34u, 0xFFFFFFFFu);
    w(0x90u, 0u);
    w(0x94u, 0u);
    w(0xA8u, 0u);
    w(0xACu, 0u);
    w(0xA0u, 0x1Eu);
    w(0xA4u, 0u);
    w(0xB8u, 0u);
    w(0xBCu, 0u);
    b(0x25u, 1u);
    b(0x27u, 1u);
    w(0x14u, 0u);
    w(0x18u, 0u);
    for (const u32 offset : {0x1Cu, 0x1Du, 0x1Eu, 0x1Fu, 0x20u, 0x21u, 0x22u, 0x23u, 0x24u, 0x26u, 0x28u}) b(offset, 0u);
    for (const u32 offset : {0x38u, 0x3Cu, 0x40u}) w(offset, 0u);
    b(0x44u, 0u);
    b(0x45u, 0u);
    for (const u32 offset : {0x48u, 0x4Cu, 0x98u, 0xB0u, 0xC0u}) w(offset, 0u);
    w(0xC4u, 0u);
    LightMutex_create(game, self + 0xC8u);
    LightMutex_create(game, self + 0xF0u);
    for (const u32 offset : {0x118u, 0x11Cu, 0x124u, 0x128u, 0x12Cu, 0x130u, 0x134u, 0x138u, 0x13Cu, 0x140u, 0x144u,
                             0x148u, 0x14Cu, 0x150u})
        w(offset, 0u);
    w(0x154u, 0u);
    set_default_settings_3(game, self + 0x158u);
    w(0x5E0u, methods_08CC4160);
    b(0x58Cu, 1u);
    w(0x5D8u, methods_08CC4140);
    for (const u32 offset : {0x590u, 0x594u, 0x598u, 0x59Cu, 0x5A0u, 0x5A4u, 0x5A8u, 0x5ACu, 0x5B0u}) w(offset, 0u);
    for (u32 offset = 0x5B4u; offset <= 0x5C1u; ++offset) b(offset, 0u);
    for (const u32 offset : {0x5C4u, 0x5C8u, 0x5CCu, 0x5D0u, 0x5D4u, 0x5DCu}) w(offset, 0u);
    w(0x5E4u, 0u);
    LightMutex_create(game, self + 0x5E8u);

    // The 0x314-byte member (0x088D29B0) at +0x610.
    const u32 member = static_cast<u32>(operator_new(game, 0x314u));
    reset_all_time_entries_v2(game, member);
    w(0x610u, member);

    // The function-local static at 0x08D75FF0 (guard byte 0x08D75FE8): its vtable word is set once.
    constexpr u32 kGuard = &g_08D75FE8;
    constexpr u32 kStatic = &g_08D75FF0;
    if (s8_at(game, kGuard) == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, kGuard)) != 0u) {
            put(game, kStatic, methods_08CC3748);
            cxa_guard_release(game, kGuard);
        }
    }
    w(0x614u, kStatic);
    w(0x618u, word(game, self + 0x610u));
    w(0x648u, 0x1770u);
    w(0x61Cu, 0u);
    w(0x620u, 0u);
    b(0x624u, 0u);
    for (const u32 offset : {0x628u, 0x62Cu, 0x630u, 0x634u, 0x63Cu, 0x640u, 0x644u, 0x64Cu, 0x650u, 0x654u, 0x65Cu}) w(offset, 0u);
    w(0x664u, 0u);
    w(0x660u, 0u);
    func_08B8ED84(game, self + 0x668u);
    func_08B8ED84(game, self + 0x678u);
    func_08B8ED84(game, self + 0x688u);
    w(0x6A0u, 0u);
    w(0x69Cu, 0u);
    w(0x698u, 0u);
    func_08B8ED84(game, self + 0x6A4u);
    w(0x6C0u, 0xFFFFFFFFu);
    w(0x6C4u, 0xFFFFFFFFu);
    w(0x6B4u, 0u);
    w(0x6B8u, 0u);
    w(0x6C8u, 0u);
    RecursiveLock_reset(game, self + 0x6CCu);
    b(0x6F8u, 1u);
    for (const u32 offset : {0x704u, 0x70Cu, 0x714u, 0x700u, 0x708u, 0x710u}) w(offset, 0u);
    func_08B1A5B4(game, self + 0x718u);
    w(0x77Cu, 0u);
    w(0x780u, 0u);
    w(0x14u, make(game, 0x38u, 0x088FEA94u));
    w(0x18u, make(game, 0x8u, 0x088FDF8Cu));

    // Four 0x2F8-byte items behind an 8-byte header holding their count.
    const u32 items_block = static_cast<u32>(operator_new_array(game, 0xBE8u));
    const u32 items = items_block + 8u;
    put(game, items_block + 4u, 4u);
    for (u32 index = 0; index < 4u; ++index) (void)Class_08CC3778_construct(game, items + index * 0x2F8u);
    w(0xC0u, items);

    const u32 block = static_cast<u32>(operator_new_array(game, 0x10u));
    w(0x12Cu, block);
    const u32 table = static_cast<u32>(operator_new(game, 0x120u));
    w(0x130u, table);
    gt_libc_memset(game, table, 0u, 0x120u);

    // Three 8-byte halfword records, then the 0x20-byte one cleared with memset.
    for (const u32 offset : {0x138u, 0x140u, 0x13Cu}) {
        const u32 record = static_cast<u32>(operator_new_array(game, 8u));
        w(offset, record);
        put16(game, record + 6u, 0u);
        put16(game, record + 0u, 0u);
        put16(game, record + 2u, 0u);
        put16(game, record + 4u, 0u);
    }
    const u32 flags = static_cast<u32>(operator_new_array(game, 0x20u));
    w(0x598u, flags);
    gt_libc_memset(game, flags, 0u, 0x20u);

    w(0x154u, make(game, 0x8u, 0x088F5670u));
    {
        const u32 object = static_cast<u32>(operator_new(game, 4u));
        func_088D2BC0(game, object, self);
        w(0x61Cu, object);
    }
    {
        const u32 object = static_cast<u32>(operator_new(game, 8u));
        func_088D2A68(game, object, self, word(game, self + 0x18u));
        w(0x620u, object);
    }
    w(0x62Cu, make(game, 0x15Cu, 0x088CEE6Cu));
    {
        const u32 object = static_cast<u32>(operator_new(game, 0x80u));
        fill_default_words(game, object);
        w(0x634u, object);
    }
    const u32 buffer = static_cast<u32>(operator_new_array(game, 0x340u));
    w(0x644u, buffer);
    gt_libc_memset(game, buffer, 0u, 0x340u);

    const u32 slots = static_cast<u32>(operator_new_array(game, 0xE0u));
    w(0x77Cu, slots);
    const u32 words = static_cast<u32>(operator_new_array(game, 0x20u));
    w(0x780u, words);
    for (u32 index = 0; index < 4u; ++index) {
        put(game, word(game, self + 0x77Cu) + index * 0x38u + 0x20u, 0xFFFFFFFFu);
        put(game, word(game, self + 0x780u) + index * 8u, 0xFFFFFFFFu);
    }

    const u32 answer = get_ranged_priority(game, 2u, 0u);
    const u32 handle = func_08B2E134(game, answer);
    put(game, frame.at(0x4u), 0x3000u);
    put(game, frame.at(0x0u), 0u);
    create_thread_record_once(game, self + 0x718u, frame.at(0u), handle);
    const u32 singleton = create_object_pair_wrapper(game);
    w(0x63Cu, singleton);
    create_and_setup_member(game, singleton, owner);
}

} // namespace

// construct_screen_scene with other constants:
GT_FUNCTION(0x088E2438u, func_088E2438, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 owner)) {
    construct(game, self, owner);
}

GT_FUNCTION(0x088E29DCu, construct_screen_scene, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_08869CCC_1> owner)) {
    construct(game, self, owner);
}

} // namespace gt::game
