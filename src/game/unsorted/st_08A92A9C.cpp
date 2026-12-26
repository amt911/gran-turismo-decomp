// Structured rewrites of functions from 08A92A9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A92A9C {

using namespace gt::game::structured;

// With one argument, calls its virtual +0xD4, builds the target (0x08A94DA0) and applies it (virtual +0xE0) with the
// argument's +0xDC(0) and +0xD8 values; with two arguments, stores the first's +0x3C at target + 0x20 and calls
// 0x08A948A8(target, second's +0x3C). Missing objects report 0x08CB211C / 0x08CB2180.
void func_08A94DE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1), count = argument(ctx, 2), arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    auto ask = [&](u32 object, u32 offset, u32 missing, bool with_zero) {
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {missing});
        const u32 method = word(rt, word(rt, object) + offset);
        return with_zero ? call_pointer(rt, ctx, method, {object, 0u}) : call_pointer(rt, ctx, method, {object});
    };
    auto target_of = [&](u32 slot) {
        const u32 target = word(rt, slot);
        if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2180u});
        return target;
    };
    if (count == 1u) {
        if (ask(word(rt, arguments), 0xD4u, 0x08CB211Cu, false) == 0u) return;
        call(rt, ctx, 0x08A94DA0u, {frame.at(0u), source});
        const u32 target = target_of(frame.at(0x0u));
        const u32 apply = word(rt, word(rt, target) + 0xE0u);
        const u32 a = ask(word(rt, arguments), 0xDCu, 0x08CB211Cu, true);
        const u32 b = ask(word(rt, arguments), 0xD8u, 0x08CB211Cu, false);
        call_pointer(rt, ctx, apply, {target, 0u, a, b});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        return;
    }
    give(ctx, 2u);
    if (count != 2u) return;
    const u32 slot = frame.at(0x4u);
    call(rt, ctx, 0x08A94DA0u, {slot, source});
    u32 target = target_of(slot);
    put(rt, target + 0x20u, ask(word(rt, arguments + 0x0u), 0x3Cu, 0x08CB211Cu, false));
    target = target_of(slot);
    const u32 second = ask(word(rt, arguments + 0x4u), 0x3Cu, 0x08CB211Cu, false);
    call(rt, ctx, 0x08A948A8u, {target, second});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}

} // namespace st_08A92A9C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A92A9C;

