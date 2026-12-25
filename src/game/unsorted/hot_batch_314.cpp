// Hot batch 314: script-binding registrations and a few other functions no route reaches, written by hand from
// `tools.disasm` and verified by synthetic cases (member-table registrations, a string-vector refill, a destructor,
// a child-node rebind and a request setup under a lock).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_314 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x0897EBCC: script-binding setup on the object in a0 (helper object, release calls, then name/handler registrations).
void func_0897EBCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x14u), G[17]);
    const std::uint32_t self = G[4];
    G[18] = self;
    const auto invoke = [&](std::uint32_t target) { call_here(rt, ctx, target); };
    const auto bind_to = [&](std::uint32_t target, std::uint32_t name, std::uint32_t handler) {
        G[4] = self;
        G[5] = name;
        G[6] = handler;
        invoke(target);
    };
    const auto bind = [&](std::uint32_t name, std::uint32_t handler) { bind_to(0x08B87108u, name, handler); };
    const auto bind2 = [&](std::uint32_t name, std::uint32_t f6, std::uint32_t f7) {
        G[4] = self;
        G[5] = name;
        G[6] = f6;
        G[7] = f7;
        invoke(0x08B878E8u);
    };
    const auto bind_d51 = [&](std::uint32_t name, std::uint32_t f6) {
        G[4] = self;
        G[5] = name;
        G[6] = f6;
        G[7] = 0u;
        invoke(0x08B8D51Cu);
    };
    const auto bind_ee = [&](std::uint32_t name, std::uint32_t f7) {
        G[4] = self;
        G[5] = name;
        G[6] = 0u;
        G[7] = f7;
        invoke(0x08BEEBB4u);
    };
    // A word pair at src is stored in the frame slot: a2 points at the slot, a3 gets the first word.
    const auto pair_arg = [&](std::uint32_t target, std::uint32_t name, std::uint32_t slot, std::uint32_t src) {
        G[4] = self;
        G[5] = name;
        G[7] = word(rt, src);
        G[8] = word(rt, src + 4u);
        put(rt, frame.at(slot), G[7]);
        put(rt, frame.at(slot + 4u), G[8]);
        G[6] = frame.at(slot);
        invoke(target);
    };
    // Two word pairs go into two frame slots; a2 and a3 point at them.
    const auto pair_slots = [&](std::uint32_t target, std::uint32_t name, std::uint32_t slot_a, std::uint32_t src_a,
                                std::uint32_t slot_b, std::uint32_t src_b) {
        G[4] = self;
        G[5] = name;
        G[6] = frame.at(slot_a);
        G[7] = frame.at(slot_b);
        put(rt, frame.at(slot_a), word(rt, src_a));
        put(rt, frame.at(slot_a + 4u), word(rt, src_a + 4u));
        put(rt, frame.at(slot_b), word(rt, src_b));
        put(rt, frame.at(slot_b + 4u), word(rt, src_b + 4u));
        invoke(target);
    };

    // The helper object: its vtable +0x108 fills frame+4.
    G[5] = 0x08CA3400u;
    G[6] = frame.at(1u);
    G[16] = frame.at(4u);
    G[2] = word(rt, self);
    G[4] = G[16];
    G[17] = word(rt, G[2] + 0x108u);
    invoke(0x08B85EB8u);
    G[5] = G[16];
    G[4] = self;
    invoke(G[17]);

    G[2] = 0x08D74FD0u;
    G[3] = word(rt, frame.at(0x4u));
    G[5] = 0xFFFFFFFFu;
    G[16] = G[3] - 0xCu;
    G[4] = G[3] - 4u;
    if (G[16] != G[2]) {
        invoke(0x08B60804u);
        G[4] = G[16];
        G[5] = frame.at(0x0u);
        if (static_cast<std::int32_t>(G[2]) <= 0) invoke(0x08B8542Cu);
    }
    invoke(0x08965B18u);
    G[16] = G[2];
    G[4] = G[2];
    if (G[2] != 0u) invoke(0x08A5BA08u);
    G[2] = word(rt, self + 0x38u);
    G[4] = G[2];
    if (G[2] != 0u) invoke(0x08A5B930u);
    put(rt, self + 0x38u, G[16]);

    // Registrations, in the order of the original (name in CA/CB/CF rodata, handler in the image).
    bind_to(0x08B8850Cu, 0x08CF6F14u, 0x0898307Cu);
    bind(0x08CA3498u, 0x0897E9E0u);
    bind(0x08CA34A0u, 0x0897E994u);
    bind_ee(0x08CA34A8u, 0x0897F474u);
    bind2(0x08CA34ACu, 0x0897FDE0u, 0x0897F54Cu);
    bind2(0x08CA34B4u, 0x0897E2D0u, 0x0897E2D8u);
    bind2(0x08CA34BCu, 0x0897FEBCu, 0x0897FEBCu);
    bind2(0x08CA33C8u, 0x0897FFA4u, 0x0897FFA4u);
    bind(0x08CA34C8u, 0x0897E948u);
    bind(0x08CA34D4u, 0x0897E8DCu);
    bind2(0x08CA34E0u, 0x089800E8u, 0x089800E8u);
    bind2(0x08CA34F0u, 0x089801B4u, 0x089801B4u);
    bind2(0x08CA3500u, 0x08980280u, 0x08980280u);
    bind2(0x08CA350Cu, 0x0898037Cu, 0x0898037Cu);
    bind(0x08CA3518u, 0x08980470u);
    bind2(0x08CA3524u, 0x089804F8u, 0x089804F8u);
    bind2(0x08CA352Cu, 0x0898060Cu, 0x0898060Cu);
    bind2(0x08CA3534u, 0x0898071Cu, 0x0898071Cu);
    bind2(0x08CA353Cu, 0x08980870u, 0x08980870u);
    bind2(0x08CA354Cu, 0x0898097Cu, 0x0898097Cu);
    bind2(0x08CA3560u, 0x08980A84u, 0x08980A84u);
    bind2(0x08CA3574u, 0x08980B8Cu, 0x08980B8Cu);
    bind2(0x08CA3580u, 0x08980C94u, 0x08980C94u);
    bind2(0x08CA358Cu, 0x08980D9Cu, 0x08980D9Cu);
    bind2(0x08CA3598u, 0x08980E98u, 0x08980E98u);
    bind2(0x08CA35A0u, 0x08980F94u, 0x08980F94u);
    bind2(0x08CA35A8u, 0x08981120u, 0x08981120u);
    bind2(0x08CA35B0u, 0x08981230u, 0x08981230u);
    bind2(0x08CA35C4u, 0x08981334u, 0x08981334u);
    bind2(0x08CA35D8u, 0x08981438u, 0x08981438u);
    bind2(0x08CA35E8u, 0x0898152Cu, 0x0898152Cu);
    bind2(0x08CA35F8u, 0x08981620u, 0x08981620u);
    bind2(0x08CA3600u, 0x08981718u, 0x08981718u);
    bind2(0x08CA3608u, 0x08981810u, 0x08981810u);
    bind2(0x08CA3618u, 0x08981904u, 0x08981904u);
    bind2(0x08CA3628u, 0x08981A28u, 0x08981A28u);
    bind2(0x08CA3638u, 0x08981B28u, 0x08981B28u);
    bind2(0x08CA3648u, 0x08981C1Cu, 0x08981C1Cu);
    bind2(0x08CA3658u, 0x08981D40u, 0x08981D40u);
    bind2(0x08CA3668u, 0x08981E40u, 0x08981E40u);
    bind2(0x08CA3674u, 0x08981F34u, 0x08981F34u);
    bind2(0x08CA3684u, 0x0898203Cu, 0x0898203Cu);
    bind(0x08CA3690u, 0x0897E884u);
    G[18] = word(rt, frame.at(0x18u));
    G[16] = word(rt, frame.at(0x10u));
    G[17] = word(rt, frame.at(0x14u));
}

