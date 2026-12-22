// 0x08BCD6A8: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
// Sibling of 0x08BCD250 (the same composite's destructor without the owner pair at +0x528 and the two extra vtable stores).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BCD6A8 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction
// sees, and a callee that sets no v0 hands the previous one on to the code after it.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                             std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                               std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                              std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// The same with float registers too (f12-f15), for the callees that take floats.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                             std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// The virtual call the way the compiler issues it: v1 = the object's vtable (object[0]), v0 = the slot's function, then jalr v0.
inline GuestResult call_virtual_full(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object,
                                     std::uint32_t offset, std::initializer_list<std::uint32_t> arguments) {
    const std::uint32_t table = word(rt, object);
    const std::uint32_t function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments, {});
}
inline std::uint32_t call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object,
                                  std::uint32_t offset, std::initializer_list<std::uint32_t> arguments) {
    return call_virtual_full(rt, ctx, object, offset, arguments).v0;
}

inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    rt.memory().store8(address, static_cast<std::uint8_t>(value));
}
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}
// `lb` / `lbu` / `lhu` and the `sra` / `sltu` the original uses: signed where the asm is signed.
inline std::int32_t signed_byte(psprecomp::Runtime &rt, std::uint32_t address) {
    return static_cast<std::int8_t>(rt.memory().load8(address));
}
inline std::uint32_t shift_right_arithmetic(std::uint32_t difference, unsigned bits) {
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(difference) >> bits);
}
inline float f32(std::uint32_t bits) { return std::bit_cast<float>(bits); }
inline std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }

// The reference-count steps of the shared-object holder: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful `sc`, then
// `addiu v0, zero, 1` in the delay slot); true when the old value was 1 (the count reached zero).
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old == 1u;
}
// The release the original repeats: the strong counter at +4 down; when it was 1 the vtable word at +8 runs with the object, then
// the weak counter at +8 down; when that was 1 the vtable word at +0xC runs. A null object does nothing.
inline void release_counted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    (void)call_virtual(rt, ctx, object, 8u, {object});
    if (!count_down(rt, ctx, object + 8u)) return;
    (void)call_virtual(rt, ctx, object, 0xCu, {object});
}

