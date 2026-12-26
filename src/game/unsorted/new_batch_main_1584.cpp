// Main-session batch 1584: structured C drafted from tools.disasm (unverified; Claude verifies).
// Singleton getters (operator new, one init call, *this = object, a function-local static guarded by a byte: acquire,
// vtable word, release; this+4 = the static object), refcount drops with a virtual call, list walks, and pair copies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1584 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 smin(s32 a, s32 b) { return a < b ? a : b; }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// operator new (func_35E344) of `size` bytes.
u32 allocate(Runtime &rt, AllegrexContext &ctx, u32 size) { return call(rt, ctx, 0x08B62344u, {size}); }

// A function-local static with a guard byte: while the byte is clear, acquire; if the acquire says go, store the vtable word
// at the object and release. The caller stores the object's address itself.
void guarded_static(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 object, u32 vtable) {
    if (signed_byte(rt, guard) != 0) {
        return;
    }
    if (call(rt, ctx, 0x08B6441Cu, {guard}) == 0u) {
        return;
    }
    put(rt, object, vtable);
    call(rt, ctx, 0x08B64494u, {guard});
}

// The singleton getter: *self = allocate(size) after init(object), then the guarded static, and self+4 = the static object.
void make_singleton(Runtime &rt, AllegrexContext &ctx, u32 self, u32 size, u32 init, u32 guard, u32 object, u32 vtable) {
    const u32 obj = allocate(rt, ctx, size);
    call(rt, ctx, init, {obj});
    put(rt, self, obj);
    ctx.gpr[2] = (object + 0x8000u) & 0xFFFF0000u;  // lui v0 before the guard test, kept when it is already set
    guarded_static(rt, ctx, guard, object, vtable);
    put(rt, self + 4u, object);
}

// Drop one count at `address` (the asm's ll/sc loop). Returns the count before; v0 is 1 after it.
u32 drop_count(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 before = word(rt, address);
    put(rt, address, before - 1u);
    ctx.gpr[2] = 1u;
    return before;
}







void func_08ACC184(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    make_singleton(rt, ctx, ctx.gpr[4], 0xD4u, 0x08ACB73Cu, 0x08D77240u, 0x08D77248u, 0x08CD6A70u);
}

void func_08ACCA18(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    make_singleton(rt, ctx, ctx.gpr[4], 0x35Cu, 0x08ACC2BCu, 0x08D77250u, 0x08D77258u, 0x08CD6AF8u);
}


void func_089069AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 inner = word(rt, self);
    ctx.gpr[2] = inner;
    const u32 obj = word(rt, inner + 0x18u);
    put(rt, inner + 0x14u, 0u);
    put(rt, inner + 0x18u, 0u);
    bool tail_now = false;
    u32 target = 0u;
    if (obj != 0u && drop_count(rt, ctx, obj + 4u) == 1u) {
        call(rt, ctx, word(rt, word(rt, obj) + 8u), {obj});
        if (drop_count(rt, ctx, obj + 8u) == 1u) {
            target = word(rt, word(rt, obj) + 0xCu);
            tail_now = true;
        }
    }
    if (tail_now) {
        tail_call(ctx, target, {obj});
    }
}



}  // namespace
}  // namespace new_batch_main_1584
}  // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1584::name, gt::ReturnKind::kind)
NEW3(0x08ACC184u, func_08ACC184, Word);
NEW3(0x08ACCA18u, func_08ACCA18, Word);
NEW3(0x089069ACu, func_089069AC, Word);
