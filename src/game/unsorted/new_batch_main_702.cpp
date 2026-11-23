// New batch 702 (main session): functions whose only evidence is the asm; structured C from `tools.disasm`.
// Draft only: the differential gate decides which of them land. Every body keeps the original's exits (`v0` on each
// path, including the ones the branch delay slot overwrites), the call order and the memory it writes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_702 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

s32 mul32(s32 a, s32 b) { return static_cast<s32>(static_cast<u32>(a) * static_cast<u32>(b)); }

// Callee-saved registers a body keeps its arguments in and puts back.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};
struct SavedS1 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS1(AllegrexContext &c) : ctx(c), value(c.gpr[17]) {}
    ~SavedS1() { ctx.gpr[17] = value; }
};
struct SavedS2 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS2(AllegrexContext &c) : ctx(c), value(c.gpr[18]) {}
    ~SavedS2() { ctx.gpr[18] = value; }
};
struct SavedS3 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS3(AllegrexContext &c) : ctx(c), value(c.gpr[19]) {}
    ~SavedS3() { ctx.gpr[19] = value; }
};
struct SavedS4 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS4(AllegrexContext &c) : ctx(c), value(c.gpr[20]) {}
    ~SavedS4() { ctx.gpr[20] = value; }
};
struct SavedS5 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS5(AllegrexContext &c) : ctx(c), value(c.gpr[21]) {}
    ~SavedS5() { ctx.gpr[21] = value; }
};
struct SavedS6 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS6(AllegrexContext &c) : ctx(c), value(c.gpr[22]) {}
    ~SavedS6() { ctx.gpr[22] = value; }
};

// The PSP's `ll`/`sc` refcount decrement: one word, minus one, always stored here (a real `sc` retries until it stores).
u32 refcount_decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

// A `lw v0, slot(vtable); jalr v0` virtual call on a refcounted object (v0/v1/f0 are the callee's afterwards).
void virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 target = word(rt, word(rt, object) + slot);
    call_indirect(rt, ctx, target, arguments);
}

// Release of one intrusive reference (PSP shared_ptr): -1 at +4; on the last one the object's virtual destructor at +8
// runs, then -1 at +8; on that last one the deallocator at +0xC runs. The vtable word is re-read before each virtual
// call, as the original's `lw v1, 0(s0)` does (the destructor may replace it).
void release_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (refcount_decrement(rt, object + 4u) != 1u) return;
    virtual_call(rt, ctx, object, 8u, {object});
    if (refcount_decrement(rt, object + 8u) != 1u) return;
    virtual_call(rt, ctx, object, 0xCu, {object});
}
// The same release for an object whose +4 count is not touched: only +8, and the deallocator at +0xC.
void release_object_second_count(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (refcount_decrement(rt, object + 8u) != 1u) return;
    virtual_call(rt, ctx, object, 0xCu, {object});
}
// The COW string buffer at `member`: unless it is the static empty string (its data pointer sits 0xC past the sentinel),
// decrement the use count 4 bytes ahead of the data with 0x08B60804 and, when that was the last use, free the block
// (0x08B93554, the caller's frame passed as its second argument).
void release_cow_buffer(Runtime &rt, AllegrexContext &ctx, u32 member, u32 sentinel, u32 free_function, u32 sp) {
    const u32 buffer = word(rt, member);
    const u32 inner = buffer - 0xCu;
    if (inner == sentinel) return;
    const u32 users = call(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu});
    if (!(static_cast<s32>(users) > 0)) call(rt, ctx, free_function, {inner, sp});
}

