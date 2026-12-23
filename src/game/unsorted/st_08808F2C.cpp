// Structured rewrites of functions from 08808F2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08808F2C {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty one is left alone.
static void release_string_501(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator_slot) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator_slot});
    }
}

} // namespace

// Fills the holder at `destination` from a four-entry descriptor array: looks up a node by the first object's name and the
// second entry, selects its child list by the third, collects the children (after an optional callback at t0) that the
// fourth entry's +0x9C method yields, attaches them to a holder (+0xA0, when the flag byte a3 is 0) and a sink (+0x88),
// and returns destination.
void func_08808F2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 array = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 callback = argument(ctx, 4);
    GuestFrame frame(ctx, 0x90u);
    put(rt, frame.at(0x50u), destination);
    put(rt, frame.at(0x54u), flag);
    if (count < 4) {
        call(rt, ctx, 0x08A76AACu, {destination, 0x08CF6ED8u});
        give(ctx, word(rt, frame.at(0x50u)));
        return;
    }
    const u32 first = word(rt, array);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08C97FCCu});
    call_virtual(rt, ctx, first, 0xCu, {frame.at(0x24u), first});
    call(rt, ctx, 0x08808690u, {frame.at(0x28u), frame.at(0x24u)});
    const u32 text = word(rt, frame.at(0x24u));
    if (text - 0xCu != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(3u)});
        }
    }
    call(rt, ctx, 0x08A76ABCu, {frame.at(0x2Cu), array + 4u});
    const u32 owner = word(rt, frame.at(0x28u));
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C980D8u});
    call_virtual(rt, ctx, owner, 0x70u, {frame.at(0x20u), owner, frame.at(0x2Cu)});
    call(rt, ctx, 0x08A40CF8u, {frame.at(0x30u), frame.at(0x20u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x20u)});
    if (word(rt, frame.at(0x30u)) == 0u) {
        const u32 name_owner = word(rt, frame.at(0x2Cu));
        if (name_owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C97FCCu});
        call_virtual(rt, ctx, name_owner, 0xCu, {frame.at(0x48u), name_owner});
        call(rt, ctx, 0x08A76AACu, {word(rt, frame.at(0x50u)), 0x08CF6ED8u});
        release_string_501(rt, ctx, word(rt, frame.at(0x48u)), frame.at(2u));
        call(rt, ctx, guest::holder_destroy, {frame.at(0x30u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x2Cu)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x28u)});
        give(ctx, word(rt, frame.at(0x50u)));
        return;
    }
    call(rt, ctx, 0x08A41258u, {frame.at(0x34u), word(rt, frame.at(0x30u)), 0u});
    call(rt, ctx, 0x08A76ABCu, {frame.at(0x38u), array + 8u});
    const u32 selector = word(rt, frame.at(0x34u));
    if (selector == 0u) call(rt, ctx, guest::null_object_check, {0x08C980D8u});
    call_virtual(rt, ctx, selector, 0x70u, {frame.at(0x18u), selector, frame.at(0x38u)});
    call(rt, ctx, 0x08A40CF8u, {frame.at(0x1Cu), frame.at(0x18u)});
    call(rt, ctx, guest::holder_reset, {frame.at(0x30u), word(rt, frame.at(0x1Cu))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x1Cu)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x18u)});
    if (word(rt, frame.at(0x30u)) == 0u) {
        const u32 name_owner = word(rt, frame.at(0x38u));
        if (name_owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C97FCCu});
        call_virtual(rt, ctx, name_owner, 0xCu, {frame.at(0x48u), name_owner});
        call(rt, ctx, 0x08A76AACu, {word(rt, frame.at(0x50u)), 0x08CF6ED8u});
        release_string_501(rt, ctx, word(rt, frame.at(0x48u)), frame.at(1u));
        call(rt, ctx, guest::holder_destroy, {frame.at(0x38u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x34u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x30u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x2Cu)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x28u)});
        give(ctx, word(rt, frame.at(0x50u)));
        return;
    }
    const u32 list_node = frame.at(0x3Cu);
    const u32 total = call(rt, ctx, 0x08A40BF8u, {word(rt, frame.at(0x30u))});
    call(rt, ctx, 0x08A76ABCu, {list_node, array + 0xCu});
    call(rt, ctx, 0x08A813F4u, {frame.at(0x40u)});
    call(rt, ctx, 0x08A98C1Cu, {frame.at(0x44u), total});
    u32 attached = 0u;
    if (signed_of(total) > 0) {
        for (u32 index = 0u; index != total; ++index) {
            const u32 source = word(rt, frame.at(0x30u));
            if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08C980E4u});
            call(rt, ctx, 0x08A41258u, {frame.at(0x14u), source, index});
            call(rt, ctx, guest::holder_reset, {frame.at(0x34u), word(rt, frame.at(0x14u))});
            call(rt, ctx, guest::holder_destroy, {frame.at(0x14u)});
            const u32 entry = word(rt, frame.at(0x34u));
            if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08C980D8u});
            call(rt, ctx, 0x08A419E0u, {frame.at(0x48u), entry});
            const u32 child_source = word(rt, frame.at(0x48u));
            if (child_source == 0u) call(rt, ctx, guest::null_object_check, {0x08C980F4u});
            call_virtual(rt, ctx, child_source, 0x9Cu, {frame.at(0x4Cu), child_source, list_node});
            u32 child = word(rt, frame.at(0x4Cu));
            if (child != 0u) {
                if (callback != 0u) {
                    call_virtual(rt, ctx, child, 0xCu, {frame.at(0xCu), child});
                    call(rt, ctx, callback, {frame.at(0x10u), frame.at(0xCu)});
                    call(rt, ctx, guest::holder_reset, {frame.at(0x4Cu), word(rt, frame.at(0x10u))});
                    call(rt, ctx, guest::holder_destroy, {frame.at(0x10u)});
                    release_string_501(rt, ctx, word(rt, frame.at(0xCu)), frame.at(0u));
                    child = word(rt, frame.at(0x4Cu));
                }
                if (child != 0u) {
                    if (word(rt, frame.at(0x54u)) == 0u) {
                        const u32 holder = word(rt, frame.at(0x40u));
                        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C980F4u});
                        call_virtual(rt, ctx, holder, 0xA0u, {holder, frame.at(0x4Cu), frame.at(0x48u)});
                    }
                    const u32 sink = word(rt, frame.at(0x44u));
                    if (sink == 0u) call(rt, ctx, guest::null_object_check, {0x08C980FCu});
                    call_virtual(rt, ctx, sink, 0x88u, {sink, attached, frame.at(0x4Cu)});
                    ++attached;
                }
            }
            call(rt, ctx, guest::holder_destroy, {frame.at(0x4Cu)});
            call(rt, ctx, guest::holder_destroy, {frame.at(0x48u)});
        }
    }
    const u32 sink = word(rt, frame.at(0x44u));
    if (sink == 0u) call(rt, ctx, guest::null_object_check, {0x08C980FCu});
    call(rt, ctx, 0x08A76AA0u, {frame.at(4u)});
    const u32 vector = sink + 0x14u;
    const u32 begin = word(rt, sink + 0x14u);
    const u32 size = static_cast<u32>(signed_of(word(rt, vector + 4u) - begin) >> 2);
    if (attached < size) {
        call(rt, ctx, 0x08B85798u, {vector, begin + attached * 4u, word(rt, sink + 0x18u)});
    } else {
        call(rt, ctx, 0x08B85F30u, {vector, word(rt, sink + 0x18u), attached - size, frame.at(4u)});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    if (word(rt, frame.at(0x54u)) != 0u) {
        call(rt, ctx, 0x08A76ABCu, {word(rt, frame.at(0x50u)), frame.at(0x44u)});
    } else {
        call(rt, ctx, 0x08808948u, {frame.at(8u), frame.at(0x40u), frame.at(0x44u)});
        call(rt, ctx, 0x08A76ABCu, {word(rt, frame.at(0x50u)), frame.at(8u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0x44u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x40u)});
    call(rt, ctx, guest::holder_destroy, {list_node});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x38u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x34u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x30u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x2Cu)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x28u)});
    give(ctx, word(rt, frame.at(0x50u)));
}

