// Big function 0x0890A78C: the counted-pointer constructor of a 0x14C-byte object (see the comment on func_0890A78C).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0890A78C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves $a1 as the callee left it: several of these functions read a1 on a path that does not set
// it, so the register has to carry over from the previous callee exactly as the original's register file does.
u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: the callee starts with v0 = its own address, which one that never
// writes v0 returns.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void store_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 min_signed(u32 a, u32 b) {
    const s32 x = static_cast<s32>(a), y = static_cast<s32>(b);
    return static_cast<u32>(x < y ? x : y);
}

// s0-s7 and fp: every epilogue of these functions restores them, and the harness compares them.
class Saved {
public:
    explicit Saved(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~Saved() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8]{};
    u32 saved_fp_{};
};

// One reference on a counted body: `ll / sc` on the counter at body + 4.
void add_reference(Runtime &rt, u32 body) { put(rt, body + 4u, word(rt, body + 4u) + 1u); }

// The control block's use count around 0x08B34888 / 0x08B34B24 (lock / unlock): raise the count at +0x2C by one.
void raise_count(Runtime &rt, AllegrexContext &ctx, u32 block) {
    call_keep(rt, ctx, 0x08B34888u, {block});
    const u32 raised = word(rt, block + 0x2Cu) + 1u;
    ctx.gpr[4] = block;
    put(rt, block + 0x2Cu, raised);
    call_keep(rt, ctx, 0x08B34B24u, {block});
}

