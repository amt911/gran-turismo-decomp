// 0x08A81C60 (a0 = this, a1 = pointer to a Ref holding a collection object): the Adhoc "add every entry" loop. When the
// collection answers vtable slot 0x90 with non-zero, slot 0xA8 fills the Ref at sp+8 with an iterator wrapper whose
// object at +0x14 has hasNext (vtable slot 8) and advance (slot 0xC). For each entry: the key Ref at that iterator's
// +4 is copied to sp+0xC (0x08A76ABC); the key object's slot 0x84 (flag 0) names it into sp+4; 0x08A818A0(this, name)
// looks it up into sp+0x10; when found, the key's slot 0x84 (flag 1) makes the value into sp and this's vtable
// slot 0xA0 is called with (found, value). 0x08A5BB7C is the null-object error stub (`jr ra`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A81C60 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that also hands on v0/v1/f0 as the callee left them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A call through the vtable of `object`: lw v1, 0(object); lw v0, slot(v1); jalr v0.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                         std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = method;
    return call_keep(rt, ctx, method, arguments);
}

void func_08A81C60(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kNullCollection = 0x08CB15A0u;
    constexpr u32 kNullIterator = 0x08CB1604u;
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 iterator_ref = frame.at(8);
    const u32 key_ref = frame.at(0xC);
    const u32 name_ref = frame.at(4);
    const u32 found_ref = frame.at(0x10);
    const u32 value_ref = frame.at(0);
    const u32 collection = word(rt, holder);
    if (collection == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (call_virtual(rt, ctx, collection, 0x90u, {collection}).v0 == 0u) return;
    u32 object = word(rt, holder);
    if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {kNullCollection});
    call_virtual(rt, ctx, object, 0xA8u, {iterator_ref, object});
    for (;;) {
        object = word(rt, iterator_ref);
        if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {kNullIterator});
        u32 iterator = word(rt, object + 0x14u);
        if (call_virtual(rt, ctx, iterator, 8u, {iterator}).v0 == 0u) {
            call_keep(rt, ctx, 0x08A5B9ECu, {iterator_ref});
            return;
        }
        iterator = word(rt, object + 0x14u);
        call_virtual(rt, ctx, iterator, 0xCu, {iterator});
        object = word(rt, iterator_ref);
        if (object == 0u) {
            call_keep(rt, ctx, 0x08A5BB7Cu, {kNullIterator});
        }
        // 08A81D0C: the iterator's +4 holds the key Ref
        call_keep(rt, ctx, 0x08A76ABCu, {key_ref, word(rt, object + 0x14u) + 4u});
        u32 key = word(rt, key_ref);
        if (key == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {kNullCollection});
        call_virtual(rt, ctx, key, 0x84u, {name_ref, key, 0u});
        call_keep(rt, ctx, 0x08A818A0u, {found_ref, self, name_ref});
        call_keep(rt, ctx, 0x08A5B9ECu, {name_ref});
        if (word(rt, found_ref) != 0u) {
            key = word(rt, key_ref);
            const u32 setter = word(rt, word(rt, self) + 0xA0u);  // the delay slot loads it even when key is null
            if (key == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {kNullCollection});
            call_virtual(rt, ctx, key, 0x84u, {value_ref, key, 1u});
            call_keep(rt, ctx, setter, {self, found_ref, value_ref});
            call_keep(rt, ctx, 0x08A5B9ECu, {value_ref});
        }
        call_keep(rt, ctx, 0x08A5B9ECu, {found_ref});
        call_keep(rt, ctx, 0x08A5B9ECu, {key_ref});
    }
}

} // namespace
} // namespace big_08A81C60
} // namespace gt::game

GT_DECOMP(0x08A81C60u, gt::game::big_08A81C60::func_08A81C60, gt::ReturnKind::Word);