// Builds into `self` (a holder) the selection of a child list through the 0x08808640 callback and flag 1; the result goes
// through a local holder: moved into self unless self is that local, which is destroyed afterwards.
void func_088094DC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 local = frame.at(0u);
    call(rt, ctx, 0x08808F2Cu, {local, argument(ctx, 1), argument(ctx, 2), 1u, 0x08808640u});
    if (self != local) call(rt, ctx, guest::holder_reset, {self, word(rt, local)});
    call(rt, ctx, guest::holder_destroy, {local});
}

// Builds into `self` (a holder) the selection of a child list through the 0x088085B8 callback and flag 0; the result goes
// through a local holder: moved into self unless self is that local, which is destroyed afterwards.
void func_08809528(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 local = frame.at(0u);
    call(rt, ctx, 0x08808F2Cu, {local, argument(ctx, 1), argument(ctx, 2), 0u, 0x088085B8u});
    if (self != local) call(rt, ctx, guest::holder_reset, {self, word(rt, local)});
    call(rt, ctx, guest::holder_destroy, {local});
}

// Allocates a 0xF0-byte block (4-aligned) on `self`, runs 0x0880A574 on it and hands it in a local holder to
// 0x08969190(self, &holder); returns that call's result.
void func_0880A7C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0xF0u, 4u});
    call(rt, ctx, 0x0880A574u, {block});
    give(ctx, block);
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08969190u, {self, frame.at(0u)});
}

