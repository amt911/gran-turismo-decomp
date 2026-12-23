// New batch 56 (big functions): 0x08A79DD4, "get or insert" on a map held at self + 0x10 (a Ref-valued
// std::map<u32, Ref> whose header is built on first use). a0 = the map's owner, a1 = the result Ref slot,
// a2 = a pointer to the key, a3 = a pointer to the source Ref. Drafted by the equivalence fuzzer, checked against the
// asm; reachable in the synthetic gate through hand-built maps and objects (config/synth_corpus/08A79DD4.txt).
//
// An existing key copies the node's object into the result slot (through the object's slot 0x60 when its slot 0x28
// answers, else by a plain Ref assignment); a missing key leaves the slot empty. Only an empty result lets the
// insert run: the value comes from the source object (slot 0xCC when its slot 0xC8 answers, else its slot 0x60) and
// is stored under the key in a new node (0x08C25E64).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A79DD4 {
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

void require(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
}

void func_08A79DD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];     // s3
    const u32 holder = ctx.gpr[5];   // s5
    const u32 key = ctx.gpr[6];      // s6
    const u32 source = ctx.gpr[7];   // s4
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[19] = self;
    ctx.gpr[21] = holder;
    ctx.gpr[22] = key;
    ctx.gpr[20] = source;
    // The result slot takes the object an output Ref holds, then the Ref goes.
    const auto take_output = [&](u32 temporary) {
        if (holder != temporary) call_keep(rt, ctx, 0x08A5BAD8u, {holder, word(rt, temporary)});
        call_keep(rt, ctx, 0x08A5B9ECu, {temporary});
    };
    // `object`'s slot 0x60 fills a temporary Ref with a copy of the object.
    const auto copy_via_virtual = [&](u32 object, u32 temporary) {
        call_virtual(rt, ctx, object, 0x60u, {temporary, object});
        take_output(temporary);
    };
    const u32 tree = word(rt, self + 0x10u);
    if (tree == 0u) {
        const u32 temporary = frame.at(0x08u);
        call_keep(rt, ctx, 0x08A76AA0u, {temporary});
        take_output(temporary);
    } else {
        const u32 node = call_keep(rt, ctx, 0x08C25C78u, {tree, key}).v0;
        ctx.gpr[17] = node;
        if (word(rt, self + 0x10u) + 4u == node) {
            const u32 temporary = frame.at(0x0Cu);
            call_keep(rt, ctx, 0x08A76AA0u, {temporary});
            take_output(temporary);
        } else {
            const u32 object = word(rt, node + 0x14u);
            bool through_virtual = false;
            if (object != 0u) {
                require(rt, ctx, object);
                through_virtual = call_virtual(rt, ctx, object, 0x28u, {object}).v0 != 0u;
            }
            if (through_virtual) {
                const u32 target = word(rt, node + 0x14u);
                require(rt, ctx, target);
                copy_via_virtual(target, frame.at(0x10u));
            } else if (holder != node + 0x14u) {
                call_keep(rt, ctx, 0x08A5BAD8u, {holder, word(rt, node + 0x14u)});
            }
        }
    }
    const u32 value = word(rt, holder);
    ctx.gpr[2] = value;
    if (value != 0u) return;
    u32 item = word(rt, source);
    ctx.gpr[16] = item;
    if (item == 0u) return;
    if (word(rt, self + 0x10u) == 0u) {
        const u32 header = call_keep(rt, ctx, 0x08A5BC20u, {0x240u, 4u}).v0;
        const u32 end = header + 4u;
        put(rt, header + 0x10u, end);
        put(rt, header + 0x14u, 0u);
        put(rt, header + 0x04u, 0u);
        put(rt, header + 0x08u, 0u);
        put(rt, header + 0x0Cu, end);
        put(rt, self + 0x10u, header);
        item = word(rt, source);
        ctx.gpr[16] = item;
    }
    require(rt, ctx, item);
    if (call_virtual(rt, ctx, item, 0xC8u, {item}).v0 != 0u) {
        const u32 object = word(rt, source);
        ctx.gpr[16] = object;
        require(rt, ctx, object);
        call_virtual(rt, ctx, object, 0xCCu, {object, holder, 0u, 0u});
    } else {
        const u32 object = word(rt, source);
        ctx.gpr[16] = object;
        require(rt, ctx, object);
        copy_via_virtual(object, frame.at(0x04u));
    }
    const u32 current = word(rt, self + 0x10u);   // s4
    ctx.gpr[20] = current;
    const u32 hint = call_keep(rt, ctx, 0x08C25AF4u, {current, key}).v0;   // s3
    ctx.gpr[19] = hint;
    u32 node = hint;                                                          // s2
    if (hint == current + 4u || word(rt, key) < word(rt, hint + 0x10u)) {
        const u32 empty = frame.at(0x00u);
        const u32 symbol = frame.at(0x14u);
        const u32 copy = frame.at(0x18u);
        call_keep(rt, ctx, 0x08A76AA0u, {empty});
        call_keep(rt, ctx, 0x08A6972Cu, {symbol, key});
        call_keep(rt, ctx, 0x08A76ABCu, {copy, empty});
        node = call_keep(rt, ctx, 0x08C25E64u, {current, hint, symbol}).v0;
        call_keep(rt, ctx, 0x08A5B9ECu, {copy});
        call_keep(rt, ctx, 0x08A69D68u, {symbol});
        call_keep(rt, ctx, 0x08A5B9ECu, {empty});
    } else {
        ctx.gpr[2] = 0u;  // the sltu of the key compare
    }
    ctx.gpr[18] = node;
    if (node + 0x14u != holder) call_keep(rt, ctx, 0x08A5BAD8u, {node + 0x14u, word(rt, holder)});
}

} // namespace
} // namespace big_08A79DD4
} // namespace gt::game

GT_DECOMP(0x08A79DD4u, gt::game::big_08A79DD4::func_08A79DD4, gt::ReturnKind::Word);
