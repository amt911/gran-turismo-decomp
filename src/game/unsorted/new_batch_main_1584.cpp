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

// Copies the 60-byte temporary at sp+0x10 .. sp+0x4C to out: 48 bytes in blocks of 16, then 12 bytes from sp+0x40.
void copy_result(Runtime &rt, u32 sp, u32 out) {
    u32 src = sp + 0x10u;
    u32 dst = out;
    do {
        put(rt, dst, word(rt, src));
        put(rt, dst + 4u, word(rt, src + 4u));
        put(rt, dst + 8u, word(rt, src + 8u));
        put(rt, dst + 0xCu, word(rt, src + 0xCu));
        src += 0x10u;
        dst += 0x10u;
    } while (src != sp + 0x40u);
    const u32 w0 = word(rt, src);
    const u32 w1 = word(rt, src + 4u);
    const u32 w2 = word(rt, src + 8u);
    put(rt, dst + 8u, w2);
    put(rt, dst, w0);
    put(rt, dst + 4u, w1);
}







void func_08ACC184(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    make_singleton(rt, ctx, ctx.gpr[4], 0xD4u, 0x08ACB73Cu, 0x08D77240u, 0x08D77248u, 0x08CD6A70u);
}

void func_08ACCA18(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    make_singleton(rt, ctx, ctx.gpr[4], 0x35Cu, 0x08ACC2BCu, 0x08D77250u, 0x08D77258u, 0x08CD6AF8u);
}


// Like the singletons, but the init gets this object + 0x82 and the result goes to a tail call with this.
void func_088D667C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 obj = allocate(rt, ctx, 0x118u);
        call(rt, ctx, 0x088EF524u, {obj + 0x82u});
        put(rt, self, obj);
        guarded_static(rt, ctx, 0x08D75FD8u, 0x08D75FE0u, 0x08CC36F8u);
        put(rt, self + 4u, 0x08D75FE0u);
    }
    tail_call(ctx, 0x088D5AFCu, {self});
}

// The singleton with a zeroed word at +0x1C and no init call, then a tail call with this.
void func_088944DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 obj = allocate(rt, ctx, 0x24u);
        put(rt, obj + 0x1Cu, 0u);
        put(rt, self, obj);
        guarded_static(rt, ctx, 0x08D75EC8u, 0x08D75ED0u, 0x08CC1DD8u);
        put(rt, self + 4u, 0x08D75ED0u);
    }
    tail_call(ctx, 0x0889406Cu, {self});
}

void func_08AF09E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 width = static_cast<s32>(ctx.gpr[5]);
    const s32 height = static_cast<s32>(ctx.gpr[6]);
    GuestFrame frame(ctx, 0x10u);
    const u32 obj = call(rt, ctx, 0x08AEFD90u, {self, 0x08C92358u});
    if (obj == 0u) {
        return;
    }
    if (call(rt, ctx, 0x08AEFCF0u, {obj}) == 0u) {
        return;
    }
    // min(arg, 0x80), or 0 when the argument is negative; each is shifted left by 5 and stored as a half.
    s32 hi = smin(width, 0x80);
    if (width < 0) {
        hi = 0;
    }
    s32 lo = smin(height, 0x80);
    if (height < 0) {
        lo = 0;
    }
    put_half(rt, obj + 0x14u, static_cast<u32>(hi) << 5);
    put_half(rt, obj + 0x16u, static_cast<u32>(lo) << 5);
    call(rt, ctx, 0x08AEFD48u, {obj});
}

void func_08B0F9C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 t1 = ctx.gpr[9];
    GuestFrame frame(ctx, 0x60u);
    const u32 sp = ctx.gpr[29];
    put(rt, sp, a3);
    put(rt, sp + 4u, t0);
    ctx.gpr[8] = t1 & 0xFFu;
    call(rt, ctx, 0x08B0F920u, {sp + 0x10u, a1, a2, sp});
    copy_result(rt, sp, out);
    ctx.gpr[2] = out;
}

