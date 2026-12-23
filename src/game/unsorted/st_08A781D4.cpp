// Structured rewrites of functions from 08A781D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A781D4 {

using namespace gt::game::structured;

// Copies the tree/list at `src` into `dst`: releases dst's old +0x10 block, copies the +0xC field, and when src has a +0x10
// node builds a new 0x240-byte block for dst whose +8 chain (0x08C2605C) gets its leftmost/rightmost links rebuilt.
// Returns dst.
void func_08A781D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (dst == src) {
        give(ctx, dst);
        return;
    }
    call(rt, ctx, 0x08A5B8B0u, {dst});
    put(rt, dst + 0xCu, word(rt, src + 0xCu));
    const u32 old = word(rt, dst + 0x10u);
    if (old != 0u) {
        call(rt, ctx, 0x08C25BFCu, {old, word(rt, old + 8u)});
        call(rt, ctx, 0x08A5BC54u, {old, 0x240u, 4u});
    }
    const u32 src_root = word(rt, src + 0x10u);
    if (src_root == 0u) {
        put(rt, dst + 0x10u, 0u);
        give(ctx, dst);
        return;
    }
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x240u, 4u});
    const u32 links = node + 4u;
    put(rt, node + 8u, 0u);
    put(rt, node + 0x14u, 0u);
    put(rt, node + 4u, 0u);
    put(rt, node + 0xCu, links);
    put(rt, node + 0x10u, links);
    const u32 subtree = word(rt, src_root + 8u);
    if (subtree != 0u) {
        const u32 copy = call(rt, ctx, 0x08C2605Cu, {node, subtree, links});
        put(rt, node + 8u, copy);
        u32 left = copy;
        while (word(rt, left + 8u) != 0u) left = word(rt, left + 8u);
        put(rt, node + 0xCu, left);
        u32 right = copy;
        while (word(rt, right + 0xCu) != 0u) right = word(rt, right + 0xCu);
        put(rt, node + 0x10u, right);
        put(rt, node + 0x14u, word(rt, src_root + 0x14u));
    }
    put(rt, dst + 0x10u, node);
    give(ctx, dst);
}

// Wraps the object at `source` (asserted non-null): formats it via virtual +0x5C into a frame string, builds a 0x18-byte
// block (0x08A5BC20) with vtable 0x08CB6B88 and +0x14 built from that string (0x08A6972C), wraps the block at frame+8
// (0x08A76AB4), assigns it into `owner` (0x08A5BAD8) unless it is the wrapper, then releases both.
void func_08A79354(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 out = frame.at(4u);
    const u32 wrapper = frame.at(8u);
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x5Cu);
    call(rt, ctx, method, {out, object});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A76ACCu, {block});
    put(rt, block, 0x08CB6B88u);
    call(rt, ctx, 0x08A6972Cu, {block + 0x14u, out});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A76AB4u, {wrapper, frame.at(0u)});
    if (owner != wrapper) call(rt, ctx, 0x08A5BAD8u, {owner, word(rt, wrapper)});
    call(rt, ctx, 0x08A5B9ECu, {wrapper});
    call(rt, ctx, 0x08A69D68u, {out});
}

