// Structured rewrites of functions from 08A92A9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A92A9C {

using namespace gt::game::structured;

// Sets the object up (0x08A7ED20). With a non-empty holder list it compares a freshly formatted key against the node's text and,
// when they are equal and the pool is live, removes the node and hands it to the pool's virtual +0x11C, storing a new key
// record. With an empty list it looks an entry up in the pool, copies it when the key is shorter and stores it in the entry.
void func_08A92A9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);
    call(rt, ctx, 0x08A7ED20u, {self, first, second, holder});
    const u32 node = word(rt, holder);
    if (node == holder) {
        const u32 pool = word(rt, self + 0x38u);
        if (pool == 0u) return;
        if (word(rt, pool + 0x4u) == 0u) return;
        if (word(rt, self + 0x38u) == 0u) return;
        call(rt, ctx, 0x08A6972Cu, {frame.at(0x20u), 0x08CF6F08u});
        const u32 entry = call(rt, ctx, 0x08BFE7D0u, {second, frame.at(0x20u)});
        u32 found;
        if (entry == second + 0x4u || word(rt, frame.at(0x20u)) < word(rt, entry + 0x10u)) {
            const u32 copy1 = frame.at(0xCu), copy2 = frame.at(0x2Cu), copy3 = frame.at(0x30u);
            call(rt, ctx, 0x08A5D438u, {copy1});
            call(rt, ctx, 0x08A6972Cu, {copy2, frame.at(0x20u)});
            call(rt, ctx, 0x08A5D424u, {copy3, copy1});
            found = call(rt, ctx, 0x08BFEBACu, {second, entry, copy2});
            call(rt, ctx, 0x08A5B9ECu, {copy3});
            call(rt, ctx, 0x08A69D68u, {copy2});
            call(rt, ctx, 0x08A5B9ECu, {copy1});
        } else {
            found = entry;
        }
        const u32 live = word(rt, self + 0x38u);
        put(rt, frame.at(0x14u), live != 0u && word(rt, live + 0x4u) != 0u ? live : 0u);
        const u32 ahead = found + 0x14u;
        call(rt, ctx, 0x08A924F0u, {frame.at(0x18u), frame.at(0x14u)});
        call(rt, ctx, 0x08A91A38u, {frame.at(0x1Cu), frame.at(0x20u), frame.at(0x18u)});
        if (ahead != frame.at(0x1Cu)) call(rt, ctx, 0x08A5BAD8u, {ahead, word(rt, frame.at(0x1Cu))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
        call(rt, ctx, 0x08A69D68u, {frame.at(0x20u)});
        return;
    }
    call(rt, ctx, 0x08B85EB8u, {frame.at(0x8u), 0x08CB1FD0u, frame.at(0x3u)});
    const u32 key = word(rt, frame.at(0x8u));
    const u32 other = word(rt, node + 0x8u);
    const u32 other_length = word(rt, other - 0xCu);
    put(rt, frame.at(0x24u), other_length);
    const u32 own_length = word(rt, key - 0xCu);
    put(rt, frame.at(0x28u), own_length);
    const u32 shortest = own_length < other_length ? frame.at(0x28u) : frame.at(0x24u);
    u32 difference = other_length - own_length;
    const u32 compared = call(rt, ctx, 0x08B36170u, {other, key, word(rt, shortest)});
    if (compared != 0u) difference = compared;
    if (key - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {key - 0x4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {key - 0xCu, frame.at(0x2u)});
    }
    if (difference != 0u) return;
    if (word(rt, self + 0x38u) == 0u) return;
    if (word(rt, word(rt, self + 0x38u) + 0x4u) == 0u) return;
    if (word(rt, self + 0x38u) == 0u) return;
    const u32 current = word(rt, holder);
    call(rt, ctx, 0x08B5C094u, {current});
    const u32 text = word(rt, current + 0x8u);
    if (text - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0x1u)});
    }
    call(rt, ctx, 0x08A5BC54u, {current, 0xCu, 4u});
    u32 pool = word(rt, self + 0x38u);
    if (pool != 0u && word(rt, pool + 0x4u) == 0u) pool = 0u;
    call_virtual(rt, ctx, pool, 0x11Cu, {pool, first, second, holder});
    call(rt, ctx, 0x08B85EB8u, {frame.at(0x10u), 0x08CB1FD0u, frame.at(0x4u)});
    const u32 record = call(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
    const u32 removed = word(rt, holder);
    if (record + 0x8u != 0u) call(rt, ctx, 0x08B88F44u, {record + 0x8u, frame.at(0x10u)});
    call(rt, ctx, 0x08B5C078u, {record, removed});
    const u32 written = word(rt, frame.at(0x10u));
    if (written - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {written - 0x4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {written - 0xCu, frame.at(0u)});
    }
}

// Formats the text on the frame, calls the object's virtual +0x108(object, text), releases the text, replaces the handle at
// object + 0x38 with a newly obtained one and registers the handler callbacks.
void func_08A92DF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(0x4u);
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB1FDCu, frame.at(0x1u)});
    call(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A7BC7Cu, {});
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A92734u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A92F60u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6FC0u, 0x08A927B8u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F9Cu, 0x08A92850u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6FE0u, 0x08A928E8u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F34u, 0x08A928E8u});
}