void func_08B0FA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 t0 = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const u32 sp = ctx.gpr[29];
    put(rt, sp, 0u);
    put(rt, sp + 4u, 0u);
    ctx.gpr[8] = t0;
    call(rt, ctx, 0x08B0F920u, {sp + 0x10u, a1, a2, sp});
    copy_result(rt, sp, out);
    ctx.gpr[2] = out;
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



void func_08A90E90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (self != src) {
        call(rt, ctx, 0x08A781D4u, {self, src});
        if (self + 0x18u != src + 0x18u) {
            call(rt, ctx, 0x08C2B54Cu, {self + 0x18u, src + 0x18u});
        }
        if (self + 0x24u != src + 0x24u) {
            call(rt, ctx, 0x08C2B54Cu, {self + 0x24u, src + 0x24u});
        }
        if (self + 0x30u != src + 0x30u) {
            call(rt, ctx, 0x08A5BAD8u, {self + 0x30u, word(rt, src + 0x30u)});
        }
        const u32 cur = word(rt, self + 0x14u);
        if (cur != 0u) {
            call(rt, ctx, 0x08A5B930u, {cur});
        }
        put(rt, self + 0x14u, 0u);
    }
    ctx.gpr[2] = self;
}


void func_08B09EF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 lock = 0x08D473C0u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B344E0u, {lock, a1});
    const u32 obj = word(rt, self) + 0xD4u;
    if (rt.memory().load8(obj + 0x29u) != 0u && call(rt, ctx, 0x08B096DCu, {obj, a1}) != 0u) {
        call(rt, ctx, 0x08B09298u, {a2, obj});
        call(rt, ctx, 0x08B3457Cu, {lock});
        ctx.gpr[2] = 1u;
        return;
    }
    call(rt, ctx, 0x08B3457Cu, {lock});
    ctx.gpr[2] = 0u;
}

void func_08B1D124(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 fn = ctx.gpr[8];
    const u32 member = self + 4u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B344E0u, {member, a1});
    const s32 index = static_cast<s32>(call(rt, ctx, 0x08B1D080u, {self, a1, a2, a3}));
    u32 result = 0u;
    if (index >= 0) {
        const u32 entry = word(rt, self + 0x2Cu) + (static_cast<u32>(index) << 4);
        result = 1u;
        const u32 arg0 = word(rt, entry + 8u);
        const u32 arg1 = word(rt, entry + 0xCu);
        call(rt, ctx, fn, {arg0, arg1});
    }
    call(rt, ctx, 0x08B3457Cu, {member});
    ctx.gpr[2] = result;
}

void func_08896AA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC1F60u);
        call(rt, ctx, 0x08B1C950u, {self + 0xDCu});
        const u32 first = word(rt, self + 0xD4u);
        if (first != 0u) {
            const u32 fn = word(rt, word(rt, first));
            call(rt, ctx, fn, {first, word(rt, self + 0xD0u)});
            put(rt, self + 0xD4u, 0u);
            put(rt, self + 0xD0u, 0u);
        }
        call(rt, ctx, 0x08B1C950u, {self + 0x98u});
        const u32 second = word(rt, self + 0x90u);
        if (second != 0u) {
            const u32 fn = word(rt, word(rt, second));
            call(rt, ctx, fn, {second, word(rt, self + 0x8Cu)});
            put(rt, self + 0x90u, 0u);
            put(rt, self + 0x8Cu, 0u);
        }
    }
    tail_call(ctx, 0x08898F78u, {self});
}


