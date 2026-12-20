// New batch 56 (big functions): 0x08A3C6B8, an Adhoc native (a0 = result slot, unused; a1 = a Ref holding self;
// a2 = the tag / argc; a3 = argv). Drafted by the equivalence fuzzer and checked against the asm; made reachable by
// the synthetic gate with a hand-built Adhoc object (config/synth_corpus/08A3C6B8.txt).
//
// a1 goes to the cast 0x08A3A9D0(sp+0xC, a1) which leaves the object in the holder at sp+0xC (null: the error
// 0x08A5BB7C). Its kind (+0x1C, 0x08A3A310), size byte (+0x24, 0x08A3A318) and value (+0x20, 0x08A3A320) are read;
// the tag (a2) then picks which of the argv members replace them (1 none, 2 the +4 member's slot 0x3C, 3 also the
// +8 member's slot 0x30, 4 also the +0xC member's slot 0x54). Tags <= 0 and > 4 skip the naming step. The naming
// step turns argv[0] into a string (its slot 0xC), assigns it to the destination string at sp+8 and calls
// 0x08A3A5BC(object, string, kind, size, f12 = value). Both strings are released, then the holder.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A3C6B8 {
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

// One member of the payload, read through its vtable (asserted non-null).
GuestResult call_member(Runtime &rt, AllegrexContext &ctx, u32 payload, u32 offset, u32 slot) {
    u32 object = word(rt, payload + offset);   // s0
    ctx.gpr[16] = object;
    if (object == 0u) {
        call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAD518u});
        object = word(rt, payload + offset);
        ctx.gpr[16] = object;
    }
    return call_virtual(rt, ctx, object, slot, {object});
}

// Release a temporary string: its block starts 0xC bytes before the text (0x08D74FD0 + 0xC is the empty sentinel),
// 0x08B60804 answers whether it is still shared, and 0x08B8542C frees it otherwise.
void release_text(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 frame_base) {
    const u32 text = word(rt, slot);
    if (text - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call_keep(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_keep(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame_base});
}

void func_08A3C6B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument1 = ctx.gpr[5];
    const u32 tag = ctx.gpr[6];              // s2
    const u32 payload = ctx.gpr[7];          // s3
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    const u32 holder = frame.at(0xCu);       // s7
    ctx.gpr[23] = holder;
    ctx.gpr[21] = 0x08D74FD0u;               // s5
    ctx.gpr[18] = tag;
    ctx.gpr[19] = payload;
    put(rt, frame.at(8u), 0x08D74FD0u + 0xCu);   // the `jal`'s delay slot: the empty string
    call_keep(rt, ctx, 0x08A3A9D0u, {holder, argument1, tag, payload});
    u32 object = word(rt, holder);           // s0
    u32 copy = object;                       // s1 (the `bnez s0`'s delay slot): the value from before the reload
    ctx.gpr[17] = copy;
    if (object == 0u) {
        call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAD544u});
        object = word(rt, holder);
    }
    const u32 kind0 = call_keep(rt, ctx, 0x08A3A310u, {copy}).v0;   // s4: word(object + 0x1C)
    ctx.gpr[20] = kind0;
    copy = object;                           // s1 again, before the second reload
    ctx.gpr[17] = copy;
    if (object == 0u) {
        call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAD544u});
        object = word(rt, holder);
    }
    const u32 size0 = call_keep(rt, ctx, 0x08A3A318u, {copy}).v0;   // s6: byte(object + 0x24)
    ctx.gpr[22] = size0;
    if (object == 0u) {
        call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAD544u});
        object = word(rt, holder);
    }
    const float value0 = call_keep(rt, ctx, 0x08A3A320u, {object}).f0;   // f20: float(object + 0x20)
    ctx.fpr[20] = value0;
    u32 kind = kind0;                        // s4
    u32 size_byte = size0;                   // s6
    float value = value0;                    // f20
    bool name_it = true;
    switch (tag) {
    case 1u:
        break;
    case 2u:
        kind = call_member(rt, ctx, payload, 4u, 0x3Cu).v0;
        break;
    case 3u:
        size_byte = call_member(rt, ctx, payload, 8u, 0x30u).v0 & 0xFFu;
        kind = call_member(rt, ctx, payload, 4u, 0x3Cu).v0;
        break;
    case 4u:
        value = call_member(rt, ctx, payload, 0xCu, 0x54u).f0;
        size_byte = call_member(rt, ctx, payload, 8u, 0x30u).v0 & 0xFFu;
        kind = call_member(rt, ctx, payload, 4u, 0x3Cu).v0;
        break;
    default:
        name_it = false;
        break;
    }
    if (name_it) {
        u32 member = word(rt, payload);      // s1
        ctx.gpr[17] = member;
        if (member == 0u) {
            call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAD518u});
            member = word(rt, payload);
            ctx.gpr[17] = member;
        }
        const u32 table = word(rt, member);
        ctx.gpr[2] = table;                  // v0 at the `jalr`: the bnel's delay slot loads it
        call_keep(rt, ctx, word(rt, table + 0xCu), {frame.at(4u), member});
        call_keep(rt, ctx, 0x08B855E0u, {frame.at(8u), frame.at(4u)});
        release_text(rt, ctx, frame.at(4u), frame.at(1u));   // the a1 the original passes is sp + 1
        u32 current = word(rt, holder);
        ctx.gpr[16] = current;
        if (current == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAD544u});  // no re-read here in the asm
        call_keepf(rt, ctx, 0x08A3A5BCu, {current, word(rt, frame.at(8u)), kind, size_byte}, {value});
    }
    // Both paths end here: the holder and the destination string go.
    call_keep(rt, ctx, 0x08A5B9ECu, {holder});
    release_text(rt, ctx, frame.at(8u), frame.at(0u));
}

} // namespace
} // namespace big_08A3C6B8
} // namespace gt::game

GT_DECOMP(0x08A3C6B8u, gt::game::big_08A3C6B8::func_08A3C6B8, gt::ReturnKind::Word);
