// New batch 56 (big functions): 0x0896E614, an Adhoc native on a record whose +0x80 block holds four 16-bit values
// (a0 = result slot, a1 = a Ref holding self, a2 = argc, a3 = argv). Drafted by the equivalence fuzzer, checked
// against the asm; reachable in the synthetic gate through a hand-built Adhoc object graph
// (config/synth_corpus/0896E614.txt).
//
// With no argument it reads the four values (0x08966B20), builds a four-element array from them (0x08A98C1C, one
// 0x08A85B1C number object per element) and hands the array back in the result slot. With one argument, an array of
// exactly four numbers, it takes each element's slot 0x3C and sets the four values (0x089668D8). Any other argument
// count only releases the temporaries.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0896E614 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 after a call are what the next instruction sees.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
// The same for callees that take floats in $f12-$f19.
inline GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                              std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` (the callee starts with v0 = its own address).
inline GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                                std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_keep(rt, ctx, ctx.gpr[2], arguments);
}

// s0-s7, $fp and f20 are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
        saved_f20_ = ctx.fpr[20];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
        ctx_.fpr[20] = saved_f20_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
    float saved_f20_;
};

constexpr u32 kValueCtor = 0x08A85B1Cu;     // (slot, value): a number object into the slot
constexpr u32 kValueMove = 0x08A5BAD8u;     // (holder, source object)
constexpr u32 kValueRelease = 0x08A5B9ECu;  // (slot)
constexpr u32 kNullObject = 0x08A5BB7Cu;    // (message)

// One element assignment: the temporary is built from the value, the element takes the temporary's object unless
// it is the temporary itself, and the temporary is released.
void assign_element(Runtime &rt, AllegrexContext &ctx, u32 element, u32 slot, u32 value) {
    call_keep(rt, ctx, kValueCtor, {slot, value});
    const u32 temporary = word(rt, slot);
    if (element != slot) call_keep(rt, ctx, kValueMove, {element, temporary});
    call_keep(rt, ctx, kValueRelease, {slot});
}

void func_0896E614(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];                 // s2
    const u32 handed = ctx.gpr[5];
    const s32 mode = static_cast<s32>(ctx.gpr[6]);   // s0
    const u32 source = ctx.gpr[7];              // s1
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    const u32 object_slot = frame.at(0x10u);    // s3
    const u32 vector_slot = frame.at(0x24u);    // s4 (set once the modes need it)
    ctx.gpr[19] = object_slot;
    ctx.gpr[18] = out;
    ctx.gpr[17] = source;
    call_keep(rt, ctx, 0x08969244u, {object_slot, handed});
    ctx.gpr[2] = 1u;
    if (mode == 0) {
        const u32 object = word(rt, object_slot);   // s0
        ctx.gpr[16] = object;
        if (object == 0u) call_keep(rt, ctx, kNullObject, {0x08CA2880u});
        call_keep(rt, ctx, 0x08966B20u, {object, frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u)});
        ctx.gpr[20] = vector_slot;
        call_keep(rt, ctx, 0x08A98C1Cu, {vector_slot, 4u});
        // the vector's storage pointer is read before each assignment's calls
        assign_element(rt, ctx, word(rt, word(rt, vector_slot) + 0x14u) + 0x0u, frame.at(0x0Cu), word(rt, frame.at(0x14u)));
        assign_element(rt, ctx, word(rt, word(rt, vector_slot) + 0x14u) + 0x4u, frame.at(0x08u), word(rt, frame.at(0x18u)));
        assign_element(rt, ctx, word(rt, word(rt, vector_slot) + 0x14u) + 0x8u, frame.at(0x04u), word(rt, frame.at(0x1Cu)));
        assign_element(rt, ctx, word(rt, word(rt, vector_slot) + 0x14u) + 0xCu, frame.at(0x00u), word(rt, frame.at(0x20u)));
        if (out != vector_slot) call_keep(rt, ctx, kValueMove, {out, word(rt, vector_slot)});
        call_keep(rt, ctx, kValueRelease, {vector_slot});
    } else if (mode == 1) {
        ctx.gpr[20] = vector_slot;
        call_keep(rt, ctx, 0x08A98674u, {vector_slot, source});
        const u32 vector = word(rt, vector_slot);
        ctx.gpr[16] = vector;
        if (vector == 0u) call_keep(rt, ctx, kNullObject, {0x08CA2ADCu});
        const u32 begin = word(rt, vector + 0x14u);
        const u32 end = word(rt, vector + 0x18u);
        if ((static_cast<s32>(end - begin) >> 2) == 4) {
            const u32 object = word(rt, object_slot);   // s5
            ctx.gpr[21] = object;
            if (object == 0u) call_keep(rt, ctx, kNullObject, {0x08CA2880u});
            u32 answers[4] = {0u, 0u, 0u, 0u};
            for (u32 index = 0u; index < 4u; ++index) {
                const u32 element = word(rt, word(rt, word(rt, vector_slot) + 0x14u) + 4u * index);
                ctx.gpr[16] = element;
                if (element == 0u) call_keep(rt, ctx, kNullObject, {0x08CA2878u});
                answers[index] = call_virtual(rt, ctx, element, 0x3Cu, {element}).v0;
            }
            call_keep(rt, ctx, 0x089668D8u, {object, answers[0], answers[1], answers[2], answers[3]});
        }
        call_keep(rt, ctx, kValueRelease, {vector_slot});
    }
    call_keep(rt, ctx, kValueRelease, {object_slot});
}

} // namespace
} // namespace big_0896E614
} // namespace gt::game

GT_DECOMP(0x0896E614u, gt::game::big_0896E614::func_0896E614, gt::ReturnKind::Word);
