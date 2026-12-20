// New batch 56 (big functions): 0x089EEA4C = MGraphFace::changePoints (Adhoc native, registrar 0x383108): a1 = the
// face's holder, a2 = the argument count, a3 = the argument array. The face's own list (count at +0x264, 8-byte
// points at +0x268) is copy-assigned from argv[0], an array of two-number arrays (each point takes element[0] and
// element[1]), starting at the index argv[1] answers through vtable slot 0x3C (fewer than two arguments mean index
// 0); the copy never passes the face's own point count. It ends with 0x089EDEDC, which rebuilds the segment
// lengths (+0xA68 flag, +0xA6C distances). a0 (the native's result holder) is not touched.
// Drafted by the equivalence fuzzer, checked against the asm; reachable in the synthetic gate through a hand-built
// Adhoc object graph (config/synth_corpus/089EEA4C.txt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089EEA4C {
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

// The release build's `assert(holder)` (0x08A5BB7C): a null holder keeps going, as the original does.
void check_holder(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 message) {
    if (holder == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {message});
}
constexpr u32 kEmptyHolderCheck = 0x08CA7EB4u;
constexpr u32 kObjectCheck = 0x08CA7F04u;
constexpr u32 kElementCheck = 0x08CA7E0Cu;
constexpr u32 kHolderDestroy = 0x08A5B9ECu;

void func_089EEA4C(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = static_cast<s32>(ctx.gpr[6]);   // s2
    const u32 arguments = ctx.gpr[7];                  // s3
    const u32 self_ref = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[18] = static_cast<u32>(count);
    ctx.gpr[19] = arguments;
    call_keep(rt, ctx, 0x089EE140u, {frame.at(0xCu), self_ref});
    if (count > 0) {
        const u32 face = word(rt, frame.at(0xCu));    // s1
        ctx.gpr[17] = face;
        check_holder(rt, ctx, face, kEmptyHolderCheck);
        call_keep(rt, ctx, 0x08A98674u, {frame.at(0x10u), arguments});
        const u32 array = word(rt, frame.at(0x10u));  // s0
        ctx.gpr[16] = array;
        check_holder(rt, ctx, array, kObjectCheck);
        const u32 list = face + 0x268u;               // s7
        ctx.gpr[23] = list;
        const s32 points = static_cast<s32>(word(rt, array + 0x18u) - word(rt, array + 0x14u)) >> 2;   // s6
        ctx.gpr[22] = static_cast<u32>(points);
        u32 first = 0u;                               // s4
        if (count >= 2) {
            const u32 index_holder = word(rt, arguments + 4u);
            check_holder(rt, ctx, index_holder, kElementCheck);
            first = call_virtual(rt, ctx, index_holder, 0x3Cu, {index_holder}).v0;
        }
        ctx.gpr[20] = first;
        const u32 face_again = word(rt, frame.at(0xCu));
        check_holder(rt, ctx, face_again, kEmptyHolderCheck);
        const u32 total = word(rt, face_again + 0x264u);   // s5
        ctx.gpr[21] = total;
        if (points > 0 && static_cast<s32>(first) < static_cast<s32>(total)) {
            const u32 room = total - first;
            const u32 element_out = frame.at(8u);
            const u32 pair_out = frame.at(0x14u);
            for (u32 index = 0u;; ++index) {
                if (index == room) break;
                const u32 holder = word(rt, frame.at(0x10u));
                check_holder(rt, ctx, holder, kObjectCheck);
                call_virtual(rt, ctx, holder, 0x84u, {element_out, holder, index});
                call_keep(rt, ctx, 0x08A98674u, {pair_out, element_out});
                call_keep(rt, ctx, kHolderDestroy, {element_out});

                const u32 pair = word(rt, pair_out);
                check_holder(rt, ctx, pair, kObjectCheck);
                call_virtual(rt, ctx, pair, 0x84u, {frame.at(4u), pair, 0u});
                u32 number = word(rt, frame.at(4u));
                check_holder(rt, ctx, number, kElementCheck);
                const float at_zero = call_virtual(rt, ctx, number, 0x54u, {number}).f0;
                ctx.fpr[20] = at_zero;

                const u32 pair_again = word(rt, pair_out);
                check_holder(rt, ctx, pair_again, kObjectCheck);
                call_virtual(rt, ctx, pair_again, 0x84u, {frame.at(0u), pair_again, 1u});
                number = word(rt, frame.at(0u));
                check_holder(rt, ctx, number, kElementCheck);
                const float at_one = call_virtual(rt, ctx, number, 0x54u, {number}).f0;

                const u32 out = list + (index + first) * 8u;
                put_float(rt, out + 4u, at_one);
                put_float(rt, out, at_zero);
                call_keep(rt, ctx, kHolderDestroy, {frame.at(0u)});
                call_keep(rt, ctx, kHolderDestroy, {frame.at(4u)});
                call_keep(rt, ctx, kHolderDestroy, {pair_out});
                if (points == static_cast<s32>(index + 1u)) break;
            }
        }
        call_keep(rt, ctx, kHolderDestroy, {frame.at(0x10u)});
    }

    const u32 face = word(rt, frame.at(0xCu));   // s1
    u32 face_final = face;                        // s0
    if (face == 0u) {
        check_holder(rt, ctx, face, kEmptyHolderCheck);
        face_final = word(rt, frame.at(0xCu));
    }
    if (face_final == 0u) check_holder(rt, ctx, face_final, kEmptyHolderCheck);
    call_keep(rt, ctx, 0x089EDEDCu, {face, word(rt, face_final + 0x264u)});
    call_keep(rt, ctx, kHolderDestroy, {frame.at(0xCu)});
}

} // namespace
} // namespace big_089EEA4C
} // namespace gt::game

GT_DECOMP(0x089EEA4Cu, gt::game::big_089EEA4C::func_089EEA4C, gt::ReturnKind::Void);
