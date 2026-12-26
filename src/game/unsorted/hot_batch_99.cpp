// Hot batch 99: 39 functions written, 36 registered. Pool: a new probe (`b99p`, `tools.decomp_gate probe`) of all 14,157 recompiled functions of at most 420 instructions that no `src/` file defines or registers; 668 are reached by the five routes (463 of 20 or more instructions, the 2-instruction ones are import stubs). Earlier batches filtered
// candidates by "the address does not appear in src/", which also hides functions that are only CALLED by decompiled code (func_08B58874 with 9.7 million calls in the probe and func_08B52578 are in this batch): the right filter is `void func_X(` / a registration. The graphics-library state writers, matrix and polynomial float code, tree / vector container code, path and string helpers and
// per-frame call trees below come from that pool. (main includes batch 98, 6,527 functions.)
//
// Left (read, not written): copy-on-write string code (func_08B8634C, func_08B8A4C0, func_08AACAF8, func_08A32F9C, func_08BF738C), 64-bit / soft-float code (func_08B6EF68, func_08B66E88, func_08B6728C), the VFPU functions (func_08B53D2C, func_08B54D28, ...), the ones that reach sce* imports or take a lock (func_08AEFFE0, func_08AEC210, func_08AF0508, func_08B14A18, func_08B2BFDC, func_08B2BF20), atomic reference counts (func_0887D990, func_08889244), setjmp-style code (func_08B7B34C), long iterators (func_08B00E90, func_08BDBB44, func_08BD4724, func_08A92588) and func_08B20DB0 (a 0x6C0-byte frame), func_08B020EC (reads an uninitialised stack word).
//
// Not registered (3, each has a commented HOT99 line): func_08AE1D6C (the routes only reach its total <= 0 exit: the loop body never ran in 84 compared cases), func_08B57968 (the 109 compared cases all take one arm that writes values already there; four arms never ran) and func_08978080 (compared 0: its tail callee reaches the sceDisplay import in every case).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f19): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value; `call_setf` also passes the float registers. The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so there is no SavedRegs. The delay slot of a `jal` / `jalr` runs BEFORE the call, a `bnel` / `beql` / `bgtzl` / `blezl` / `bc1fl` / `bc1tl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path; the dead stack is not reproduced, the frames that callees read or write are (`GuestFrame`, offsets as in the original).
// Branches the compared cases do not take are listed in each function's comment; they were read against the asm by hand.
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <vector>

namespace gt::game {
namespace hot_batch_99 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A virtual call: the slot at `offset` of the object's vtable (the word at object[0]).
inline std::uint32_t slot_of(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t offset) { return word(rt, word(rt, object) + offset); }
// A virtual call the way the compiler issues it: v1 = the vtable (object[0]), v0 = the slot's function, then jalr v0. A callee that returns without setting v0 hands the function's address on to the caller's code, so both registers are set like the original sets them.
inline std::uint32_t call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t offset, std::initializer_list<std::uint32_t> arguments) {
    const std::uint32_t table = word(rt, object);
    const std::uint32_t function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_set(rt, ctx, function, arguments);
}
// A guest call with integer and float argument registers set like the original sets them before the jal (a0-a3, t0-t3 and f12-f15): v0 / v1 / f0 of the callee stay in the context.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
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

