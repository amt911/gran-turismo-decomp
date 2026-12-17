// New batch, main session 56: 80 short functions the recompiler emitted, none decompiled before, written by hand as
// structured C from `tools.disasm`. Several repeat a shape, which the helpers hold: the "allocate an object, fill it, hand
// it to a registry" constructors (0x08C24xxx..0x08C37xxx), the C++ pointer-to-member call pairs (0x08BEExxx..0x08C3Axxx),
// and the two constructors with a string-keyed lookup (0x08C5Cxxx / 0x08C5Fxxx). v0 is left as the original leaves it on
// every path (a callee that never writes v0 hands the previous value on). No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_56_p9 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
// `jalr v0` with the target in v0 (the compiler's pointer-to-member call): v0 holds the target at the call.
GuestResult call_through(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call_full(rt, ctx, target, arguments);
}
// `lw v1, (object); lw v0, slot(v1); jalr v0`.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_full(rt, ctx, target, arguments);
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
float float_bits(u32 bits) { return std::bit_cast<float>(bits); }

// C++ pointer to member as the compiler lays it out: `adjust` (bit 0 = virtual, the rest is twice the this-adjustment) and
// `pointer` (the function, or the vtable offset when virtual). Gives the adjusted object and the function to call.
void resolve_member(Runtime &rt, u32 base, u32 adjust, u32 pointer, u32 &object, u32 &target) {
    object = base + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    target = (adjust & 1u) != 0u ? word(rt, word(rt, object) + pointer) : pointer;
}

// --- a node walk over [first, last) with stride 0x10: each node's first word minus 0xC is an object; unless it is the global
// sentinel 0x08D75298 (or `sentinel`), 0x08B60804(word - 4, -1) is asked and a non-positive answer runs `action(object, frame)`.
void walk_nodes(Runtime &rt, AllegrexContext &ctx, u32 sentinel, u32 action) {
    u32 node = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (node == last) return;
    do {
        const u32 value = word(rt, node);
        ctx.gpr[2] = value;
        const u32 object = value - 0xCu;
        if (object != sentinel) {
            const s32 count = static_cast<s32>(call(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu}));
            if (count <= 0) call(rt, ctx, action, {object, frame.at(0)});
        }
        node += 0x10u;
    } while (node != last);
}

// --- a freshly allocated 0x24-byte object (allocator 0x08A5BC20, constructor 0x08A80214(object, a1)), with the vtable `vtable`
// and the two word pairs at a2 / a3 stored at +0x14/+0x18 and +0x1C/+0x20, is put in a frame slot, handed to 0x08A5D414 and
// 0x08A7C5C8(a0, slot copy) and the copy released with 0x08A5B9EC.
void new_registered_object(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 holder = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 first_pair = ctx.gpr[6];
    const u32 second_pair = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 second_low = word(rt, second_pair);
    const u32 first_low = word(rt, first_pair);
    const u32 second_high = word(rt, second_pair + 4u);
    const u32 first_high = word(rt, first_pair + 4u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A80214u, {object, argument});
    put(rt, object, vtable);
    put(rt, object + 0x18u, first_high);
    put(rt, object + 0x14u, first_low);
    put(rt, object + 0x20u, second_high);
    put(rt, object + 0x1Cu, second_low);
    put(rt, frame.at(0), object);
    call(rt, ctx, 0x08A5D414u, {frame.at(4), frame.at(0)});
    call(rt, ctx, 0x08A7C5C8u, {holder, frame.at(4)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4)});
}

// --- erase-shaped move: a0 = a vector (end pointer at +4), a1 = the destination iterator, a2 = the source iterator; the
// elements from a2 to the end are copied down one by one with `copy`, `finish(end, frame)` closes the range, and the end
// pointer drops by the moved span (rounded down to whole words); v0 = the destination.
void vector_move_down(Runtime &rt, AllegrexContext &ctx, u32 copy, u32 finish) {
    const u32 vector = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const s32 count = static_cast<s32>(word(rt, vector + 4u) - source) >> 2;
    u32 to = destination;
    u32 from = source;
    if (count > 0) {
        for (s32 index = 0; index != count;) {
            call(rt, ctx, copy, {to, from});
            ++index;
            from += 4u;
            to += 4u;
        }
    }
    call(rt, ctx, finish, {to, word(rt, vector + 4u), frame.at(0)});
    const u32 span = (source - destination) & ~3u;
    put(rt, vector + 4u, word(rt, vector + 4u) - span);
    ctx.gpr[2] = destination;
}