// Initializes the object: 0x08A719F0(self), vtable 0x08CD3B28, 0x08A76AA0(self + 0x1C), 0x08A94CE8(self + 0x20),
// word(self + 0x24) = 0, then tail-calls 0x08A93DD4(self).
void func_08A9402C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A719F0u, {self});
        put(rt, self, 0x08CD3B28u);
        call(rt, ctx, 0x08A76AA0u, {self + 0x1Cu});
        call(rt, ctx, 0x08A94CE8u, {self + 0x20u});
        put(rt, self + 0x24u, 0u);
    }
    tail_call(ctx, 0x08A93DD4u, {self});
}

// Stores vtable 0x08CD3B28 at self, calls 0x08A93704(self), releases self + 0x20 and self + 0x1C and tail-calls 0x08A72308.
void func_08A942A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD3B28u);
        call(rt, ctx, 0x08A93704u, {self});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x20u});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x1Cu});
    }
    tail_call(ctx, 0x08A72308u, {self});
}

// Builds a temporary integer from the byte at word(a1 + 0x14) + a2, appends it to self and destroys the temporary; answers self.
void func_08A948DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 entry = word(rt, argument(ctx, 1) + 0x14u) + argument(ctx, 2);
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0x0u), u8_at(rt, entry)});
    call(rt, ctx, 0x08A76ABCu, {self, frame.at(0x0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    give(ctx, self);
}

// Reads the object *a1 (checking null with 0x08A5BB7C), takes virtual +0xD8(object) and +0xDC(object, 0), calls
// 0x08A948A8(self, n) and, with both values set, tail-calls 0x08B79A88(word(self + 0x14), p, n).
void func_08A94BE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        auto object_of = [&]() {
            const u32 object = word(rt, holder);
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB211Cu});
            return object;
        };
        u32 object = object_of();
        const u32 n = call_virtual(rt, ctx, object, 0xD8u, {object});
        object = object_of();
        const u32 p = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
        call(rt, ctx, 0x08A948A8u, {self, n});
        if (p != 0u && n != 0u) tail_call(ctx, 0x08B79A88u, {word(rt, self + 0x14u), p, n});
    }
}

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

// Stores the sentinel table 0x08D74FD0 + 0xC at self. When word(a1 + 0x1C) is set, 0x08C00AD4 builds an object (from a1 + 0x14
// and that word), 0x08B35F60 / 0x08B8A4C0 work on self and it, and the node at slot - 0xC is released unless it is the sentinel.
// Answers self.
void func_08A95718(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = argument(ctx, 0);
        const u32 source = argument(ctx, 1);
        const u32 sentinel = 0x08D74FD0u;
        put(rt, self, sentinel + 0xCu);
        const u32 extra = word(rt, source + 0x1Cu);
        if (extra != 0u) {
            call(rt, ctx, 0x08C00AD4u, {frame.at(4u), word(rt, source + 0x14u), extra, frame.at(1u)});
            const u32 obj = word(rt, frame.at(4u));
            const u32 length = call(rt, ctx, 0x08B35F60u, {obj});
            call(rt, ctx, 0x08B8A4C0u, {self, obj, length});
            const u32 slot = word(rt, frame.at(4u));
            if (slot - 0xCu != sentinel) {
                if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {slot - 4u, 0xFFFFFFFFu})) <= 0)
                    call(rt, ctx, 0x08B8542Cu, {slot - 0xCu, frame.at(0u)});
            }
        }
        give(ctx, self);
    }
}

// Builds a temporary integer from -(signed byte at a0 + 0x14) and assigns it to the target a1 (released first unless it is the
// temporary), then destroys the temporary.
void func_08A96A10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x08A85B1Cu, {temporary, 0u - static_cast<u32>(s8_at(rt, self + 0x14u))});
    if (target != temporary) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, temporary)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
}

// Builds a temporary integer from the signed byte at a0 + 0x14 and assigns it to the target a1 (released first unless it is
// the temporary), then destroys the temporary.
void func_08A96A58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x08A85B1Cu, {temporary, static_cast<u32>(s8_at(rt, self + 0x14u))});
    if (target != temporary) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, temporary)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
}

} // namespace st_08A92A9C
} // namespace gt::game

GT_DECOMP(0x08A92A9Cu, gt::game::st_08A92A9C::func_08A92A9C, gt::ReturnKind::Word);
GT_DECOMP(0x08A92DF8u, gt::game::st_08A92A9C::func_08A92DF8, gt::ReturnKind::Word);
GT_DECOMP(0x08A9402Cu, gt::game::st_08A92A9C::func_08A9402C, gt::ReturnKind::Word);
GT_DECOMP(0x08A942A0u, gt::game::st_08A92A9C::func_08A942A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A948DCu, gt::game::st_08A92A9C::func_08A948DC, gt::ReturnKind::Word);
GT_DECOMP(0x08A94BE8u, gt::game::st_08A92A9C::func_08A94BE8, gt::ReturnKind::Word);
GT_DECOMP(0x08A94DE0u, gt::game::st_08A92A9C::func_08A94DE0, gt::ReturnKind::Word);
GT_DECOMP(0x08A95718u, gt::game::st_08A92A9C::func_08A95718, gt::ReturnKind::Word);
GT_DECOMP(0x08A96A10u, gt::game::st_08A92A9C::func_08A96A10, gt::ReturnKind::Word);
GT_DECOMP(0x08A96A58u, gt::game::st_08A92A9C::func_08A96A58, gt::ReturnKind::Word);