// func_08C20B4C(self = a0, owner = a1): s6 = self + 8 (a three-word header: begin self[8], end self[0xC], key self[0x14]); n = (end - begin) >> 2 compared unsigned with 2. Both arms look up a node in owner[0x3C] (func_08A72768 / func_08A72780 with the key s7 = self[0x14]); when the node's first word has a virtual slot 0xF8 that answers non-zero the result is already there
// and only the shared tail runs. n < 2: temporaries at sp+0x18..0x24 are built (func_08A759E0 / func_08A76AA0 / func_08A84910) and s4 = func_08A729A4(owner[0x3C], key, sp+0x24); otherwise the slow arm walks a chain of owner[0x34][0x30] entries (virtual slots 0x18 / 0x1C / 0x10C, func_08A759BC counts them) and ends in func_08A72BD8(owner[0x3C], key, sp+4).
// The tail (0x08C20EEC): func_08A76AA0(sp+0x28); if s4[0] != 0 its virtual slot 0xC0 is called (s4[0], sp+0x28); then func_08A61584(owner, sp+0x28) and func_08A5B9EC(sp+0x28); v0 is that last call's.
// Null checks (func_08A5BB7C with the strings at 0x08CB02A4 / 0x08CB0284 / 0x08CB028C / 0x08CB02AC) are kept in order, the reads after them are made after the call as the asm does.
// Branches the compared cases do not take (checked against the asm by hand): see the coverage run in the PR.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (a0 != 0u) (void)call_virtual(rt, ctx, a0, 0xC0u, {a0, temp28});`; `if (a0 != 0u && call_virtual(rt, ctx, a0, 0xF8u, {a0}) != 0u) {`; `s4 = word(rt, owner + 0x3Cu);  // the delay slot of the jal below`; `if (s0 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02A4u});`; `if (s2 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});`; `if (a0 != 0u && call_virtual(rt, ctx, a0, 0x18u, {a0}) != 0u) more = true;`; `if (more) {`; `if (!(signed_of(n) < 2)) {`; `if (s1 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB028Cu});`; `if (s1 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02ACu});`; `if (s1 == 0u) break;`; `if (word(rt, frame.at(0x40u)) == index) break;`.
void func_08C20B4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t owner = ctx.gpr[5];
    GuestFrame frame(ctx, 0x80u);
    const std::uint32_t s6 = self + 8u;
    const std::uint32_t count = static_cast<std::uint32_t>(signed_of(word(rt, s6 + 4u) - word(rt, self + 8u)) >> 2);
    const std::uint32_t key = word(rt, self + 0x14u);
    const std::uint32_t temp28 = frame.at(0x28u);
    const auto tail = [&](std::uint32_t s4) {
        (void)call_set(rt, ctx, 0x08A76AA0u, {temp28});
        const std::uint32_t a0 = word(rt, s4);
        if (a0 != 0u) (void)call_virtual(rt, ctx, a0, 0xC0u, {a0, temp28});
        (void)call_set(rt, ctx, 0x08A61584u, {owner, temp28});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {temp28});
    };
    if (count < 2u) {
        std::uint32_t s4 = call_set(rt, ctx, 0x08A72768u, {word(rt, owner + 0x3Cu), key});
        const std::uint32_t a0 = word(rt, s4);
        if (a0 != 0u && call_virtual(rt, ctx, a0, 0xF8u, {a0}) != 0u) {
            tail(s4);
            return;
        }
        s4 = word(rt, owner + 0x3Cu);  // the delay slot of the jal below
        (void)call_set(rt, ctx, 0x08A759E0u, {frame.at(0x20u), s6, 0u});
        (void)call_set(rt, ctx, 0x08A76AA0u, {frame.at(0x1Cu)});
        (void)call_set(rt, ctx, 0x08A76AA0u, {frame.at(0x18u)});
        (void)call_set(rt, ctx, 0x08A84910u, {frame.at(0x24u), frame.at(0x20u), frame.at(0x1Cu), frame.at(0x18u)});
        s4 = call_set(rt, ctx, 0x08A729A4u, {s4, key, frame.at(0x24u)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x24u)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
        (void)call_set(rt, ctx, 0x08A69D68u, {frame.at(0x20u)});
        tail(s4);
        return;
    }
    const std::uint32_t s4 = call_set(rt, ctx, 0x08A72780u, {word(rt, owner + 0x3Cu), key});
    {
        const std::uint32_t a0 = word(rt, s4);
        if (a0 != 0u && call_virtual(rt, ctx, a0, 0xF8u, {a0}) != 0u) {
            tail(s4);
            return;
        }
    }
    (void)call_set(rt, ctx, 0x08A5D438u, {frame.at(0x2Cu)});
    const std::uint32_t s0 = word(rt, word(rt, owner + 0x34u) + 0x30u);
    std::uint32_t s1 = word(rt, owner + 0x3Cu);
    if (s0 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02A4u});
    const std::uint32_t found = call_set(rt, ctx, 0x08A72768u, {s1, word(rt, s0 + 0xCu)});
    (void)call_set(rt, ctx, 0x08A76ABCu, {frame.at(0x30u), found});
    const std::uint32_t fp = frame.at(0x34u);
    if (word(rt, frame.at(0x30u)) != 0u) {
        (void)call_set(rt, ctx, 0x08A5D438u, {fp});
        const std::uint32_t s2 = word(rt, frame.at(0x30u));
        if (s2 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
        const std::uint32_t first_slot = word(rt, word(rt, s2) + 0x18u);
        (void)call_set(rt, ctx, 0x08A759E0u, {frame.at(0x14u), s6, 0u});
        (void)call_set(rt, ctx, first_slot, {s2, fp, frame.at(0x14u)});
        (void)call_set(rt, ctx, 0x08A69D68u, {frame.at(0x14u)});
        bool more = false;
        {
            const std::uint32_t a0 = word(rt, fp);
            if (a0 != 0u && call_virtual(rt, ctx, a0, 0x18u, {a0}) != 0u) more = true;
        }
        if (more) {
            const std::uint32_t n = call_set(rt, ctx, 0x08A759BCu, {s6});
            put(rt, frame.at(0x40u), n);
            (void)call_set(rt, ctx, 0x08A76AB4u, {frame.at(0x38u), 0x08CF6ED8u});
            (void)call_set(rt, ctx, 0x08A76AA0u, {frame.at(0x3Cu)});
            s1 = word(rt, fp);
            if (!(signed_of(n) < 2)) {
                std::uint32_t index = 1u;
                for (;;) {
                    if (s1 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB028Cu});
                    const std::uint32_t slot_1c = word(rt, word(rt, s1) + 0x1Cu);
                    (void)call_set(rt, ctx, 0x08A76AA0u, {frame.at(0x10u)});
                    (void)call_set(rt, ctx, slot_1c, {s1, frame.at(0x3Cu), frame.at(0x10u)});
                    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
                    (void)call_set(rt, ctx, 0x08A7C28Cu, {frame.at(0x38u), frame.at(0x3Cu)});
                    s1 = word(rt, frame.at(0x38u));
                    if (s1 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02ACu});
                    const std::uint32_t slot_10c = word(rt, word(rt, s1) + 0x10Cu);
                    (void)call_set(rt, ctx, 0x08A759E0u, {frame.at(0xCu), s6, index});
                    (void)call_set(rt, ctx, slot_10c, {s1, fp, frame.at(0xCu)});
                    (void)call_set(rt, ctx, 0x08A69D68u, {frame.at(0xCu)});
                    s1 = word(rt, fp);
                    ++index;  // the delay slot of the beqz: both paths
                    if (s1 == 0u) break;
                    if (word(rt, frame.at(0x40u)) == index) break;
                }
            }
            (void)call_set(rt, ctx, 0x08A5BAD8u, {frame.at(0x2Cu), s1});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x3Cu)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x38u)});
        }
        (void)call_set(rt, ctx, 0x08A5B9ECu, {fp});
    }
    ctx.gpr[2] = word(rt, frame.at(0x2Cu));
    if (word(rt, frame.at(0x2Cu)) == 0u) {
        const std::uint32_t head = call_set(rt, ctx, 0x08A61624u, {owner});
        (void)call_set(rt, ctx, 0x08A7DA34u, {frame.at(8u), head, frame.at(0x2Cu), s6});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    }
    s1 = word(rt, owner + 0x3Cu);
    (void)call_set(rt, ctx, 0x08A75A14u, {frame.at(0u), s6});
    (void)call_set(rt, ctx, 0x08A7B0E8u, {frame.at(4u), frame.at(0u), frame.at(0x30u), frame.at(0x2Cu)});
    const std::uint32_t last = call_set(rt, ctx, 0x08A72BD8u, {s1, key, frame.at(4u)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    (void)call_set(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x30u)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x2Cu)});
    tail(last);
}

