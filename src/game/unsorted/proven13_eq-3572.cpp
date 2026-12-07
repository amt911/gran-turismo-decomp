// New batch main 3572 (draft only, verified by formal proof): structured C from `tools.disasm`; delay slots run before
// their call or branch, v0 / v1 / f0 are left as the asm leaves them, frame offsets are the original's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3572_p13 {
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
void func_089A5994(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);

    put(rt, self, 0x08CBAD20u);
    put(rt, self + 0x38u, 0x08CBAF78u);
    ctx.gpr[2] = 0x08CBAF78u;
    call_set(rt, ctx, 0x08BF7980u, {self + 0x16Cu, word(rt, self + 0x174u)});
    call_set(rt, ctx, 0x08BF738Cu, {self + 0x154u, word(rt, self + 0x15Cu)});
    call_set(rt, ctx, 0x08A5B9ECu, {self + 0x150u});
    const u32 owned = word(rt, self + 0x144u);
    if (owned != 0u) call_set(rt, ctx, 0x08A5B930u, {owned});
    call_set(rt, ctx, 0x08BF5ADCu, {self + 0x13Cu});
    release_string(rt, ctx, self + 0x130u, frame.at(2u));
    release_string(rt, ctx, self + 0x12Cu, frame.at(1u));
    release_string(rt, ctx, self + 0x128u, frame.at(0u));
    call_set(rt, ctx, 0x089A29E4u, {self});
}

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



// Looks a name up and, if it is registered, hands the found object to `self`; v0 = whether one was handed over.
void func_08AA03E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(8u);

    call_set(rt, ctx, 0x08B85EB8u, {text, key, frame.at(1u)});
    const u32 found = call_set(rt, ctx, 0x08A69530u, {text});
    release_string(rt, ctx, text, frame.at(0u));

    u32 handed = 0u;
    if (found != 0u) {
        const u32 module = frame.at(0x0Cu);
        const u32 result = frame.at(0x10u);
        call_set(rt, ctx, 0x08A9DD14u, {module});
        call_set(rt, ctx, 0x08A85C88u, {result});
        const u32 instance = word(rt, module);
        if (instance == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB277Cu});
        const u32 slot = call_set(rt, ctx, 0x08A9BD30u, {instance});
        const u32 loader = word(rt, slot);
        if (loader == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2784u});
        const u32 name = frame.at(4u);
        call_set(rt, ctx, 0x08A69B3Cu, {name, key});
        call_set(rt, ctx, 0x08A7BFD0u, {loader, result, name});
        call_set(rt, ctx, 0x08A69D68u, {name});
        const u32 object = word(rt, result);
        if (object != 0u) {
            call_set(rt, ctx, 0x08A855D8u, {object, self});
            handed = 1u;
        }
        call_set(rt, ctx, 0x08A5B9ECu, {result});
        call_set(rt, ctx, 0x08A5B9ECu, {module});
    }
    ctx.gpr[2] = handed;
}

// Replaces the child at self+0x24 with its successor, after registering a new entry and notifying the child.

// Projects `position` with the matrix of entry `index` into the 0..1 screen square at `out`; v0 = 0 when behind.

// Formats a message from the object's two strings and a counter, reloads the resource at self+0x150 and passes it on.
void func_089A4DB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xB0u);
    const u32 buffer = frame.at(0x10u);
    const u32 first_text = frame.at(0x0Cu);
    const u32 second_text = frame.at(8u);

    ctx.gpr[2] = 0x08D70000u;
    const u32 number = call_set(rt, ctx, 0x08B49634u, {word(rt, 0x08D69524u)});
    const u32 source = call_set(rt, ctx, 0x089BD608u, {self});
    call_set(rt, ctx, 0x089B3560u, {first_text, source});
    const u32 first = word(rt, first_text);
    call_set(rt, ctx, 0x08B88F44u, {second_text, self + 0x130u});
    const u32 second = word(rt, second_text);
    call_set(rt, ctx, 0x08B3767Cu, {buffer, 0x80u, 0x08CA4EE8u, first, number, second});
    release_string(rt, ctx, second_text, frame.at(1u));
    release_string(rt, ctx, first_text, frame.at(0u));

    const u32 loaded = frame.at(4u);
    const u32 member = self + 0x150u;
    call_set(rt, ctx, 0x089F0AA4u, {loaded});
    if (member != loaded) call_set(rt, ctx, 0x08A5BAD8u, {member, word(rt, loaded)});
    call_set(rt, ctx, 0x08A5B9ECu, {loaded});
    const u32 resource = word(rt, self + 0x150u);
    if (resource == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA4D10u});
    call_set(rt, ctx, 0x089F0AF4u, {resource, buffer});
}

} // namespace
} // namespace new_batch_main_3572_p13
} // namespace gt::game

#define NEW3572(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3572_p13::name, gt::ReturnKind::kind)
NEW3572(0x089A5994u, func_089A5994, Word);
NEW3572(0x08AA03E8u, func_08AA03E8, Word);
NEW3572(0x089A4DB8u, func_089A4DB8, Word);