// Looks up the key of *arg for `self`, checks the held object with guest::isInstanceOf, then swaps the holder to the
// object's own pointer; returns 1 when done, 0 when the holder was empty or the type did not match.
void func_0880ABAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    const u32 handle = word(rt, arg);
    if (handle == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 key = call(rt, ctx, 0x0880AA4Cu, {self, arg});
    const u32 found = call(rt, ctx, guest::isInstanceOf, {handle, key});
    if (found == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::holder_reset, {self, word(rt, arg)});
    give(ctx, 1u);
}

// Resets `out` with the empty string and tail-calls 0x0880AC18(out, source).
void func_0880AD24(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08969190u, {out, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x0880AC18u, {out, source});
}

// Destroys the object at `self`: stores the vtables 0x08CBA3A0 and 0x08CBA5D8, releases the member at +0xEC through its
// first virtual with the pointer at +0xE8, clears both words and tail-calls 0x0896BC0C(self).
void func_0880AEC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBA3A0u);
        put(rt, self + 0x38u, 0x08CBA5D8u);
        const u32 helper = word(rt, self + 0xECu);
        if (helper != 0u) {
            call_virtual(rt, ctx, helper, 0u, {helper, word(rt, self + 0xE8u)});
            put(rt, self + 0xECu, 0u);
            put(rt, self + 0xE8u, 0u);
        }
    }
    tail_call(ctx, 0x0896BC0Cu, {self});
}

// Frees the object at `self`: stores the vtables 0x08CBA3A0 and 0x08CBA5D8, releases the member at +0xEC through its
// first virtual with the pointer at +0xE8, clears both words, calls 0x0896BC0C(self) and tail-calls
// 0x08A5BC54(self, 0xF0, 4).
void func_0880AF30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBA3A0u);
        put(rt, self + 0x38u, 0x08CBA5D8u);
        const u32 helper = word(rt, self + 0xECu);
        if (helper != 0u) {
            call_virtual(rt, ctx, helper, 0u, {helper, word(rt, self + 0xE8u)});
            put(rt, self + 0xECu, 0u);
            put(rt, self + 0xE8u, 0u);
        }
        call(rt, ctx, 0x0896BC0Cu, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0xF0u, 4u});
}

// Registers the service setup for mode a0: 1 runs 0x08B88BA0 then tail-calls 0x08A92114 with six arguments, 0 tail-calls
// 0x08B88C48, and when a1 is not 0xFFFF (or a0 is neither 0 nor 1) returns 0xFFFF or 1.
void func_0880B678(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (mode == 1u) {
            give(ctx, 0xFFFFu);
            if (flag != 0xFFFFu) return;
            call(rt, ctx, 0x08B88BA0u, {0x08CE2998u, 0x08C98420u, 0u});
            tail = 0x08A92114u;
        } else if (mode == 0u) {
            give(ctx, 0xFFFFu);
            if (flag != 0xFFFFu) return;
            tail = 0x08B88C48u;
        } else {
            give(ctx, 1u);
            return;
        }
    }
    if (tail == 0x08A92114u) tail_call(ctx, tail, {0x08CE2980u, 0x08C98430u, 0xF0u, 0x0880B648u, 0x0880C578u, 0x0880B66Cu});
    else tail_call(ctx, tail, {0x08CE2998u, 0xFFFFu});
}

} // namespace st_08808F2C
} // namespace gt::game

GT_DECOMP(0x08808F2Cu, gt::game::st_08808F2C::func_08808F2C, gt::ReturnKind::Word);
GT_DECOMP(0x088094DCu, gt::game::st_08808F2C::func_088094DC, gt::ReturnKind::Word);
GT_DECOMP(0x08809528u, gt::game::st_08808F2C::func_08809528, gt::ReturnKind::Word);
GT_DECOMP(0x0880A7C4u, gt::game::st_08808F2C::func_0880A7C4, gt::ReturnKind::Word);
GT_DECOMP(0x0880ABACu, gt::game::st_08808F2C::func_0880ABAC, gt::ReturnKind::Word);
GT_DECOMP(0x0880AD24u, gt::game::st_08808F2C::func_0880AD24, gt::ReturnKind::Void);
GT_DECOMP(0x0880AEC4u, gt::game::st_08808F2C::func_0880AEC4, gt::ReturnKind::Word);
GT_DECOMP(0x0880AF30u, gt::game::st_08808F2C::func_0880AF30, gt::ReturnKind::Word);
GT_DECOMP(0x0880B678u, gt::game::st_08808F2C::func_0880B678, gt::ReturnKind::Word);