// Sets the object up (0x08A7ED20). With a non-empty holder list it compares a freshly formatted key against the node's text and,
// when they are equal and the pool is live, removes the node and hands it to the pool's virtual +0x11C, storing a new key
// record. With an empty list it looks an entry up in the pool, copies it when the key is shorter and stores it in the entry.
GT_FUNCTION(0x08A92A9Cu, func_08A92A9C, Void, (Game &game, u32 self, u32 first, u32 second, u32 holder)) {
    Frame frame(game, 0x70u);
    func_08A7ED20(game, self, first, second, holder);
    const u32 node = word(game, holder);
    if (node == holder) {
        const u32 pool = word(game, self + 0x38u);
        if (pool == 0u) return;
        if (word(game, pool + 0x4u) == 0u) return;
        if (word(game, self + 0x38u) == 0u) return;
        func_08A6972C(game, frame.at(0x20u), 0x08CF6F08u);
        const u32 entry = func_08BFE7D0(game, second, frame.at(0x20u));
        u32 found;
        if (entry == second + 0x4u || word(game, frame.at(0x20u)) < word(game, entry + 0x10u)) {
            const u32 copy1 = frame.at(0xCu), copy2 = frame.at(0x2Cu), copy3 = frame.at(0x30u);
            func_08A5D438(game, copy1);
            func_08A6972C(game, copy2, frame.at(0x20u));
            func_08A5D424(game, copy3, copy1);
            found = func_08BFEBAC(game, second, entry, copy2);
            gt_core_holder_destroy(game, copy3);
            func_08A69D68(game, copy2);
            gt_core_holder_destroy(game, copy1);
        } else {
            found = entry;
        }
        const u32 live = word(game, self + 0x38u);
        put(game, frame.at(0x14u), live != 0u && word(game, live + 0x4u) != 0u ? live : 0u);
        const u32 ahead = found + 0x14u;
        func_08A924F0(game, frame.at(0x18u), frame.at(0x14u));
        func_08A91A38(game, frame.at(0x1Cu), frame.at(0x20u), frame.at(0x18u));
        if (ahead != frame.at(0x1Cu)) gt_core_holder_reset(game, ahead, word(game, frame.at(0x1Cu)));
        gt_core_holder_destroy(game, frame.at(0x1Cu));
        gt_core_holder_destroy(game, frame.at(0x18u));
        func_08A69D68(game, frame.at(0x20u));
        return;
    }
    func_08B85EB8(game, frame.at(0x8u), 0x08CB1FD0u, frame.at(0x3u));
    const u32 key = word(game, frame.at(0x8u));
    const u32 other = word(game, node + 0x8u);
    const u32 other_length = word(game, other - 0xCu);
    put(game, frame.at(0x24u), other_length);
    const u32 own_length = word(game, key - 0xCu);
    put(game, frame.at(0x28u), own_length);
    const u32 shortest = own_length < other_length ? frame.at(0x28u) : frame.at(0x24u);
    u32 difference = other_length - own_length;
    const u32 compared = gt_libc_memcmp(game, other, key, word(game, shortest));
    if (compared != 0u) difference = compared;
    if (key - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, key - 0x4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, key - 0xCu);
    }
    if (difference != 0u) return;
    if (word(game, self + 0x38u) == 0u) return;
    if (word(game, word(game, self + 0x38u) + 0x4u) == 0u) return;
    if (word(game, self + 0x38u) == 0u) return;
    const u32 current = word(game, holder);
    func_08B5C094(game, current);
    const u32 text = word(game, current + 0x8u);
    if (text - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, text - 0xCu);
    }
    func_08A5BC54(game, current);
    u32 pool = word(game, self + 0x38u);
    if (pool != 0u && word(game, pool + 0x4u) == 0u) pool = 0u;
    call_virtual(game, pool, 0x11Cu, {pool, first, second, holder});
    func_08B85EB8(game, frame.at(0x10u), 0x08CB1FD0u, frame.at(0x4u));
    const u32 record = func_08A5BC20(game, 0xCu, 4u);
    const u32 removed = word(game, holder);
    if (record + 0x8u != 0u) func_08B88F44(game, record + 0x8u, frame.at(0x10u));
    func_08B5C078(game, record, removed);
    const u32 written = word(game, frame.at(0x10u));
    if (written - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, written - 0x4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, written - 0xCu);
    }
}

// Formats the text on the frame, calls the object's virtual +0x108(object, text), releases the text, replaces the handle at
// object + 0x38 with a newly obtained one and registers the handler callbacks.
GT_FUNCTION(0x08A92DF8u, func_08A92DF8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(0x4u);
    const u32 virtual_call = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, text, 0x08CB1FDCu, frame.at(0x1u));
    call_address(game, virtual_call, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
    }
    const u32 handle = func_08A7BC7C(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08A92734u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08A92F60u);
    func_08B8A004(game, object, 0x08CF6FC0u, 0x08A927B8u);
    func_08B8A004(game, object, 0x08CF6F9Cu, 0x08A92850u);
    func_08B8A004(game, object, 0x08CF6FE0u, 0x08A928E8u);
    return func_08B8A004(game, object, 0x08CF6F34u, 0x08A928E8u);
}

// Initializes the object: 0x08A719F0(self), vtable 0x08CD3B28, 0x08A76AA0(self + 0x1C), 0x08A94CE8(self + 0x20),
// word(self + 0x24) = 0, then tail-calls 0x08A93DD4(self).
GT_FUNCTION(0x08A9402Cu, func_08A9402C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08A719F0(game, self);
        put(game, self, 0x08CD3B28u);
        func_08A76AA0(game, self + 0x1Cu);
        func_08A94CE8(game, self + 0x20u);
        put(game, self + 0x24u, 0u);
    }
    func_08A93DD4(game, self);
}