// 0x089E8CF4: script-binding setup on the object in a0 (helper object, release calls, then name/handler registrations
// and word pairs copied into frame slots, 0x089E/0x089F handlers).
void func_089E8CF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x120u);
    put(rt, frame.at(0x110u), G[31]);
    put(rt, frame.at(0x10Cu), G[19]);
    put(rt, frame.at(0x100u), G[16]);
    put(rt, frame.at(0x108u), G[18]);
    put(rt, frame.at(0x104u), G[17]);
    const std::uint32_t self = G[4];
    G[18] = self;
    G[19] = self;
    const auto invoke = [&](std::uint32_t target) { call_here(rt, ctx, target); };
    const auto bind_to = [&](std::uint32_t target, std::uint32_t name, std::uint32_t handler) {
        G[4] = self;
        G[5] = name;
        G[6] = handler;
        invoke(target);
    };
    const auto bind = [&](std::uint32_t name, std::uint32_t handler) { bind_to(0x08B87108u, name, handler); };
    const auto bind2 = [&](std::uint32_t name, std::uint32_t f6, std::uint32_t f7) {
        G[4] = self;
        G[5] = name;
        G[6] = f6;
        G[7] = f7;
        invoke(0x08B878E8u);
    };
    const auto bind_d51 = [&](std::uint32_t name, std::uint32_t f6) {
        G[4] = self;
        G[5] = name;
        G[6] = f6;
        G[7] = 0u;
        invoke(0x08B8D51Cu);
    };
    const auto bind_ee = [&](std::uint32_t name, std::uint32_t f7) {
        G[4] = self;
        G[5] = name;
        G[6] = 0u;
        G[7] = f7;
        invoke(0x08BEEBB4u);
    };
    // A word pair at src is stored in the frame slot: a2 points at the slot, a3 gets the first word.
    const auto pair_arg = [&](std::uint32_t target, std::uint32_t name, std::uint32_t slot, std::uint32_t src) {
        G[4] = self;
        G[5] = name;
        G[7] = word(rt, src);
        G[8] = word(rt, src + 4u);
        put(rt, frame.at(slot), G[7]);
        put(rt, frame.at(slot + 4u), G[8]);
        G[6] = frame.at(slot);
        invoke(target);
    };
    // Two word pairs go into two frame slots; a2 and a3 point at them.
    const auto pair_slots = [&](std::uint32_t target, std::uint32_t name, std::uint32_t slot_a, std::uint32_t src_a,
                                std::uint32_t slot_b, std::uint32_t src_b) {
        G[4] = self;
        G[5] = name;
        G[6] = frame.at(slot_a);
        G[7] = frame.at(slot_b);
        put(rt, frame.at(slot_a), word(rt, src_a));
        put(rt, frame.at(slot_a + 4u), word(rt, src_a + 4u));
        put(rt, frame.at(slot_b), word(rt, src_b));
        put(rt, frame.at(slot_b + 4u), word(rt, src_b + 4u));
        invoke(target);
    };

    // The helper object: its vtable +0x108 fills frame+4.
    G[5] = 0x08CA7A10u;
    G[6] = frame.at(1u);
    G[16] = frame.at(4u);
    G[2] = word(rt, self);
    G[4] = G[16];
    G[17] = word(rt, G[2] + 0x108u);
    invoke(0x08B85EB8u);
    G[5] = G[16];
    G[4] = self;
    invoke(G[17]);

    G[2] = 0x08D74FD0u;
    G[3] = word(rt, frame.at(0x4u));
    G[5] = 0xFFFFFFFFu;
    G[16] = G[3] - 0xCu;
    G[4] = G[3] - 4u;
    if (G[16] != G[2]) {
        invoke(0x08B60804u);
        G[4] = G[16];
        G[5] = frame.at(0x0u);
        if (static_cast<std::int32_t>(G[2]) <= 0) invoke(0x08B8542Cu);
    }
    invoke(0x0899A8ECu);
    G[16] = G[2];
    G[4] = G[2];
    if (G[2] != 0u) invoke(0x08A5BA08u);
    G[2] = word(rt, self + 0x38u);
    G[4] = G[2];
    if (G[2] != 0u) invoke(0x08A5B930u);
    put(rt, self + 0x38u, G[16]);

    // Registrations, in the order of the original (name in CA/CB/CF rodata, handler in the image).
    bind_to(0x08B8850Cu, 0x08CF6F14u, 0x089E9504u);
    pair_slots(0x08C09D7Cu, 0x08CA7A70u, 0xF8u, 0x08C8D7B8u, 0xF0u, 0x08C8D7B0u);
    pair_slots(0x08C09D7Cu, 0x08CA7A7Cu, 0xE8u, 0x08C8D7A8u, 0xE0u, 0x08C8D7A0u);
    pair_slots(0x08C09D7Cu, 0x08CA78ECu, 0xD8u, 0x08C8D798u, 0xD0u, 0x08C8D790u);
    pair_slots(0x08C09D7Cu, 0x08CA78F8u, 0xC8u, 0x08C8D788u, 0xC0u, 0x08C8D780u);
    pair_slots(0x08C09A84u, 0x08CA7904u, 0xB8u, 0x08C8D778u, 0xB0u, 0x08C8D770u);
    pair_slots(0x08C09A84u, 0x08CA7918u, 0xA8u, 0x08C8D768u, 0xA0u, 0x08C8D760u);
    pair_slots(0x08C09A84u, 0x08CA7924u, 0x98u, 0x08C8D758u, 0x90u, 0x08C8D750u);
    pair_slots(0x08C09C00u, 0x08CA7968u, 0x88u, 0x08C8D748u, 0x80u, 0x08C8D740u);
    pair_slots(0x08C09C00u, 0x08CA7978u, 0x78u, 0x08C8D738u, 0x70u, 0x08C8D730u);
    pair_slots(0x08C09C00u, 0x08CA7994u, 0x68u, 0x08C8D728u, 0x60u, 0x08C8D720u);
    pair_slots(0x08C09C00u, 0x08CA7980u, 0x58u, 0x08C8D718u, 0x50u, 0x08C8D710u);
    pair_slots(0x08C09A84u, 0x08CA7930u, 0x48u, 0x08C8D708u, 0x40u, 0x08C8D700u);
    pair_slots(0x08C09A84u, 0x08CA7940u, 0x38u, 0x08C8D6F8u, 0x30u, 0x08C8D6F0u);
    pair_slots(0x08C09A84u, 0x08CA7950u, 0x28u, 0x08C8D6E8u, 0x20u, 0x08C8D6E0u);
    pair_slots(0x08C09A84u, 0x08CA795Cu, 0x18u, 0x08C8D6D8u, 0x10u, 0x08C8D6D0u);
    bind2(0x08CA7A88u, 0x089EBB1Cu, 0x089EBB1Cu);
    bind2(0x08CA7A98u, 0x089EBC24u, 0x089EBC24u);
    bind2(0x08CA7AA8u, 0x089EBD2Cu, 0x089EBD2Cu);
    bind(0x08CA7AB8u, 0x089E9544u);
    bind(0x08CA7AC4u, 0x089E9620u);
    bind(0x08CA7AD0u, 0x089E96FCu);
    bind(0x08CA7AD8u, 0x089E97D8u);
    bind(0x08CA7AE4u, 0x089E6160u);
    bind(0x08CA7AF4u, 0x089E98B4u);
    bind(0x08CA7B04u, 0x089E8894u);
    bind(0x08CA7B14u, 0x089E9944u);
    bind(0x08CA7B24u, 0x089E7A00u);
    bind(0x08CA7B34u, 0x089E9AC8u);
    bind(0x08CA7B44u, 0x089E7630u);
    bind(0x08CA7B54u, 0x089E9B94u);
    bind(0x08CA7B68u, 0x089E7450u);
    bind(0x08CA7B7Cu, 0x089E9C60u);
    bind(0x08CA7B90u, 0x089E7270u);
    bind(0x08CA7BA4u, 0x089E9D2Cu);
    bind(0x08CA7BB4u, 0x089E709Cu);
    bind(0x08CA7BC4u, 0x089E9DF8u);
    bind(0x08CA7BD4u, 0x089E6D90u);
    bind(0x08CA7BE4u, 0x089E9EC4u);
    bind(0x08CA7BF8u, 0x089E6BB0u);
    bind(0x08CA7C0Cu, 0x089E6460u);
    bind(0x08CA7C1Cu, 0x089E6FA0u);
    pair_arg(0x08C0A010u, 0x08CA7C2Cu, 0x8u, 0x08C8D6C8u);
    bind2(0x08CA7C38u, 0x089EBB1Cu, 0x089EBB1Cu);
    bind2(0x08CA7C48u, 0x089EBC24u, 0x089EBC24u);
    bind2(0x08CA7C5Cu, 0x089EBD2Cu, 0x089EBD2Cu);
    G[19] = word(rt, frame.at(0x10Cu));
    G[16] = word(rt, frame.at(0x100u));
    G[18] = word(rt, frame.at(0x108u));
    G[17] = word(rt, frame.at(0x104u));
}

