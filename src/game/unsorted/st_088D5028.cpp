// Structured rewrites of functions from 088D5028 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D5028 {

using namespace gt::game::structured;

namespace {

// Copies `size` bytes from `source` to `destination`; each 0x10-byte chunk is moved as four words, unaligned.
static void copy_words_r380(Runtime &rt, u32 destination, u32 source, u32 size) {
    u32 out = destination;
    for (u32 in = source; in != source + size; in += 0x10u) {
        const u32 first = word(rt, in);
        const u32 second = word(rt, in + 4u);
        const u32 third = word(rt, in + 8u);
        const u32 fourth = word(rt, in + 0xCu);
        if (((in | out) & 3u) != 0u) {
            put_unaligned(rt, out, first);
            put_unaligned(rt, out + 4u, second);
            put_unaligned(rt, out + 8u, third);
            put_unaligned(rt, out + 0xCu, fourth);
        } else {
            put(rt, out, first);
            put(rt, out + 4u, second);
            put(rt, out + 8u, third);
            put(rt, out + 0xCu, fourth);
        }
        out += 0x10u;
    }
}

} // namespace

// (self, destination): size = 0x088D4808(self); when size > 0x60 memset(destination, 0, size); copies the 0x60 bytes at
// *(self) to destination; v0 = destination + size.
void func_088D5028(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 size = call(rt, ctx, 0x088D4808u, {self});
    if (signed_of(size) > 0x60) call(rt, ctx, guest::memset, {destination, 0u, size});
    copy_words_r380(rt, destination, word(rt, self), 0x60u);
    give(ctx, destination + size);
}

// Returns the byte-swapped halfword at +0x66 of the table behind object a0, at entry a1, sign-extended.
void func_088D61C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0));
    const u32 entry = table + argument(ctx, 1) * 2u;
    const u32 halfword = u16_at(rt, entry + 0x66u);
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s16>((halfword << 16) | (halfword >> 16)))));
}

// (self) -> float: 0 unless self->+0x14 is set and the byte at self+0x1E is non-zero; then 0x088FE518(inner), and when
// that is non-zero its result is tail-called into 0x088FB028 (otherwise 0 in f0 and v0).
void func_088DA460(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inner = word(rt, self + 0x14u);
    give(ctx, self);
    give_float(ctx, 0.0f);
    if (inner == 0u) return;
    if (u8_at(rt, self + 0x1Eu) == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x088FE518u, {inner});
    }
    if (object == 0u) {
        give_float(ctx, 0.0f);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x088FB028u, {object});
}

// Searches the indices below the count 0x088D9F80(self) returns (asked again each step) for the first one
// 0x088DB2C8(self, index) accepts; returns that index, or -1 when the count runs out first.
void func_088DB2E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (u32 index = 0u;; ++index) {
        const u32 count = call(rt, ctx, 0x088D9F80u, {self});
        if (index >= count) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        if (call(rt, ctx, 0x088DB2C8u, {self, index}) != 0u) {
            give(ctx, index);
            return;
        }
    }
}

// Returns 1 when the object's slot at +0x640 is already set. Otherwise the slot is refilled from +0x63C under the heap lock
// (0x088E412C, heap_lock, heap_unlock, 0x088E4160); when it is then set, 0x088E58DC(slot) decides: 0 releases the slot
// (virtual +0x70 of +0x148, then 0x088E49D0, slot cleared; result 0), else it finishes it (0x088E4B08, 0x088E4B34, the same
// virtual, 0x088E49C8, 0x088E5148, 0x088E4718; result 1).
void func_088DC1F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 pending = object + 0xC8u;
    u32 result = 1u;
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, object + 0x640u) == 0u) {
        put8(rt, object + 0x5BCu, 1u);
        put(rt, object + 0x5B0u, 0u);
        call(rt, ctx, 0x088E412Cu, {1u});
        call(rt, ctx, guest::heap_lock, {pending});
        call(rt, ctx, guest::heap_unlock, {pending});
        put(rt, object + 0x640u, word(rt, object + 0x63Cu));
        call(rt, ctx, 0x088E4160u, {});
        const u32 slot = word(rt, object + 0x640u);
        result = 0u;
        if (slot != 0u) {
            if (call(rt, ctx, 0x088E58DCu, {slot}) == 0u) {
                const u32 owner = word(rt, object + 0x148u);
                const u32 value = call_virtual(rt, ctx, owner, 0x70u, {owner});
                call(rt, ctx, 0x088E49D0u, {word(rt, object + 0x640u), value});
                put(rt, object + 0x640u, 0u);
            } else {
                call(rt, ctx, 0x088E4B08u,
                     {word(rt, object + 0x640u), 0x088DE6F8u, 0x088DB990u, 0x088E15BCu, object, word(rt, object + 0x124u)});
                call(rt, ctx, 0x088E4B34u, {word(rt, object + 0x640u), 0x088DC128u, object});
                const u32 owner = word(rt, object + 0x148u);
                const u32 value = call_virtual(rt, ctx, owner, 0x70u, {owner});
                call(rt, ctx, 0x088E49C8u, {word(rt, object + 0x640u), value});
                call(rt, ctx, 0x088E5148u, {word(rt, object + 0x640u), 0u, 0u});
                call(rt, ctx, 0x088E4718u, {word(rt, object + 0x640u), 0x088DCBD4u, object});
                result = 1u;
            }
        }
    }
    give(ctx, result);
}

} // namespace st_088D5028
} // namespace gt::game

GT_DECOMP(0x088D5028u, gt::game::st_088D5028::func_088D5028, gt::ReturnKind::Word);
GT_DECOMP(0x088D61C4u, gt::game::st_088D5028::func_088D61C4, gt::ReturnKind::Word);
GT_DECOMP(0x088DA460u, gt::game::st_088D5028::func_088DA460, gt::ReturnKind::Float);
GT_DECOMP(0x088DB2E4u, gt::game::st_088D5028::func_088DB2E4, gt::ReturnKind::Word);
GT_DECOMP(0x088DC1F0u, gt::game::st_088D5028::func_088DC1F0, gt::ReturnKind::Word);
