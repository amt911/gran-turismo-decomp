// Functions that share the helpers of this file.
#include "gt/types/08C0.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static void copy_pair(Game &game, u32 to, u32 from) {
    const u32 low = word(game, from);
    const u32 high = word(game, from + 4u);
    put(game, to, low);
    put(game, to + 4u, high);
}
// Copies two value pairs (source, source - 8) into the frame (copy, copy - 8) and registers them under `name`.
static void add_with_pairs(Game &game, void (*add)(Game &, u32, u32, u32, u32), u32 object, u32 name, u32 copy, u32 source) {
    copy_pair(game, copy, source);
    copy_pair(game, copy - 8u, source - 8u);
    add(game, object, name, copy, copy - 8u);
}

} // namespace

// Sets up the object: runs its virtual at +0x108, replaces the weak reference at +0x38, then registers its named
// entries (value pairs, handler pairs and single handlers) one by one.
GT_FUNCTION(0x089D31C0u, func_089D31C0, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x1D0u);
    GT_LOCAL(Object_08C034DC_2, local_88, 0x88u);
    GT_LOCAL(Object_08C0333C_2, local_190, 0x190u);
    const u32 text = frame.at(4u);
    const u32 setup = object->f0->f108;
    func_08B85EB8(game, text, 0x08CA69B8u, frame.at(1u));
    call_pointer(game, setup, {object, text});
    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, header);
    }

    const Ptr<Object_08808D54> linked = func_08994F90(game);
    if (linked != 0u) gt_core_object_retain_weak(game, linked);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, linked);
    func_08B8850C(game, object, 0x08CF6F14u, 0x089D0BA0u);

    add_with_pairs(game, func_08C03728, object, 0x08CA6A64u, frame.at(0x1A0u), 0x08C8CF98u);

    copy_pair(game, address_of(local_190), 0x08C8CF88u);
    func_08C0333C(game, object, 0x08CA6A70u, &local_190, 0u);

    add_with_pairs(game, func_08C03728, object, 0x08CA6A84u, frame.at(0x188u), 0x08C8CF80u);
    add_with_pairs(game, func_08C03728, object, 0x08CA67CCu, frame.at(0x178u), 0x08C8CF70u);
    add_with_pairs(game, func_08C03728, object, 0x08CA67D8u, frame.at(0x168u), 0x08C8CF60u);
    add_with_pairs(game, func_08C0305C, object, 0x08CA67E4u, frame.at(0x158u), 0x08C8CF50u);
    add_with_pairs(game, func_08C0305C, object, 0x08CA67F8u, frame.at(0x148u), 0x08C8CF40u);
    add_with_pairs(game, func_08C0305C, object, 0x08CA6804u, frame.at(0x138u), 0x08C8CF30u);
    add_with_pairs(game, func_08C031D8, object, 0x08CA6838u, frame.at(0x128u), 0x08C8CF20u);
    add_with_pairs(game, func_08C031D8, object, 0x08CA6848u, frame.at(0x118u), 0x08C8CF10u);
    add_with_pairs(game, func_08C031D8, object, 0x08CA6850u, frame.at(0x108u), 0x08C8CF00u);
    add_with_pairs(game, func_08C031D8, object, 0x08CA686Cu, frame.at(0xF8u), 0x08C8CEF0u);
    add_with_pairs(game, func_08C031D8, object, 0x08CA687Cu, frame.at(0xE8u), 0x08C8CEE0u);

    func_08B878E8(game, object, 0x08CA6890u, 0x089D0BE0u, 0x089D0BE0u);

    add_with_pairs(game, func_08C031D8, object, 0x08CA6858u, frame.at(0xD8u), 0x08C8CED0u);
    add_with_pairs(game, func_08C0305C, object, 0x08CA6810u, frame.at(0xC8u), 0x08C8CEC0u);
    add_with_pairs(game, func_08C0305C, object, 0x08CA6820u, frame.at(0xB8u), 0x08C8CEB0u);
    add_with_pairs(game, func_08C0305C, object, 0x08CA682Cu, frame.at(0xA8u), 0x08C8CEA0u);
    copy_pair(game, frame.at(0x98u), 0x08C8CE90u);
    copy_pair(game, frame.at(0x90u), 0x08C8CE88u);
    func_08C02EE0(game, object, 0x08CA68A4u, frame.at(0x98u), frame.at(0x90u));

    func_08B878E8(game, object, 0x08CA6A90u, 0x089D2EC4u, 0x089D2EC4u);
    func_08B878E8(game, object, 0x08CA6AA0u, 0x089D2FCCu, 0x089D2FCCu);
    func_08B878E8(game, object, 0x08CA6AB0u, 0x089D30D4u, 0x089D30D4u);

    static constexpr u32 handlers[][2] = {
        {0x08CA6AC0u, 0x089D0D4Cu}, {0x08CA6ACCu, 0x089D0E28u}, {0x08CA6AD8u, 0x089CDD40u}, {0x08CA6AE8u, 0x089D0F04u},
        {0x08CA6AF8u, 0x089D02B8u}, {0x08CA6B08u, 0x089D0F94u}, {0x08CA6B18u, 0x089CF6D4u}, {0x08CA6B28u, 0x089D1118u},
        {0x08CA6B38u, 0x089CEEBCu}, {0x08CA6B48u, 0x089D11E4u}, {0x08CA6B5Cu, 0x089CED30u}, {0x08CA6B70u, 0x089D12B0u},
        {0x08CA6B84u, 0x089CEBA4u}, {0x08CA6B98u, 0x089D137Cu}, {0x08CA6BA8u, 0x089CEA18u}, {0x08CA6BB8u, 0x089D1448u},
        {0x08CA6BC8u, 0x089CE750u}, {0x08CA6BD8u, 0x089D1514u}, {0x08CA6BECu, 0x089CE5C4u}, {0x08CA6C00u, 0x089CFDA0u},
        {0x08CA6C10u, 0x089CF2B0u},
    };
    for (const auto &entry : handlers) func_08B87108(game, object, entry[0], entry[1]);

    copy_pair(game, address_of(local_88), 0x08C8CE80u);
    func_08C034DC(game, object, 0x08CA6C20u, &local_88);

    func_08B878E8(game, object, 0x08CA68B4u, 0x089D15E0u, 0x089D15E0u);

    add_with_pairs(game, func_08C0305C, object, 0x08CA68C4u, frame.at(0x80u), 0x08C8CE78u);
    add_with_pairs(game, func_08C0305C, object, 0x08CA68D0u, frame.at(0x70u), 0x08C8CE68u);
    add_with_pairs(game, func_08C0305C, object, 0x08CA68DCu, frame.at(0x60u), 0x08C8CE58u);
    add_with_pairs(game, func_08C0305C, object, 0x08CA68ECu, frame.at(0x50u), 0x08C8CE48u);
    add_with_pairs(game, func_08C0305C, object, 0x08CA6C2Cu, frame.at(0x40u), 0x08C8CE38u);
    add_with_pairs(game, func_08C031D8, object, 0x08CA68FCu, frame.at(0x30u), 0x08C8CE28u);
    add_with_pairs(game, func_08C0305C, object, 0x08CA690Cu, frame.at(0x20u), 0x08C8CE18u);

    func_08B878E8(game, object, 0x08CA6C34u, 0x089D2FCCu, 0x089D2FCCu);
    func_08B878E8(game, object, 0x08CA6C48u, 0x089D30D4u, 0x089D30D4u);

    copy_pair(game, frame.at(0x10u), 0x08C8CE08u);
    copy_pair(game, frame.at(0x8u), 0x08C8CE00u);
    return func_08C02EE0(game, object, 0x08CA68A4u, frame.at(0x10u), frame.at(0x8u));
}

} // namespace gt::game