// 0x0890A78C (a0 = the value stored at +0x40, a1 = the four-word source, a2 = the value 0x08B93CD8 builds +0x54
// from, a3 = a flag byte that builds the +0x64 pointer, t0 = a holder whose word is the control block, t1 = the
// {control block, counted body} pair): the counted-pointer constructor of a 0x14C-byte object (vtable word 0,
// slot word at +0x30) next to the one at 0x08961928. The pair's body gets a reference, the object is allocated and
// set up, the block and body are stored (their counts raised), the source's four words are copied to +0x44 (the
// counted ones at +4 / +0xC raised), 0x08B93CD8 builds +0x54, the flag builds +0x64 from 0x0890AD68, the block's
// count is raised four more times, a 0x14-byte holder {0x08CC5648, 1, 1, object, block} is allocated, and each of
// the three taken references is released (0x08BD668C assigns the +0x20 slot, 0x08BD7974 drops the temporary).
// v0 is not a return value (Void: the asm ends on whichever release path ran).
void func_0890A78C(Runtime &rt, AllegrexContext &ctx) {
    const u32 at_40 = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 built_from = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    const u32 holder_slot = ctx.gpr[8];
    const u32 pair = ctx.gpr[9];
    GuestFrame frame(ctx, 0x40u);
    Saved saved(ctx);

    const u32 body = word(rt, pair + 4u);
    u32 block = word(rt, pair);
    if (body != 0u) add_reference(rt, body);

    const u32 object = call_keep(rt, ctx, 0x08B62344u, {0x14Cu});
    call_keep(rt, ctx, 0x08AC0640u, {object});
    put(rt, object + 0x30u, 0x08BD7974u);
    put(rt, object + 0x00u, 0x08CC5608u);
    put(rt, object + 0x38u, block);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x24u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    put(rt, object + 0x34u, 0u);
    put(rt, object + 0x3Cu, body);
    if (body != 0u) add_reference(rt, body);
    put(rt, object + 0x40u, at_40);
    // The asm addresses the four copied words off a0 = object + 0x44 (`sw .., 0x8(a0)` / `sw .., 0xC(a0)`).
    const u32 fields = object + 0x44u;
    put(rt, fields, word(rt, source));
    u32 counted = word(rt, source + 4u);
    put(rt, fields + 4u, counted);
    if (counted != 0u) add_reference(rt, counted);
    put(rt, fields + 8u, word(rt, source + 8u));
    counted = word(rt, source + 0xCu);
    put(rt, fields + 0xCu, counted);
    if (counted != 0u) add_reference(rt, counted);
    call_keep(rt, ctx, 0x08B93CD8u, {object + 0x54u, built_from, frame.at(0u)});
    put(rt, object + 0x64u, 0u);
    put(rt, object + 0x68u, 0u);
    put(rt, object + 0x13Cu, 0u);
    put(rt, object + 0x140u, 0u);
    put(rt, object + 0x144u, 0u);
    put(rt, object + 0x148u, 0u);
    if (flag != 0u) {
        const u32 built = call_keep(rt, ctx, 0x0890AD68u, {object + 0x58u, object + 0x68u, word(rt, object + 0x54u)});
        put(rt, object + 0x64u, built);
    }

    block = word(rt, holder_slot);
    raise_count(rt, ctx, block);
    put(rt, frame.at(4u), object);
    raise_count(rt, ctx, block);
    raise_count(rt, ctx, block);
    const u32 holder = call_keep(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, holder + 4u, 1u);
    put(rt, holder + 8u, 1u);
    put(rt, holder + 0u, 0x08CC5648u);
    put(rt, holder + 0xCu, object);
    put(rt, holder + 0x10u, block);
    raise_count(rt, ctx, block);
    call_keep(rt, ctx, 0x08B34888u, {block});
    put(rt, frame.at(8u), holder);

    // The three releases. Each one lowers the block's count and, when it hits zero, drops the two children at
    // +0x34 / +0x38 (the first through its slot 0, the second through slot 8) and the extra behind byte +0x30.
    const auto lower_and_unlock = [&](u32 &child, u32 &extra) {
        put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) - 1u);
        child = 0u;
        extra = 0u;
        if (word(rt, block + 0x2Cu) == 0u) {
            if (word(rt, block + 0x34u) != 0u) {
                extra = word(rt, block + 0x38u);
                child = word(rt, block + 0x34u);
                put(rt, block + 0x34u, 0u);
                put(rt, block + 0x38u, 0u);
            }
            if (rt.memory().load8(block + 0x30u) != 0u) call_keep(rt, ctx, 0x08B34C1Cu, {block});
        }
        call_keep(rt, ctx, 0x08B34B24u, {block});
        if (child != 0u) call_virtual(rt, ctx, word(rt, word(rt, child) + 8u), {child});
        if (extra != 0u) call_virtual(rt, ctx, word(rt, word(rt, extra)), {extra, child});
    };
    // The count was already zero: unlock, release the child at +0x38, then the block's own teardown.
    const auto unlock_and_drop = [&]() {
        call_keep(rt, ctx, 0x08B34B24u, {block});
        const u32 child = word(rt, block + 0x38u);
        if (child != 0u) {
            call_virtual(rt, ctx, word(rt, word(rt, child)), {child, word(rt, block + 0x34u)});
            put(rt, block + 0x38u, 0u);
            put(rt, block + 0x34u, 0u);
        }
        call_keep(rt, ctx, 0x08B28BE0u, {block});
        call_keep(rt, ctx, 0x08B64654u, {block});
    };

    u32 child = 0u, extra = 0u;
    if (word(rt, block + 0x2Cu) != 0u) {
        lower_and_unlock(child, extra);
    } else {
        unlock_and_drop();
        ctx.gpr[2] = word(rt, frame.at(8u));
    }

    if (word(rt, frame.at(8u)) == 0u) call_virtual(rt, ctx, word(rt, word(rt, object) + 4u), {object});

    call_keep(rt, ctx, 0x08B34888u, {block});
    if (word(rt, block + 0x2Cu) != 0u) {
        lower_and_unlock(child, extra);
    } else {
        unlock_and_drop();
    }

    call_keep(rt, ctx, 0x08BD668Cu, {frame.at(8u), object + 0x20u, object});
    call_keep(rt, ctx, 0x08BD7974u, {word(rt, frame.at(4u))});

    const u32 shared = word(rt, frame.at(8u));
    if (shared != 0u) {
        const u32 strong = word(rt, shared + 4u);
        put(rt, shared + 4u, strong - 1u);
        ctx.gpr[2] = 1u;
        if (strong == 1u) {
            call_virtual(rt, ctx, word(rt, word(rt, shared) + 8u), {shared});
            const u32 weak = word(rt, shared + 8u);
            put(rt, shared + 8u, weak - 1u);
            ctx.gpr[2] = 1u;
            if (weak == 1u) call_virtual(rt, ctx, word(rt, word(rt, shared) + 0xCu), {shared});
        }
    }

    call_keep(rt, ctx, 0x08B34888u, {block});
    if (word(rt, block + 0x2Cu) != 0u) {
        lower_and_unlock(child, extra);
    } else {
        unlock_and_drop();
    }

    if (body != 0u) {
        const u32 strong = word(rt, body + 4u);
        put(rt, body + 4u, strong - 1u);
        ctx.gpr[2] = 1u;
        if (strong == 1u) {
            call_virtual(rt, ctx, word(rt, word(rt, body) + 8u), {body});
            const u32 weak = word(rt, body + 8u);
            put(rt, body + 8u, weak - 1u);
            ctx.gpr[2] = 1u;
            if (weak == 1u) call_virtual(rt, ctx, word(rt, word(rt, body) + 0xCu), {body});
        }
    }
}

} // namespace
} // namespace big_0890A78C
} // namespace gt::game
GT_DECOMP(0x0890A78Cu, gt::game::big_0890A78C::func_0890A78C, gt::ReturnKind::Void);

