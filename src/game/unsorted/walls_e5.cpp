// Seven functions whose originals reach imports that block or have side effects (kernel locks, semaphores, thread waits), so
// the synthetic gate compares them by answering each import itself and checking the import calls of both runs. Hand-written
// from `tools.disasm`.
//
// 0x088D81C4 (a0 = loader object): the loading loop. Each pass runs 0x08B28C44 on +0x6CC and, while +0x14 is set and the byte
// +0x6F8 (quit) is clear, resolves the "crs/..." path, releases the previous shared resource, loads and builds the new one and
// hands it on. Ends when the quit byte is set.
// 0x088DD144 (a0 = race object, a1 = car index, a2 = word, a3 / t0 = flag bytes): sets up the state of one car's slot.
// 0x08862438 (a0 = object, a1 = slot, a2 = request): fills the 80-byte record of a slot (and mirrors it to a second one).
// 0x08862C90 (a0 = object): builds the sub-objects of a screen.
// 0x08874C04 (a0 = object, a1 = loader, a2 = path "name:ext%suffix"): splits the path and stores the file names.
// 0x088FCCCC (a0 = owner, a1 / a2 = words): creates a shared object, then runs a member function or queues it.
// 0x0897BC08 (a0 = object): pushes a `true` on the bit stack at +0x74 and pumps until it is popped.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call(rt, ctx, function, arguments);
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// One more reference on a non-null control block (ll/sc: v0 = 1 afterwards).
void retain(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    put(rt, control + 4u, word(rt, control + 4u) + 1u);
    ctx.gpr[2] = 1u;
}

// Drops one reference of a non-null control block: at the last one slot +8 runs, then the weak count +8 drops and at its
// last one slot +0xC runs. v0 = 1 (the `sc`) unless a slot ran last.
void release(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    const u32 count = word(rt, control + 4u);
    put(rt, control + 4u, count - 1u);
    ctx.gpr[2] = 1u;
    if (count != 1u) return;
    call_slot(rt, ctx, control, 0x08u, {control});
    const u32 weak = word(rt, control + 8u);
    put(rt, control + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak == 1u) call_slot(rt, ctx, control, 0x0Cu, {control});
}

constexpr u32 kNew = 0x08B62344u;
constexpr u32 kLink = 0x08B8E380u;       // shared pointer set-up (&control, object, object)
constexpr u32 kLock = 0x08B34888u;
constexpr u32 kUnlock = 0x08B34B24u;
constexpr u32 kMemcpy = 0x08B7C830u;
constexpr u32 kEmptyText = 0x08D75298u;

// ---- 0x088DD144 ----
// Byte offset of a car's 760-byte record.
u32 car_offset(u32 index) { return ((index << 7) - (index << 5) - index) << 3; }

