// Functions that share the helpers of this file.
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 owner_of(Runtime &rt, u32 member) {
    const u32 owner = word(rt, member + 0x10u);
    if (owner == 0u) return 0u;
    return word(rt, owner + 4u) != 0u ? owner : 0u;
}

u32 member_of(Game &game, u32 node) {
    const u32 member = word(game, node + 0x14u);
    if (member == 0u) gt_core_null_object_check(game);
    return member;
}

void release_string(Game &game, u32 data, u32 scratch) {
    constexpr u32 kEmptyRep = 0x08D74FD0u;
    const u32 rep = data - 0xCu;
      // the compare's address is the result when nothing is dropped
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

} // namespace

GT_FUNCTION(0x08A192D4u, func_08A192D4, Void, (Game &game, u32 self, u32 out)) {
    constexpr u32 kEmptyRep = 0x08D74FD0u;
    Frame frame(game, 0x90u);
    const u32 name = frame.at(0x0Cu);
    const u32 name_vector = frame.at(0x34u);
    u32 klass = word(game, self + 0x14u);
    if (klass == 0u) gt_core_null_object_check(game);
    func_08A7F8E8(game, name, klass, 0u, 0x08CA9CCCu);
    func_08A76724(game, name_vector, name);
    func_08A8DB8C(game, out, name_vector);
    func_08A75A88(game, name_vector);

    const u32 tree = frame.at(0x40u);
    const u32 header = frame.at(0x44u);
    klass = word(game, self + 0x14u);
    put(game, frame.at(0x54u), 0u);
    put(game, header, 0u);
    put(game, frame.at(0x48u), 0u);
    put(game, frame.at(0x4Cu), header);
    put(game, frame.at(0x50u), header);
    if (klass == 0u) gt_core_null_object_check(game);
    func_08A7D1F8(game, klass, tree);

    const u32 owner_ref = frame.at(0x10u);
    const u32 owner_slot = frame.at(8u);
    const u32 text = frame.at(0x14u);
    const u32 found = frame.at(0x18u);
    const u32 wrapper = frame.at(4u);
    const u32 entry_name = frame.at(0x1Cu);
    const u32 lookup_name = frame.at(0x28u);
    u32 node = word(game, frame.at(0x4Cu));
    while (node != header) {
        u32 member = member_of(game, node);
        const u32 first_owner = owner_of(game, member);
        const u32 own_class = word(game, self + 0x14u);
        member = word(game, node + 0x14u);
        if (first_owner == own_class) {
            member = member_of(game, node);
            const u32 table = word(game, member);
            const u32 method = word(game, table + 0x28u);
            call_pointer(game, method, {member, out});
        } else {
            if (member == 0u) gt_core_null_object_check(game);
            const u32 owner_pointer = word(game, member + 0x10u);
            if (owner_pointer != 0u && word(game, owner_pointer + 4u) != 0u) {
                member = member_of(game, node);
                put(game, owner_slot, owner_of(game, member));
                func_08A7C0E0(game, owner_ref, owner_slot);
                const u32 owner = word(game, owner_ref);
                if (owner == 0u) gt_core_null_object_check(game);
                func_08A7F8E8(game, text, owner, 0u, 0x08CA9CCCu);
                func_08A76724(game, lookup_name, text);
                func_08A8CE2C(game, found, out, lookup_name);
                func_08A75A88(game, lookup_name);
                if (word(game, found) == 0u) {
                    const u32 registered = word(game, owner_ref);
                    if (registered == 0u) gt_core_null_object_check(game);
                    const u32 owner_name = func_08A7BCC0(game, registered);
                    func_08A7B544(game, wrapper, owner_name, owner_ref);
                    const u32 object = word(game, wrapper);
                    if (object == 0u) gt_core_null_object_check(game);
                    const u32 table = word(game, object);
                    const u32 method = word(game, table + 0x28u);
                    call_pointer(game, method, {object, out});
                    gt_core_holder_destroy(game, wrapper);
                }
                func_08A76724(game, entry_name, text);
                member = member_of(game, node);
                const u32 member_name = func_08A5D444(game, member);
                func_08A9032C(game, out, entry_name, member_name, node + 0x10u);
                func_08A75A88(game, entry_name);
                gt_core_holder_destroy(game, found);
                const u32 data = word(game, text);
                const u32 rep = data - 0xCu;
                if (rep != kEmptyRep &&
                    static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0)
                    func_08B8542C(game, rep);
                gt_core_holder_destroy(game, owner_ref);
            }
        }
        node = func_08B5F100(game, node);
    }
    func_08A8C1C4(game, out);
    func_08C00860(game, tree, word(game, frame.at(0x48u)));
    release_string(game, word(game, name), frame.at(0u));
}

} // namespace gt::game