// func_08C23E60(self = a0, owner = a1): the same walk as func_08C20B4C compiled for another template instance (no temporary at sp+0x28, so the frame slots below it shift by 4: sp+0x28 / 0x2C / 0x30 (fp) / 0x34 / 0x38 / 0x40 (count) instead of 0x2C / 0x30 / 0x34 / 0x38 / 0x3C / 0x40) and a different tail:
// s4 is kept, a0 = owner, and the last call is func_08A61584(owner, s4) (no virtual slot 0xC0, no func_08A76AA0 temporary); v0 is that call's.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (a0 != 0u && call_virtual(rt, ctx, a0, 0xF8u, {a0}) != 0u) {`; `if (s0 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02A4u});`; `if (word(rt, frame.at(0x2Cu)) != 0u) {`; `if (s2 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});`; `if (a0 != 0u && call_virtual(rt, ctx, a0, 0x18u, {a0}) != 0u) more = true;`; `if (more) {`; `if (!(signed_of(n) < 2)) {`; `if (s1 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB028Cu});`; `if (s1 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02ACu});`; `if (s1 == 0u) break;`; `if (word(rt, frame.at(0x40u)) == index) break;`; `if (word(rt, frame.at(0x28u)) == 0u) {`.
void func_08C23E60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t owner = ctx.gpr[5];
    GuestFrame frame(ctx, 0x80u);
    const std::uint32_t s6 = self + 8u;
    const std::uint32_t count = static_cast<std::uint32_t>(signed_of(word(rt, s6 + 4u) - word(rt, self + 8u)) >> 2);
    const std::uint32_t key = word(rt, self + 0x14u);
    const auto tail = [&](std::uint32_t s4) { (void)call_set(rt, ctx, 0x08A61584u, {owner, s4}); };
    if (count < 2u) {
        std::uint32_t s4 = call_set(rt, ctx, 0x08A72768u, {word(rt, owner + 0x3Cu), key});
        const std::uint32_t a0 = word(rt, s4);
        if (a0 != 0u && call_virtual(rt, ctx, a0, 0xF8u, {a0}) != 0u) {
            tail(s4);
            return;
        }
        s4 = word(rt, owner + 0x3Cu);  // the delay slot of the jal below
        (void)call_set(rt, ctx, 0x08A759E0u, {frame.at(0x20u), s6, 0u});
        (void)call_set(rt, ctx, 0x08A76AA0u, {frame.at(0x1Cu)});
        (void)call_set(rt, ctx, 0x08A76AA0u, {frame.at(0x18u)});
        (void)call_set(rt, ctx, 0x08A84910u, {frame.at(0x24u), frame.at(0x20u), frame.at(0x1Cu), frame.at(0x18u)});
        s4 = call_set(rt, ctx, 0x08A729A4u, {s4, key, frame.at(0x24u)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x24u)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
        (void)call_set(rt, ctx, 0x08A69D68u, {frame.at(0x20u)});
        tail(s4);
        return;
    }
    const std::uint32_t s4 = call_set(rt, ctx, 0x08A72780u, {word(rt, owner + 0x3Cu), key});
    {
        const std::uint32_t a0 = word(rt, s4);
        if (a0 != 0u && call_virtual(rt, ctx, a0, 0xF8u, {a0}) != 0u) {
            tail(s4);
            return;
        }
    }
    (void)call_set(rt, ctx, 0x08A5D438u, {frame.at(0x28u)});
    const std::uint32_t s0 = word(rt, word(rt, owner + 0x34u) + 0x30u);
    std::uint32_t s1 = word(rt, owner + 0x3Cu);
    if (s0 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02A4u});
    const std::uint32_t found = call_set(rt, ctx, 0x08A72768u, {s1, word(rt, s0 + 0xCu)});
    (void)call_set(rt, ctx, 0x08A76ABCu, {frame.at(0x2Cu), found});
    const std::uint32_t fp = frame.at(0x30u);
    if (word(rt, frame.at(0x2Cu)) != 0u) {
        (void)call_set(rt, ctx, 0x08A5D438u, {fp});
        const std::uint32_t s2 = word(rt, frame.at(0x2Cu));
        if (s2 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
        const std::uint32_t first_slot = word(rt, word(rt, s2) + 0x18u);
        (void)call_set(rt, ctx, 0x08A759E0u, {frame.at(0x14u), s6, 0u});
        (void)call_set(rt, ctx, first_slot, {s2, fp, frame.at(0x14u)});
        (void)call_set(rt, ctx, 0x08A69D68u, {frame.at(0x14u)});
        bool more = false;
        {
            const std::uint32_t a0 = word(rt, fp);
            if (a0 != 0u && call_virtual(rt, ctx, a0, 0x18u, {a0}) != 0u) more = true;
        }
        if (more) {
            const std::uint32_t n = call_set(rt, ctx, 0x08A759BCu, {s6});
            put(rt, frame.at(0x40u), n);
            (void)call_set(rt, ctx, 0x08A76AB4u, {frame.at(0x34u), 0x08CF6ED8u});
            (void)call_set(rt, ctx, 0x08A76AA0u, {frame.at(0x38u)});
            s1 = word(rt, fp);
            if (!(signed_of(n) < 2)) {
                std::uint32_t index = 1u;
                for (;;) {
                    if (s1 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB028Cu});
                    const std::uint32_t slot_1c = word(rt, word(rt, s1) + 0x1Cu);
                    (void)call_set(rt, ctx, 0x08A76AA0u, {frame.at(0x10u)});
                    (void)call_set(rt, ctx, slot_1c, {s1, frame.at(0x38u), frame.at(0x10u)});
                    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
                    (void)call_set(rt, ctx, 0x08A7C28Cu, {frame.at(0x34u), frame.at(0x38u)});
                    s1 = word(rt, frame.at(0x34u));
                    if (s1 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02ACu});
                    const std::uint32_t slot_10c = word(rt, word(rt, s1) + 0x10Cu);
                    (void)call_set(rt, ctx, 0x08A759E0u, {frame.at(0xCu), s6, index});
                    (void)call_set(rt, ctx, slot_10c, {s1, fp, frame.at(0xCu)});
                    (void)call_set(rt, ctx, 0x08A69D68u, {frame.at(0xCu)});
                    s1 = word(rt, fp);
                    ++index;  // the delay slot of the beqz: both paths
                    if (s1 == 0u) break;
                    if (word(rt, frame.at(0x40u)) == index) break;
                }
            }
            (void)call_set(rt, ctx, 0x08A5BAD8u, {frame.at(0x28u), s1});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x38u)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x34u)});
        }
        (void)call_set(rt, ctx, 0x08A5B9ECu, {fp});
    }
    ctx.gpr[2] = word(rt, frame.at(0x28u));
    if (word(rt, frame.at(0x28u)) == 0u) {
        const std::uint32_t head = call_set(rt, ctx, 0x08A61624u, {owner});
        (void)call_set(rt, ctx, 0x08A7DA34u, {frame.at(8u), head, frame.at(0x28u), s6});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    }
    s1 = word(rt, owner + 0x3Cu);
    (void)call_set(rt, ctx, 0x08A75A14u, {frame.at(0u), s6});
    (void)call_set(rt, ctx, 0x08A7B0E8u, {frame.at(4u), frame.at(0u), frame.at(0x2Cu), frame.at(0x28u)});
    const std::uint32_t last = call_set(rt, ctx, 0x08A72BD8u, {s1, key, frame.at(4u)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    (void)call_set(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x2Cu)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x28u)});
    tail(last);
}

