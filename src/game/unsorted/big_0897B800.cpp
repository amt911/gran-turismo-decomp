// 0x0897B800 (a0 = this): a scheduler step over two lists of Refs (this+0x184 = the pending list A, this+0x18C = list B)
// and a local list L at sp+4. Every pass moves the first Ref of A into B, checks it with 0x08973C2C (the frame time
// window: a window <= 0 answers 1 at once), and while the object's virtual method +0x10C answers non-zero runs the
// queue drain 0x0897B6E4(this) as long as list B is non-empty, the bit (count - 1) of the bitset at this+0x74 is set
// (count at this+0x80) and the flag byte of 0x08D689D0+0x10 (0x08B1A844) is clear. Then the last Ref of B moves
// into L, and once the bit/flag test stops the pass the loop starts again with the next Ref of A. At the end the Refs of
// L whose object has byte +0x14 clear go back to A, and L is destroyed (0x08BEDDC4).
// The 0x08A5BB7C error stub is a `jr ra` that leaves v0/v1/f0 alone, so every call goes through call_keep.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0897B800 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Is bit (count - 1) of the bitset set? The original's signed division by 32 (a negative index reads the word before).
bool last_bit_set(Runtime &rt, u32 bitset, s32 count) {
    const s32 index = count - 1;
    const u32 correction = static_cast<u32>(index >> 31) >> 27;  // 31 when negative, else 0
    const s32 adjusted = index < 0 ? count + 0x1E : index;
    u32 address = bitset + static_cast<u32>(adjusted >> 5) * 4u;
    s32 bit = static_cast<s32>(((static_cast<u32>(index) + correction) & 0x1Fu) - correction);
    if (bit < 0) {
        bit += 0x20;
        address -= 4u;
    }
    return (word(rt, address) & (1u << static_cast<u32>(bit))) != 0u;
}

constexpr u32 kNullRefError = 0x08CA32C0u;

// Frees the list node at `node`: unlink, release its Ref (node + 8), free the 12 bytes.
void drop_node(Runtime &rt, AllegrexContext &ctx, u32 node) {
    call_keep(rt, ctx, 0x08B5C094u, {node});
    call_keep(rt, ctx, 0x08A5B9ECu, {node + 8u});
    call_keep(rt, ctx, 0x08A5BC54u, {node, 0x0Cu, 4u});
}

// Allocates a node, copies the Ref at `ref` into it and links it before `position`.
void add_node(Runtime &rt, AllegrexContext &ctx, u32 position, u32 ref) {
    const u32 node = call_keep(rt, ctx, 0x08A5BC20u, {0x0Cu, 4u}).v0;
    if (node + 8u != 0u) call_keep(rt, ctx, 0x08973DB0u, {node + 8u, ref});
    call_keep(rt, ctx, 0x08B5C078u, {node, position});
}

void func_0897B800(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 list_a = self + 0x184u;
    const u32 list_b = self + 0x18Cu;
    const u32 bits = self + 0x74u;
    const u32 ref = frame.at(0);
    const u32 local = frame.at(4);  // the local list's sentinel: next, prev
    rt.memory().store32(local + 4u, local);
    rt.memory().store32(local, local);

    u32 first = word(rt, list_a);
    if (first != list_a) {
        for (;;) {
            call_keep(rt, ctx, 0x08973DB0u, {ref, first + 8u});
            drop_node(rt, ctx, word(rt, list_a));
            add_node(rt, ctx, list_b, ref);
            u32 object = word(rt, ref);
            if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {kNullRefError});
            if (call_keep(rt, ctx, 0x08973C2Cu, {object}).v0 != 0u) {
                for (;;) {
                    object = word(rt, ref);
                    if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {kNullRefError});
                    const u32 table = word(rt, object);
                    const u32 method = word(rt, table + 0x10Cu);
                    ctx.gpr[3] = table;
                    if (call_guest(rt, ctx, method, {object}, {}).v0 == 0u) break;
                    call_keep(rt, ctx, 0x0897B6E4u, {self});
                    if (word(rt, list_b) == list_b) break;
                    if (!last_bit_set(rt, word(rt, bits + 8u), static_cast<s32>(word(rt, bits + 0xCu)))) break;
                    if (call_keep(rt, ctx, 0x08B1A844u).v0 != 0u) break;
                }
            }
            if (word(rt, list_b) != list_b) {
                drop_node(rt, ctx, word(rt, list_b + 4u));
                add_node(rt, ctx, local, ref);
            }
            if (last_bit_set(rt, word(rt, bits + 8u), static_cast<s32>(word(rt, bits + 0xCu))) &&
                call_keep(rt, ctx, 0x08B1A844u).v0 == 0u) {
                call_keep(rt, ctx, 0x08A5B9ECu, {ref});
                first = word(rt, list_a);
                if (first != list_a) continue;
                break;
            }
            call_keep(rt, ctx, 0x08A5B9ECu, {ref});
            break;
        }
    }

    for (u32 node = word(rt, local + 0u); node != local; node = word(rt, node)) {
        const u32 holder = node + 8u;
        const u32 object = word(rt, holder);
        if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {kNullRefError});
        if (rt.memory().load8(object + 0x14u) == 0u) add_node(rt, ctx, list_a, holder);
    }
    // v0 = the local list's first node (0x0897BA70), or the sentinel the walk ends on (delay slot at 0x0897BAE0): the
    // local list in both cases. 0x08BEDDC4 leaves v0 alone on an empty list, so it is the return value then.
    ctx.gpr[2] = local;
    call_keep(rt, ctx, 0x08BEDDC4u, {local});
}

} // namespace
} // namespace big_0897B800
} // namespace gt::game

GT_DECOMP(0x0897B800u, gt::game::big_0897B800::func_0897B800, gt::ReturnKind::Word);
