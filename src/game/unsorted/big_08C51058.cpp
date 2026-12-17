// 0x08C51058: synthetic-shape verified draft (equiv drafts, fixed against the asm). See config/synth_shapes.txt for the shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <cstdint>
#include <initializer_list>
#include <bit>

namespace gt::game {
namespace big_08C51058 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
bool less(u32 left, u32 right) { return static_cast<s32>(left) < static_cast<s32>(right); }

// 0x08C51058: find in an ordered tree keyed by (flag byte, string {data, length}). a0 = tree (header at a0+4, root at
// a0+8), a1 = key {u8 flag; string at +4}; node {+8 left, +0xC right, +0x10 flag byte, +0x14 string}. v0 = the node found
// or the header. v1 is left as the last load / address the original put there.
void func_08C51058(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = ctx.gpr[5];
    const u32 header = ctx.gpr[4] + 4u;
    u32 v1 = ctx.gpr[3];
    u32 node = word(rt, ctx.gpr[4] + 8u);
    u32 candidate = header;

    while (node != 0u) {
        const u32 key_flag = byte_at(rt, key);
        const u32 node_flag = byte_at(rt, node + 0x10u);
        v1 = node + 0x10u;
        bool go_right = false;
        if (node_flag == 0u && key_flag != 0u) {
            go_right = true;
        } else if (node_flag != 0u && key_flag == 0u) {
            go_right = false;
        } else {
            const u32 node_string = v1 + 4u;
            const u32 key_string = key + 4u;
            const u32 node_length = word(rt, node_string + 4u);
            const u32 key_length = word(rt, key_string + 4u);
            if (less(node_length, key_length)) {
                go_right = true;
            } else if (!less(key_length, node_length)) {
                // Same length: is the node's text below the key's?
                if (less(0u, node_length)) {
                    const u32 node_text = word(rt, node_string);
                    const u32 key_text = word(rt, key_string);
                    for (u32 index = 0u;;) {
                        const u32 node_char = byte_at(rt, node_text + index);
                        const u32 key_char = byte_at(rt, key_text + index);
                        v1 = index == 0u ? key_char : node_char;
                        if (node_char < key_char) {
                            go_right = true;
                            break;
                        }
                        if (key_char < node_char) break;
                        if (++index == node_length) break;
                    }
                }
                // The reverse comparison: every way out of it goes left.
                if (!go_right && less(0u, key_length)) {
                    const u32 key_text = word(rt, key_string);
                    const u32 node_text = word(rt, node_string);
                    for (u32 index = 0u;;) {
                        const u32 key_char = byte_at(rt, key_text + index);
                        const u32 node_char = byte_at(rt, node_text + index);
                        v1 = node_char;
                        if (key_char < node_char || node_char < key_char) break;
                        if (++index == key_length) break;
                    }
                }
            }
        }
        if (go_right) {
            node = word(rt, node + 0x0Cu);
        } else {
            candidate = node;
            node = word(rt, node + 8u);
        }
    }

    u32 found = header;
    if (candidate != header) {
        const u32 key_flag = byte_at(rt, key);
        v1 = candidate + 0x10u;
        const u32 node_flag = byte_at(rt, candidate + 0x10u);
        if (key_flag == 0u && node_flag != 0u) {
            found = header;
        } else if (key_flag != 0u && node_flag == 0u) {
            found = candidate;
        } else {
            const u32 key_string = key + 4u;
            const u32 node_string = v1 + 4u;
            const u32 key_length = word(rt, key_string + 4u);
            const u32 node_length = word(rt, node_string + 4u);
            if (less(key_length, node_length)) {
                found = header;
            } else if (less(node_length, key_length)) {
                found = candidate;
            } else {
                bool below = false;  // key < node
                if (less(0u, key_length)) {
                    const u32 key_text = word(rt, key_string);
                    const u32 node_text = word(rt, node_string);
                    for (u32 index = 0u;;) {
                        const u32 key_char = byte_at(rt, key_text + index);
                        const u32 node_char = byte_at(rt, node_text + index);
                        v1 = index == 0u ? node_char : key_char;
                        if (key_char < node_char) {
                            below = true;
                            break;
                        }
                        if (node_char < key_char) {
                            break;
                        }
                        if (++index == key_length) break;
                    }
                }
                found = candidate;
                if (below) {
                    found = header;
                } else if (less(0u, node_length)) {
                    const u32 node_text = word(rt, node_string);
                    const u32 key_text = word(rt, key_string);
                    for (u32 index = 0u;;) {
                        const u32 node_char = byte_at(rt, node_text + index);
                        const u32 key_char = byte_at(rt, key_text + index);
                        v1 = index == 0u ? key_char : node_char;
                        if (node_char < key_char || key_char < node_char) break;
                        if (++index == node_length) break;
                    }
                }
            }
        }
    }
    ctx.gpr[3] = v1;
    ctx.gpr[2] = found;
}

} // namespace
} // namespace big_08C51058
} // namespace gt::game

GT_DECOMP(0x08C51058u, gt::game::big_08C51058::func_08C51058, gt::ReturnKind::Word);