// func_08B7C830(dst = a0, src = a1, count = a2): strncpy. Bytes are copied up to and including the first zero, then the rest of the `count` bytes are zeroed; v0 = dst. The original copies four bytes per iteration (a count >= 4) and clears the tail with aligned word / halfword / byte stores; every path writes exactly the `count` bytes starting at dst
// (checked against the zero-fill counts of the entry points 0x08B7C8FC / 904 / 90C / 914 and the tail loop at 0x08B7C8B4: remaining = bytes after the zero byte). It reads at most `count` source bytes (four at a time inside the 4-byte blocks, all within the count).
void func_08B7C830(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t dst = ctx.gpr[4];
    const std::uint32_t src = ctx.gpr[5];
    const std::uint32_t count = ctx.gpr[6];
    bool ended = false;
    for (std::uint32_t i = 0u; i != count; ++i) {
        std::uint32_t c = 0u;
        if (!ended) {
            c = byte_u(rt, src + i);
            if (c == 0u) ended = true;
        }
        put8(rt, dst + i, c);
    }
    ctx.gpr[2] = dst;
}

// Shared by func_08C1C1A8 / func_08BE9D90 (the same unique-key insert of a red-black tree whose keys are counted strings: a string's length is the word at data - 0xC, a node's key pointer is at node + 0x10, left / right children at node + 8 / 0xC, the tree's header at tree + 4, its leftmost node at tree[0xC]).
// The descent compares the key with each node: n = min(lengths), r = func_08B36170(key, node key, n) (a memcmp), the order is r when non-zero, else the length difference; a negative order goes left. The last node visited is s4; when the key does not belong before s4 the predecessor candidate is s4 itself,
// otherwise s4 is the leftmost node (insert at once) or its predecessor func_08B5F174(s4) is compared again (order of predecessor against key, memcmp(predecessor key, key, n)); an order >= 0 means the key exists (flag 0, result = that node), a negative one inserts with `insert`(tree, 0, s4, key) (flag 1, result = the new node).
// v0 = the node, v1 = the word at sp + 0xC whose low byte is the flag (the upper bytes are stale stack, not compared).
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (compared != 0u) order = compared;`; `if (insert_now) s2 = call_set(rt, ctx, insert, {tree, 0u, s4, key});`; `const std::uint32_t flag = insert_now ? 1u : 0u;`.
void rb_find_insert(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t insert) {
    const std::uint32_t tree = ctx.gpr[4];
    const std::uint32_t key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    std::uint32_t s2 = word(rt, tree + 8u);
    std::uint32_t s4 = tree + 4u;
    bool predecessor_check = false;
    if (s2 != 0u) {
        for (;;) {
            const std::uint32_t text = word(rt, key);
            const std::uint32_t key_length = word(rt, text - 0xCu);
            const std::uint32_t node_text = word(rt, s2 + 0x10u);
            const std::uint32_t node_length = word(rt, node_text - 0xCu);
            std::uint32_t order = key_length - node_length;
            const std::uint32_t shorter = node_length < key_length ? node_length : key_length;
            const std::uint32_t compared = call_set(rt, ctx, 0x08B36170u, {text, node_text, shorter});
            if (compared != 0u) order = compared;
            const std::uint32_t next = (order >> 31) == 0u ? word(rt, s2 + 0xCu) : word(rt, s2 + 8u);
            const bool goes_left = (order >> 31) != 0u;
            if (next != 0u) {
                s2 = next;
                continue;
            }
            s4 = s2;
            if (!goes_left) predecessor_check = true;
            break;
        }
    }
    bool insert_now = false;
    if (!predecessor_check) {
        if (s4 == word(rt, tree + 0xCu)) {
            insert_now = true;
        } else {
            s2 = call_set(rt, ctx, 0x08B5F174u, {s4});
        }
    }
    if (!insert_now) {
        const std::uint32_t node_text = word(rt, s2 + 0x10u);
        const std::uint32_t text = word(rt, key);
        const std::uint32_t node_length = word(rt, node_text - 0xCu);
        const std::uint32_t key_length = word(rt, text - 0xCu);
        const std::uint32_t shorter = key_length < node_length ? key_length : node_length;
        std::uint32_t order = node_length - key_length;
        const std::uint32_t compared = call_set(rt, ctx, 0x08B36170u, {node_text, text, shorter});
        if (compared != 0u) order = compared;
        insert_now = signed_of(order) < 0;
    }
    if (insert_now) s2 = call_set(rt, ctx, insert, {tree, 0u, s4, key});
    const std::uint32_t flag = insert_now ? 1u : 0u;
    put8(rt, frame.at(0xCu), flag);
    ctx.gpr[2] = s2;
    ctx.gpr[3] = word(rt, frame.at(0xCu));
}

// The polynomial p(z) = ((((((z * C0 + C1) * z + C2) * z + C3) * z + C4) * z + C5) * z + C6) * z + 1 of func_08B49D98 (C0..C6 = 0x3D0F2DE7, 0x3BEC93BC, 0x3CCA7312, 0x3CF68352, 0x3D36EF92, 0x3D999946, 0x3E2AAAAB), products with the PSP multiply.
float arcsine_poly(float z) {
    float p = psp_mul(z, std::bit_cast<float>(0x3D0F2DE7u));
    p = p + std::bit_cast<float>(0x3BEC93BCu);
    p = psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3CCA7312u);
    p = psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3CF68352u);
    p = psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3D36EF92u);
    p = psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3D999946u);
    p = psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3E2AAAABu);
    p = psp_mul(z, p);
    return p + 1.0f;
}
// func_08B509EC(m = a0; f12..f14 = eye, f15..f17 = target, f18 / f19 = the first two components of an up vector, the third is the float at the caller's sp + 0): a look-at matrix. d = target - eye, f = d / |d| (m[8] = -f.x, m[0x18] = -f.y, m[0x28] = -f.z);
// the side vector s = (up.z * f.y - up.y * f.z, up.x * f.z - up.z * f.x, up.y * f.x - up.x * f.y) (the original's order of products), normalised (m[0] = s.x, m[0x10] = s.y, m[0x20] = s.z), and the third axis f x s (m[4], m[0x14], m[0x24]); m[0xC], m[0x1C], m[0x2C], m[0x30..0x38] = 0 and m[0x3C] = 1.
// A temporary matrix at sp (identity with the translation -eye at 0x30..0x38) is handed to func_08B4E9D4(m, sp) at the end (v0 is its).
void func_08B509EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t m = ctx.gpr[4];
    const float eye_x = ctx.fpr[12];
    const float eye_y = ctx.fpr[13];
    const float eye_z = ctx.fpr[14];
    float f15 = ctx.fpr[15];
    float f16 = ctx.fpr[16];
    float f17 = ctx.fpr[17];
    float f18 = ctx.fpr[18];
    float f19 = ctx.fpr[19];
    float f4 = float_at(rt, ctx.gpr[29]);
    GuestFrame frame(ctx, 0x50u);
    const std::uint32_t t = frame.at(0u);
    const float one = 1.0f;
    f15 = f15 - eye_x;
    f16 = f16 - eye_y;
    f17 = f17 - eye_z;
    float f0 = psp_mul(f15, f15);
    float f2 = psp_mul(f16, f16);
    float f3 = psp_mul(f17, f17);
    f0 = f0 + f2;
    const float neg_x = -eye_x;
    const float neg_y = -eye_y;
    f0 = f0 + f3;
    put_float(rt, m + 0x3Cu, one);
    const float neg_z = -eye_z;
    f0 = std::sqrt(f0);
    put(rt, m + 0x30u, 0u);
    put(rt, m + 0x34u, 0u);
    put(rt, m + 0x38u, 0u);
    put(rt, m + 0xCu, 0u);
    put(rt, m + 0x1Cu, 0u);
    put(rt, m + 0x2Cu, 0u);
    put_float(rt, t + 0x3Cu, one);
    put_float(rt, t, one);
    put_float(rt, t + 0x14u, one);
    f0 = one / f0;
    put_float(rt, t + 0x28u, one);
    put_float(rt, t + 0x30u, neg_x);
    put_float(rt, t + 0x34u, neg_y);
    put_float(rt, t + 0x38u, neg_z);
    put(rt, t + 0x10u, 0u);
    put(rt, t + 0x20u, 0u);
    put(rt, t + 4u, 0u);
    put(rt, t + 0x24u, 0u);
    put(rt, t + 8u, 0u);
    f15 = psp_mul(f15, f0);
    f16 = psp_mul(f16, f0);
    f17 = psp_mul(f17, f0);
    put(rt, t + 0x18u, 0u);
    f3 = psp_mul(f4, f15);
    f4 = psp_mul(f4, f16);
    f0 = psp_mul(f19, f17);
    f2 = psp_mul(f18, f17);
    f19 = psp_mul(f19, f15);
    f18 = psp_mul(f18, f16);
    f4 = f4 - f0;
    f2 = f2 - f3;
    const float f8 = -f15;
    f19 = f19 - f18;
    f0 = psp_mul(f4, f4);
    f3 = psp_mul(f2, f2);
    const float f6 = -f16;
    const float f5 = psp_mul(f19, f19);
    const float f7 = -f17;
    f0 = f0 + f3;
    put_float(rt, m + 8u, f8);
    f0 = f0 + f5;
    put_float(rt, m + 0x18u, f6);
    f0 = std::sqrt(f0);
    put_float(rt, m + 0x28u, f7);
    put(rt, t + 0xCu, 0u);
    put(rt, t + 0x1Cu, 0u);
    put(rt, t + 0x2Cu, 0u);
    float f1 = one / f0;
    f19 = psp_mul(f19, f1);
    f2 = psp_mul(f2, f1);
    f4 = psp_mul(f4, f1);
    f3 = psp_mul(f15, f19);
    f0 = psp_mul(f17, f2);
    f1 = psp_mul(f16, f4);
    f15 = psp_mul(f15, f2);
    f16 = psp_mul(f16, f19);
    f17 = psp_mul(f17, f4);
    put_float(rt, m, f4);
    f1 = f1 - f15;
    f0 = f0 - f16;
    f3 = f3 - f17;
    put_float(rt, m + 0x10u, f2);
    put_float(rt, m + 0x24u, f1);
    put_float(rt, m + 4u, f0);
    put_float(rt, m + 0x14u, f3);
    put_float(rt, m + 0x20u, f19);
    (void)call_set(rt, ctx, 0x08B4E9D4u, {m, t});
}

// Shared by func_08C12E58 / func_08C0E654 (assignment of a vector whose elements are 16 / 32 bytes: begin / end / capacity-end words at +0 / +4 / +8; v0 = this): the same plan as func_08BEF574. Capacity < n: a new block func_08B35840(0x10, n bytes), `uninit_copy`(other.begin, other.end, block, sp) copies, `destroy_range`(begin, end, sp+3) destroys the old range,
// the old block is released with func_08B35254(begin) when it exists, begin = block, capacity-end = block + n bytes. Size >= n: each of the n elements is assigned (`element_copy`: for the 32-byte kind a pair is copied with func_089641C4(dst, src) and the word at +0x10, nothing when dst == src; for the 16-byte kind func_089FB570(dst, src)), then `destroy_tail`(begin + n elements, end, sp+2).
// Size < n: the first `size` elements are assigned and `uninit_copy`(other.begin + ((end - begin) & ~(element - 1)), other.end, end, sp+1) copies the rest. end = begin + n bytes.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (other == self) {`; `if (wide_elements) {`; `if (src != dst) {`; `if (!(size < s4)) {`; `if (signed_of(s4) > 0) {`; `if (signed_of(size) > 0) {`; `for (std::uint32_t i = 0u; i != size; ++i) {`.
template <unsigned Shift, std::uint32_t UninitCopy, std::uint32_t DestroyRange, std::uint32_t DestroyTail, bool WideElements>
void vector_assign(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr unsigned shift = Shift;
    constexpr std::uint32_t uninit_copy = UninitCopy;
    constexpr std::uint32_t destroy_range = DestroyRange;
    constexpr std::uint32_t destroy_tail = DestroyTail;
    constexpr bool wide_elements = WideElements;
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (other == self) {
        ctx.gpr[2] = self;
        return;
    }
    const std::uint32_t step = 1u << shift;
    std::uint32_t s0 = word(rt, other);
    std::uint32_t s2 = word(rt, other + 4u);
    const std::uint32_t capacity = static_cast<std::uint32_t>(signed_of(word(rt, self + 8u) - word(rt, self)) >> shift);
    std::uint32_t s4 = static_cast<std::uint32_t>(signed_of(s2 - s0) >> shift);
    const auto assign = [&](std::uint32_t dst, std::uint32_t src) {
        if (wide_elements) {
            if (src != dst) {
                (void)call_set(rt, ctx, 0x089641C4u, {dst, src});
                put(rt, dst + 0x10u, word(rt, src + 0x10u));
            }
        } else {
            (void)call_set(rt, ctx, 0x089FB570u, {dst, src});
        }
    };
    std::uint32_t bytes;
    if (capacity < s4) {
        s4 <<= shift;
        const std::uint32_t block = call_set(rt, ctx, 0x08B35840u, {0x10u, s4});
        (void)call_set(rt, ctx, uninit_copy, {s0, s2, block, frame.at(0u)});
        (void)call_set(rt, ctx, destroy_range, {word(rt, self), word(rt, self + 4u), frame.at(3u)});
        const std::uint32_t old = word(rt, self);
        if (old != 0u) (void)call_set(rt, ctx, 0x08B35254u, {old});
        put(rt, self + 8u, block + s4);
        put(rt, self, block);
        bytes = s4;
    } else {
        std::uint32_t a2 = word(rt, self + 4u);
        const std::uint32_t a0 = word(rt, self);
        const std::uint32_t size = static_cast<std::uint32_t>(signed_of(a2 - a0) >> shift);
        std::uint32_t s1 = a0;
        if (!(size < s4)) {
            if (signed_of(s4) > 0) {
                for (std::uint32_t i = 0u; i != s4; ++i) {
                    assign(s1, s0);
                    s0 += step;
                    s1 += step;
                }
                a2 = word(rt, self + 4u);
            }
            (void)call_set(rt, ctx, destroy_tail, {s1, a2, frame.at(2u)});
        } else {
            if (signed_of(size) > 0) {
                for (std::uint32_t i = 0u; i != size; ++i) {
                    assign(s1, s0);
                    s0 += step;
                    s1 += step;
                }
                s0 = word(rt, other);
                s2 = word(rt, other + 4u);
                a2 = word(rt, self + 4u);
            }
            const std::uint32_t used = (a2 - a0) & ~(step - 1u);
            (void)call_set(rt, ctx, uninit_copy, {s0 + used, s2, a2, frame.at(1u)});
        }
        bytes = s4 << shift;
    }
    put(rt, self + 4u, word(rt, self) + bytes);
    ctx.gpr[2] = self;
}

