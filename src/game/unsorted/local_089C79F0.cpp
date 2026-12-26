// Functions that share the helpers of this file.
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 pointer, u32 second) {
    const u32 control = pointer - 0xCu;
    if (control == 0x08D74FD0u) return;
    const u32 code = func_08B60804(game, pointer - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(code) > 0) return;
    func_08B8542C(game, control);
}

} // namespace

GT_FUNCTION(0x089C79F0u, func_089C79F0, Void, (Game &game, u32 self, u32 flags, u32 tree, u32 argument_value)) {
    Frame frame(game, 0x90u);
    const u32 key = frame.at(0xCu);
    const u32 first_item = func_08A7BDB0(game, tree);
    func_08B88F44(game, key, argument_value);
    const u32 answer = gt_libc_strlen(game, first_item);
    func_08BEED1C(game, key, first_item, answer);
    if (func_089C72A0(game, self, key) == 0u) {
        const u32 holder = frame.at(0x10u);
        func_089BAC14(game, holder);
        put(game, frame.at(4u), tree);
        func_089BAC3C(game, frame.at(8u), frame.at(4u));
        gt_core_holder_reset(game, holder, word(game, frame.at(8u)));
        gt_core_holder_destroy(game, frame.at(8u));
        const u32 object = word(game, holder);
        if (object != 0u) {
            put(game, object + 0x60u, word(game, object + 0x60u) & ~0x10u);
            if ((flags & 0x24u) == 4u) {
                const u32 local = frame.at(0x30u);
                put(game, frame.at(0x2Cu), flags);
                const u32 member = word(game, self + 0x2Cu);
                func_089BAC2C(game, local, holder);
                func_08B88F44(game, frame.at(0x40u), key);
                put(game, frame.at(0x44u), word(game, frame.at(0x2Cu)));
                func_089BAC2C(game, frame.at(0x48u), local);
                const u64 written = func_08C011A0(game, member, frame.at(0x40u));
                put(game, frame.at(0x54u), static_cast<u32>(written >> 32));
                put(game, frame.at(0x1Cu), static_cast<u32>(written));
                put8(game, frame.at(0x20u), u8_at(game, frame.at(0x54u)));
                put(game, frame.at(0x50u), static_cast<u32>(written));
                gt_core_holder_destroy(game, frame.at(0x48u));
                release_string(game, word(game, frame.at(0x40u)), frame.at(2u));
                gt_core_holder_destroy(game, local);
            } else {
                const u32 local = frame.at(0x28u);
                put(game, frame.at(0x24u), flags);
                const u32 member = self + 0x14u;
                func_089BAC2C(game, local, holder);
                func_08B88F44(game, frame.at(0x34u), key);
                put(game, frame.at(0x38u), word(game, frame.at(0x24u)));
                func_089BAC2C(game, frame.at(0x3Cu), local);
                const u64 written = func_08C011A0(game, member, frame.at(0x34u));
                put(game, frame.at(0x54u), static_cast<u32>(written >> 32));
                put(game, frame.at(0x14u), static_cast<u32>(written));
                put8(game, frame.at(0x18u), u8_at(game, frame.at(0x54u)));
                put(game, frame.at(0x50u), static_cast<u32>(written));
                gt_core_holder_destroy(game, frame.at(0x3Cu));
                release_string(game, word(game, frame.at(0x34u)), frame.at(1u));
                gt_core_holder_destroy(game, local);
            }
        }
        gt_core_holder_destroy(game, holder);
    }
    func_08BEED1C(game, key, 0x08CA65F0u, 2u);
    u32 node = word(game, tree + 0x44u);
    while (node != 0u) {
        u32 child = word(game, node + 0xCu);
        while (child != 0u) {
            func_089C79F0(game, self, flags | 8u, child, key);
            child = word(game, child + 0x54u);
        }
        node = word(game, node + 0x18u);
    }
    release_string(game, word(game, key), frame.at(0u));
}

} // namespace gt::game
