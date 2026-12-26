// Functions that share the helpers of this file.
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

void release(Game &game, u32 slot_address) {
    const u32 control = word(game, slot_address);
    if (control == 0u) return;
    if (decrement(game, control + 4u) != 1u) return;
    {
        const u32 vtable = word(game, control);
        call_pointer(game, word(game, vtable + 8u), {control});
    }
    if (decrement(game, control + 8u) != 1u) return;
    {
        const u32 vtable = word(game, control);
        call_pointer(game, word(game, vtable + 0xCu), {control});
    }
}

void init_static(Game &game, u32 guard, u32 object, u32 vtable) {
    if (s8_at(game, guard) != 0) return;
    if (static_cast<u32>(func_08B6441C(game, guard)) == 0u) return;
    put(game, object, vtable);
    func_08B64494(game, guard);
}

u32 new_plain_item(Game &game, u32 item) {
    put(game, item + 0xCu, 0u);
    put(game, item + 8u, 0u);
    put(game, item, 0x08CD7080u);
    put_float(game, item + 0x1Cu, 1.0f);
    put8(game, item + 0x20u, 1u);
    put(game, item + 4u, 0u);
    put8(game, item + 0x14u, 0u);
    put8(game, item + 0x15u, 0u);
    put(game, item + 0x18u, 0u);
    return item;
}

} // namespace