// Stores vtable 0x08CD3B28 at self, calls 0x08A93704(self), releases self + 0x20 and self + 0x1C and tail-calls 0x08A72308.
GT_FUNCTION(0x08A942A0u, func_08A942A0, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD3B28u);
        func_08A93704(game, self);
        gt_core_holder_destroy(game, self + 0x20u);
        gt_core_holder_destroy(game, self + 0x1Cu);
    }
    return func_08A72308(game, self);
}

// Builds a temporary integer from the byte at word(a1 + 0x14) + a2, appends it to self and destroys the temporary; answers self.
GT_FUNCTION(0x08A948DCu, func_08A948DC, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 entry = word(game, a1 + 0x14u) + a2;
    adhoc_new_integer_object(game, frame.at(0x0u), u8_at(game, entry));
    func_08A76ABC(game, self, frame.at(0x0u));
    gt_core_holder_destroy(game, frame.at(0x0u));
    return self;
}

// Reads the object *a1 (checking null with 0x08A5BB7C), takes virtual +0xD8(object) and +0xDC(object, 0), calls
// 0x08A948A8(self, n) and, with both values set, tail-calls 0x08B79A88(word(self + 0x14), p, n).
GT_FUNCTION(0x08A94BE8u, func_08A94BE8, Word, (Game &game, u32 self, u32 holder)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x20u);
        auto object_of = [&]() {
            const u32 object = word(game, holder);
            if (object == 0u) gt_core_null_object_check(game);
            return object;
        };
        u32 object = object_of();
        const u32 n = call_virtual(game, object, 0xD8u, {object}).v0;
        object = object_of();
        const u32 p = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
        result = func_08A948A8(game, self, n);
        if (p != 0u && n != 0u) { frame.close(); return gt_libc_memcpy(game, word(game, self + 0x14u), p, n); }
    }
    return result;
}

// Stores the sentinel table 0x08D74FD0 + 0xC at self. When word(a1 + 0x1C) is set, 0x08C00AD4 builds an object (from a1 + 0x14
// and that word), 0x08B35F60 / 0x08B8A4C0 work on self and it, and the node at slot - 0xC is released unless it is the sentinel.
// Answers self.
GT_FUNCTION(0x08A95718u, func_08A95718, Word, (Game &game, u32 a0, u32 a1)) {
    {
        Frame frame(game, 0x20u);
        const u32 self = a0;
        const u32 source = a1;
        const u32 sentinel = 0x08D74FD0u;
        put(game, self, sentinel + 0xCu);
        const u32 extra = word(game, source + 0x1Cu);
        if (extra != 0u) {
            func_08C00AD4(game, frame.at(4u), word(game, source + 0x14u), extra, frame.at(1u));
            const u32 obj = word(game, frame.at(4u));
            const u32 length = gt_libc_strlen(game, obj);
            func_08B8A4C0(game, self, obj, length);
            const u32 slot = word(game, frame.at(4u));
            if (slot - 0xCu != sentinel) {
                if (static_cast<s32>(func_08B60804(game, slot - 4u, 0xFFFFFFFFu)) <= 0)
                    func_08B8542C(game, slot - 0xCu);
            }
        }
        return self;
    }
}

// Builds a temporary integer from -(signed byte at a0 + 0x14) and assigns it to the target a1 (released first unless it is the
// temporary), then destroys the temporary.
GT_FUNCTION(0x08A96A10u, func_08A96A10, Word, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    adhoc_new_integer_object(game, temporary, 0u - static_cast<u32>(s8_at(game, self + 0x14u)));
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

// Builds a temporary integer from the signed byte at a0 + 0x14 and assigns it to the target a1 (released first unless it is
// the temporary), then destroys the temporary.
GT_FUNCTION(0x08A96A58u, func_08A96A58, Word, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    adhoc_new_integer_object(game, temporary, static_cast<u32>(s8_at(game, self + 0x14u)));
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

} // namespace gt::game

GT_DECOMP(0x08A94DE0u, gt::game::st_08A92A9C::func_08A94DE0, gt::ReturnKind::Word);