void func_089B25B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x100u); put(rt, frame.at(0xFCu), G[31]); put(rt, frame.at(0xF8u), G[18]); put(rt, frame.at(0xF0u), G[16]); put(rt, frame.at(0xF4u), G[17]); G[5] = 0x08CA50C4u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[2] = 0x08D74FD0u; G[3] = word(rt, frame.at(0x4u)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CA5200u; G[6] = 0x089B2324u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA520Cu; G[6] = 0x089B2014u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5218u; G[6] = 0x089B1D10u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5224u; G[6] = 0x089AFE00u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5230u; G[6] = 0x089B1820u; call_here(rt, ctx, 0x08B87108u); G[3] = 0x08C90000u; G[2] = 0x08C8C8D8u; G[8] = word(rt, G[2] + 0x4u); G[7] = word(rt, 0x08C8C8D8u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0xE0u); G[5] = 0x08CA523Cu; put(rt, frame.at(0xE0u), G[7]); put(rt, frame.at(0xE4u), G[8]); call_here(rt, ctx, 0x08BFB644u); G[3] = 0x08C90000u; G[2] = 0x08C8C8D0u; G[8] = word(rt, G[2] + 0x4u); G[7] = word(rt, 0x08C8C8D0u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0xD8u); G[5] = 0x08CA524Cu; put(rt, frame.at(0xD8u), G[7]); put(rt, frame.at(0xDCu), G[8]); call_here(rt, ctx, 0x08BFB644u); G[3] = 0x08C90000u; G[2] = 0x08C8C8C8u; G[8] = word(rt, G[2] + 0x4u); G[7] = word(rt, 0x08C8C8C8u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0xD0u); G[5] = 0x08CA525Cu; put(rt, frame.at(0xD0u), G[7]); put(rt, frame.at(0xD4u), G[8]); call_here(rt, ctx, 0x08BFD13Cu); G[3] = 0x08C90000u; G[2] = 0x08C8C8C0u; G[8] = word(rt, G[2] + 0x4u); G[7] = word(rt, 0x08C8C8C0u); G[5] = 0x08CA0000u; G[6] = frame.at(0xC8u); G[4] = G[18]; G[5] = 0x08CA526Cu; put(rt, frame.at(0xC8u), G[7]); put(rt, frame.at(0xCCu), G[8]); call_here(rt, ctx, 0x08BFD13Cu); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA527Cu; G[6] = 0x089AB5D8u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5284u; G[6] = 0x089AEF20u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA528Cu; G[6] = 0x089AECECu; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5298u; G[6] = 0x089AEBE4u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = 0x089A890Cu; G[5] = 0x08CA52A8u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = 0x089A890Cu; G[5] = 0x08CA52B0u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA52B8u; G[6] = 0x089AB54Cu; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA52C4u; G[6] = 0x089AB4F4u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA52D8u; G[6] = 0x089AB49Cu; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA52ECu; G[6] = 0x089AB444u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA52FCu; G[6] = 0x089AB3ECu; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA530Cu; G[6] = 0x089AF064u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5318u; G[6] = 0x089AF1CCu; call_here(rt, ctx, 0x08B87108u); G[3] = 0x08C90000u; G[2] = 0x08C8C8B8u; G[8] = word(rt, G[2] + 0x4u); G[7] = word(rt, 0x08C8C8B8u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0xC0u); G[5] = 0x08CA5324u; put(rt, frame.at(0xC0u), G[7]); put(rt, frame.at(0xC4u), G[8]); call_here(rt, ctx, 0x08BFCC68u); G[3] = 0x08C90000u; G[2] = 0x08C8C8B0u; G[8] = word(rt, G[2] + 0x4u); G[7] = word(rt, 0x08C8C8B0u); G[5] = 0x08CA0000u; G[6] = frame.at(0xB8u); G[4] = G[18]; G[5] = 0x08CA5334u; put(rt, frame.at(0xBCu), G[8]); put(rt, frame.at(0xB8u), G[7]); call_here(rt, ctx, 0x08BFCC68u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5344u; G[6] = 0x089AEB0Cu; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = 0x089AD804u; G[5] = 0x08CA5350u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[7] = 0u; G[4] = G[18]; G[6] = 0x089AD804u; G[5] = 0x08CA5364u; call_here(rt, ctx, 0x08B8D51Cu); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA536Cu; G[6] = 0x089AE690u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5378u; G[6] = 0x089AE57Cu; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5388u; G[6] = 0x089AD88Cu; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5398u; G[6] = 0x089AB3B0u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA53A8u; G[6] = 0x089AD9FCu; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA53BCu; G[6] = 0x089ADA98u; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA53D0u; G[6] = 0x089ABA7Cu; call_here(rt, ctx, 0x08B87108u); G[4] = 0x08C90000u; G[5] = 0x08C90000u; G[2] = 0x08C8C8A8u; G[3] = 0x08C8C8A0u; G[8] = word(rt, G[2] + 0x4u); G[9] = word(rt, G[3] + 0x4u); G[2] = word(rt, 0x08C8C8A8u); G[3] = word(rt, 0x08C8C8A0u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0xB0u); G[7] = frame.at(0xA8u); G[5] = 0x08CA53E8u; put(rt, frame.at(0xB0u), G[2]); put(rt, frame.at(0xB4u), G[8]); put(rt, frame.at(0xA8u), G[3]); put(rt, frame.at(0xACu), G[9]); call_here(rt, ctx, 0x08BFB06Cu); G[4] = 0x08C90000u; G[5] = 0x08C90000u; G[2] = 0x08C8C898u; G[3] = 0x08C8C890u; G[8] = word(rt, G[2] + 0x4u); G[9] = word(rt, G[3] + 0x4u); G[2] = word(rt, 0x08C8C898u); G[3] = word(rt, 0x08C8C890u); G[5] = 0x08CA0000u; G[6] = frame.at(0xA0u); G[7] = frame.at(0x98u); G[4] = G[18]; G[5] = 0x08CA53F0u; put(rt, frame.at(0xA0u), G[2]); put(rt, frame.at(0xA4u), G[8]); put(rt, frame.at(0x98u), G[3]); put(rt, frame.at(0x9Cu), G[9]); call_here(rt, ctx, 0x08BFB4E0u); G[6] = 0x089B0000u; G[6] = 0x089ADB38u; G[5] = 0x08CA0000u; G[4] = G[18]; G[7] = G[6]; G[5] = 0x08CA53FCu; call_here(rt, ctx, 0x08B878E8u); G[4] = 0x08C90000u; G[5] = 0x08C90000u; G[2] = 0x08C8C888u; G[3] = 0x08C8C880u; G[8] = word(rt, G[2] + 0x4u); G[9] = word(rt, G[3] + 0x4u); G[2] = word(rt, 0x08C8C888u); G[3] = word(rt, 0x08C8C880u); G[5] = 0x08CA0000u; G[6] = frame.at(0x90u); G[7] = frame.at(0x88u); G[4] = G[18]; G[5] = 0x08CA5404u; put(rt, frame.at(0x90u), G[2]); put(rt, frame.at(0x94u), G[8]); put(rt, frame.at(0x88u), G[3]); put(rt, frame.at(0x8Cu), G[9]); call_here(rt, ctx, 0x08BFB06Cu); G[6] = 0x089B0000u; G[6] = 0x089ADC30u; G[5] = 0x08CA0000u; G[4] = G[18]; G[7] = G[6]; G[5] = 0x08CA540Cu; call_here(rt, ctx, 0x08B878E8u); G[6] = 0x089B0000u; G[6] = 0x089A8918u; G[5] = 0x08CA0000u; G[4] = G[18]; G[7] = G[6]; G[5] = 0x08CA541Cu; call_here(rt, ctx, 0x08B878E8u); G[6] = 0x089B0000u; G[6] = 0x089ADD40u; G[5] = 0x08CA0000u; G[4] = G[18]; G[7] = G[6]; G[5] = 0x08CA5428u; call_here(rt, ctx, 0x08B878E8u); G[4] = 0x08C90000u; G[5] = 0x08C90000u; G[2] = 0x08C8C878u; G[3] = 0x08C8C870u; G[8] = word(rt, G[2] + 0x4u); G[9] = word(rt, G[3] + 0x4u); G[2] = word(rt, 0x08C8C878u); G[3] = word(rt, 0x08C8C870u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0x80u); G[7] = frame.at(0x78u); G[5] = 0x08CA5440u; put(rt, frame.at(0x80u), G[2]); put(rt, frame.at(0x84u), G[8]); put(rt, frame.at(0x78u), G[3]); put(rt, frame.at(0x7Cu), G[9]); call_here(rt, ctx, 0x08BFB364u); G[4] = 0x08C90000u; G[5] = 0x08C90000u; G[2] = 0x08C8C868u; G[3] = 0x08C8C860u; G[8] = word(rt, G[2] + 0x4u); G[9] = word(rt, G[3] + 0x4u); G[2] = word(rt, 0x08C8C868u); G[3] = word(rt, 0x08C8C860u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0x70u); G[7] = frame.at(0x68u); G[5] = 0x08CA5448u; put(rt, frame.at(0x70u), G[2]); put(rt, frame.at(0x74u), G[8]); put(rt, frame.at(0x68u), G[3]); put(rt, frame.at(0x6Cu), G[9]); call_here(rt, ctx, 0x08BFB1E8u); G[4] = 0x08C90000u; G[5] = 0x08C90000u; G[2] = 0x08C8C858u; G[3] = 0x08C8C850u; G[9] = word(rt, G[3] + 0x4u); G[8] = word(rt, G[2] + 0x4u); G[3] = word(rt, 0x08C8C850u); G[2] = word(rt, 0x08C8C858u); G[5] = 0x08CA0000u; G[6] = frame.at(0x60u); G[7] = frame.at(0x58u); G[4] = G[18]; G[5] = 0x08CA5450u; put(rt, frame.at(0x5Cu), G[9]); put(rt, frame.at(0x60u), G[2]); put(rt, frame.at(0x64u), G[8]); put(rt, frame.at(0x58u), G[3]); call_here(rt, ctx, 0x08BFB06Cu); G[6] = 0x089B0000u; G[6] = 0x089ADE38u; G[5] = 0x08CA0000u; G[4] = G[18]; G[7] = G[6]; G[5] = 0x08CA5460u; call_here(rt, ctx, 0x08B878E8u); G[6] = 0x089B0000u; G[6] = 0x089B04FCu; G[5] = 0x08CA0000u; G[4] = G[18]; G[7] = G[6]; G[5] = 0x08CA5474u; call_here(rt, ctx, 0x08B878E8u); G[5] = 0x08CA0000u; G[7] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5480u; G[7] = 0x089AB9FCu; G[6] = 0u; call_here(rt, ctx, 0x08BEEBB4u); G[5] = 0x08CA0000u; G[7] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5490u; G[7] = 0x089AFF8Cu; G[6] = 0u; call_here(rt, ctx, 0x08BEEBB4u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[7] = 0u; G[5] = 0x08CA54A0u; G[6] = 0x089ADF28u; call_here(rt, ctx, 0x08B8D51Cu); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA54ACu; G[6] = 0x089ADF70u; call_here(rt, ctx, 0x08B87108u); G[3] = 0x08C90000u; G[2] = 0x08C8C848u; G[8] = word(rt, G[2] + 0x4u); G[7] = word(rt, 0x08C8C848u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0x50u); G[5] = 0x08CA54C0u; put(rt, frame.at(0x50u), G[7]); put(rt, frame.at(0x54u), G[8]); call_here(rt, ctx, 0x08BFCFA0u); G[4] = 0x08C90000u; G[5] = 0x08C90000u; G[2] = 0x08C8C840u; G[3] = 0x08C8C838u; G[8] = word(rt, G[2] + 0x4u); G[9] = word(rt, G[3] + 0x4u); G[2] = word(rt, 0x08C8C840u); G[3] = word(rt, 0x08C8C838u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0x48u); G[7] = frame.at(0x40u); G[5] = 0x08CA54D4u; put(rt, frame.at(0x48u), G[2]); put(rt, frame.at(0x4Cu), G[8]); put(rt, frame.at(0x40u), G[3]); put(rt, frame.at(0x44u), G[9]); call_here(rt, ctx, 0x08BFB06Cu); G[4] = 0x08C90000u; G[5] = 0x08C90000u; G[2] = 0x08C8C830u; G[3] = 0x08C8C828u; G[9] = word(rt, G[3] + 0x4u); G[8] = word(rt, G[2] + 0x4u); G[3] = word(rt, 0x08C8C828u); G[2] = word(rt, 0x08C8C830u); G[5] = 0x08CA0000u; G[7] = frame.at(0x30u); G[4] = G[18]; G[6] = frame.at(0x38u); G[5] = 0x08CA54E4u; put(rt, frame.at(0x34u), G[9]); put(rt, frame.at(0x38u), G[2]); put(rt, frame.at(0x3Cu), G[8]); put(rt, frame.at(0x30u), G[3]); call_here(rt, ctx, 0x08BFB06Cu); G[3] = 0x08C90000u; G[2] = 0x08C8C820u; G[8] = word(rt, G[2] + 0x4u); G[7] = word(rt, 0x08C8C820u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0x28u); G[5] = 0x08CA54F4u; put(rt, frame.at(0x28u), G[7]); put(rt, frame.at(0x2Cu), G[8]); call_here(rt, ctx, 0x08BFCE04u); G[3] = 0x08C90000u; G[2] = 0x08C8C818u; G[8] = word(rt, G[2] + 0x4u); G[7] = word(rt, 0x08C8C818u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0x20u); G[5] = 0x08CA5504u; put(rt, frame.at(0x20u), G[7]); put(rt, frame.at(0x24u), G[8]); call_here(rt, ctx, 0x08BFCC68u); G[3] = 0x08C90000u; G[2] = 0x08C8C810u; G[8] = word(rt, G[2] + 0x4u); G[7] = word(rt, 0x08C8C810u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0x18u); G[5] = 0x08CA551Cu; put(rt, frame.at(0x18u), G[7]); put(rt, frame.at(0x1Cu), G[8]); call_here(rt, ctx, 0x08BFCC68u); G[3] = 0x08C90000u; G[2] = 0x08C8C808u; G[8] = word(rt, G[2] + 0x4u); G[7] = word(rt, 0x08C8C808u); G[5] = 0x08CA0000u; G[4] = G[18]; G[6] = frame.at(0x10u); G[5] = 0x08CA5534u; put(rt, frame.at(0x10u), G[7]); put(rt, frame.at(0x14u), G[8]); call_here(rt, ctx, 0x08BFCC68u); G[3] = 0x08C90000u; G[2] = 0x08C8C800u; G[8] = word(rt, G[2] + 0x4u); G[7] = word(rt, 0x08C8C800u); G[5] = 0x08CA0000u; G[6] = frame.at(0x8u); G[4] = G[18]; G[5] = 0x08CA554Cu; put(rt, frame.at(0x8u), G[7]); put(rt, frame.at(0xCu), G[8]); call_here(rt, ctx, 0x08BFCC68u); G[5] = 0x08CA0000u; G[6] = 0x089B0000u; G[4] = G[18]; G[5] = 0x08CA5564u; G[6] = 0x089AC020u; call_here(rt, ctx, 0x08B87108u);  G[18] = word(rt, frame.at(0xF8u)); G[16] = word(rt, frame.at(0xF0u)); G[17] = word(rt, frame.at(0xF4u)); }  } }
void func_089CB2B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[2] = 0x08CC9FD8u; G[20] = G[4] + 0x12Cu; G[19] = G[4] + 0x138u; G[18] = G[4] + 0x144u; G[17] = G[4]; G[16] = G[4] + 0x150u; put(rt, G[4], G[2]); G[2] = 0x08CCA230u; put(rt, G[4] + 0x38u, G[2]); G[4] = word(rt, G[17] + 0x150u); G[5] = word(rt, G[16] + 4u); G[6] = frame.at(0x3u); call_here(rt, ctx, 0x08C01F00u); G[2] = word(rt, G[17] + 0x150u); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = word(rt, G[17] + 0x144u); G[5] = word(rt, G[18] + 4u); G[6] = frame.at(0x2u); call_here(rt, ctx, 0x08C01F00u); G[2] = word(rt, G[17] + 0x144u); G[5] = word(rt, G[18] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = word(rt, G[17] + 0x138u); G[5] = word(rt, G[19] + 4u); G[6] = frame.at(0x1u); call_here(rt, ctx, 0x08BEEA84u); G[2] = word(rt, G[17] + 0x138u); G[5] = word(rt, G[19] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = word(rt, G[17] + 0x12Cu); G[5] = word(rt, G[20] + 4u); G[6] = frame.at(0x0u); call_here(rt, ctx, 0x08BEEA84u); G[2] = word(rt, G[17] + 0x12Cu); G[5] = word(rt, G[20] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[17]; call_here(rt, ctx, 0x08A0DD40u); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_088EC42C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x90u); put(rt, frame.at(0x78u), G[18]); put(rt, frame.at(0x74u), G[17]); put(rt, frame.at(0x84u), G[31]); put(rt, frame.at(0x80u), G[20]); put(rt, frame.at(0x7Cu), G[19]); put(rt, frame.at(0x70u), G[16]); G[18] = frame.at(0x28u); G[6] = 0x40u; G[5] = 0u; G[17] = G[4]; G[4] = G[18]; G[20] = G[17] + 0xECu; call_here(rt, ctx, 0x08B36018u); G[5] = 0u; G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x18u); G[4] = G[17]; call_here(rt, ctx, G[2]); put(rt, frame.at(0x48u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x4Cu), G[3]); store8(frame.at(0x32u), G[2]); call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08B09974u); G[5] = G[2]; G[6] = 0x11u; G[4] = frame.at(0x33u); call_here(rt, ctx, 0x08B7C830u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B09F98u); G[5] = frame.at(0u); G[4] = G[16]; call_here(rt, ctx, 0x08B09528u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B09530u); G[4] = word(rt, G[17] + 0x538u); put(rt, frame.at(0x60u), G[2]); G[8] = G[18]; G[3] = word(rt, G[4]); G[5] = sext(load16(G[17] + 0x584u), 16); G[6] = 0x08CA0AC0u; G[2] = word(rt, G[3] + 0x68u); G[7] = 0u; G[9] = 0u; call_here(rt, ctx, G[2]); G[4] = word(rt, G[17] + 0x538u); G[19] = G[2]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x90u); call_here(rt, ctx, G[2]); G[4] = word(rt, G[17] + 0x538u); G[16] = G[2]; G[5] = G[19]; G[3] = word(rt, G[4]); G[16] <<= 2; G[2] = word(rt, G[3] + 0x70u); G[16] += G[17]; call_here(rt, ctx, G[2]); G[18] = G[2]; G[4] = G[20]; call_here(rt, ctx, 0x08B344E0u); put(rt, G[16] + 0x5A8u, G[18]); G[4] = G[20]; put(rt, G[16] + 0x598u, G[19]); call_here(rt, ctx, 0x08B3457Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B09290u); G[18] = word(rt, frame.at(0x78u)); G[17] = word(rt, frame.at(0x74u)); G[20] = word(rt, frame.at(0x80u)); G[19] = word(rt, frame.at(0x7Cu)); G[16] = word(rt, frame.at(0x70u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_314
} // namespace gt::game

#define HOT314(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_314::name, gt::ReturnKind::kind)
// HOT314(0x089B25B4u, func_089B25B4, Word);  // no comparable synthetic case yet
HOT314(0x0897EBCCu, func_0897EBCC, Word);
HOT314(0x089E8CF4u, func_089E8CF4, Word);
// HOT314(0x089CB2B4u, func_089CB2B4, Word);  // no comparable synthetic case yet
// HOT314(0x088EC42Cu, func_088EC42C, Word);  // no comparable synthetic case yet
