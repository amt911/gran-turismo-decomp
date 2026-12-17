// Big function 0x08C515B4 (a0 = the tree object, a1 = the key): the lookup half of a std::map-style
// insert_unique over a red-black tree whose nodes hold {left +8, right +0xC, value at +0x10}. A key is a
// flag byte at +0 followed by a (data pointer +4, length +8) byte string; keys order by flag, then length, then
// bytes. The tree (+4 header, +8 root, +0xC leftmost) is walked down, the predecessor is taken through
// 0x08B5F174 when the walk ended on a left edge, and an equal key answers the existing node (v0 = node, v1 =
// 0); a new key calls the inserter 0x08C51360 (v0 = the new node, v1 = 1).
// Drafted by the equivalence fuzzer's batch (eq-3586), simplified: no callee-saved register is touched.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C515B4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A call keeping both result words (v0 and v1) in the context.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const auto result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

void func_08C515B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    u32 parent = self + 4u;
    u32 node = word(rt, self + 8u);
    const auto byte = [&rt](u32 address) -> u32 { return rt.memory().load8(address); };

    const auto finish = [&](u32 result, u32 inserted) {
        rt.memory().store8(frame.at(4u), static_cast<std::uint8_t>(inserted));
        ctx.gpr[2] = result;
        ctx.gpr[3] = word(rt, frame.at(4u));
    };
    const auto insert = [&]() {
        const u32 added = call(rt, ctx, 0x08C51360u, {self, 0u, parent, key});
        finish(added, 1u);
    };

    bool went_left = true;
    if (node != 0u) {
        const u32 key_first = byte(key);
        u32 next;
        do {
            const u32 value = node + 0x10u;
            bool decided = false;
            went_left = false;
            if (key_first != 0u) {
                if (byte(node + 0x10u) == 0u) decided = true;
            } else if (byte(node + 0x10u) != 0u) {
                decided = true;
                went_left = true;
            }
            if (!decided) {
                const u32 mine = value + 4u;
                const u32 theirs = key + 4u;
                const s32 key_length = static_cast<s32>(word(rt, theirs + 4u));
                const s32 node_length = static_cast<s32>(word(rt, mine + 4u));
                if (key_length < node_length) {
                    went_left = true;
                } else if (!(node_length < key_length)) {
                    if (key_length > 0) {
                        const u32 key_data = word(rt, theirs);
                        const u32 node_data = word(rt, mine);
                        s32 index = 0;
                        do {
                            const u32 a = byte(key_data + static_cast<u32>(index));
                            const u32 b = byte(node_data + static_cast<u32>(index));
                            if (a < b) {
                                went_left = true;
                                break;
                            }
                            if (b < a) break;
                            ++index;
                        } while (key_length != index);
                    }
                }
            }
            next = word(rt, node + (went_left ? 8u : 0xCu));
            if (next != 0u) node = next;
        } while (next != 0u);
        parent = node;
    }

    if (went_left) {
        if (parent == word(rt, self + 0xCu)) {
            insert();
            return;
        }
        node = call(rt, ctx, 0x08B5F174u, {parent});
    }

    const u32 value = node + 0x10u;
    if (byte(node + 0x10u) != 0u) {
        if (byte(key) == 0u) {
            finish(node, 0u);
            return;
        }
    } else if (byte(key) != 0u) {
        insert();
        return;
    }
    const u32 mine = value + 4u;
    const u32 theirs = key + 4u;
    const s32 node_length = static_cast<s32>(word(rt, mine + 4u));
    const s32 key_length = static_cast<s32>(word(rt, theirs + 4u));
    if (node_length < key_length) {
        insert();
        return;
    }
    if (!(key_length < node_length) && node_length > 0) {
        const u32 node_data = word(rt, mine);
        const u32 key_data = word(rt, theirs);
        s32 index = 0;
        do {
            const u32 a = byte(node_data + static_cast<u32>(index));
            const u32 b = byte(key_data + static_cast<u32>(index));
            if (a < b) {
                insert();
                return;
            }
            if (b < a) break;
            ++index;
        } while (node_length != index);
    }
    finish(node, 0u);
}

} // namespace
} // namespace big_08C515B4
} // namespace gt::game

GT_DECOMP(0x08C515B4u, gt::game::big_08C515B4::func_08C515B4, gt::ReturnKind::Word);
