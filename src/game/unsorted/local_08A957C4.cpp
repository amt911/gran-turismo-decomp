// Functions that share the helpers of this file.
#include "gt/types/08C2.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies an 8-byte value from `from` to `to`.
void copy_value(Game &game, u32 from, u32 to) {
    const u32 low = word(game, from);
    const u32 high = word(game, from + 4u);
    put(game, to, low);
    put(game, to + 4u, high);
}

} // namespace

// Sets up `object`: runs its virtual +0x108 with a temporary string, stores a new weakly held handle at +0x38, then registers two
// handlers and seven named members, each given by an 8-byte value.
GT_FUNCTION(0x08A957C4u, func_08A957C4, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08C2D1E8_2, local_8, 8u);
    GT_LOCAL(Object_08C2D1E8_2, local_10, 0x10u);
    GT_LOCAL(Object_08C2D1E8_2, local_18, 0x18u);
    GT_LOCAL(Object_08C2D384_2, local_20, 0x20u);
    GT_LOCAL(Object_08C2D520_2, local_28, 0x28u);
    const u32 text = frame.at(4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, text, 0x08CB21BCu, frame.at(1u));
    call_pointer(game, method, {object, text});
    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
        if (uses <= 0) func_08B8542C(game, header);
    }
    const Ptr<Object_08808D54> handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08A955F8u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08A94DE0u);

    // Two members take a pair of 8-byte values each, passed by address.
    copy_value(game, 0x08C8F80Cu, frame.at(0x48u));
    copy_value(game, 0x08C8F804u, frame.at(0x40u));
    func_08C2CB68(game, object, 0x08CB21C8u, frame.at(0x48u), frame.at(0x40u));
    copy_value(game, 0x08C8F7FCu, frame.at(0x38u));
    copy_value(game, 0x08C8F7F4u, frame.at(0x30u));
    func_08C2CB68(game, object, 0x08CB21D0u, frame.at(0x38u), frame.at(0x30u));

    // The rest take one value by address.
    copy_value(game, 0x08C8F7ECu, address_of(local_28));
    func_08C2D520(game, object, 0x08CB21D8u, &local_28);
    copy_value(game, 0x08C8F7E4u, address_of(local_20));
    func_08C2D384(game, object, 0x08CB21E0u, &local_20);
    copy_value(game, 0x08C8F7DCu, address_of(local_18));
    func_08C2D1E8(game, object, 0x08CF6FD0u, &local_18);
    copy_value(game, 0x08C8F7D4u, address_of(local_10));
    func_08C2D1E8(game, object, 0x08CF6FC0u, &local_10);
    copy_value(game, 0x08C8F7CCu, address_of(local_8));
    return func_08C2D1E8(game, object, 0x08CF6F9Cu, &local_8);
}

} // namespace gt::game