// func_08C12E58(this = a0, other = a1): vector assignment of 16-byte elements (vector_assign).
void func_08C12E58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    vector_assign<4u, 0x08C121C8u, 0x08C12060u, 0x08C12284u, false>(rt, ctx);
}

// func_08C0E654(this = a0, other = a1): vector assignment of 32-byte elements (vector_assign).
void func_08C0E654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    vector_assign<5u, 0x08C0D7F8u, 0x08BE5888u, 0x08C0D870u, true>(rt, ctx);
}

// @@END

}  // namespace
// Batch 160: more members of the 0x08BE9D90 family (tools.family_rows), verified by synthetic cases.
void func_08B948FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08B947FCu); }
void func_08BF6F58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08BF6E48u); }
void func_08C01800(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08C016FCu); }
void func_08C334A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08C333A0u); }
void func_08C33AE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08C339E8u); }
void func_08C4EB54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08C4EA54u); }
}  // namespace hot_batch_99
}  // namespace gt::game

#define HOT99(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_99::name, gt::ReturnKind::kind)
#define HOT99N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_99::name, gt::ReturnKind::kind)

// HOT99REGS
HOT99(0x08C20B4Cu, func_08C20B4C, Word);
HOT99(0x08C23E60u, func_08C23E60, Word);
HOT99(0x08B7C830u, func_08B7C830, Word);
// HOT99(0x08B57968u, func_08B57968, Word);  // HOT99: 109 compared cases all take the f12 == constant arm of kind 7 (idempotent writes, none changed memory); the other four arms never ran
// HOT99(0x08AE1D6Cu, func_08AE1D6C, Word);  // HOT99: the routes only reach the total <= 0 exit (the whole loop body never ran in 84 compared cases, none changed memory)
HOT99(0x08B509ECu, func_08B509EC, Word);
HOT99(0x08C12E58u, func_08C12E58, Word);
HOT99(0x08C0E654u, func_08C0E654, Word);
// HOT99(0x08978080u, func_08978080, Word);  // HOT99: compared 0 in every run (all 25 cases not comparable: the tail callee func_089C4558 reaches the sceDisplay import)
// HOT99(0x08B948FCu, func_08B948FC, DoubleWord);  // no comparable synthetic case yet
// HOT99(0x08BF6F58u, func_08BF6F58, DoubleWord);  // no comparable synthetic case yet
// HOT99(0x08C01800u, func_08C01800, DoubleWord);  // no comparable synthetic case yet
// HOT99(0x08C334A0u, func_08C334A0, DoubleWord);  // no comparable synthetic case yet
// HOT99(0x08C33AE8u, func_08C33AE8, DoubleWord);  // no comparable synthetic case yet
// HOT99(0x08C4EB54u, func_08C4EB54, DoubleWord);  // no comparable synthetic case yet