// --- two-stage constructor: a0 = this, a1 = a string, a2 = a flag; `base(this, 0, 0)` runs under the first vtable, the second
// vtable is stored and, when the string matches both keys (0x08CB57E4, 0x08CB57E8 through 0x08B35FD8), 0x08B61B90 parses it into
// a frame slot and `base(this, slot word, 0)` runs again; the slot is released with 0x08B61BC8.
void keyed_constructor_a(Runtime &rt, AllegrexContext &ctx, u32 first_vtable, u32 second_vtable, u32 base) {
    const u32 self = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x20u);
    put(rt, self + 4u, flag);
    put(rt, self, first_vtable);
    put(rt, self + 8u, 0u);
    call(rt, ctx, base, {self, 0u, 0u});
    put(rt, self, second_vtable);
    if (call(rt, ctx, 0x08B35FD8u, {text, 0x08CB57E4u}) == 0u) return;
    if (call(rt, ctx, 0x08B35FD8u, {text, 0x08CB57E8u}) == 0u) return;
    call(rt, ctx, 0x08B61B90u, {frame.at(0), text, 0u});
    call(rt, ctx, base, {self, word(rt, frame.at(0)), 0u});
    call(rt, ctx, 0x08B61BC8u, {frame.at(0)});
}
// The same with the member at +8 built by 0x08B5C230(this, text, flag) and released / refilled around the parse.
void keyed_constructor_b(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x20u);
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB7C0u);
    ctx.gpr[2] = 0x08CDB7C0u;
    const u32 member = call(rt, ctx, 0x08B5C230u, {self, text, flag});
    put(rt, self + 8u, member);
    put(rt, self, 0x08CDBA98u);
    ctx.gpr[2] = 0x08CDBA98u;
    if (call(rt, ctx, 0x08B35FD8u, {text, 0x08CB57E4u}) == 0u) return;
    if (call(rt, ctx, 0x08B35FD8u, {text, 0x08CB57E8u}) == 0u) return;
    call(rt, ctx, 0x08B61BC8u, {self + 8u});
    call(rt, ctx, 0x08B61B90u, {self + 8u, text, 0u});
}

// --- the member-call pair: a0 = this, a1 = a result slot, a2 = pointer to a base pointer. The member pointer at this+0x14/+0x18
// is called on the base, the member pointer at this+0x1C/+0x20 on its result, `parse(sp, result)` turns that into a frame
// object, the slot is assigned from it when it is not the frame itself, and the frame object is released.
void member_pair_call(Runtime &rt, AllegrexContext &ctx, u32 parse) {
    const u32 self = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    const u32 base_pointer = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 base = word(rt, base_pointer);
    const u32 pointer = word(rt, self + 0x14u);
    u32 object = 0u;
    u32 target = 0u;
    resolve_member(rt, base, adjust, pointer, object, target);
    const u32 first = call_through(rt, ctx, target, {object, pointer, base, adjust}).v0;
    resolve_member(rt, first, word(rt, self + 0x20u), word(rt, self + 0x1Cu), object, target);
    const u32 second = call_through(rt, ctx, target, {object, first}).v0;
    call(rt, ctx, parse, {frame.at(0), second});
    if (slot != frame.at(0)) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(0))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}