// Copies the element array of `holder`'s object (virtual +0x7C count, +0x84 get) into a fresh array and passes it to
// `table`'s object virtual +0xCC(owner, count, begin) after a 0x08B856B0 pass; frees the array. Mode 0 (or a count of 0)
// only calls +0xCC(owner, 0, 0); any other mode returns 1.
void func_08A7951C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 array = frame.at(4u);
    const u32 spare = frame.at(8u);
    if (mode == 0u) {
        u32 object = word(rt, table);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
        call_virtual(rt, ctx, object, 0xCCu, {object, owner, 0u, 0u});
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 source = word(rt, holder);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    const u32 count = call_virtual(rt, ctx, source, 0x7Cu, {source});
    if (count == 0u) {
        u32 object = word(rt, table);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
        call_virtual(rt, ctx, object, 0xCCu, {object, owner, 0u, 0u});
        return;
    }
    const u32 bytes = count << 2;
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    const u32 base = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    put(rt, frame.at(0x14u), base + bytes);
    put(rt, frame.at(0xCu), base);
    put(rt, frame.at(0x10u), base);
    call(rt, ctx, 0x08A76AA0u, {array});
    call(rt, ctx, 0x08B85AF4u, {base, count, array, frame.at(1u)});
    call(rt, ctx, 0x08A5B9ECu, {array});
    const u32 begin = word(rt, frame.at(0xCu));
    put(rt, frame.at(0x10u), begin + bytes);
    for (u32 index = 0u; index != count; ++index) {
        const u32 element = begin + index * 4u;
        u32 current = word(rt, holder);
        if (current == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
            current = word(rt, holder);
        }
        call_virtual(rt, ctx, current, 0x84u, {spare, current, index});
        if (element != spare) call(rt, ctx, 0x08A5BAD8u, {element, word(rt, spare)});
        call(rt, ctx, 0x08A5B9ECu, {spare});
    }
    u32 target = word(rt, table);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    call_virtual(rt, ctx, target, 0xCCu, {target, owner, count, begin});
    call(rt, ctx, 0x08B856B0u, {word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u)), frame.at(0u)});
    const u32 start = word(rt, frame.at(0xCu));
    const s32 elements = signed_of(word(rt, frame.at(0x14u)) - start) >> 2;
    if (start == 0u) return;
    call(rt, ctx, 0x08A5BC54u, {start, static_cast<u32>(elements) << 2, 4u});
}

// Builds a text in the frame slot out (0x08A5D438), fills a second holder (0x08A7D710), releases it, calls the object's
// virtual +0x118(self, out, arg2), releases out and returns whether out's word was non-zero.
void func_08A7DC44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(0u);
    const u32 out = frame.at(4u);
    call(rt, ctx, 0x08A5D438u, {out, first});
    call(rt, ctx, 0x08A7D710u, {holder, self, out, first});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    call_virtual(rt, ctx, self, 0x118u, {self, out, second});
    const u32 flag = word(rt, frame.at(4u));
    call(rt, ctx, 0x08A5B9ECu, {out});
    give(ctx, flag != 0u ? 1u : 0u);
}