// The class destructor shape of 0x08BC12AC: five refcounted members (0xA0, 0x98, 0x8C, 0x84, 0x2C) released in that
// order, the vtable moving to the base's between the fourth and the fifth, and a sixth member (0x24) released on its +8
// count only. `v0` ends as the base vtable.
void destroy_members(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 base_vtable, u32 last_vtable) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, vtable);
    release_object(rt, ctx, word(rt, self + 0xA0u));
    release_object(rt, ctx, word(rt, self + 0x98u));
    release_object(rt, ctx, word(rt, self + 0x8Cu));
    release_object(rt, ctx, word(rt, self + 0x84u));
    put(rt, self, base_vtable);
    release_object(rt, ctx, word(rt, self + 0x2Cu));
    release_object_second_count(rt, ctx, word(rt, self + 0x24u));
    put(rt, self, last_vtable);
    ctx.gpr[2] = last_vtable;
}
// The same destructor shape whose body ends with a tail call of 0x08B64654(this) after the frame is popped.
void destroy_members_then_tail(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 base_vtable, u32 last_vtable, u32 tail) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, vtable);
        release_object(rt, ctx, word(rt, self + 0xA0u));
        release_object(rt, ctx, word(rt, self + 0x98u));
        release_object(rt, ctx, word(rt, self + 0x8Cu));
        release_object(rt, ctx, word(rt, self + 0x84u));
        put(rt, self, base_vtable);
        release_object(rt, ctx, word(rt, self + 0x2Cu));
        release_object_second_count(rt, ctx, word(rt, self + 0x24u));
        put(rt, self, last_vtable);
        ctx.gpr[2] = last_vtable;
    }
    tail_call(ctx, tail, {self});
}

void func_08BC1538(Runtime &rt, AllegrexContext &ctx) {
    destroy_members_then_tail(rt, ctx, 0x08CC5200u, 0x08CC5220u, 0x08CC3000u, 0x08B64654u);
}
void func_08BD045C(Runtime &rt, AllegrexContext &ctx) { destroy_members(rt, ctx, 0x08CC53A0u, 0x08CC53C0u, 0x08CC3000u); }
void func_08BD06E8(Runtime &rt, AllegrexContext &ctx) {
    destroy_members_then_tail(rt, ctx, 0x08CC53A0u, 0x08CC53C0u, 0x08CC3000u, 0x08B64654u);
}