// --- the member call with a constructed argument: a0 = this, a1 = a base pointer holder, a2 = the argument for `construct`;
// the member pointer at this+0x14/+0x18 is called on the base, the second at +0x24/+0x28 on its result with the
// argument object built on the frame by `construct(sp, a2)`, which `0x08A5B9EC` releases.
void member_call_with_argument(Runtime &rt, AllegrexContext &ctx, u32 construct) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 pointer = word(rt, self + 0x14u);
    u32 object = 0u;
    u32 target = 0u;
    resolve_member(rt, base, adjust, pointer, object, target);
    const u32 first = call_through(rt, ctx, target, {object, pointer, base, adjust}).v0;
    resolve_member(rt, first, word(rt, self + 0x28u), word(rt, self + 0x24u), object, target);
    call(rt, ctx, construct, {frame.at(0), argument});
    call_through(rt, ctx, target, {object, frame.at(0)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

// 0x08BBE6F0 (a0 = first node, a1 = last node, stride 0x10): the node walk with action 0x08B93554.

// 0x08BBEBE4: the same walk (it differs only in where the compiler put the loop test).

// 0x08C2B76C (a0 = first, a1 = last, a2 = destination; stride 0xC): each element is copied to the destination (when it is
// not null) with 0x08A6972C(dest, src), the word at +4 and 0x08A76ABC(dest + 8, src + 8); v0 = the end of the destination.

// 0x0880C0AC (a0 = this, a1 = pointer to a word): 0x08B344E0(this); the frame pair {vtable 0x0880C838, this} (or {0, 0} when
// the word is zero) goes to 0x0886924C(this + 0x30, pair); the word is copied to this+0x208 with 0x08A5BAD8 (unless a1 is
// that very address); 0x08B3457C(this).

// 0x08843680 / 0x08843DF4 (a0 = a result slot): 0x088435A8(frame) fills a handle; a null handle asserts with 0x08C9C7CC;
// the member at `offset` of 0x08843404(handle) goes through 0x08A85B1C(frame + 4, member); the slot takes the frame copy with
// 0x08A5BAD8 (unless it is the frame copy) and both frame objects are released.
void handle_member_copy(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 slot = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088435A8u, {frame.at(0)});
    const u32 handle = word(rt, frame.at(0));
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C7CCu});
    const u32 record = call(rt, ctx, 0x08843404u, {handle});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(4), word(rt, record + offset)});
    if (slot != frame.at(4)) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(4))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

// 0x08C4F268 (a0 = first, a1 = last, a2 = destination; stride 0x10): copies the elements {word at +0 = a byte buffer of
// word(+4) bytes, bytes +8 and +9, word +0xC}, allocating each destination buffer with 0x08B6461C(size); v0 = the end.



void func_08C5CD5C(Runtime &rt, AllegrexContext &ctx) { keyed_constructor_a(rt, ctx, 0x08CDB838u, 0x08CDB890u, 0x08B60910u); }



// 0x0880D564 (a0 = this, a1 = an argument): 0x0896D6A4(this, a1) and 0x0880C020(this->0xE8, a1); when the member at +0xE8 is
// still set, the object at +0xEC is released through its vtable slot 0 and both members are cleared; then the function-local
// static at 0x08D75100 is created once (guard byte 0x08D750F8, 0x08B6441C / 0x08B64494 around the construction, vtable
// 0x08CBCD90) and its address is stored at +0xEC. v0 is 0x000A0000 (a `lui` leftover) unless the construction ran.

// 0x088EBAC8 (a0 = an object): 0x08B08754(member at +0x538, 0x088EE14C); the member's vtable slot 0xD4; when the byte at +0x521
// is set: this vtable slot 0x10, then the member's 0x08B08544 / 0x08B0859C / 0x08B085F4 with (0, 0), its vtable slot 0xF8 with
// (0, 0), and +0x578 / +0x57C / +0x580 = -1, byte +0x588 = 0; ends in a tail call through the member's vtable slot 0xD8.

// 0x08908F70 (a0 = a table: count at +4, entries of 0x10 bytes at the pointer at +0x24; a1 = a query): the entry whose
// 0x08908DD0(entry, query) distance is the smallest (strictly below FLT_MAX) wins; v0 = that entry (0 if none), v1 = its
// distance's bits.

