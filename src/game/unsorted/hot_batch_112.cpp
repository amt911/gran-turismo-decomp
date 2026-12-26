// Hot batch 112: functions of 81-140 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_112 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;

// The end of a function that built a value object in its frame at `temporary`: assigned to `target` (skipped when the
// target is that temporary itself), then the temporary is destroyed.
inline void keep_temporary(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t temporary) {
    if (target != temporary) call_set(rt, ctx, kAssign, {target, word(rt, temporary)});
    call_set(rt, ctx, kDestroy, {temporary});
}

} // namespace

// The reference-count steps of a shared object: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful
// `sc`); true when the old value was 1.
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// Releases one use of a shared object: its use count (+4) goes down; when that was the last use the virtual slot 8 runs,
// then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
inline void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) {
        ctx.gpr[2] = empty;  // the original compares the rep with v0 = the empty rep, which a Word caller returns (synthetic cases)
        return;
    }
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// The `ll/sc` increment of a reference count (single-threaded here): v1 = the address, v0 = 1 (the successful `sc`).
inline void count_up(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

// The shared body of func_0883C988 / func_0883CCC8 (target, count, args): nothing when count <= 0. A frame record
// (func_0893600C; ended by func_08932448) is filled by func_08935B10(record, .., func_0883B848(args) as 64 bits); its name
// `getter`(record) becomes the text: the 4 bytes at 0x08C9C45C when the name is 0x08C9C460, otherwise the name formatted
// by func_08B3767C into a 0x80-byte buffer with 0x08C9C478, or with 0x08C9C470 and func_08B48CFC(0x08D6950C) when count is
// 1 or args->+4's virtual slot 0x3C is nonzero (func_08A5BB7C(0x08C9BD48) for a null object); func_08A6D2D4(temp,
// &string) of it builds a value object that goes to target.
inline void record_name(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t getter) {
    const std::uint32_t target = ctx.gpr[4];
    const std::uint32_t count = ctx.gpr[5];
    const std::uint32_t args = ctx.gpr[6];
    if (signed_of(count) <= 0) return;
    GuestFrame frame(ctx, 0x230u);
    const std::uint32_t record = frame.at(0x90u);
    const std::uint32_t buffer = frame.at(0xCu);
    call_set(rt, ctx, 0x0893600Cu, {record});
    const std::uint32_t low = call_set(rt, ctx, 0x0883B848u, {args});
    call_set(rt, ctx, 0x08935B10u, {record, ctx.gpr[5], low, ctx.gpr[3]});
    const std::uint32_t name = call_set(rt, ctx, getter, {record});
    if (call_set(rt, ctx, 0x08B35FD8u, {name, 0x08C9C460u}) == 0u) {
        for (std::uint32_t offset = 0u; offset < 4u; ++offset) put8(rt, buffer + offset, byte_u(rt, 0x08C9C45Cu + offset));
    } else {
        bool numbered = count == 1u;
        if (!numbered) {
            const std::uint32_t object = word(rt, args + 4u);
            if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
            numbered = call_virtual_at(rt, ctx, object, 0x3Cu, {object}) != 0u;
        }
        if (numbered) {
            const std::uint32_t number = call_set(rt, ctx, 0x08B48CFCu, {0x08D6950Cu});
            call_set(rt, ctx, 0x08B3767Cu, {buffer, 0x80u, 0x08C9C470u, name, number});
        } else {
            call_set(rt, ctx, 0x08B3767Cu, {buffer, 0x80u, 0x08C9C478u, name});
        }
    }
    const std::uint32_t text = frame.at(4u);
    const std::uint32_t temporary = frame.at(8u);
    call_set(rt, ctx, 0x08B85EB8u, {text, buffer, frame.at(1u)});
    call_set(rt, ctx, 0x08A6D2D4u, {temporary, text});
    keep_temporary(rt, ctx, target, temporary);
    release_string(rt, ctx, text, 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    call_set(rt, ctx, 0x08932448u, {record});
}

// The original's unsigned-to-float conversion: halves a value with the top bit set (keeping the low bit) and doubles
// the converted result.
inline float unsigned_to_float(std::uint32_t value) {
    if (signed_of(value) >= 0) return static_cast<float>(signed_of(value));
    const float half = static_cast<float>(signed_of((value >> 1) | (value & 1u)));
    return half + half;
}

} // namespace hot_batch_112
} // namespace gt::game

#define HOT112(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_112::name, gt::ReturnKind::kind)
// HOT112(0x088FEFC0u, func_088FEFC0, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x0894419Cu, func_0894419C, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x08C3D12Cu, func_08C3D12C, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x0885C3C8u, func_0885C3C8, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x088D57A0u, func_088D57A0, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x08AC9B54u, func_08AC9B54, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x08C4B5C8u, func_08C4B5C8, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x08AF5164u, func_08AF5164, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x08AAC96Cu, func_08AAC96C, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x08B196B8u, func_08B196B8, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x08B67C70u, func_08B67C70, Float);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x089ABDCCu, func_089ABDCC, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x08978950u, func_08978950, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x08ABEAECu, func_08ABEAEC, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x08AFF62Cu, func_08AFF62C, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x088F0064u, func_088F0064, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x08AB7754u, func_08AB7754, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x088FB728u, func_088FB728, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x088BDA50u, func_088BDA50, Float);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x08B05DC4u, func_08B05DC4, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x0880DE48u, func_0880DE48, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT112(0x0888D3D0u, func_0888D3D0, Word);  // batch 112: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