// Under the global lock 0x08CFF450: looks up `key` in self's table at +0x20 (0x08BFE7D0). When the entry is the end
// marker (self+0x24) or its word +0x10 differs from key's word, builds a temporary pair (0x08A6972C/0x08A5D424) and inserts
// it (0x08BFEBAC), then releases it. Ends with 0x08AAD93C(0x08CF705C, self, key, extra) and unlocks.
void func_08A7E360(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = self + 0x20u;
    call(rt, ctx, 0x08B344E0u, {0x08CFF450u});
    const u32 item = call(rt, ctx, 0x08BFE7D0u, {table, key});
    if (item == self + 0x24u || word(rt, item + 0x10u) != word(rt, key)) {
        call(rt, ctx, 0x08A6972Cu, {frame.at(0u), key});
        call(rt, ctx, 0x08A5D424u, {frame.at(4u), extra});
        call(rt, ctx, 0x08BFEBACu, {table, item, frame.at(0u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    }
    call(rt, ctx, 0x08AAD93Cu, {0x08CF705Cu, self, key, extra});
    call(rt, ctx, 0x08B3457Cu, {0x08CFF450u});
}

// Under the global lock 0x08CFF450: looks up `key` in self's table at +0x20; on a hit with equal key word, refreshes the
// payload at entry+0x14 with `value`'s word (0x08A5BAD8) unless it is that payload; otherwise inserts a new entry built
// from the frame temporaries (0x08A6972C/0x08A5D424/0x08BFEBAC) and releases them. Ends with 0x08AAD93C and unlock.
void func_08A7E6E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = self + 0x20u;
    call(rt, ctx, 0x08B344E0u, {0x08CFF450u});
    const u32 found = call(rt, ctx, 0x08BFE7D0u, {table, key});
    if (found != self + 0x24u && word(rt, found + 0x10u) == word(rt, key)) {
        const u32 payload = found + 0x14u;
        if (value != payload) call(rt, ctx, 0x08A5BAD8u, {payload, word(rt, value)});
    } else {
        call(rt, ctx, 0x08A6972Cu, {frame.at(0u), key});
        call(rt, ctx, 0x08A5D424u, {frame.at(4u), value});
        call(rt, ctx, 0x08BFEBACu, {table, found, frame.at(0u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    }
    call(rt, ctx, 0x08AAD93Cu, {0x08CF705Cu, self, key, value});
    call(rt, ctx, 0x08B3457Cu, {0x08CFF450u});
}

// Builds a 0xC-byte node: vtable 0x08CD1F30, initialises node+4 (0x08A76AA0), stamps vtable 0x08CD4168, creates its
// member at node+8 (0x08A62AB8, asserted non-null), fills it (0x08A641F4(member, holder, second, third)), registers the node
// with `object` (0x08A851CC), releases the holder and returns `object`.
void func_08A80840(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(4u);
    put(rt, frame.at(0u), first);
    call(rt, ctx, 0x08A76AACu, {holder, frame.at(0u)});
    const u32 node = call(rt, ctx, 0x08B62344u, {0xCu});
    put(rt, node, 0x08CD1F30u);
    call(rt, ctx, 0x08A76AA0u, {node + 4u});
    put(rt, node, 0x08CD4168u);
    call(rt, ctx, 0x08A62AB8u, {node + 8u});
    const u32 member = word(rt, node + 8u);
    if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB14E0u});
    call(rt, ctx, 0x08A641F4u, {member, holder, second, third});
    call(rt, ctx, 0x08A851CCu, {object, node});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    give(ctx, object);
}

// Initialises `object`: formats a text (0x08B85EB8) into the frame, calls the object's virtual +0x108(object, text), drops
// the text (release string 0x08D74FD0 skipped), creates a handle (0x08A76A94), retains it, releases the old +0x38 and stores
// it, registers a handler (0x08B878E8) and two 8-byte pairs from 0x08C8F1B8 / 0x08C8F1B0 via 0x08C28510.
void func_08A80D88(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB1574u, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u, {});
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B878E8u, {object, 0x08CB1584u, 0x08A80BECu, 0x08A80BECu});
    put(rt, frame.at(0x10u), word(rt, 0x08C8F1B8u));
    put(rt, frame.at(0x14u), word(rt, 0x08C8F1B8u + 4u));
    put(rt, frame.at(8u), word(rt, 0x08C8F1B0u));
    put(rt, frame.at(0xCu), word(rt, 0x08C8F1B0u + 4u));
    call(rt, ctx, 0x08C28510u, {object, 0x08CF6FC0u, frame.at(0x10u)});
    call(rt, ctx, 0x08C28510u, {object, 0x08CF6F9Cu, frame.at(8u)});
}

// Replaces self's vtable with 0x08CB8798, destroys self+0x30 and self+0x2C (0x08A5B9EC), clears the list at self+0x14
// (0x08C28648(list, word(list+8))) and tail-calls 0x08A780B0(self).
void func_08A81288(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CB8798u);
        call(rt, ctx, 0x08A5B9ECu, {self + 0x30u});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x2Cu});
        const u32 list = self + 0x14u;
        call(rt, ctx, 0x08C28648u, {list, word(rt, list + 8u)});
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// Gives `self` the text held at `holder`, assigning it from `source` first: source+0x28 clear assigns it to source+0x30
// (0x08A5BAD8 unless already there); otherwise source+0x30's object is asked virtual +0x24 and 0x08A76F20(text, answer)
// decides whether the text is taken as it is or whether the object's virtual +0x68(sp, object, holder) produces a new
// holder for it. A non-empty holder is assigned to self (0x08A76ABC); an empty one gets 0x08A76AA0(self). Returns self.
void func_08A818A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 local = frame.at(0u);
    const u32 text = word(rt, holder);
    if (text == 0u) {
        call(rt, ctx, 0x08A76AA0u, {self});
        give(ctx, self);
        return;
    }
    if (word(rt, source + 0x28u) == 0u) {
        const u32 slot = source + 0x30u;
        if (holder != slot) call(rt, ctx, 0x08A5BAD8u, {slot, text});
        call(rt, ctx, 0x08A76ABCu, {self, holder});
        give(ctx, self);
        return;
    }
    const u32 object = word(rt, source + 0x30u);
    if (object == 0u) {
        call(rt, ctx, 0x08A76AA0u, {self});
        give(ctx, self);
        return;
    }
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x24u);
    const u32 answer = call(rt, ctx, method, {object});
    if (call(rt, ctx, 0x08A76F20u, {text, answer}) != 0u) {
        call(rt, ctx, 0x08A76ABCu, {self, holder});
        give(ctx, self);
        return;
    }
    const u32 next = word(rt, source + 0x30u);
    if (next == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});
    const u32 next_table = word(rt, next);
    const u32 write = word(rt, next_table + 0x68u);
    call(rt, ctx, write, {local, next, holder});
    if (word(rt, local) != 0u) {
        call(rt, ctx, 0x08A76ABCu, {self, local});
        call(rt, ctx, 0x08A5B9ECu, {local});
    } else {
        call(rt, ctx, 0x08A5B9ECu, {local});
        call(rt, ctx, 0x08A76AA0u, {self});
    }
    give(ctx, self);
}