// 0x08938BEC (a0 = this): 0x08938DC8 fills a 0x3C-byte block on the frame, which is copied down; its words +0x20 / +0x10
// go to this+4 / this+8; when the word the first points at is 'BDTG' (0x42445447), 0x08938AA4 and 0x0893A31C(this + 0x28,
// that block's +0xC, 3) run and v0 = this->+8, otherwise v0 = -1.

// 0x08978C74 (a0 = this): destructor: vtable 0x08CBB740, the four members at +0x19C..+0x1A8 released with 0x08A5B9EC (last
// first), the lists at +0x18C / +0x184 with 0x08BEDDC4, the buffer at +0x74 (end at +0x84, size rounded to words) freed with
// 0x08A5BC54, then 0x08B28BE0(+0x48), 0x08B28DC4(+0x20), 0x08BEDD64(+0x18), 0x08A780B0(this) and a tail call
// 0x08A5BC54(this, 0x210, 4).

// 0x089C677C (a0 = this, a1 = pointer to a key): under the lock 0x08CF4E98 (0x08B344E0 / 0x08B3457C), the list at +0x4C
// (first node at +0x54, next through 0x08B5F100) is searched for a node whose object (+0x14; null asserts with 0x08CA638C)
// accepts the key through 0x089F0B0C; v0 = 1 when one does, else 0.

// 0x089EF980 (a0 = this): destructor body: vtables 0x08CBF080 at +0 and 0x08CBF2BC at +0x38, 0x08A5B9EC(+0x244), (+0x240),
// then the two reference-counted strings at +0x23C and +0x238 (a count word at -4, the string at -0xC; the shared empty
// string 0x08D74FD0 is skipped) are released through 0x08B8542C when 0x08B60804 reports no users, and 0x089E2430(this).

// 0x08A8DFC8 (a0 = a stack-like object: top pointer at +0x48 (end at +0x44), current item at +0x50): pops the top slot (-4),
// finishes the item that was current (0x08C2BA70(item, item->+8), 0x08B64654(item)), makes the new top current (or clears it
// when the stack is empty) and ends in a tail call: 0x08A8C688(this) when empty or when the old item's flag byte (+0x20) was
// clear, else 0x08A8C628(this, 0x08A67DE4(this->0x60->+8, 0x08A8BFE8(this))).

// 0x08AA2F1C (a0 = a result object, a1 = pointer to a holder): the holder (null asserts with 0x08CB2B50) fills a frame
// string through its vtable slot 0xC, 0x08A6D2D4 / 0x08A76ABC turn it into the result, the frame strings are released and
// the shared-string header is dropped through 0x08B8542C; v0 = the result object.
void func_08AA2F1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const u32 holder_pointer = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = word(rt, holder_pointer);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2B50u});
    call_virtual(rt, ctx, holder, 0xCu, {frame.at(4), holder});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(8), frame.at(4)});
    call(rt, ctx, 0x08A76ABCu, {result, frame.at(8)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8)});
    const u32 text = word(rt, frame.at(4));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0)});
    }
    ctx.gpr[2] = result;
}

// 0x08B126BC (a0 = an object): a 64-bit saturating difference: (object's slot 0xD0 answer + 0x100000) minus the answer of
// 0x08B122C4 on a frame buffer (0 when that answer is negative), 0 when it would be negative. v0 / v1 = low / high.

// 0x08B617E4 (a0, a1, a2 = count, a3, t0): when a2 is non-zero, 0x08B61484(0x08B61664(a0), a1, a2) is tried first and its
// result is the answer if it differs from a2; otherwise 0x08B61484(0x08B61664(a0), a3, t0) is added to the total.
void func_08B617E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first_target = ctx.gpr[4];
    const u32 first_pointer = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 second_pointer = ctx.gpr[7];
    const u32 second_count = ctx.gpr[8];
    GuestFrame frame(ctx, 0x20u);
    u32 total = 0u;
    if (count != 0u) {
        const u32 stream = call(rt, ctx, 0x08B61664u, {first_target});
        total = call(rt, ctx, 0x08B61484u, {stream, first_pointer, count});
        if (count != total) {
            ctx.gpr[2] = total;
            return;
        }
    }
    const u32 stream = call(rt, ctx, 0x08B61664u, {first_target});
    total += call(rt, ctx, 0x08B61484u, {stream, second_pointer, second_count});
    ctx.gpr[2] = total;
}

