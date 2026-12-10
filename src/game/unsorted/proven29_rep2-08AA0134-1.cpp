// Main-session batch 3573: functions no route reaches, drafted as structured C for tools.equiv (formal proof).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3573_p29 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The empty string's representation block; its text starts 0xC bytes in.
constexpr u32 kEmptyRep = 0x08D74FD0u;
constexpr u32 kEmptyRepOther = 0x08D75298u;

// Drops one reference of the string whose text pointer is `text`; frees the block (text - 0xC) at the last one.
// Returns false when it is the shared empty block (nothing was called).
bool release_string(Runtime &rt, AllegrexContext &ctx, u32 text, u32 empty, u32 free_function, u32 scratch) {
    const u32 block = text - 0xCu;
    if (block == empty) return false;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, free_function, {block, scratch});
    return true;
}

// ll/sc decrement (single-threaded here); true when the old value was 1.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// The value's append to the vector at `list` (+4 = write pointer, +8 = limit), the value being in the stack word `slot`.
void push_value(Runtime &rt, AllegrexContext &ctx, u32 list, u32 value, u32 slot) {
    u32 end = word(rt, list + 4u);
    const u32 limit = word(rt, list + 8u);
    ctx.gpr[2] = limit;
    if (end == limit) {
        call(rt, ctx, 0x08C2B0D4u, {list, end, slot});
        return;
    }
    if (end != 0u) {
        put(rt, end, value);
        end = word(rt, list + 4u);
    }
    put(rt, list + 4u, end + 4u);
}

// a0 = object with a circular list at +head_offset, a1 = pointer to a key: appends a new element to the vector of the
// node with that key (searched from the last node back), or of the last node when the key is the "current" one.
void add_to_keyed_list(Runtime &rt, AllegrexContext &ctx, u32 head_offset, u32 message) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 key = word(rt, ctx.gpr[5]);
    const u32 current = word(rt, 0x08CF6FDCu);
    const u32 head = self + head_offset;
    if (key == current) {
        const u32 first = word(rt, head);
        if (first == head) {
            const u32 vtable = word(rt, self);
            const u32 target = word(rt, vtable + 0x108u);
            ctx.gpr[2] = vtable;
            ctx.gpr[3] = target;
            call(rt, ctx, target, {self, message});
            return;
        }
        const u32 node = word(rt, head + 4u);
        const u32 list = node + 0xCu;
        const u32 created = call(rt, ctx, 0x08A65A54u, {0u});
        const u32 value = call(rt, ctx, 0x08A8C628u, {self, created});
        put(rt, frame.at(4u), value);
        push_value(rt, ctx, list, value, frame.at(4u));
        return;
    }
    const u32 first = word(rt, head);
    ctx.gpr[2] = head;
    if (head == first) return;
    u32 node = word(rt, head + 4u);
    for (;;) {
        const u32 node_key = word(rt, node + 8u);
        ctx.gpr[2] = node_key;
        if (key == node_key) break;
        if (first == node) return;
        node = word(rt, node + 4u);
    }
    const u32 list = node + 0xCu;
    const u32 created = call(rt, ctx, 0x08A65A54u, {0u});
    const u32 value = call(rt, ctx, 0x08A8C628u, {self, created});
    put(rt, frame.at(0u), value);
    push_value(rt, ctx, list, value, frame.at(0u));
}

// 0x08A8CA60
// 0x08A8CBA8

// 0x08ABAA00 (a0 = object): under the lock at +0x14, copies the global text into a buffer and calls the virtual +0x28
// for every zero byte of it; then drops the pointer at +0x40.

// 0x08C2DF68 (a1, a2 = pointers to objects): v0 = 1 when the name of the first sorts before the name of the second.

// 0x08AA0134 (a0 = name, f12 = value): when the name is accepted, builds the object for it and stores the value.
void func_08AA0134(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 name = ctx.gpr[4];
    const float value = ctx.fpr[12];
    // The original keeps `value` in $f20 across its calls and saves the caller's $f20 in the frame.
    const float saved_f20 = ctx.fpr[20];
    put(rt, frame.at(0x40u), std::bit_cast<u32>(saved_f20));
    ctx.fpr[20] = value;
    call(rt, ctx, 0x08B85EB8u, {frame.at(8u), name, frame.at(1u)});
    const u32 accepted = call(rt, ctx, 0x08A69530u, {frame.at(8u)});
    release_string(rt, ctx, word(rt, frame.at(8u)), kEmptyRep, 0x08B8542Cu, frame.at(0u));
    u32 stored = 0u;
    if (accepted != 0u) {
        call(rt, ctx, 0x08A9DD14u, {frame.at(0xCu)});
        ctx.gpr[2] = call_guest(rt, ctx, 0x08A87EECu, {frame.at(0x10u)}, {0.0f}).v0;
        const u32 owner = word(rt, frame.at(0xCu));
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB277Cu});
        const u32 found = call(rt, ctx, 0x08A9BD30u, {owner});
        const u32 container = word(rt, found);
        if (container == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2784u});
        call(rt, ctx, 0x08A69B3Cu, {frame.at(4u), name});
        call(rt, ctx, 0x08A7BFD0u, {container, frame.at(0x10u), frame.at(4u)});
        call(rt, ctx, 0x08A69D68u, {frame.at(4u)});
        const u32 entry = word(rt, frame.at(0x10u));
        if (entry != 0u) {
            ctx.gpr[2] = call_guest(rt, ctx, 0x08A87814u, {entry}, {value}).v0;
            stored = 1u;
        }
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    }
    ctx.fpr[20] = saved_f20;
    ctx.gpr[2] = stored;
}

// 0x08909038 (a0 = mesh, a1 = point, a2 = side): v0 = the plane the point is in front of (or behind, side 0) whose
// vertices come nearest to it; 0 when none.

// 0x08885B90 (a0 = object): destructor; releases the two owned objects, two strings and a shared object.

// 0x089C8B14 (a0 = result string, a2 = pointer to a name): v0 = a0; the result is empty when the lookup fails.

} // namespace
} // namespace new_batch_main_3573_p29
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3573_p29::name, gt::ReturnKind::Word)
NEWM(0x08AA0134u, func_08AA0134);
