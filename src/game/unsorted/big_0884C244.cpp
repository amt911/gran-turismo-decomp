// Big function 0x0884C244 (a0 = this, a1 = a holder whose word 0 is a script object): asks the object, through its vtable slot 0x9C,
// for a value named by the text at 0x08C9D04C (the name goes through 0x08A69B3C, a holder of the new argument record is built from
// 0x08A5BC20 / 0x08A76ACC / 0x08A6972C / 0x08A76AB4, and the answer lands in a frame holder at sp+0x18). When that value's own
// virtual at slot 0x3C answers what 0x088D47E4 does (0x66), it asks again with the text at 0x08C9D054 (frame holder sp+0x1C), and the
// answer's virtual at slot 0xDC (index 0) is the source of the 0x60-byte copy 0x088D5588 makes into the block held by 0x08846E50(this).
// Every frame holder is released with 0x08A5B9EC. A null holder or answer calls the null check 0x08A5BB7C(0x08C9CB80) first, which is
// an empty function, so the reads go on. v0 = the last release's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0884C244 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// s0-s5 are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

void func_0884C244(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    ctx.gpr[30] = self;
    ctx.gpr[21] = holder;
    u32 object = word(rt, holder);
    ctx.gpr[20] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
    // The virtual at slot 0x9C of the object's vtable is loaded before the call that builds the first name.
    const u32 fill = word(rt, word(rt, object) + 0x9Cu);
    call(rt, ctx, 0x08A69B3Cu, {frame.at(8u), 0x08C9D04Cu});
    const u32 created = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A76ACCu, {created});
    put(rt, created, 0x08CB6B88u);
    call(rt, ctx, 0x08A6972Cu, {created + 0x14u, frame.at(8u)});
    put(rt, frame.at(0xCu), created);
    call(rt, ctx, 0x08A76AB4u, {frame.at(0x14u), frame.at(0xCu)});
    call(rt, ctx, 0x08A69D68u, {frame.at(8u)});
    call(rt, ctx, fill, {frame.at(0x18u), object, frame.at(0x14u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
    u32 type_holder = word(rt, frame.at(0x18u));
    if (type_holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
    const u32 type = call_indirect(rt, ctx, word(rt, word(rt, type_holder) + 0x3Cu), {type_holder});
    const u32 expected = call(rt, ctx, 0x088D47E4u, {});
    if (type == expected) {
        object = word(rt, holder);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        const u32 fill2 = word(rt, word(rt, object) + 0x9Cu);
        call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08C9D054u});
        const u32 created2 = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
        call(rt, ctx, 0x08A76ACCu, {created2});
        put(rt, created2, 0x08CB6B88u);
        call(rt, ctx, 0x08A6972Cu, {created2 + 0x14u, frame.at(0u)});
        put(rt, frame.at(4u), created2);
        call(rt, ctx, 0x08A76AB4u, {frame.at(0x10u), frame.at(4u)});
        call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
        call(rt, ctx, fill2, {frame.at(0x1Cu), object, frame.at(0x10u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        const u32 destination = call(rt, ctx, 0x08846E50u, {self});
        u32 source_holder = word(rt, frame.at(0x1Cu));
        if (source_holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        const u32 source = call_indirect(rt, ctx, word(rt, word(rt, source_holder) + 0xDCu), {source_holder, 0u});
        call(rt, ctx, 0x088D5588u, {destination, source});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
}

}  // namespace
}  // namespace big_0884C244
}  // namespace gt::game

GT_DECOMP(0x0884C244u, gt::game::big_0884C244::func_0884C244, gt::ReturnKind::Word);