void func_08862438(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    const u32 request = ctx.gpr[6];
    GuestFrame frame(ctx, 0xE0u);
    const u32 base = frame.at(0u);
    const u32 elements = frame.at(0x48u);
    const u32 info = frame.at(0x10u);
    call(rt, ctx, 0x088A79ACu, {base, 0u});
    call(rt, ctx, 0x08897B8Cu, {elements});
    call(rt, ctx, 0x08897B8Cu, {elements + 0x30u});
    call(rt, ctx, 0x08866510u, {word(rt, request + 8u), word(rt, request + 0xCu), info, base, elements});

    auto destroy = [&] {
        call(rt, ctx, 0x088978B4u, {elements + 0x30u});
        call(rt, ctx, 0x088978B4u, {elements});
        call(rt, ctx, 0x088A7548u, {base});
    };
    if (static_cast<s32>(slot) < 0) {
        destroy();
        return;
    }
    const u32 record = self + slot * 80u + 0x4120u;
    put_byte(rt, record + 0x17u, 1u);
    const u32 name = record + 6u;
    const u32 kind = word(rt, request);
    put_byte(rt, record + 0x19u, 0u);
    put_byte(rt, record + 0x18u, kind != 0u ? 1u : 0u);
    put_byte(rt, record + 0x1Au, 0u);
    put(rt, record + 0x44u, word(rt, request + 8u));
    const u32 number = word(rt, frame.at(0x10u));
    const u32 sign = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(byte_at(rt, frame.at(0x1Bu)))));
    put(rt, record + 0x48u, word(rt, request + 0xCu));
    const u32 value_a = word(rt, frame.at(0x20u));
    const u32 value_b = word(rt, frame.at(0x24u));
    const u32 value_c = word(rt, frame.at(0x28u));
    const u32 extra = word(rt, request + 0x14u);
    put_half(rt, record + 0x1Eu, number);
    put(rt, record + 0x24u, sign);
    put(rt, record + 0x38u, value_a);
    put(rt, record + 0x3Cu, value_b);
    put(rt, record + 0x40u, value_c);
    put(rt, record + 0x28u, extra);
    put_byte(rt, record + 0x1Bu, 0u);
    put_byte(rt, record + 0x1Cu, 0u);
    call(rt, ctx, kMemcpy, {name, frame.at(0x32u), 0x10u});
    call(rt, ctx, kMemcpy, {record, frame.at(0x2Cu), 4u});
    put_byte(rt, record + 0x16u, 0u);
    put_byte(rt, record + 4u, static_cast<u32>(-1));
    put_byte(rt, record + 5u, static_cast<u32>(-1));

    if (byte_at(rt, record + 0x18u) == 0u) {
        const s32 which = static_cast<std::int16_t>(half_at(rt, record + 0x1Eu));
        const u32 table = word(rt, self + 0x3F50u);
        const u32 units = (static_cast<u32>(which) << 6) - (static_cast<u32>(which) << 3);
        const u32 target = word(rt, table) + (units << 3) - units;  // 0x188-byte entries
        call(rt, ctx, 0x0885D508u, {target, slot});
        put_byte(rt, target + 0x15u, word(rt, frame.at(0x14u)) != 0u ? 1u : 0u);
    }
    call(rt, ctx, 0x088DAA40u, {word(rt, self + 0x5ACu), slot, word(rt, record + 0x40u)});
    const u32 entry = call(rt, ctx, 0x0885DDD8u,
                           {self, ctx.gpr[5], word(rt, record + 0x38u), word(rt, record + 0x3Cu)});
    put(rt, entry + 0xCu, word(rt, record + 0x40u));

    if (word(rt, frame.at(0x14u)) != 0u) {
        const u32 bank = word(rt, self + 0x3E78u);
        const u32 units = (bank << 6) - (bank << 3);
        const u32 target = units + (units << 7) + self + 0x608u;  // 7224-byte banks
        ctx.gpr[2] = bank;
        call(rt, ctx, 0x0888A9B8u, {target, slot, name, ctx.gpr[7], 0xFFFFFFFFu, 0xFFFFFFFFu, 0u});
        destroy();
        return;
    }
    if (byte_at(rt, request + 0x18u) != 0u) {
        call(rt, ctx, 0x08860C80u, {self, slot, 0u, 0xFFFFFFFFu});
        destroy();
        return;
    }
    const s32 partner = static_cast<s32>(word(rt, request + 0x10u));
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    s32 slots = 1;
    put(rt, frame.at(8u), slot);
    if (partner >= 0) {
        const u32 twin = self + static_cast<u32>(partner) * 80u + 0x4120u;
        const u32 twin_name = twin + 6u;
        std::uint8_t text[16];
        for (u32 k = 0u; k < 16u; ++k) text[k] = static_cast<std::uint8_t>(byte_at(rt, name + k));
        const u32 flag18 = byte_at(rt, record + 0x18u);
        const u32 half1e = half_at(rt, record + 0x1Eu);
        const u32 word24 = word(rt, record + 0x24u);
        const u32 word28 = word(rt, record + 0x28u);
        const u32 word44 = word(rt, record + 0x44u);
        const u32 word48 = word(rt, record + 0x48u);
        const u32 half20 = half_at(rt, record + 0x20u);
        put(rt, frame.at(0xCu), static_cast<u32>(partner));
        slots = 2;
        put_byte(rt, twin + 0x18u, flag18);
        put_half(rt, twin + 0x1Eu, half1e);
        put(rt, twin + 0x24u, word24);
        put(rt, twin + 0x28u, word28);
        put(rt, twin + 0x44u, word44);
        put(rt, twin + 0x48u, word48);
        put_half(rt, twin + 0x20u, half20);
        put_byte(rt, twin + 0x19u, 0u);
        put_byte(rt, twin + 0x1Au, 0u);
        put_byte(rt, twin + 0x1Bu, 0u);
        for (u32 k = 0u; k < 16u; ++k) put_byte(rt, twin_name + k, text[k]);
        const u32 last = byte_at(rt, name + 0x10u);
        std::uint8_t head[4];
        for (u32 k = 0u; k < 4u; ++k) head[k] = static_cast<std::uint8_t>(byte_at(rt, record + k));
        put_byte(rt, twin_name + 0x10u, last);
        for (u32 k = 0u; k < 4u; ++k) put_byte(rt, twin + k, head[k]);
    }
    if (call(rt, ctx, 0x088D4D9Cu, {word(rt, self + 0x5ACu) + 4u}) != 0u) {
        call(rt, ctx, 0x088DC784u, {word(rt, self + 0x5ACu), 1u});
    }
    for (s32 i = 0; i < slots; ++i) {
        const u32 value = word(rt, frame.at(8u + 4u * static_cast<u32>(i)));
        call(rt, ctx, 0x08860C80u, {self, value, base, i != 0 ? slot : 0xFFFFFFFFu});
    }
    destroy();
}

// ---- 0x088FCCCC ----

}  // namespace
}  // namespace walls_e5
}  // namespace gt::game

GT_DECOMP(0x08862438u, gt::game::walls_e5::func_08862438, gt::ReturnKind::Word);
