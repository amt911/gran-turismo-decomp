// Main-session batch 3581: drafts for the formal-equivalence proof (tools.equiv); no game route reaches them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3581_f22 {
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
// A call whose v0, v1 and f0 are all kept, with optional float arguments ($f12, $f13).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
// A big-endian word of the loaded data (`lw` + `wsbw`).
u32 swapped_word(Runtime &rt, u32 a) { return __builtin_bswap32(word(rt, a)); }

// a0 = object, a1 = data header, a2 = entry index, a3 = a context passed to every callee, t0, t1 = further objects,
// t2 = mode byte. The two locals the callees fill are at sp + 0 and sp + 8.
void func_088921E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 header = ctx.gpr[5];
    const u32 entry_offset = ctx.gpr[6] << 5;
    const u32 context = ctx.gpr[7];
    const u32 table = ctx.gpr[8];
    const u32 owner = ctx.gpr[9];
    const u32 mode = ctx.gpr[10] & 0xFFu;
    GuestFrame frame(ctx, 0x90u);
    const u32 state = frame.at(0u);
    const u32 item = frame.at(8u);
    const u32 entry = swapped_word(rt, header + 0xDCu) + entry_offset;
    // The prologue's saves and spills: callees see them and the asm re-reads them after every call.
    const u32 saved_registers[8] = {ctx.gpr[16], ctx.gpr[17], ctx.gpr[18], ctx.gpr[19], ctx.gpr[20], ctx.gpr[21], ctx.gpr[22], ctx.gpr[23]};
    for (unsigned i = 0; i < 8u; ++i) put(rt, state + 0x60u + i * 4u, saved_registers[i]);
    put(rt, state + 0x80u, ctx.gpr[30]);
    put(rt, state + 0x84u, ctx.gpr[31]);
    put(rt, state + 0x44u, self);
    put(rt, state + 0x48u, header);
    put(rt, state + 0x4Cu, table);
    struct ReloadFromFrame {
        Runtime &rt_;
        AllegrexContext &ctx_;
        u32 base_;
        ~ReloadFromFrame() {
            for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = word(rt_, base_ + 0x60u + i * 4u);
            ctx_.gpr[30] = word(rt_, base_ + 0x80u);
            ctx_.gpr[31] = word(rt_, base_ + 0x84u);
        }
    } reload_from_frame{rt, ctx, state};

    call(rt, ctx, 0x088A79ACu, {state, 0u});
    const u32 found = call(rt, ctx, 0x088DCD28u, {word(rt, state + 0x4Cu), context});
    call(rt, ctx, 0x088A6DE4u, {state, swapped_word(rt, entry + 4u)});
    if (mode == 0u) {
        call(rt, ctx, 0x088A4068u, {found, state});
    } else {
        call(rt, ctx, 0x088A6C18u, {found + 8u, state});
        call(rt, ctx, 0x088A1A3Cu, {word(rt, word(rt, state + 0x44u) + 0x90u), context, state, 0u});
    }

    u32 points = swapped_word(rt, entry + 0x14u);
    put(rt, state + 0x40u, points);
    put(rt, state + 0x50u, entry + 0x10u);
    s32 index = 0;
    while (index < static_cast<s32>(swapped_word(rt, entry + 0x10u))) {
        const u32 object = call(rt, ctx, 0x088984C4u, {owner, context, static_cast<u32>(index)});
        call(rt, ctx, 0x08897B8Cu, {item});
        const u32 raw = word(rt, points);
        const GuestResult position = call_full(rt, ctx, 0x088A5EE0u, {state});
        call(rt, ctx, 0x08897F60u, {item, __builtin_bswap32(raw), position.v0, position.v1});
        if (mode == 0u) {
            call(rt, ctx, 0x088981E0u, {object, item});
        } else {
            call(rt, ctx, 0x08897470u, {object + 0x20u, item});
        }
        call(rt, ctx, 0x088978B4u, {item});
        ++index;
        points += 0x10u;
    }

    if (mode == 1u) {
        const u32 value = swapped_word(rt, entry + 8u);
        call(rt, ctx, 0x088A13F4u, {word(rt, word(rt, state + 0x44u) + 0x90u), context, value});
        call(rt, ctx, 0x088DD714u, {word(rt, state + 0x4Cu), context, context});
    }
    {
        const u32 value = swapped_word(rt, entry + 8u);
        call(rt, ctx, 0x088A2240u, {word(rt, word(rt, state + 0x44u) + 0x90u), context, value});
    }
    if (swapped_word(rt, word(rt, state + 0x48u) + 0xE4u) != 0u) {
        const u32 flag = swapped_word(rt, word(rt, state + 0x48u) + 0x68u);
        const u32 value = swapped_word(rt, entry + 0xCu);
        call(rt, ctx, 0x088DA7ACu, {word(rt, word(rt, state + 0x44u) + 0x8Cu), context, value, flag != 0u ? 1u : 0u});
    }

    u32 record = word(rt, state + 0x40u);
    s32 second = 0;
    while (second < static_cast<s32>(swapped_word(rt, word(rt, state + 0x50u)))) {
        const s32 current = second;
        ++second;
        const u32 object = call(rt, ctx, 0x088984C4u, {owner, context, static_cast<u32>(current)});
        const u32 table_of = word(rt, object);
        const u32 value = word(rt, record + 4u);
        const u32 method = word(rt, table_of + 0x70u);
        call_indirect(rt, ctx, method, {object, context, __builtin_bswap32(value)});
        record += 0x10u;
    }
    // a1 = s5 (the context) and a2 = s1 (the loop counter at its last test) are left set by the loop test.
    call_full(rt, ctx, 0x088A7548u, {state, context, static_cast<u32>(second)});
}

// a0 = object, a1 = index. Returns a value in f0, limited to the range [global 0x08CE30AC, data + 0x1360].

} // namespace
} // namespace new_batch_main_3581_f22
} // namespace gt::game

#define NEW3581(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3581_f22::name, gt::ReturnKind::kind)
NEW3581(0x088921E0u, func_088921E0, Word);