// Calls 0x08A818A0(holder, self, arg1) into a frame holder; when the holder is non-empty, asks 0x08C29370(self+0x14,
// holder) for a pointer and returns whether it differs from self+0x18 (0 when the holder is empty). Releases the holder.
void func_08A81BF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A818A0u, {frame.at(0u), self, arg1});
    u32 result = 0u;
    if (word(rt, frame.at(0u)) != 0u) {
        const u32 found = call(rt, ctx, 0x08C29370u, {self + 0x14u, frame.at(0u)});
        result = found != self + 0x18u ? 1u : 0u;
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    give(ctx, result);
}

} // namespace st_08A781D4
} // namespace gt::game

GT_DECOMP(0x08A781D4u, gt::game::st_08A781D4::func_08A781D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A79354u, gt::game::st_08A781D4::func_08A79354, gt::ReturnKind::Word);
GT_DECOMP(0x08A7951Cu, gt::game::st_08A781D4::func_08A7951C, gt::ReturnKind::Word);
GT_DECOMP(0x08A7DC44u, gt::game::st_08A781D4::func_08A7DC44, gt::ReturnKind::Word);
GT_DECOMP(0x08A7E360u, gt::game::st_08A781D4::func_08A7E360, gt::ReturnKind::Word);
GT_DECOMP(0x08A7E6E0u, gt::game::st_08A781D4::func_08A7E6E0, gt::ReturnKind::Word);
GT_DECOMP(0x08A80840u, gt::game::st_08A781D4::func_08A80840, gt::ReturnKind::Word);
GT_DECOMP(0x08A80D88u, gt::game::st_08A781D4::func_08A80D88, gt::ReturnKind::Word);
GT_DECOMP(0x08A81288u, gt::game::st_08A781D4::func_08A81288, gt::ReturnKind::Word);
GT_DECOMP(0x08A818A0u, gt::game::st_08A781D4::func_08A818A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A81BF4u, gt::game::st_08A781D4::func_08A81BF4, gt::ReturnKind::Word);