// The two list walkers: a node-removal loop over the sentinel at 0x08D74FD0.
void func_08987BE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 head = 0x08D74FD0u;
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = ctx.gpr[29];
    u32 result = 0u;
    put(rt, sp + 4u, head + 0xCu);
    const u32 code = call(rt, ctx, 0x08987A74u, {self, sp + 4u});
    if (code == 0x101u) {
        result = 1u;
        const u32 made = call(rt, ctx, 0x08B77BFCu, {word(rt, sp + 4u)});
        put(rt, out, made);
    }
    const u32 cur = word(rt, sp + 4u);
    const u32 node = cur - 0xCu;
    if (node != head) {
        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {cur - 4u, 0xFFFFFFFFu}));
        if (left <= 0) {
            call(rt, ctx, 0x08B8542Cu, {node, sp});
        }
    }
    ctx.gpr[2] = result;
}

void func_08987D24(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 head = 0x08D74FD0u;
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = ctx.gpr[29];
    put(rt, sp + 4u, head + 0xCu);
    const u32 code = call(rt, ctx, 0x08987A74u, {self, sp + 4u});
    u32 result = 0u;
    if (code == 0x102u) {
        result = 1u;
        call(rt, ctx, 0x08B855E0u, {arg, sp + 4u});
    }
    const u32 cur = word(rt, sp + 4u);
    const u32 node = cur - 0xCu;
    if (node != head) {
        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {cur - 4u, 0xFFFFFFFFu}));
        if (left <= 0) {
            call(rt, ctx, 0x08B8542Cu, {node, sp});
        }
    }
    ctx.gpr[2] = result;
}

void func_089FAE20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5] << 5;
    const u32 src = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 begin = word(rt, self);
    const s32 count = static_cast<s32>(word(rt, self + 4u) - begin) >> 5;
    const u32 target = begin + index;
    if (count == 1) {
        if (begin != src) {
            call(rt, ctx, 0x089641C4u, {begin, src});
            put(rt, begin + 0x10u, word(rt, src + 0x10u));
        }
    } else if (target != src) {
        call(rt, ctx, 0x089641C4u, {target, src});
        put(rt, target + 0x10u, word(rt, src + 0x10u));
    }
    put(rt, self + 0xCu, 0xFFFFFFFFu);
    ctx.gpr[2] = 0xFFFFFFFFu;
}

void func_088EF110(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 obj = allocate(rt, ctx, 0x3Cu);
        call(rt, ctx, 0x08B083E4u, {obj});
        put(rt, obj, 0x08CC3A20u);
        put(rt, obj + 0x38u, self);
        put(rt, self, obj);
        const u32 arr = allocate(rt, ctx, 0x240u);
        u32 slot = arr;
        for (u32 i = 0; i < 4u; ++i) {
            put(rt, slot, 0u);
            put_byte(rt, slot + 0x88u, 0u);
            call(rt, ctx, 0x08B36018u, {slot + 0x48u, 0u, 0x40u});
            slot += 0x90u;
        }
        put(rt, self + 4u, arr);
    }
    tail_call(ctx, 0x08B28DCCu, {self + 8u});
}

}  // namespace
}  // namespace new_batch_main_1584
}  // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1584::name, gt::ReturnKind::kind)
NEW3(0x08ACC184u, func_08ACC184, Word);
NEW3(0x08ACCA18u, func_08ACCA18, Word);
NEW3(0x088944DCu, func_088944DC, Word);
NEW3(0x088D667Cu, func_088D667C, Word);
NEW3(0x08AF09E0u, func_08AF09E0, Word);
NEW3(0x08B0F9C0u, func_08B0F9C0, Word);
NEW3(0x08B0FA54u, func_08B0FA54, Word);
NEW3(0x089069ACu, func_089069AC, Word);
NEW3(0x08A90E90u, func_08A90E90, Word);
NEW3(0x08B09EF4u, func_08B09EF4, Word);
NEW3(0x08B1D124u, func_08B1D124, Word);
NEW3(0x08896AA0u, func_08896AA0, Word);
NEW3(0x08987BE0u, func_08987BE0, Word);
NEW3(0x08987D24u, func_08987D24, Word);
NEW3(0x089FAE20u, func_089FAE20, Word);
NEW3(0x088EF110u, func_088EF110, Word);