GT_FUNCTION(0x0890D050u, func_0890D050, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x100u);
    const u32 root = static_cast<u32>(func_08B62344(game, 8u));
    func_08AF2ECC(game, root, 0u, 0u);
    put(game, self, root);
    init_static(game, 0x08D769E8u, 0x08D769F0u, 0x08CC56D8u);
    put(game, self + 4u, 0x08D769F0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);

    constexpr u32 kGuard = 0x08D769E0u;
    constexpr u32 kShared = 0x08D769F4u;
    constexpr u32 kSharedVtable = 0x08CC5708u;

    u32 list = static_cast<u32>(func_08B62344(game, 0xCu));
    func_08AF1FC0(game, list);
    put(game, self + 0x10u, list);
    init_static(game, kGuard, kShared, kSharedVtable);
    put(game, self + 0x14u, kShared);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);

    list = static_cast<u32>(func_08B62344(game, 0xCu));
    func_08AF1FC0(game, list);
    put(game, self + 0x20u, list);
    init_static(game, kGuard, kShared, kSharedVtable);
    put(game, self + 0x24u, kShared);

    list = static_cast<u32>(func_08B62344(game, 0xCu));
    func_08AF1FC0(game, list);
    put(game, self + 0x28u, list);
    init_static(game, kGuard, kShared, kSharedVtable);

    const u32 first_list = word(game, self + 0x10u);
    put(game, self + 0x2Cu, kShared);
    put(game, self + 0xE8u, 2u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x5Cu, 0u);
    put(game, self + 0xE0u, 0u);
    put8(game, self + 0xE4u, 0u);
    put_float(game, self + 0xECu, 1.0f);
    put(game, self + 0xFCu, 0u);
    put(game, self + 0x100u, 0u);
    func_08AF11A0(game, first_list, 0x08CA1744u);

    u32 owner;
    u32 item;

    owner = word(game, self + 0x10u);
    item = new_plain_item(game, static_cast<u32>(func_08B62344(game, 0x24u)));
    func_08BDB484(game, frame.at(0xC0u), item);
    func_08BDB2C0(game, frame.at(0xC8u), frame.at(0xC0u));
    func_08AF188C(game, owner, frame.at(0xC8u), 0x20u, 0u, 1u, 1u);
    release(game, frame.at(0xCCu));
    release(game, frame.at(0xC4u));

    owner = word(game, self + 0x10u);
    {
        u32 first = frame.at(0xB0u);
        u32 second = frame.at(0xB8u);
        const u32 item = static_cast<u32>(func_08B62344(game, 0x18u));
        func_08BDB2F4(game, item, 0u, 0u);
        func_08BDB3C0(game, first, item);
        func_08BDB2C0(game, second, first);
    }
    func_08AF188C(game, owner, frame.at(0xB8u), 8u, 0u, 1u, 1u);
    release(game, frame.at(0xBCu));
    release(game, frame.at(0xB4u));

    func_08AF12B0(game, word(game, self + 0x10u), 0u);
    func_08AF11A0(game, word(game, self + 0x20u), 0x08CA174Cu);

    owner = word(game, self + 0x20u);
    item = static_cast<u32>(func_08B62344(game, 0x24u));
    new_plain_item(game, item);
    func_08BDB484(game, frame.at(0xA0u), item);
    func_08BDB2C0(game, frame.at(0xA8u), frame.at(0xA0u));
    func_08AF188C(game, owner, frame.at(0xA8u), 0x20u, 0u, 1u, 1u);
    release(game, frame.at(0xACu));
    release(game, frame.at(0xA4u));

    owner = word(game, self + 0x20u);
    item = static_cast<u32>(func_08B62344(game, 0x28u));
    put(game, item + 0xCu, 0u);
    put(game, item + 8u, 0u);
    put_float(game, item + 0x1Cu, 1.0f);
    put_float(game, item + 0x20u, 25.0f);
    put(game, item, 0x08CD7068u);
    put(game, item + 4u, 0u);
    put8(game, item + 0x14u, 0u);
    put8(game, item + 0x15u, 0u);
    put(game, item + 0x18u, 0u);
    put8(game, item + 0x24u, 0u);
    put(game, frame.at(0x90u), item);
    {
        u32 slot_address = frame.at(0x94u);
        const u32 control = static_cast<u32>(func_08B62344(game, 0x10u));
        put(game, control + 4u, 1u);
        put(game, control + 8u, 1u);
        put(game, control + 0xCu, item);
        put(game, control, 0x08CC5750u);
        put(game, slot_address, control);
        func_08B8E380(game, slot_address, item, item, 1u);
    }
    func_08BDB2C0(game, frame.at(0x98u), frame.at(0x90u));
    func_08AF188C(game, owner, frame.at(0x98u), 0x20000u, 1u, 1u, 1u);
    release(game, frame.at(0x9Cu));
    release(game, frame.at(0x94u));

    owner = word(game, self + 0x20u);
    item = static_cast<u32>(func_08B62344(game, 0x28u));
    put(game, item + 0xCu, 0u);
    put(game, item + 8u, 0u);
    put(game, item + 0x18u, 0xBB160000u);
    put(game, item + 0x1Cu, 0x3F7FFF00u);
    put_float(game, item + 0x20u, 25.0f);
    put(game, item, 0x08CD7068u);
    put8(game, item + 0x24u, 1u);
    put(game, item + 4u, 0u);
    put8(game, item + 0x14u, 0u);
    put8(game, item + 0x15u, 0u);
    put(game, frame.at(0x80u), item);
    {
        u32 slot_address = frame.at(0x84u);
        const u32 control = static_cast<u32>(func_08B62344(game, 0x10u));
        put(game, control + 4u, 1u);
        put(game, control + 8u, 1u);
        put(game, control + 0xCu, item);
        put(game, control, 0x08CC5750u);
        put(game, slot_address, control);
        func_08B8E380(game, slot_address, item, item, 1u);
    }
    func_08BDB2C0(game, frame.at(0x88u), frame.at(0x80u));
    func_08AF188C(game, owner, frame.at(0x88u), 0x40000u, 2u, 0u, 0u);
    release(game, frame.at(0x8Cu));
    release(game, frame.at(0x84u));

    owner = word(game, self + 0x20u);
    {
        u32 first = frame.at(0x70u);
        u32 second = frame.at(0x78u);
        const u32 item = static_cast<u32>(func_08B62344(game, 0x18u));
        func_08BDB2F4(game, item, 0u, 0u);
        func_08BDB3C0(game, first, item);
        func_08BDB2C0(game, second, first);
    }
    func_08AF1B78(game, owner, frame.at(0x78u), 0x800u, 1u, 1u);
    release(game, frame.at(0x7Cu));
    release(game, frame.at(0x74u));

    owner = word(game, self + 0x20u);
    {
        u32 first = frame.at(0x60u);
        u32 second = frame.at(0x68u);
        const u32 item = static_cast<u32>(func_08B62344(game, 0x18u));
        func_08BDB2F4(game, item, 0u, 0u);
        func_08BDB3C0(game, first, item);
        func_08BDB2C0(game, second, first);
    }
    func_08AF188C(game, owner, frame.at(0x68u), 8u, 1u, 1u, 1u);
    release(game, frame.at(0x6Cu));
    release(game, frame.at(0x64u));

    owner = word(game, self + 0x20u);
    item = static_cast<u32>(func_08B62344(game, 0x20u));
    put(game, item + 0xCu, 0u);
    put(game, item + 8u, 0u);
    put(game, item + 4u, 0u);
    put(game, item + 0x18u, 0xBB160000u);
    put(game, item + 0x1Cu, 0x3F7FFF00u);
    put(game, item, 0x08CD7098u);
    put8(game, item + 0x14u, 0u);
    put8(game, item + 0x15u, 0u);
    put(game, frame.at(0x50u), item);
    {
        u32 slot_address = frame.at(0x54u);
        const u32 control = static_cast<u32>(func_08B62344(game, 0x10u));
        put(game, control + 4u, 1u);
        put(game, control + 8u, 1u);
        put(game, control + 0xCu, item);
        put(game, control, 0x08CC5768u);
        put(game, slot_address, control);
        func_08B8E380(game, slot_address, item, item, 1u);
    }
    func_08BDB2C0(game, frame.at(0x58u), frame.at(0x50u));
    func_08AF188C(game, owner, frame.at(0x58u), 1u, 2u, 0u, 0u);
    release(game, frame.at(0x5Cu));
    release(game, frame.at(0x54u));

    owner = word(game, self + 0x20u);
    {
        u32 first = frame.at(0x40u);
        u32 second = frame.at(0x48u);
        const u32 item = static_cast<u32>(func_08B62344(game, 0x18u));
        func_08BDB2F4(game, item, 1u, 1u);
        func_08BDB3C0(game, first, item);
        func_08BDB2C0(game, second, first);
    }
    func_08AF1B78(game, owner, frame.at(0x48u), 0x10u, 0u, 0u);
    release(game, frame.at(0x4Cu));
    release(game, frame.at(0x44u));

    owner = word(game, self + 0x20u);
    {
        u32 first = frame.at(0x30u);
        u32 second = frame.at(0x38u);
        const u32 item = static_cast<u32>(func_08B62344(game, 0x14u));
        put(game, item, 0x08CD70B0u);
        put(game, item + 0xCu, 0u);
        put(game, item + 4u, 0u);
        put(game, item + 8u, 0u);
        func_08BDB33C(game, first, item);
        func_08BDB2C0(game, second, first);
    }
    func_08AF188C(game, owner, frame.at(0x38u), 0x10000u, 0u, 1u, 1u);
    release(game, frame.at(0x3Cu));
    release(game, frame.at(0x34u));

    owner = word(game, self + 0x20u);
    {
        u32 first = frame.at(0x20u);
        u32 second = frame.at(0x28u);
        const u32 item = static_cast<u32>(func_08B62344(game, 0x14u));
        put(game, item, 0x08CD70B0u);
        put(game, item + 0xCu, 0u);
        put(game, item + 4u, 0u);
        put(game, item + 8u, 0u);
        func_08BDB33C(game, first, item);
        func_08BDB2C0(game, second, first);
    }
    func_08AF1B78(game, owner, frame.at(0x28u), 0x400u, 0u, 0u);
    release(game, frame.at(0x2Cu));
    release(game, frame.at(0x24u));

    func_08AF12D0(game, word(game, self + 0x20u), 0u, 1u, 1u);

    owner = word(game, self + 0x20u);
    {
        u32 first = frame.at(0x10u);
        u32 second = frame.at(0x18u);
        const u32 item = static_cast<u32>(func_08B62344(game, 0x14u));
        put(game, item, 0x08CD70B0u);
        put(game, item + 0xCu, 0u);
        put(game, item + 4u, 0u);
        put(game, item + 8u, 0u);
        func_08BDB33C(game, first, item);
        func_08BDB2C0(game, second, first);
    }
    func_08AF1B78(game, owner, frame.at(0x18u), 0x2000u, 0u, 0u);
    release(game, frame.at(0x1Cu));
    release(game, frame.at(0x14u));

    func_08AF11A0(game, word(game, self + 0x28u), 0x08CA1754u);

    owner = word(game, self + 0x28u);
    {
        u32 first = frame.at(0u);
        u32 second = frame.at(8u);
        const u32 item = static_cast<u32>(func_08B62344(game, 0x14u));
        put(game, item, 0x08CD70B0u);
        put(game, item + 0xCu, 0u);
        put(game, item + 4u, 0u);
        put(game, item + 8u, 0u);
        func_08BDB33C(game, first, item);
        func_08BDB2C0(game, second, first);
    }
    func_08AF1B78(game, owner, frame.at(8u), 0x2000u, 0u, 0u);
    release(game, frame.at(0xCu));
    release(game, frame.at(4u));

    func_08AF12B0(game, word(game, self + 0x28u), 0u);
    func_0890B5A0(game, self);
}

} // namespace gt::game