// 0x08BCD6A8 (a0 = self): the destructor of a composite object. The object's vtable word goes in at +0, its owner at +4 is asked
// through 0x08B34888, its case byte at +0x30 set around 0x08B34B2C while a word at +0x2C is not zero, 0x08B34B24 runs, the member
// at +0x540 goes through 0x08BBC0A0, the counted object at +0x53C and the pair at +0x528 / +0x52C are released (the pair through
// its own virtual word 0), five more vtable words go in at +0x74 / +0x70 (+0x74 twice) / +0x6C / +0x3C and the counted objects at
// +0x38 / +0x2C / +0x1C / +0x14 / +0xC are released (self+4 is the owner word, reloaded for the next 0x08B34888, not a
// counted object). 0x08B34888(owner) runs again, and the closing step depends on the owner's
// word at +0x2C: nonzero counts it down and, when it reaches zero, hands the block at +0x34 / +0x38 out and releases it after
// 0x08B34B24 (a nonzero +0x30 byte runs 0x08B34C1C first); a nonzero block word at +0x38 is then called through its virtual word 0
// with the released block as a1. When that block is null the object is tail-called into 0x08B64654(owner); otherwise its vtable word
// 0 is the tail target with (block, released). A zero +0x2C releases the owner's block the same way, runs 0x08B28BE0(owner) and
// tail-calls 0x08B64654(owner).
void func_08BCD6A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];            // s1
    std::uint32_t owner = word(rt, self + 4u);  // s0
    GuestFrame frame(ctx, 0x10u);
    // The prologue's saves (s1, ra, s2, s0); the epilogue reloads them from the frame on every exit.
    put(rt, frame.at(4u), ctx.gpr[17]);
    put(rt, frame.at(0xCu), ctx.gpr[31]);
    put(rt, frame.at(8u), ctx.gpr[18]);
    put(rt, frame.at(0u), ctx.gpr[16]);
    struct Epilogue {
        psprecomp::Runtime &rt;
        psprecomp::AllegrexContext &ctx;
        GuestFrame &frame;
        ~Epilogue() {
            ctx.gpr[31] = word(rt, frame.at(0xCu));
            ctx.gpr[18] = word(rt, frame.at(8u));
            ctx.gpr[17] = word(rt, frame.at(4u));
            ctx.gpr[16] = word(rt, frame.at(0u));
        }
    } epilogue{rt, ctx, frame};
    put(rt, self, 0x08CC4310u);
    (void)call_set(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) != 0u && byte_u(rt, owner + 0x30u) == 0u) {
        put8(rt, owner + 0x30u, 1u);
        (void)call_set(rt, ctx, 0x08B34B2Cu, {owner});
        put8(rt, owner + 0x30u, 0u);
    }
    (void)call_set(rt, ctx, 0x08B34B24u, {owner});
    (void)call_set(rt, ctx, 0x08BBC0A0u, {self + 0x540u});
    release_counted(rt, ctx, word(rt, self + 0x53Cu));
    const std::uint32_t pair = word(rt, self + 0x528u + 4u);
    if (pair != 0u) {
        (void)call_virtual(rt, ctx, pair, 0u, {pair, word(rt, self + 0x528u)});
        put(rt, self + 0x528u + 4u, 0u);
        put(rt, self + 0x528u, 0u);
    }
    put(rt, self + 0x74u, 0x08CC5454u);
    put(rt, self + 0x70u, 0x08CC5438u);
    put(rt, self + 0x74u, 0x08CC4320u);
    put(rt, self + 0x70u, 0x08CD7118u);
    put(rt, self + 0x6Cu, 0x08CC4338u);
    put(rt, self + 0x3Cu, 0x08CC4358u);
    release_counted(rt, ctx, word(rt, self + 0x38u));
    release_counted(rt, ctx, word(rt, self + 0x2Cu));
    release_counted(rt, ctx, word(rt, self + 0x1Cu));
    release_counted(rt, ctx, word(rt, self + 0x14u));
    release_counted(rt, ctx, word(rt, self + 0xCu));
    owner = word(rt, self + 4u);  // lw s0, 4(s1): reloaded, the releases may have changed it
    (void)call_set(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) != 0u) {
        std::uint32_t released = 0u;  // s1
        std::uint32_t block = 0u;     // s2
        put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
        if (word(rt, owner + 0x2Cu) == 0u) {
            const std::uint32_t held = word(rt, owner + 0x34u);
            if (held != 0u) {
                block = word(rt, owner + 0x38u);
                released = held;
                put(rt, owner + 0x34u, 0u);
                put(rt, owner + 0x38u, 0u);
            }
            if (byte_u(rt, owner + 0x30u) != 0u) (void)call_set(rt, ctx, 0x08B34C1Cu, {owner});
        }
        (void)call_set(rt, ctx, 0x08B34B24u, {owner});
        if (released != 0u) (void)call_virtual(rt, ctx, released, 8u, {released});
        if (block != 0u) {
            const std::uint32_t table = word(rt, block);
            ctx.gpr[2] = table;  // v0 at the jump: a callee that returns nothing hands it back
            tail_call(ctx, word(rt, table), {block, released});
            return;
        }
        return;  // the original returns here with the last call's v0
    }
    (void)call_set(rt, ctx, 0x08B34B24u, {owner});
    const std::uint32_t held = word(rt, owner + 0x38u);
    if (held != 0u) {
        (void)call_virtual(rt, ctx, held, 0u, {held, word(rt, owner + 0x34u)});
        put(rt, owner + 0x38u, 0u);
        put(rt, owner + 0x34u, 0u);
    }
    (void)call_set(rt, ctx, 0x08B28BE0u, {owner});
    tail_call(ctx, 0x08B64654u, {owner});
}
// func_08BCD6A8 with other constants:
void func_08BC26B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];            // s1
    std::uint32_t owner = word(rt, self + 4u);  // s0
    GuestFrame frame(ctx, 0x10u);
    // The prologue's saves (s1, ra, s2, s0); the epilogue reloads them from the frame on every exit.
    put(rt, frame.at(4u), ctx.gpr[17]);
    put(rt, frame.at(0xCu), ctx.gpr[31]);
    put(rt, frame.at(8u), ctx.gpr[18]);
    put(rt, frame.at(0u), ctx.gpr[16]);
    struct Epilogue {
        psprecomp::Runtime &rt;
        psprecomp::AllegrexContext &ctx;
        GuestFrame &frame;
        ~Epilogue() {
            ctx.gpr[31] = word(rt, frame.at(0xCu));
            ctx.gpr[18] = word(rt, frame.at(8u));
            ctx.gpr[17] = word(rt, frame.at(4u));
            ctx.gpr[16] = word(rt, frame.at(0u));
        }
    } epilogue{rt, ctx, frame};
    put(rt, self, 0x08CC4310u);
    (void)call_set(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) != 0u && byte_u(rt, owner + 0x30u) == 0u) {
        put8(rt, owner + 0x30u, 1u);
        (void)call_set(rt, ctx, 0x08B34B2Cu, {owner});
        put8(rt, owner + 0x30u, 0u);
    }
    (void)call_set(rt, ctx, 0x08B34B24u, {owner});
    (void)call_set(rt, ctx, 0x08BBC0A0u, {self + 0x540u});
    release_counted(rt, ctx, word(rt, self + 0x53Cu));
    const std::uint32_t pair = word(rt, self + 0x528u + 4u);
    if (pair != 0u) {
        (void)call_virtual(rt, ctx, pair, 0u, {pair, word(rt, self + 0x528u)});
        put(rt, self + 0x528u + 4u, 0u);
        put(rt, self + 0x528u, 0u);
    }
    put(rt, self + 0x74u, 0x08CC5454u);
    put(rt, self + 0x70u, 0x08CC5438u);
    put(rt, self + 0x74u, 0x08CC4320u);
    put(rt, self + 0x70u, 0x08CD7118u);
    put(rt, self + 0x6Cu, 0x08CC4338u);
    put(rt, self + 0x3Cu, 0x08CC4358u);
    release_counted(rt, ctx, word(rt, self + 0x38u));
    release_counted(rt, ctx, word(rt, self + 0x2Cu));
    release_counted(rt, ctx, word(rt, self + 0x1Cu));
    release_counted(rt, ctx, word(rt, self + 0x14u));
    release_counted(rt, ctx, word(rt, self + 0xCu));
    owner = word(rt, self + 4u);  // lw s0, 4(s1): reloaded, the releases may have changed it
    (void)call_set(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) != 0u) {
        std::uint32_t released = 0u;  // s1
        std::uint32_t block = 0u;     // s2
        put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
        if (word(rt, owner + 0x2Cu) == 0u) {
            const std::uint32_t held = word(rt, owner + 0x34u);
            if (held != 0u) {
                block = word(rt, owner + 0x38u);
                released = held;
                put(rt, owner + 0x34u, 0u);
                put(rt, owner + 0x38u, 0u);
            }
            if (byte_u(rt, owner + 0x30u) != 0u) (void)call_set(rt, ctx, 0x08B34C1Cu, {owner});
        }
        (void)call_set(rt, ctx, 0x08B34B24u, {owner});
        if (released != 0u) (void)call_virtual(rt, ctx, released, 8u, {released});
        if (block != 0u) {
            const std::uint32_t table = word(rt, block);
            ctx.gpr[2] = table;  // v0 at the jump: a callee that returns nothing hands it back
            tail_call(ctx, word(rt, table), {block, released});
            return;
        }
        return;  // the original returns here with the last call's v0
    }
    (void)call_set(rt, ctx, 0x08B34B24u, {owner});
    const std::uint32_t held = word(rt, owner + 0x38u);
    if (held != 0u) {
        (void)call_virtual(rt, ctx, held, 0u, {held, word(rt, owner + 0x34u)});
        put(rt, owner + 0x38u, 0u);
        put(rt, owner + 0x34u, 0u);
    }
    (void)call_set(rt, ctx, 0x08B28BE0u, {owner});
    tail_call(ctx, 0x08B64654u, {owner});
}
void func_08BCCDE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];            // s1
    std::uint32_t owner = word(rt, self + 4u);  // s0
    GuestFrame frame(ctx, 0x10u);
    // The prologue's saves (s1, ra, s2, s0); the epilogue reloads them from the frame on every exit.
    put(rt, frame.at(4u), ctx.gpr[17]);
    put(rt, frame.at(0xCu), ctx.gpr[31]);
    put(rt, frame.at(8u), ctx.gpr[18]);
    put(rt, frame.at(0u), ctx.gpr[16]);
    struct Epilogue {
        psprecomp::Runtime &rt;
        psprecomp::AllegrexContext &ctx;
        GuestFrame &frame;
        ~Epilogue() {
            ctx.gpr[31] = word(rt, frame.at(0xCu));
            ctx.gpr[18] = word(rt, frame.at(8u));
            ctx.gpr[17] = word(rt, frame.at(4u));
            ctx.gpr[16] = word(rt, frame.at(0u));
        }
    } epilogue{rt, ctx, frame};
    put(rt, self, 0x08CC4310u);
    (void)call_set(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) != 0u && byte_u(rt, owner + 0x30u) == 0u) {
        put8(rt, owner + 0x30u, 1u);
        (void)call_set(rt, ctx, 0x08B34B2Cu, {owner});
        put8(rt, owner + 0x30u, 0u);
    }
    (void)call_set(rt, ctx, 0x08B34B24u, {owner});
    (void)call_set(rt, ctx, 0x08BBC0A0u, {self + 0x540u});
    release_counted(rt, ctx, word(rt, self + 0x53Cu));
    const std::uint32_t pair = word(rt, self + 0x528u + 4u);
    if (pair != 0u) {
        (void)call_virtual(rt, ctx, pair, 0u, {pair, word(rt, self + 0x528u)});
        put(rt, self + 0x528u + 4u, 0u);
        put(rt, self + 0x528u, 0u);
    }
    put(rt, self + 0x74u, 0x08CC5454u);
    put(rt, self + 0x70u, 0x08CC5438u);
    put(rt, self + 0x74u, 0x08CC4320u);
    put(rt, self + 0x70u, 0x08CD7118u);
    put(rt, self + 0x6Cu, 0x08CC4338u);
    put(rt, self + 0x3Cu, 0x08CC4358u);
    release_counted(rt, ctx, word(rt, self + 0x38u));
    release_counted(rt, ctx, word(rt, self + 0x2Cu));
    release_counted(rt, ctx, word(rt, self + 0x1Cu));
    release_counted(rt, ctx, word(rt, self + 0x14u));
    release_counted(rt, ctx, word(rt, self + 0xCu));
    owner = word(rt, self + 4u);  // lw s0, 4(s1): reloaded, the releases may have changed it
    (void)call_set(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) != 0u) {
        std::uint32_t released = 0u;  // s1
        std::uint32_t block = 0u;     // s2
        put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
        if (word(rt, owner + 0x2Cu) == 0u) {
            const std::uint32_t held = word(rt, owner + 0x34u);
            if (held != 0u) {
                block = word(rt, owner + 0x38u);
                released = held;
                put(rt, owner + 0x34u, 0u);
                put(rt, owner + 0x38u, 0u);
            }
            if (byte_u(rt, owner + 0x30u) != 0u) (void)call_set(rt, ctx, 0x08B34C1Cu, {owner});
        }
        (void)call_set(rt, ctx, 0x08B34B24u, {owner});
        if (released != 0u) (void)call_virtual(rt, ctx, released, 8u, {released});
        if (block != 0u) {
            const std::uint32_t table = word(rt, block);
            ctx.gpr[2] = table;  // v0 at the jump: a callee that returns nothing hands it back
            tail_call(ctx, word(rt, table), {block, released});
            return;
        }
        return;  // the original returns here with the last call's v0
    }
    (void)call_set(rt, ctx, 0x08B34B24u, {owner});
    const std::uint32_t held = word(rt, owner + 0x38u);
    if (held != 0u) {
        (void)call_virtual(rt, ctx, held, 0u, {held, word(rt, owner + 0x34u)});
        put(rt, owner + 0x38u, 0u);
        put(rt, owner + 0x34u, 0u);
    }
    (void)call_set(rt, ctx, 0x08B28BE0u, {owner});
    tail_call(ctx, 0x08B64654u, {owner});
}

} // namespace
} // namespace big_08BCD6A8
} // namespace gt::game

GT_DECOMP(0x08BCD6A8u, gt::game::big_08BCD6A8::func_08BCD6A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BC26B0u, gt::game::big_08BCD6A8::func_08BC26B0, gt::ReturnKind::Word);
GT_DECOMP(0x08BCCDE4u, gt::game::big_08BCD6A8::func_08BCCDE4, gt::ReturnKind::Word);
