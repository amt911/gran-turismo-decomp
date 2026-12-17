// New batch 960 (main session): the 23 managed-attribute accessors at 0x0885228C..0x088538E4, all one shape with a
// different field and width. Written as structured C from `tools.disasm`; unverified (the differential gate runs later).
//
// Shape (identical bodies, 65 instructions each): a0 = the text a read is appended to, a1 unused, a2 <= 0 reads and
// a2 > 0 writes, a3 = a pointer to the holder of the managed object.
//  - write: build a handle at frame + 8 (0x088547C4; a null handle reports 0x08C9D3BC through 0x08A5BB7C), convert it
//    with 0x08854678, release the handle with 0x08A5B9EC, and take the writable object 0x088A6608 hands out; the
//    holder's object's virtual +0x3C result goes into the field (a null object reports 0x08C9D394). v0 = that result.
//  - read: the same through the handle at frame + 4 and the reader 0x088A65E8; the field is loaded as the asm loads it
//    (lbu / lb / lhu: unsigned byte, sign-extended byte, unsigned half) and appended to a text built at frame + 0 by
//    0x08A85B1C, which 0x08A5BAD8 then assigns over a0 unless a0 already is that builder.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_960_p14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result and v1 the callee's, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// The prologue's frame (addiu sp, sp, -0x20) and the callee-saved registers it keeps in it, given back like its
// epilogue: s0 at +0x10, s1 at +0x14, s2 at +0x18, ra at +0x1C.
class Saved {
public:
    Saved(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame)
        : ctx_(ctx), s0_(ctx.gpr[16]), s1_(ctx.gpr[17]), s2_(ctx.gpr[18]), ra_(ctx.gpr[31]) {
        put(rt, frame.at(0x10u), s0_);
        put(rt, frame.at(0x14u), s1_);
        put(rt, frame.at(0x18u), s2_);
        put(rt, frame.at(0x1Cu), ra_);
    }
    ~Saved() {
        ctx_.gpr[16] = s0_;
        ctx_.gpr[17] = s1_;
        ctx_.gpr[18] = s2_;
        ctx_.gpr[31] = ra_;
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 s0_;
    u32 s1_;
    u32 s2_;
    u32 ra_;
};

// The field's width, as the accessor's `sb`/`sh` pair and its `lbu`/`lb`/`lhu` say.
enum class Field { UnsignedByte, SignedByte, UnsignedHalf };

void store_field(Runtime &rt, u32 address, u32 value, Field kind) {
    if (kind == Field::UnsignedHalf) rt.memory().store16(address, static_cast<std::uint16_t>(value));
    else rt.memory().store8(address, static_cast<std::uint8_t>(value));
}
u32 load_field(Runtime &rt, u32 address, Field kind) {
    switch (kind) {
    case Field::SignedByte:
        return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
    case Field::UnsignedHalf:
        return rt.memory().load16(address);
    case Field::UnsignedByte:
        break;
    }
    return rt.memory().load8(address);
}

// One managed-attribute accessor: a2 > 0 writes, anything else reads, a3 points at the holder of the object.
void attribute_accessor(Runtime &rt, AllegrexContext &ctx, u32 field, Field kind) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame);
    const u32 text = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 handle = frame.at(8u);
        call(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
        const u32 converted = call(rt, ctx, 0x08854678u, {owner});
        call(rt, ctx, 0x08A5B9ECu, {handle});
        const u32 object = call(rt, ctx, 0x088A6608u, {converted});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
        ctx.gpr[3] = word(rt, subject);
        const u32 value = call_indirect(rt, ctx, word(rt, ctx.gpr[3] + 0x3Cu), {subject});
        store_field(rt, object + field, value, kind);
        ctx.gpr[2] = value;
        return;
    }
    const u32 handle = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
    const u32 converted = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, 0x08A5B9ECu, {handle});
    const u32 object = call(rt, ctx, 0x088A65E8u, {converted});
    const u32 appended = frame.at(0u);
    call(rt, ctx, 0x08A85B1Cu, {appended, load_field(rt, object + field, kind)});
    const u32 line = word(rt, appended);
    if (text != appended) call(rt, ctx, 0x08A5BAD8u, {text, line});
    call(rt, ctx, 0x08A5B9ECu, {appended});
}

// The same, for func_0885269C: the original never writes $a1 between its calls, so each callee starts with the $a1
// the previous callee left (GuestResult::a1), not with the entry value. Only func_0885269C uses this variant; the
// other accessors keep attribute_accessor as it is.
u32 call_keeping_a1(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

void attribute_accessor_keeping_a1(Runtime &rt, AllegrexContext &ctx, u32 field, Field kind) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame);
    const u32 text = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 handle = frame.at(8u);
        call_keeping_a1(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call_keeping_a1(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
        const u32 converted = call_keeping_a1(rt, ctx, 0x08854678u, {owner});
        call_keeping_a1(rt, ctx, 0x08A5B9ECu, {handle});
        const u32 object = call_keeping_a1(rt, ctx, 0x088A6608u, {converted});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call_keeping_a1(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
        ctx.gpr[3] = word(rt, subject);
        const u32 vtable_slot = word(rt, ctx.gpr[3] + 0x3Cu);
        ctx.gpr[2] = vtable_slot;  // jalr v0: the callee starts with v0 = its own address
        const GuestResult result = call_guest(rt, ctx, vtable_slot, {subject}, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.gpr[5] = result.a1;
        ctx.fpr[0] = result.f0;
        store_field(rt, object + field, result.v0, kind);
        ctx.gpr[2] = result.v0;
        return;
    }
    const u32 handle = frame.at(4u);
    call_keeping_a1(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call_keeping_a1(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
    const u32 converted = call_keeping_a1(rt, ctx, 0x08854678u, {owner});
    call_keeping_a1(rt, ctx, 0x08A5B9ECu, {handle});
    const u32 object = call_keeping_a1(rt, ctx, 0x088A65E8u, {converted});
    const u32 appended = frame.at(0u);
    call_keeping_a1(rt, ctx, 0x08A85B1Cu, {appended, load_field(rt, object + field, kind)});
    const u32 line = word(rt, appended);
    ctx.gpr[5] = line;  // lw a1 in the beq's delay slot: set even when the assignment is skipped
    if (text != appended) call_keeping_a1(rt, ctx, 0x08A5BAD8u, {text, line});
    call_keeping_a1(rt, ctx, 0x08A5B9ECu, {appended});
}

// --- the attribute accessors (one per field) ---
void func_0885269C(Runtime &rt, AllegrexContext &ctx) { attribute_accessor_keeping_a1(rt, ctx, 0x139u, Field::SignedByte); }

} // namespace
} // namespace new_batch_main_960_p14
} // namespace gt::game

#define NEW960(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_960_p14::name, gt::ReturnKind::kind)
NEW960(0x0885269Cu, func_0885269C, Word);