// 0x08B77654 (a0 = an object): the weak-symbol guard (0x08B79E68 is always present) then 0x08B79E68 / 0x08B796C4; when they
// differ, 0x08C7A960(0x08C96B9C, 0x08C96B94) and 0x08C7AAA8(a0) run; 0x08B7AE14 / 0x08B7A0A8 on the first result, and when
// 0x08C7A8E0() answers something else than that, 0x08C7A8D0 (with a frame word), 0x08C7A8C8 and 0x08C7AAA8(a0); ends
// with 0x08C7A908(1, 0, 0, 0, 0).

// 0x08C1CE44 (a0, a1 = two tree headers: root +8, left-most +0xC, right-most +0x10, anchor +4, size +0x14): swaps their
// contents, fixing the roots' parent links to the other header's anchor; v0 / v1 = the old sizes of a1 / a0.

// 0x08C215DC / 0x08C216A4 (a0 = a descriptor with a value at +8, a1 = a target): the object 0x08A6158C(a1) points at (null
// asserts with 0x08CB0284) is asked through its vtable slot 0x30; depending on the flag either 0x08A61DD4(a1, +8) runs first
// and a converted frame string (0x08A85B1C(frame + 4, full_argument)) or 0x08A85B1C(frame, plain_argument) is applied to a1 with
// 0x08A61584, and the string is released.
void flag_convert(Runtime &rt, AllegrexContext &ctx, bool full_when_set, u32 full_argument, u32 plain_argument) {
    const u32 descriptor = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = call(rt, ctx, 0x08A6158Cu, {target});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
    const bool set = call_virtual(rt, ctx, object, 0x30u, {object}).v0 != 0u;
    if (set == full_when_set) {
        call(rt, ctx, 0x08A61DD4u, {target, word(rt, descriptor + 8u)});
        call(rt, ctx, 0x08A85B1Cu, {frame.at(4), full_argument});
        call(rt, ctx, 0x08A61584u, {target, frame.at(4)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(4)});
    } else {
        call(rt, ctx, 0x08A85B1Cu, {frame.at(0), plain_argument});
        call(rt, ctx, 0x08A61584u, {target, frame.at(0)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    }
}

// 0x08C38048 (a0 = this, a2 = pointer to a base pointer, t0 = an argument): 0x08AA2854(t0) gives a pair; the member pointer at
// this+0x14/+0x18 is called on the base, the one at +0x1C/+0x20 is tail-called on its result with (first result, pair).

// 0x08C3E628 (a0 = a heap of 8-byte {word, float} entries, a1 = hole index, a2 = top index, a3 = pointer to the new entry): the
// sift-up of a push: while the hole is above the top and the parent's key is not >= the new key, the parent moves down; then the
// entry is stored in the hole. v0 = the address of the stored entry.

// A shared string's header is 0xC below its text and its use count 4 below: unless it is the shared empty string 0x08D74FD0,
// 0x08B60804(count, -1) answers whether others still use it and, when none do, 0x08B8542C(header, scratch) frees it.
void release_shared_string(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    ctx.gpr[2] = text;
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// 0x08850684 (a0 = a result slot): 0x088547C4(frame) fills a handle (null asserts with 0x08C9D3BC); 0x08854678(handle) and
// 0x088A6C68 give a value that 0x08B2B5E0 maps; 0x088A748C(object, mapped, value) and 0x08A44D9C(frame + 4, mapped, value, 1)
// build a frame string that is copied into the slot (unless it is the slot) and released.

// 0x0888BF70 (a0 = a table owner, a1 = an index, a2 = a flag, a3 = a descriptor, t0 = an optional named object): a record
// {3, a1, flag byte, 0x088A5EE0's pair, the name (0x08896FB8 of t0 + 0x20, copied with 0x08B7C830, or an empty string)} is built on
// the frame; the use counter pair at owner->0x34 + 0x1560 + 0x1B0 * a1 is advanced (the second half moves to the first, the
// first + 1 goes to the second) and 0x088936A4(owner->0x18, record) consumes the record.

// 0x088A3070 (a0 = this): destructor: vtable 0x08CC27E8; 0x08B61FC0 frees the buffer at +0xC; the object at +8 is released
// through its vtable slot 4; the array at +4 (count in the word before it, elements of 0x7C bytes) is destroyed last to first
// through each element's vtable slot 0 and its header freed with 0x08B61FC0; vtable 0x08CC2990.

// 0x088BF760 (a0 = this, a1 = a request): when the byte at request->+4 + 0x69E is set and this vtable slot 0x18(this, 3) is
// non-zero the answer is 3; otherwise the request's pair 0x088DF13C(+8, +0xC) and the request's own floats go to a tail call
// 0x088BBED4(this, 0; f12, f13, f14) (flag set) or 0x088BDC24(this, 0; f12..f15) (flag clear).

// 0x088C066C (a0 = this): a state step: 0x088BCA5C(this); when the state record (+0x24) has no pending count (+8 <= 0) and
// the byte at this->+8 + 3 is 2, its float at +0x28 is put back, +0x24 / +0x34 cleared and 0x088BCC9C(this, 2) runs; then
// states 7 and 9 (byte +0xA5) call 0x088BD0C4(this; f12 = 0); any other state runs 0x088BEC3C(this; f12 = 0), clears bit 0 of the word
// the +0x2C pointer holds and calls 0x088BFE70(this, frame).

// 0x0892D520 (a1 = a record, a2 = four percentages): the unsigned half at a1+0xBA and the signed halves at +0x174, +0x176,
// +0x164, +0x166 are multiplied by the bytes a2[3..7] and divided by 100 with the compiler's multiply-high; v0 = the
// third result.

// 0x08A50AC0 (a0 = this, a1, a2): 0x08A50634(a1, a2, frame, frame + 4) gives a pair; when it differs from the cached pair at
// +0x84 / +0x88 the cache is replaced and 0x08B544B0(0x08CF6930, 0x08C8E8D0, pair) runs; 0x08A50328(a1, a2) gives a value that is
// cached at +0x8C (0x08B54694(value, 0x08CF6930) and 0x08B55B90() when it changed).

// 0x08A79354 (a0 = a result slot, a1 = pointer to a holder): the holder (null asserts with 0x08CB0E38) fills a frame object through
// its vtable slot 0x5C; a new 0x18-byte object (allocator 0x08A5BC20, 0x08A76ACC, vtable 0x08CB6B88, +0x14 copied from the frame
// object with 0x08A6972C) goes through 0x08A76AB4 into a frame slot that is copied to the result (unless it is the result) and released;
// the frame object is released with 0x08A69D68.

// 0x08A7D418 (a0 = a result, a1 = an argument): a new 0x2C-byte object (0x08B62344), vtable 0x08CD4108 (after 0x08CD1F30 for
// 0x08A76AA0(+4)), 0x08A76AAC(+8, frame word = a1), an empty list at +0xC (head +0x10) filled by 0x08A7D1F8(a1, list); the first
// and last links go to +0x24 / +0x28 and 0x08A851CC(result, object) takes it; v0 = the result.

// 0x08A83758 (a0 = a pair holder, a1 = a result slot, a3 = pointer to an object): the 64-bit values map through 0x08B6EE80 /
// 0x08B6683C / 0x08B6F300 and 0x08A83160(frame, ..., result) builds a frame string that is copied to the slot and released;
// the object (null asserts with 0x08CB168C) supplies the second operand through its vtable slot 0x40.
void func_08A83758(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    const u32 object_pointer = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const GuestResult left = call_full(rt, ctx, 0x08B6EE80u, {word(rt, holder + 0x18u), word(rt, holder + 0x1Cu)});
    const u32 object = word(rt, object_pointer);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB168Cu});
    const GuestResult asked = call_virtual(rt, ctx, object, 0x40u, {object});
    const GuestResult right = call_full(rt, ctx, 0x08B6EE80u, {asked.v0, asked.v1});
    const GuestResult sum = call_full(rt, ctx, 0x08B6683Cu, {left.v0, left.v1, right.v0, right.v1});
    const GuestResult mapped = call_full(rt, ctx, 0x08B6F300u, {sum.v0, sum.v1});
    call(rt, ctx, 0x08A83160u, {frame.at(0), sum.v1, mapped.v0, mapped.v1});
    if (slot != frame.at(0)) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(0))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

// 0x08A882A0 (a0 = a descriptor with a float at +0x14, a1 = a result slot, a3 = pointer to an object): the object (null asserts with
// 0x08CB195C) is asked twice through its vtable slot 0x54; the second answer (float) and the descriptor's float go to
// 0x08B6728C and its result to 0x08A87EEC(frame), whose string is copied to the slot (unless it is the slot) and released.

// 0x08B17924: creates two global handles once. 0x08D62B40 from the record {0x08B17444, 0x08D6112C, 0, 0x2800} through
// 0x08B2E314(3, 2) / 0x08B2E134 / 0x08B1B92C, then 0x08D62B3C from {0x08B174C8, 0x08D6112C} through 0x08B2E314(3, -1) / 0x08B2E134 /
// 0x08B1B96C. v0 is the second handle.
void func_08B17924(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, 0x08D62B40u) == 0u) {
        put(rt, frame.at(0), 0x08B17444u);
        put(rt, frame.at(4), 0x08D6112Cu);
        put(rt, frame.at(0xC), 0x2800u);
        put(rt, frame.at(8), 0u);
        const u32 token = call(rt, ctx, 0x08B2E314u, {3u, 2u});
        const u32 thread = call(rt, ctx, 0x08B2E134u, {token});
        put(rt, 0x08D62B40u, call(rt, ctx, 0x08B1B92Cu, {frame.at(0), frame.at(8), thread, 0u}));
    }
    ctx.gpr[2] = word(rt, 0x08D62B3Cu);
    if (word(rt, 0x08D62B3Cu) == 0u) {
        put(rt, frame.at(0xC), 0x08D6112Cu);
        put(rt, frame.at(8), 0x08B174C8u);
        const u32 token = call(rt, ctx, 0x08B2E314u, {3u, 0xFFFFFFFFu});
        const u32 thread = call(rt, ctx, 0x08B2E134u, {token});
        put(rt, 0x08D62B3Cu, call(rt, ctx, 0x08B1B96Cu, {frame.at(8), thread, 0u}));
    }
}