// ---- 0x08BD972C / 0x08BD99B4: destructor of a class with refcounted members and one plain buffer ----
// vtable 0x08CC5608, then the members at 0x148, 0x140, 0x50, 0x48 and 0x3C released, and the pointer at 0x54 freed by
// 08B93554(this-0xC, frame) unless it sits on the sentinel 0x08D75298 or 08B60804(p-4, -1) still counts references.
// The body then calls 0x08BD7388(this); 0x08BD99B4 additionally calls 0x08B64654(this), and v0 is the last call's.
void destroy_members_bd(Runtime &rt, AllegrexContext &ctx, bool extra_call) {
    const u32 self = ctx.gpr[4];
    SavedS0 saved0(ctx);
    SavedS1 saved1(ctx);
    SavedS2 saved2(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = self;
    put(rt, self, 0x08CC5608u);
    release_object(rt, ctx, word(rt, self + 0x148u));
    release_object(rt, ctx, word(rt, self + 0x140u));
    ctx.gpr[18] = self + 0x44u;
    release_cow_buffer(rt, ctx, self + 0x54u, 0x08D75298u, 0x08B93554u, frame.at(0u));
    release_object(rt, ctx, word(rt, self + 0x50u));
    release_object(rt, ctx, word(rt, self + 0x48u));
    release_object(rt, ctx, word(rt, self + 0x3Cu));
    call(rt, ctx, 0x08BD7388u, {self});
    if (extra_call) call(rt, ctx, 0x08B64654u, {self});
}
void func_08BD972C(Runtime &rt, AllegrexContext &ctx) { destroy_members_bd(rt, ctx, false); }
void func_08BD99B4(Runtime &rt, AllegrexContext &ctx) { destroy_members_bd(rt, ctx, true); }

// ---- 0x08BE1AD4: destructor of a wider class, same intrusive-pointer members plus one COW string ----
// vtable 0x08CC68D0, the member at 0x68 released, the buffer at 0x50 unshared (sentinel 0x08D75298), then the members at
// 0x4C, 0x44 and 0x3C; the vtable moves to 0x08CC68F0, the member at 0x2C is released, 0x24 on its +8 count only, and
// the final vtable 0x08CC3000 is stored; v0 ends as that address.
void func_08BE1AD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedS0 saved0(ctx);
    SavedS1 saved1(ctx);
    SavedS2 saved2(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = self;
    put(rt, self, 0x08CC68D0u);
    release_object(rt, ctx, word(rt, self + 0x68u));
    release_cow_buffer(rt, ctx, self + 0x50u, 0x08D75298u, 0x08B93554u, frame.at(0u));
    release_object(rt, ctx, word(rt, self + 0x4Cu));
    ctx.gpr[18] = self + 0x40u;
    release_object(rt, ctx, word(rt, ctx.gpr[18] + 4u));
    release_object(rt, ctx, word(rt, self + 0x3Cu));
    put(rt, self, 0x08CC68F0u);
    release_object(rt, ctx, word(rt, self + 0x2Cu));
    release_object_second_count(rt, ctx, word(rt, self + 0x24u));
    put(rt, self, 0x08CC3000u);
    ctx.gpr[2] = 0x08CC3000u;
}

// ---- 0x08ACD5D4: one step of a loader state machine ----
// a0 = the owner (its byte at +0x304 asks for the hurry-up path), a1 = the object. While the flag byte at object +0xE8
// is set: the mutex at object +0x84 and the inner one at *(object+0xB0)+0x164 bracket a status query (0x08C7ADE8 over
// the words at +0xB4 / +0xC0 / +0xBC and the owner's frame). Status 0 appends a 0xC-byte record to the list its
// arithmetic on the words at +4 / +0x10 / +0x14 of *(object+0xAC) addresses (0x08B79A88 sizes the buffer), waits and
// repeats; 0x80618001 waits 10000 (and raises the flag at +0xE1) or 1000, or runs 0x08ACD4A8; anything else clears the
// flag and returns. Every `v0` the original leaves is kept, including the two paths where a delay-slot load wins.

// ---- 0x08A6FDF0: append a formatted run to a COW string ----
// a0 = the string owner (word at +0 is the data pointer, the 0xC-byte header ahead of it holds length, capacity and a
// signed limit), a1 = an object whose virtual at +0xC answers the text to append (its a0 gets the caller's slot at
// sp+4). 0x08B85EB8 opens the run, each byte goes through one of three paths: control characters 7..13 map to a fixed
// replacement string (2 bytes), printable 0x20..0x7E is appended through 0x08B864EC when the capacity is short or the
// limit positive, everything else is formatted by 0x08B3767C/0x08B35F60 and appended; 0x08BEED1C does the appending.
// A closing 1-byte run ends it, the returned string is unshared (sentinel 0x08D74FD0, free 0x08B8542C), and v0 = a0.
void func_08A6FDF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedS0 saved0(ctx);
    SavedS1 saved1(ctx);
    SavedS2 saved2(ctx);
    SavedS3 saved3(ctx);
    SavedS4 saved4(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[17] = self;
    const u32 method = word(rt, word(rt, source) + 0xCu);
    call_indirect(rt, ctx, method, {frame.at(4u), source});
    u32 data = word(rt, frame.at(4u));
    call(rt, ctx, 0x08B85EB8u, {self, 0x08CB08BCu, frame.at(1u)});
    for (;;) {
        const u32 raw = rt.memory().load8(data);
        if (raw == 0u) break;
        const s32 character = static_cast<std::int8_t>(raw);
        if (static_cast<u32>(character - 7) < 7u) {
            u32 replacement = 0x08CB08D8u;
            switch (character) {
            case 7: replacement = 0x08CB08C0u; break;
            case 8: replacement = 0x08CB08C4u; break;
            case 9: replacement = 0x08CB08C8u; break;
            case 10: replacement = 0x08CB08CCu; break;
            case 11: replacement = 0x08CB08D0u; break;
            case 12: replacement = 0x08CB08D4u; break;
            case 13: replacement = 0x08CB08D8u; break;
            default: break;
            }
            call(rt, ctx, 0x08BEED1Cu, {self, replacement, 2u});
            data += 1u;
            continue;
        }
        if (static_cast<u32>(character - 0x20) < 0x5Fu) {
            const u32 header = word(rt, self) - 0xCu;
            const u32 length = word(rt, header);
            const u32 capacity = word(rt, header + 4u);
            const u32 needed = length + 1u;
            u32 index;
            if (capacity < needed) {
                call(rt, ctx, 0x08B864ECu, {self, needed});
                index = word(rt, word(rt, self) - 0xCu);
            } else if (static_cast<s32>(word(rt, header + 8u)) > 0) {
                call(rt, ctx, 0x08B864ECu, {self, needed});
                index = word(rt, word(rt, self) - 0xCu);
            } else {
                index = length;
            }
            const u32 buffer = word(rt, self);
            rt.memory().store8(buffer + index, static_cast<u8>(character));
            put(rt, buffer - 4u, 0u);
            put(rt, buffer - 0xCu, needed);
            rt.memory().store8(buffer + needed, 0u);
            data += 1u;
            continue;
        }
        call(rt, ctx, 0x08B3767Cu, {frame.at(8u), 0xAu, 0x08CB08DCu});
        const u32 formatted = call(rt, ctx, 0x08B35F60u, {frame.at(8u)});
        call(rt, ctx, 0x08BEED1Cu, {self, frame.at(8u), formatted});
        data += 1u;
    }
    call(rt, ctx, 0x08BEED1Cu, {self, 0x08CB08BCu, 1u});
    release_cow_buffer(rt, ctx, frame.at(4u), 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    ctx.gpr[2] = self;
}

// ---- 0x08C789F4: read a run of bytes from a stream object into an 8-word result ----
// a1 = stream (its +0x90 object's virtual +0x14 gives the count), a2/a3 the 64-bit offset so far and t0 a mode flag.
// The 64-bit position is carried in (s2, s3) and passed to 0x08C77B74, which fills the stack result; v0 = a0.
void func_08C789F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 stream = ctx.gpr[5];
    const u32 low_arg = ctx.gpr[6];
    const u32 high_arg = ctx.gpr[7];
    const u32 mode = ctx.gpr[8];
    SavedS0 saved0(ctx);
    SavedS1 saved1(ctx);
    SavedS2 saved2(ctx);
    SavedS3 saved3(ctx);
    SavedS4 saved4(ctx);
    SavedS5 saved5(ctx);
    SavedS6 saved6(ctx);
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[17] = out;
    ctx.gpr[22] = mode;
    ctx.gpr[21] = high_arg;
    ctx.gpr[20] = low_arg;
    ctx.gpr[16] = stream;
    u32 count = 0u;
    const u32 object = word(rt, stream + 0x90u);
    if (object != 0u) {
        const u32 got = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object});
        if (!(static_cast<s32>(got) < 0)) count = got;
    }
    put(rt, out + 4u, 0xFFFFFFFFu);
    put(rt, out + 0u, 0xFFFFFFFFu);
    put(rt, out + 8u, 0u);
    put(rt, out + 0xCu, 0u);
    put(rt, out + 0x10u, 0u);
    put(rt, out + 0x14u, 0u);
    put(rt, out + 0x18u, 0u);
    put(rt, out + 0x1Cu, 0u);
    const u32 any_32 = (low_arg | high_arg) != 0u ? 1u : 0u;
    const u32 empty = static_cast<s32>(count) < 1 ? 1u : 0u;
    const u32 stop = empty & any_32;
    const u64 product = static_cast<u64>(low_arg) * static_cast<u64>(count);
    if (call(rt, ctx, 0x08B61534u, {stream + 0x24u}) == 0u) {
        ctx.gpr[2] = out;
        return;
    }
    if (stop != 0u) {
        ctx.gpr[2] = out;
        return;
    }
    if (rt.memory().load8(stream + 0x8Cu) != 0u) {
        const u32 moved = word(rt, stream + 8u) ^ word(rt, stream + 4u);
        const u32 updated = (moved != 0u ? 1u : 0u) + word(rt, stream + 0x84u);
        put(rt, stream + 4u, word(rt, stream + 0x78u));
        put(rt, stream + 8u, updated);
        put(rt, stream + 0xCu, word(rt, stream + 0x88u));
        put(rt, stream + 0x84u, updated);
        rt.memory().store8(stream + 0x8Cu, 0u);
    }
    u32 position_low = static_cast<u32>(product);
    u32 position_high = static_cast<u32>(product >> 32) +
                        static_cast<u32>(mul32(static_cast<s32>(low_arg), static_cast<s32>(count) >> 31)) +
                        static_cast<u32>(mul32(static_cast<s32>(count), static_cast<s32>(high_arg)));
    const u32 six_words[6] = {word(rt, stream + 0x30u), word(rt, stream + 0x34u), word(rt, stream + 0x38u),
                              word(rt, stream + 0x3Cu), word(rt, stream + 0x40u), word(rt, stream + 0x44u)};
    for (u32 i = 0; i < 6u; ++i) put(rt, frame.at(4u * i), six_words[i]);
    if (rt.memory().load8(stream + 0x81u) != 0u && mode == 1u) {
        const u32 object_again = word(rt, stream + 0x90u);
        if (call_indirect(rt, ctx, word(rt, word(rt, object_again) + 0x18u), {object_again}) != 0u) {
            const u32 delta = word(rt, stream + 8u) - word(rt, stream + 0xCu);
            const u32 sum = position_low + delta;
            const u32 carry = sum < position_low ? 1u : 0u;
            position_high = position_high + static_cast<u32>(static_cast<s32>(delta) >> 31) + carry;
            position_low = sum;
        } else {
            const u32 object_third = word(rt, stream + 0x90u);
            const u32 size = word(rt, stream + 8u) - word(rt, stream + 4u);
            const u32 read = call_indirect(rt, ctx, word(rt, word(rt, object_third) + 0x1Cu),
                                          {object_third, stream + 0x60u, word(rt, stream + 0x94u),
                                           word(rt, stream + 0x9Cu), size});
            const u32 base = word(rt, stream + 0x94u) + read - word(rt, stream + 0xA0u);
            const u32 sum = position_low + base;
            const u32 carry = sum < position_low ? 1u : 0u;
            position_high = position_high + static_cast<u32>(static_cast<s32>(base) >> 31) + carry;
            position_low = sum;
            const u32 next_words[6] = {word(rt, stream + 0x60u), word(rt, stream + 0x64u), word(rt, stream + 0x68u),
                                       word(rt, stream + 0x6Cu), word(rt, stream + 0x70u), word(rt, stream + 0x74u)};
            for (u32 i = 0; i < 6u; ++i) put(rt, frame.at(4u * i), next_words[i]);
        }
    }
    call(rt, ctx, 0x08C77B74u, {frame.at(0x20u), stream, position_low, position_high, mode, frame.at(0u)});
    put(rt, out + 4u, word(rt, frame.at(0x24u)));
    put(rt, out + 0u, word(rt, frame.at(0x20u)));
    put(rt, out + 8u, word(rt, frame.at(0x28u)));
    put(rt, out + 0xCu, word(rt, frame.at(0x2Cu)));
    put(rt, out + 0x10u, word(rt, frame.at(0x30u)));
    put(rt, out + 0x14u, word(rt, frame.at(0x34u)));
    put(rt, out + 0x18u, word(rt, frame.at(0x38u)));
    put(rt, out + 0x1Cu, word(rt, frame.at(0x3Cu)));
    ctx.gpr[2] = out;
}

} // namespace
} // namespace new_batch_main_702
} // namespace gt::game

#define NEW702(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_702::name, gt::ReturnKind::kind)
NEW702(0x08A6FDF0u, func_08A6FDF0, Word);
NEW702(0x08BC1538u, func_08BC1538, Word);
NEW702(0x08BD045Cu, func_08BD045C, Word);
NEW702(0x08BD06E8u, func_08BD06E8, Word);
NEW702(0x08BD972Cu, func_08BD972C, Word);
NEW702(0x08BD99B4u, func_08BD99B4, Word);
NEW702(0x08BE1AD4u, func_08BE1AD4, Word);
NEW702(0x08C789F4u, func_08C789F4, Word);
