// New batch main 3572 (draft only, verified by formal proof): structured C from `tools.disasm`; delay slots run before
// their call or branch, v0 / v1 / f0 are left as the asm leaves them, frame offsets are the original's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3572_p12 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The data pointer of an empty string rep: such a string owns nothing.
constexpr u32 kEmptyString = 0x08D74FD0u;

// Sets a0.. like the original before its jal; v0 / v1 / f0 are then the callee's. Returns v0.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) ctx.gpr[reg++] = argument;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Drops one reference of the string whose data pointer is at `holder`; `scratch` is the allocator byte on the frame.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 scratch) {
    const u32 data = word(rt, holder);
    const u32 rep = data - 0x0Cu;
    if (rep == kEmptyString) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

// Destructor: sets the two vtables, destroys the members and three strings, then the base.

// Picks the largest positive of `count` floats, notifies a change of the best index, then drives the object's three
// virtuals with it.

// Whether `point` lies, on all three axes, inside the box `centre` +- `extent` after moving it into the object's frame.

// Builds a 0x18-byte node holding a copy of the name and of the word array of a temporary, links it into the list at
// self+list_offset and notifies it. The two functions below differ only in that offset.
void append_node(Runtime &rt, AllegrexContext &ctx, u32 list_offset) {
    const u32 self = ctx.gpr[4];
    const u32 extra = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const u32 name = frame.at(4u);
    const u32 begin = frame.at(8u);
    const u32 end = frame.at(0x0Cu);
    const u32 capacity = frame.at(0x10u);
    const u32 list = self + list_offset;

    call_set(rt, ctx, 0x08A696E4u, {name});
    put(rt, begin, 0u);
    put(rt, end, 0u);
    put(rt, capacity, 0u);
    const u32 node = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 vector = node + 0x0Cu;
    ctx.gpr[2] = node + 8u;
    if (node + 8u != 0u) {
        call_set(rt, ctx, 0x08A6972Cu, {node + 8u, name});
        const u32 limit = word(rt, end);
        const u32 first = word(rt, begin);
        put(rt, vector + 4u, 0u);
        const u32 bytes = (limit - first) & ~3u;
        put(rt, node + 0x0Cu, 0u);
        put(rt, vector + 8u, 0u);
        ctx.gpr[2] = first;
        const u32 storage = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        put(rt, node + 0x0Cu, storage);
        put(rt, vector + 4u, storage);
        const u32 from = word(rt, begin);
        const u32 to = word(rt, end);
        put(rt, vector + 8u, storage + bytes);
        const u32 copied = call_set(rt, ctx, 0x08C2AA50u, {from, to, storage, frame.at(1u)});
        put(rt, vector + 4u, copied);
    }
    call_set(rt, ctx, 0x08B5C078u, {node, list});
    const u32 to = word(rt, end);
    const u32 from = word(rt, begin);
    call_set(rt, ctx, 0x08C2AA40u, {from, to, frame.at(0u)});
    const u32 data = word(rt, begin);
    const u32 size = static_cast<u32>(static_cast<s32>(word(rt, capacity) - data) >> 2) << 2;
    ctx.gpr[2] = data;
    ctx.gpr[4] = data;
    ctx.gpr[5] = size;
    ctx.gpr[6] = 4u;
    if (data != 0u) call_set(rt, ctx, 0x08A5BC54u, {data, size, 4u});
    call_set(rt, ctx, 0x08A69D68u, {name});
    call_set(rt, ctx, 0x08A6A23Cu, {word(rt, list + 4u) + 8u, extra});
}

void func_08A8C924(Runtime &rt, AllegrexContext &ctx) { append_node(rt, ctx, 0x34u); }

void func_08A8CCF0(Runtime &rt, AllegrexContext &ctx) { append_node(rt, ctx, 0x3Cu); }

// Looks a name up and, if it is registered, hands the found object to `self`; v0 = whether one was handed over.

// Replaces the child at self+0x24 with its successor, after registering a new entry and notifying the child.
void func_08C27E30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(0x0Cu);
    const u32 argument = frame.at(4u);
    const u32 created = frame.at(8u);

    call_set(rt, ctx, 0x08A98C1Cu, {holder, 2u});
    u32 value = word(rt, holder);
    ctx.gpr[2] = value;
    const u32 child = word(rt, self + 0x24u);
    const u32 map = word(rt, value + 0x14u);
    const u32 entry = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call_set(rt, ctx, 0x08A76ACCu, {entry});
    ctx.gpr[2] = 0x08CB6B88u;
    put(rt, entry, 0x08CB6B88u);
    call_set(rt, ctx, 0x08A6972Cu, {entry + 0x14u, child + 0x10u});
    put(rt, frame.at(0u), entry);
    call_set(rt, ctx, 0x08A76AB4u, {created, frame.at(0u)});
    if (map != created) call_set(rt, ctx, 0x08A5BAD8u, {map, word(rt, created)});
    call_set(rt, ctx, 0x08A5B9ECu, {created});

    value = word(rt, self + 0x24u);
    ctx.gpr[2] = value;
    const u32 target = word(rt, value + 0x14u);
    if (target == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB1358u});
    value = word(rt, holder);
    const u32 table = word(rt, target);
    ctx.gpr[2] = value;
    ctx.gpr[3] = table;
    const u32 source = word(rt, value + 0x14u);
    const u32 method = word(rt, table + 0x1Cu);
    call_set(rt, ctx, 0x08A76AA0u, {argument});
    call_set(rt, ctx, method, {target, source + 4u, argument});
    call_set(rt, ctx, 0x08A5B9ECu, {argument});

    const u32 slot = self + 4u;
    ctx.gpr[2] = slot;
    if (slot != holder) call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, holder)});
    const u32 next = call_set(rt, ctx, 0x08B5F16Cu, {word(rt, self + 0x24u)});
    put(rt, self + 0x24u, next);
    call_set(rt, ctx, 0x08A5B9ECu, {holder});
}

// Projects `position` with the matrix of entry `index` into the 0..1 screen square at `out`; v0 = 0 when behind.

// Formats a message from the object's two strings and a counter, reloads the resource at self+0x150 and passes it on.

} // namespace
} // namespace new_batch_main_3572_p12
} // namespace gt::game

#define NEW3572(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3572_p12::name, gt::ReturnKind::kind)
NEW3572(0x08A8C924u, func_08A8C924, Word);
NEW3572(0x08A8CCF0u, func_08A8CCF0, Word);
NEW3572(0x08C27E30u, func_08C27E30, Word);
