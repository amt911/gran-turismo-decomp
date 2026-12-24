// Structured rewrites of functions from 0881F5CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881F5CC_r319 {

using namespace gt::game::structured;

namespace {

// Puts the frame pointer ($fp = $sp) where callees save or read it, and gives the caller's back on the way out.
class FramePointer_r319 {
public:
    FramePointer_r319(AllegrexContext &ctx, u32 value) : ctx_(ctx), entry_(ctx.gpr[30]) { ctx.gpr[30] = value; }
    ~FramePointer_r319() { ctx_.gpr[30] = entry_; }

private:
    AllegrexContext &ctx_;
    u32 entry_;
};

// s0-s3 as the original holds them across its calls (callees spill them, and the spills can be copied out of the stack).
class CalleeSaved_r319 {
public:
    explicit CalleeSaved_r319(AllegrexContext &ctx) : ctx_(ctx) {
        for (u32 i = 0u; i < 4u; ++i) entry_[i] = ctx.gpr[16u + i];
    }
    ~CalleeSaved_r319() {
        for (u32 i = 0u; i < 4u; ++i) ctx_.gpr[16u + i] = entry_[i];
    }
    void set(u32 index, u32 value) { ctx_.gpr[16u + index] = value; }

private:
    AllegrexContext &ctx_;
    u32 entry_[4];
};

} // namespace

// a0 = unused, a2 = count, a3 = pointer to a pair of object pointers. Does nothing when count < 2; otherwise queries
// virtual slot 0x3C on both objects and passes the two values, with a skill id fetched through a temporary holder,
// to guest::set_ai_skill.
void func_0884D6A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) < 2) return;
    const u32 slot = frame.at(0u);
    call(rt, ctx, 0x0884D660u, {slot, argument(ctx, 1), 0u});
    const u32 handle = word(rt, slot);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D198u});
    const u32 skill = call(rt, ctx, 0x0884D3D8u, {handle});
    call(rt, ctx, guest::holder_destroy, {slot});
    const u32 first = word(rt, pair);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D158u});
    const u32 first_value = call_virtual(rt, ctx, first, 0x3Cu, {first});
    const u32 second = word(rt, pair + 4u);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D158u});
    const u32 second_value = call_virtual(rt, ctx, second, 0x3Cu, {second});
    call(rt, ctx, guest::set_ai_skill, {skill, first_value, second_value});
}

// a0 = text holder, a2 = direction (> 0 writes), a3 = object holder. Reads or writes the u16 at +0x136 of the
// object returned by 0x088A6608 (write) or 0x088A65E8 (read) through a virtual slot-0x3C value or an integer object.
void func_08851A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(argument(ctx, 2)) > 0) {
        const u32 handle = frame.at(8u);
        call(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
        const u32 container = call(rt, ctx, 0x08854678u, {owner});
        call(rt, ctx, guest::holder_destroy, {handle});
        const u32 object = call(rt, ctx, 0x088A6608u, {container});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject});
        put16(rt, object + 0x136u, value);
        return;
    }
    const u32 handle = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
    const u32 container = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, guest::holder_destroy, {handle});
    const u32 object = call(rt, ctx, 0x088A65E8u, {container});
    const u32 value = u16_at(rt, object + 0x136u);
    const u32 buffer = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {buffer, value});
    const u32 temporary = word(rt, buffer);
    if (text != buffer) call(rt, ctx, guest::holder_reset, {text, temporary});
    call(rt, ctx, guest::holder_destroy, {buffer});
}

} // namespace st_0881F5CC_r319
} // namespace gt::game

GT_DECOMP(0x0884D6A0u, gt::game::st_0881F5CC_r319::func_0884D6A0, gt::ReturnKind::Word);
GT_DECOMP(0x08851A6Cu, gt::game::st_0881F5CC_r319::func_08851A6C, gt::ReturnKind::Word);