// 0x08B47708 (a0 = this, a1 = a key, a2, a3 = optional pointers): this vtable slot 0x14 runs; the list at +0x30 is searched for the
// entry whose first word equals the key; a hit copies a2 / a3 with 0x08B3F7CC (to entry+4 / entry+0x1A when non-null), runs this vtable
// slot 0x18 and answers 1; no hit runs slot 0x18 too and answers 0.

// 0x08BA61DC (a0 = this, a1 = an output of three floats): a position (x, y, z, w = 1) is built on the frame: from the object at
// +8 through 0x088854DC (when its half at +0x7A is positive; w from 1.0, the others 0) or from the floats at the object at +0x10's
// block (+0x30: y/x/z order); 0x08B4A774(frame, +8 or +0xC, frame, +0x10) runs and the first three floats are copied out.

// 0x08BA8AA8 (a0 = this): destructor: vtable 0x08CC18E0; the shared control block at +0x1C loses its strong (+4) and weak (+8) counts
// and runs its vtable slots 8 / 0xC when each reaches zero; 0x08B8E5D8(+8, +0xC, frame), 0x08B35254(+8) when set; vtable 0x08CBF518.

// 0x08BDFA4C (a0 = a vector with the end pointer at +4, a1 = destination, a2 = source; elements of 0x10 bytes): erase-shaped move:
// each element's half at +0 is copied and its +4 part with 0x08BDF848; 0x08BDDC68(dest end, vector end, frame) closes the range
// and the end pointer drops by the moved span rounded to 0x10; v0 = the destination.

