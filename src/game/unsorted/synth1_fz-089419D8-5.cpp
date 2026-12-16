// New batch, main session 245: functions the recompiler emitted that no src/ file defines or registers. Written by
// hand from `tools/disasm` as structured C; a draft batch, not yet verified by the differential gate. The helpers below
// cover the shapes it repeats: a guest call that leaves v0/v1/f0 as the callee leaves them, the byte readers, and the
// frame guard for the callee-saved floats.
//
// Input shapes (the gate's synthetic generator needs them; see /tmp/claude-1000/shapes_main245.txt): 0x089419D8 writes
// a 0x60-byte section and reads a 0x18-byte record, 0x08AA6E38 reads a cursor word and walks the byte string it points
// at, 0x08B137E0 walks the record array at +0x2D4 of a large section (its record count at +0x4D4 is past the 1024-byte
// shape cap, so most synthetic inputs end in the same fault as the original and are simply not comparable).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_245_s1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s16 = std::int16_t;
using s8 = std::int8_t;
using GuestResult = gt::GuestResult;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them (a callee that never writes v0 hands the caller's value on).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments in $f12-$f19.
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lbu` / `lhu` / `lh` / `seb` widen a loaded field the way the instruction does.
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
s16 half_s(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<s8>(value))); }

// $f20 and $f22 are callee-saved: the body sets them where the original does and the caller's values come back at exit.
class SavedFloats {
public:
    SavedFloats(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(0u) {
        for (const unsigned reg : registers) {
            saved_[count_] = ctx.fpr[reg];
            indexes_[count_] = reg;
            ++count_;
        }
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < count_; ++i) ctx_.fpr[indexes_[i]] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[8]{};
    unsigned indexes_[8]{};
    unsigned count_;
};

// The flag word the two vector writers check (0x08CDE508 + 0x14D); nonzero stores the vectors straight.
constexpr u32 kVectorFlagBase = 0x08CDE508u;

// 0x089419D8 (a0 = the section to fill, a1 = the packed record, a2 = a percentage byte, a3 = the mode, t0 = a config
// object, f12 = a scale): fills the section's twelve parameters. In modes 1 and 3 the first value is the halfword at
// +0x12 through 0x0895EDD8 (fourth and fifth float arguments), otherwise the halfword at +0x10 times 980, scaled by
// the byte's percentage twice. 0x089416B8 turns the byte into the second scale. Modes 1 and 2 read two more halves as
// spline weights (0x0895EE04); every other mode reads four bytes (0x089416D4). Each pair of vectors then goes through
// 0x08941750, and with the flag at 0x08CDE655 set it is stored into the section as is, otherwise 0x08941784 writes it
// (a0-a2 point at the three x/y/z words, a3 is the config object, t0 the axis table).
void func_089419D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 percentage = ctx.gpr[6] & 0xFFu;
    const s32 mode = static_cast<s32>(ctx.gpr[7]);
    const u32 config = ctx.gpr[8];
    GuestFrame frame(ctx, 0x70u);
    // The prologue's register saves (the epilogue reloads them from these words).
    put(rt, frame.at(0x3Cu), ctx.gpr[19]);
    put(rt, frame.at(0x4Cu), ctx.gpr[23]);
    put_float(rt, frame.at(0x64u), ctx.fpr[21]);
    put(rt, frame.at(0x38u), ctx.gpr[18]);
    put(rt, frame.at(0x34u), ctx.gpr[17]);
    put(rt, frame.at(0x30u), ctx.gpr[16]);
    put_float(rt, frame.at(0x60u), ctx.fpr[20]);
    put(rt, frame.at(0x50u), ctx.gpr[31]);
    put(rt, frame.at(0x48u), ctx.gpr[22]);
    put(rt, frame.at(0x44u), ctx.gpr[21]);
    put(rt, frame.at(0x40u), ctx.gpr[20]);
    put_float(rt, frame.at(0x68u), ctx.fpr[22]);
    ctx.fpr[21] = ctx.fpr[12];
    ctx.fpr[20] = psp_mul(static_cast<float>(percentage), 0.01f);
    // The original reads +0x12 only for modes 1 and 3.
    s16 first = 0;
    if (mode == 1 || mode == 3) {
        first = half_s(rt, record + 0x12u);
    }
    if ((mode == 1 || mode == 3) && first > 0) {
        ctx.fpr[13] = ctx.fpr[20];
        ctx.fpr[14] = static_cast<float>(first) / 100.0f;
        call_keepf(rt, ctx, 0x0895EDD8u, {frame.at(0x28u), frame.at(0x2Cu)},
                   {ctx.fpr[12], ctx.fpr[13], ctx.fpr[14]});
        put_float(rt, output + 0x14u, float_at(rt, frame.at(0x2Cu)));
    } else {
        const s16 other = half_s(rt, record + 0x10u);
        const float scaled = psp_mul(ctx.fpr[20], psp_mul(static_cast<float>(other), 980.0f));
        put_float(rt, output + 0x14u, psp_mul(scaled, ctx.fpr[20]));
    }
    const float scale = call_keepf(rt, ctx, 0x089416B8u, {percentage}, {}).f0;
    ctx.fpr[22] = scale;
    const bool spline = (static_cast<u32>(mode) - 1u) < 2u;
    bool vectors_from_floats = false;
    if (spline) {
        const s16 high = half_s(rt, record + 0x14u);
        if (high > 0) {
            const s16 second_angle = half_s(rt, record + 0x16u);
            if (second_angle > 0) {
                // The vector helper takes the two angles as a percentage (the divisor sits in $f14's delay slot).
                ctx.fpr[14] = ctx.fpr[20];
                ctx.fpr[15] = static_cast<float>(high) / 100.0f;
                ctx.fpr[16] = static_cast<float>(second_angle) / 100.0f;
                ctx.fpr[13] = float_at(rt, output + 0x14u);
                call_keepf(rt, ctx, 0x0895EE04u,
                           {frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u),
                            frame.at(0x24u)},
                           {ctx.fpr[12], ctx.fpr[13], ctx.fpr[14], ctx.fpr[15], ctx.fpr[16]});
                // The first vector is the last two outputs and the middle two, in the section's own order.
                put_float(rt, frame.at(0x0u), float_at(rt, frame.at(0x20u)));
                put_float(rt, frame.at(0x4u), float_at(rt, frame.at(0x24u)));
                put_float(rt, frame.at(0x8u), float_at(rt, frame.at(0x10u)));
                put_float(rt, frame.at(0xCu), float_at(rt, frame.at(0x18u)));
                vectors_from_floats = true;
            }
        }
    }
    if (!vectors_from_floats) {
        call_keepf(rt, ctx, 0x089416D4u,
                   {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu), byte_u(rt, record + 4u),
                    byte_u(rt, record + 5u), byte_u(rt, record + 6u), byte_u(rt, record + 7u)},
                   {});
    }
    // First vector pair: 0x08941750 pairs the four words at sp+0 / +8 / +4 / +C, then either they are stored or the
    // axis-table writer fills the section's words.
    call_keepf(rt, ctx, 0x08941750u, {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu)},
               {ctx.fpr[20], scale});
    ctx.gpr[2] = kVectorFlagBase;
    ctx.gpr[3] = byte_u(rt, kVectorFlagBase + 0x14Du);
    if (ctx.gpr[3] != 0u) {
        put_float(rt, output + 0x18u, float_at(rt, frame.at(0x0u)));
        put_float(rt, output + 0x1Cu, float_at(rt, frame.at(0x8u)));
        put_float(rt, output + 0x20u, float_at(rt, frame.at(0x4u)));
        put_float(rt, output + 0x24u, float_at(rt, frame.at(0xCu)));
    } else {
        call_keepf(rt, ctx, 0x08941784u,
                   {output + 0x18u, output + 0x1Cu, output + 0x20u, config, 0x08CA2288u},
                   {float_at(rt, frame.at(0x0u)), float_at(rt, frame.at(0x8u)), float_at(rt, frame.at(0x4u)),
                    float_at(rt, frame.at(0xCu))});
    }
    if (vectors_from_floats) {
        put_float(rt, frame.at(0x0u), float_at(rt, frame.at(0x20u)));
        put_float(rt, frame.at(0x4u), float_at(rt, frame.at(0x24u)));
        put_float(rt, frame.at(0x8u), float_at(rt, frame.at(0x14u)));
        put_float(rt, frame.at(0xCu), float_at(rt, frame.at(0x1Cu)));
    } else {
        call_keepf(rt, ctx, 0x089416D4u,
                   {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu), byte_u(rt, record + 8u),
                    byte_u(rt, record + 9u), byte_u(rt, record + 0xAu), byte_u(rt, record + 0xBu)},
                   {});
    }
    call_keepf(rt, ctx, 0x08941750u, {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu)},
               {ctx.fpr[20], scale});
    ctx.gpr[2] = kVectorFlagBase;
    ctx.gpr[3] = byte_u(rt, kVectorFlagBase + 0x14Du);
    if (ctx.gpr[3] != 0u) {
        put_float(rt, output + 0x28u, float_at(rt, frame.at(0x0u)));
        put_float(rt, output + 0x2Cu, float_at(rt, frame.at(0x8u)));
        put_float(rt, output + 0x30u, float_at(rt, frame.at(0x4u)));
        put_float(rt, output + 0x34u, float_at(rt, frame.at(0xCu)));
    } else {
        call_keepf(rt, ctx, 0x08941784u,
                   {output + 0x28u, output + 0x2Cu, output + 0x30u, config, 0x08CA2290u},
                   {float_at(rt, frame.at(0x0u)), float_at(rt, frame.at(0x8u)), float_at(rt, frame.at(0x4u)),
                    float_at(rt, frame.at(0xCu))});
    }
    // The three scalar parameters: the two percentage bytes times 10 and the third times 10000, each scaled by 9.8.
    put(rt, output + 0x38u, 0u);
    put(rt, output + 0x50u, 0u);
    rt.memory().store8(output + 0x5Cu, 0u);
    constexpr float kTen = 10.0f;
    constexpr float kGravity = 9.8f;
    put_float(rt, output + 0x38u,
              psp_mul(psp_mul(static_cast<float>(byte_u(rt, record + 1u)), kTen), kGravity));
    // The original loads this byte once; the stores at +0x3C and +0x48 may alias it, so $v0 keeps this value.
    const u32 second_byte = byte_u(rt, record + 2u);
    put_float(rt, output + 0x3Cu, psp_mul(psp_mul(static_cast<float>(second_byte), 10000.0f), kGravity));
    put_float(rt, output + 0x48u,
              psp_mul(psp_mul(static_cast<float>(byte_u(rt, record + 0xDu)), kTen), kGravity));
    ctx.gpr[2] = second_byte;
    // The epilogue reloads ra and s0-s7 from the frame.
    ctx.gpr[31] = word(rt, frame.at(0x50u));
    ctx.gpr[23] = word(rt, frame.at(0x4Cu));
    ctx.gpr[22] = word(rt, frame.at(0x48u));
    ctx.gpr[21] = word(rt, frame.at(0x44u));
    ctx.gpr[20] = word(rt, frame.at(0x40u));
    ctx.gpr[19] = word(rt, frame.at(0x3Cu));
    ctx.gpr[18] = word(rt, frame.at(0x38u));
    ctx.gpr[17] = word(rt, frame.at(0x34u));
    ctx.gpr[16] = word(rt, frame.at(0x30u));
    ctx.fpr[22] = float_at(rt, frame.at(0x68u));
    ctx.fpr[21] = float_at(rt, frame.at(0x64u));
    ctx.fpr[20] = float_at(rt, frame.at(0x60u));
}

// 0x08AA6E38 (a0 = a flag byte: zero takes the signed form, anything else the unsigned one; a1 = the format
// character; a2 = the reader's cursor word; a3 = a word holding the destination object): reads the value the character
// asks for out of the byte stream the cursor points at (B/b one byte, s two, i/f four, l/d eight, big-endian across the
// bytes), formats it into a temporary string object on the frame and appends that to the destination's vector at
// +0x14. Every formatter is picked by the character (0x08AB19B0 unsigned byte, 0x08A960C0 signed byte, 0x08AB022C
// unsigned half, 0x08A7334C signed half, 0x08A5FA8C int, 0x08A5DEE8 64-bit, 0x08A85B1C unsigned, 0x08A87EEC float,
// 0x08A8B098 another 64-bit); the temporary is released after the append. With the append room exhausted the vector
// grows through 0x08B8A03C, else the write pointer advances.

// 0x08B137E0 (a0 = the section, a1 = a key, a2 = a class byte): finds the key among the 8-byte records at +0x2D4
// (count at +0x4D4, the key being the halfword at record+4) by bubbling the matching record into order (the class
// bytes at record+6/+7 through 0x08B1205C decide); when it is absent, allocates the record's buffer for the key's
// range (the halfword pair at word(+0x248)[2*key] / [2*key+1], 64 bytes each) through 0x08B2BFDC, dropping the last
// record while that fails, finds the insertion point by the class bytes and stores the record. The buffer's answer
// from 0x08B2C1C0 is returned, and 0x08B2C1C0's argument (the record) is left at +0x2D0.

// 0x08908A14 (a0 = the output object, a1 = a path object whose word at +0x98 is the node list, a2 = the control
// array of six floats: four values at 0,4,8,0xC and their weights at 0xC,0x10,0x14, i.e. four (value, rate) pairs).
// 0x08908260 fills sp+0/sp+4 with two parameters (the path object at +0x20, the control array, the two outputs).
// The frame holds a table of 24-byte records from sp+8, each {node, parent level, step, value[3]}: levels 0 and 1
// are seeded with the two interpolations of the control array's first and last pair, then the loop walks the node
// list. A node's low two bits pick which of the four stencils it uses (0 ends the branch and asks 0x0890835C
// whether to accept it, storing the node's offset at a0+0x34); the stencil is evaluated (the node's value at +4
// against the four values and weights), the result pushed as a new level, and the walk either follows the node's
// +8 link or backtracks to the record's saved node and parent level. The return is 1 when a branch was accepted and
// 0 when the list is exhausted.
} // namespace
} // namespace new_batch_main_245_s1
} // namespace gt::game

#define NEW245(address, name) GT_DECOMP(address, gt::game::new_batch_main_245_s1::name, gt::ReturnKind::Word)
NEW245(0x089419D8u, func_089419D8);
