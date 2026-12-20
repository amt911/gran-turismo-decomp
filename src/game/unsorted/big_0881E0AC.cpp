// New batch 56 (big functions): 0x0881E0AC (MCarCollection::getCarsForMenu, Adhoc native; a0 = the result Ref slot,
// a1 = a Ref holding self, a3 = the argument array). Drafted by the equivalence fuzzer, checked against the asm;
// reachable in the synthetic gate through hand-built Adhoc objects (config/synth_corpus/0881E0AC.txt).
//
// self (0x0881BD98) gives the engine object (0x0881B068), the arguments are cast to an array (0x08A98674) and an empty
// result array is built (0x08A98A70). For each argument its slot 0x50 answers two words (v0, v1), which 0x08930458 turns
// into a count and 0x0881A840 into a table of flag bytes: every entry whose low nibble at +2 is non-zero becomes an
// item (0x0884CD28 with the position and the nibble) pushed into the result array's vector at +0x14; an argument that
// built none gets one item with position 0 and count 0. The result array replaces *out and is released.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0881E0AC {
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

// Pushes the Ref `item` into the vector (begin +0, end +4, capacity +8) at `vector`: a full vector grows through
// 0x08B8A03C, otherwise the Ref is copied into the end slot.
void push_item(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 item) {
    const u32 end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        call_keep(rt, ctx, 0x08B8A03Cu, {vector, end, item});
    } else {
        if (end != 0u) call_keep(rt, ctx, 0x08A76ABCu, {end, item});
        put(rt, vector + 4u, word(rt, vector + 4u) + 4u);
    }
}

void func_0881E0AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    const u32 arguments = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x60u);
    const u32 self_holder = frame.at(8u);
    const u32 item = frame.at(4u);              // s7
    ctx.gpr[17] = arguments;
    ctx.gpr[18] = self_holder;
    ctx.gpr[23] = item;
    put(rt, frame.at(0x28u), out);              // the spilled output pointer, re-read after the loop
    call_keep(rt, ctx, 0x0881BD98u, {self_holder, self_ref});
    const u32 collection = word(rt, self_holder);
    ctx.gpr[16] = collection;
    if (collection == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
    const u32 engine = call_keep(rt, ctx, 0x0881B068u, {collection}).v0;
    put(rt, frame.at(0x24u), engine);
    call_keep(rt, ctx, 0x08A5B9ECu, {self_holder});
    call_keep(rt, ctx, 0x08A98674u, {frame.at(0xCu), arguments});
    call_keep(rt, ctx, 0x08A98A70u, {frame.at(0x10u)});
    put(rt, frame.at(0x20u), 0u);               // the loop index lives in the frame
    for (;;) {
        const u32 index = word(rt, frame.at(0x20u));
        const u32 list = word(rt, frame.at(0xCu));
        ctx.gpr[16] = list;
        if (list == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C99264u});
        const u32 begin = word(rt, list + 0x14u);
        if (!(index < static_cast<u32>(static_cast<s32>(word(rt, list + 0x18u) - begin) >> 2))) break;
        const u32 element = word(rt, begin + 4u * index);
        ctx.gpr[16] = element;
        if (element == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C98EFCu});
        const GuestResult name = call_virtual(rt, ctx, element, 0x50u, {element});
        ctx.gpr[20] = name.v0;                  // s4
        ctx.gpr[21] = name.v1;                  // s5
        const s32 count = static_cast<s32>(call_keep(rt, ctx, 0x08930458u, {name.v0, name.v1}).v0);   // s6
        ctx.gpr[22] = static_cast<u32>(count);
        const GuestResult flags = call_keep(rt, ctx, 0x0881A840u, {word(rt, frame.at(0x24u)), 0u, name.v0, name.v1});
        bool built = false;
        if (count > 0) {
            for (u32 position = 0u; position < static_cast<u32>(count); ++position) {
                const u32 length = rt.memory().load8(flags.v0 + position + 2u) & 0xFu;   // s1
                if (length == 0u) continue;
                u32 array = word(rt, frame.at(0x10u));
                if (array == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C99264u});
                array += 0x14u;                 // the original keeps going with +0x14 from a null array
                call_keep(rt, ctx, 0x0884CD28u, {item, 0u, name.v0, name.v1, position, length});
                push_item(rt, ctx, array, item);
                call_keep(rt, ctx, 0x08A5B9ECu, {item});
                built = true;
            }
        }
        if (!built) {
            u32 array = word(rt, frame.at(0x10u));
            if (array == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C99264u});
            array += 0x14u;
            call_keep(rt, ctx, 0x0884CD28u, {frame.at(0u), 0u, name.v0, name.v1, 0u, 0u});
            push_item(rt, ctx, array, frame.at(0u));
            call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        }
        put(rt, frame.at(0x20u), word(rt, frame.at(0x20u)) + 1u);
    }
    const u32 array = frame.at(0x10u);
    if (word(rt, frame.at(0x28u)) != array) call_keep(rt, ctx, 0x08A5BAD8u, {word(rt, frame.at(0x28u)), word(rt, array)});
    call_keep(rt, ctx, 0x08A5B9ECu, {array});
    call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
}

} // namespace
} // namespace big_0881E0AC
} // namespace gt::game

GT_DECOMP(0x0881E0ACu, gt::game::big_0881E0AC::func_0881E0AC, gt::ReturnKind::Word);