// 0x08C6D18C (a0, a1 = pointer to a pair, a2 = pointer to a pair, a3 = a flags holder, t0 = a pointer to flags, t1 = an output word):
// the flags word at a3+0xC has its mask 0x4A cleared and bit 3 set while 0x08C6C56C(a0, frame pair, frame pair, a3, t0, frame) runs;
// the result pair is kept in the frame and returned; unless bit 2 of *t0 is set the frame's first word goes to *t1.

// 0x0885C8A8 (a0 = this): under the lock at this+8 (0x08B344E0 / 0x08B3457C), for each record of 0x188 bytes in the list at *this whose
// id (+0x1C) is not -1, a frame object is built (0x088A79AC(frame, 0)), 0x08861C2C(this->+4, id, frame) runs and the frame object is
// released with 0x088A7548; then 0x0885C3C8(this).

// 0x0885FE4C (a0 = this, a1 = a flag byte): the owner object at *this has a helper at +0x5AC. With the flag clear the helper is
// started (0x088D6E58) and polled (0x088D9E58, 0x08B1A844 giving up, 0x08B2E2B8(0x2710) between tries), then 0x088D78EC(helper,
// helper + 4, 0) and 0x0885EBDC(this) are polled (0x08B2E2B8(0x3E80) between tries); the answer is 1 only when all succeeded; the
// helper is closed (0x088DB974) and the byte at owner + 0x3FDB cleared.

// 0x08878D44 (a0 = an object): 0x08AB85F0(frame); the frame's value (0x08AB856C) goes to 0x088755B4(object, value) and the next one
// (0x08AB856C again) to 0x088756F0(object, 0x08CA008C, value); a non-null result is passed through 0x0886A9A0(result, 2) and, when
// that is non-null too, 0x08885288(second, first); the frame string is released like a shared string.

// 0x08A5B5C0 (a0 = a result slot, a1 = a source, a2 = a descriptor, a3 = a count): the source's object at +0x38 (null asserts with
// 0x08CAFB04) is asked through its vtable slot 0x120 for an element size, times a3; added to the descriptor's +0x1C or to the +0xC of
// the one at +0x18 (null asserts with 0x08CAFB0C) it gives an end; 0x08A57B54(frame, source + 0x38, descriptor + 0x18, end) builds a
// frame string that is copied to the slot and released; v0 = the slot.

// 0x08AB7190 (a0 = a source, a1 = a result): 0x08AB7054(frame + 8, a0), 0x08AB7004(frame + 4) and 0x08A767EC(a1, 0x08CB4280, first,
// second) build the result; the two frame strings are released like shared strings.

// 0x08ACEF04 (a0 = this): destructor: vtable 0x08CD6B28; 0x08ACDD14(this), 0x08C7AD80(), the three 0x08B2EE2C members (+0x2C, +0x18,
// +4), the two inline tables at +0x420 / +0x334 (each with its own two sub-tables, unless it is null or the table after it) and
// 0x08B28DC4(+0x164); ends with a tail call 0x08B0C808(this + 0x40).

} // namespace
} // namespace new_batch_main_56_p9
} // namespace gt::game

#define NEW_MAIN56(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_56_p9::name, gt::ReturnKind::kind)
NEW_MAIN56(0x08C5CD5Cu, func_08C5CD5C, Word);
NEW_MAIN56(0x08AA2F1Cu, func_08AA2F1C, Word);
NEW_MAIN56(0x08B617E4u, func_08B617E4, Word);
NEW_MAIN56(0x08A83758u, func_08A83758, Word);
NEW_MAIN56(0x08B17924u, func_08B17924, Word);
