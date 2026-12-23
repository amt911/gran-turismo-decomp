// Structured rewrites of functions from 089B4E2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B4E2C {

using namespace gt::game::structured;

namespace {

// Copies a two-word constant to the stack (both words are read first) and returns its first word.
static u32 copy_pair_068(Runtime &rt, u32 to, u32 from) {
    const u32 first = word(rt, from), second = word(rt, from + 4u);
    put(rt, to, first);
    put(rt, to + 4u, second);
    return first;
}

// Drops one use of the string whose characters are at `data`; the shared empty string is never freed.
static void release_text_068(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// The object held at `slot`; an empty one is reported to the null check.
static u32 held_child_068(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 child = word(rt, slot);
    if (child == 0u) call(rt, ctx, guest::null_object_check, {0x08CA59E4u});
    return child;
}

} // namespace

// Sets up `object`: its virtual +0x108 fills a string that is then dropped, +0x38 takes a new weakly held object,
// and handlers and two pairs of constant ranges are registered on it.
void func_089B4E2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CA57CCu, frame.at(1u)});
    call(rt, ctx, method, {object, frame.at(4u)});
    const u32 data = word(rt, frame.at(4u));
    give(ctx, 0x08D74FD0u);
    release_text_068(rt, ctx, data, frame.at(0u));

    const u32 found = call(rt, ctx, 0x089DF9E4u);
    if (found != 0u) call(rt, ctx, guest::object_retain_weak, {found});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, found);
    call(rt, ctx, 0x08BFD550u, {object, 0x08CF6F14u, 0x089B4D10u});

    const u32 upper = copy_pair_068(rt, frame.at(0x20u), 0x08C8C968u);
    copy_pair_068(rt, frame.at(0x18u), 0x08C8C960u);
    give(ctx, upper);
    call(rt, ctx, 0x08BFD880u, {object, 0x08CA57DCu, frame.at(0x20u), frame.at(0x18u)});

    const u32 lower = copy_pair_068(rt, frame.at(0x10u), 0x08C8C958u);
    copy_pair_068(rt, frame.at(8u), 0x08C8C950u);
    give(ctx, lower);
    call(rt, ctx, 0x08BFD704u, {object, 0x08CA57E8u, frame.at(0x10u), frame.at(8u)});

    call(rt, ctx, 0x08B878E8u, {object, 0x08CA57F4u, 0x089B4838u, 0x089B4838u});
}

// Static registration: only for (1, 0xFFFF). Registers two classes and two constant pairs; other arguments do nothing.
void func_089B5A3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (initialize != 1u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08A92114u, {0x08CF4BECu, 0x08CA58BCu, 0x180u, 0x089B57F8u, 0x089B8574u, 0x089B581Cu});
    call(rt, ctx, 0x0897D534u, {0x08CF4BDCu, 0x08CA58BCu, 0x089B86A4u, 0x089B7334u});

    copy_pair_068(rt, frame.at(8u), 0x08C8C988u);
    give(ctx, 0x08C8C988u);
    call(rt, ctx, 0x08BFDF00u, {0x08CF4C18u, 0x08CA58C8u, frame.at(8u), 0x08CF4BDCu});

    copy_pair_068(rt, frame.at(0u), 0x08C8C980u);
    give(ctx, 0x08C8C980u);
    call(rt, ctx, 0x08BFDF00u, {0x08CF4C08u, 0x08CA58D0u, frame.at(0u), 0x08CF4BDCu});
}

// Runs 0x089687D8(child, 0) on every child of the object at +0x124 whose flag 0x1000 is clear, then
// 0x089687D8(extra, 1) on `extra` when there is one.
void func_089B5C4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = word(rt, object + 0x124u);
        give(ctx, owner);
        if (owner != 0u) {
            for (u32 child = word(rt, owner + 0xF4u); child != 0u; child = call(rt, ctx, 0x08968A38u, {child})) {
                const u32 excluded = word(rt, child + 0xE0u) & 0x1000u;
                give(ctx, excluded);
                if (excluded == 0u) call(rt, ctx, 0x089687D8u, {child, 0u});
            }
        }
    }
    if (extra != 0u) tail_call(ctx, 0x089687D8u, {extra, 1u});
}

// Fetches a held object, calls 0x08A34DA8 on it with a constant name, drops it and runs 0x089B601C(self, value).
void func_089B6244(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A36C3Cu, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5910u});
    call(rt, ctx, 0x08A34DA8u, {object, 0x08CA5918u});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, 0x089B601Cu, {self, value});
}

// Refreshes `object` in one or two directions, asks its virtual +0x19C and, if that says so, recurses over its children.
void func_089B6344(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x08966434u, {object}) != 0u) {
        put(rt, frame.at(0u), 0u);
        call(rt, ctx, 0x08966E24u, {object, frame.at(0u), 0u});
        call(rt, ctx, 0x08966CF0u, {object}, {0.0f, -1.0f});
    }
    if (call(rt, ctx, 0x08966370u, {object}) != 0u) {
        put(rt, frame.at(0u), 0u);
        call(rt, ctx, 0x08966E24u, {object, 0u, frame.at(0u)});
        call(rt, ctx, 0x08966CF0u, {object}, {-1.0f, 0.0f});
    }
    if (call_virtual(rt, ctx, object, 0x19Cu, {object}) == 0u) return;
    for (u32 child = word(rt, object + 0xF4u); child != 0u; child = call(rt, ctx, 0x08968A38u, {child})) {
        call(rt, ctx, 0x089B6344u, {child});
    }
}

// Key handler (self, input, event): keys 0xFF52/0xFF97 and 0xFF54/0xFF99 step by -1 / +1, keys 0xFF0D and 0xFF1B
// send virtual +0x108 to an object built for the input. Returns 2, or 0x0896ED94's answer when byte +0x158 is 0.
void func_089B6408(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 input = argument(ctx, 1);
    const u32 event = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 enabled = u8_at(rt, self + 0x158u);
    give(ctx, enabled);
    if (enabled == 0u) {
        call(rt, ctx, 0x0896ED94u, {self});
        return;
    }
    const u32 selection = word(rt, self + 0x138u);
    if (call(rt, ctx, 0x0896ED94u, {self}) == 0u) {
        const u32 key = word(rt, event + 0x28u);
        if (key == 0xFF52u || key == 0xFF97u) {
            give(ctx, key);
            call(rt, ctx, 0x089B5E70u, {self, 0xFFFFFFFFu});
        } else if (key == 0xFF54u || key == 0xFF99u) {
            give(ctx, 0xFF99u);
            call(rt, ctx, 0x089B5E70u, {self, 1u});
        }
    }
    const u32 current = word(rt, self + 0x138u);
    give(ctx, current);
    if (selection != current) call(rt, ctx, 0x089B6244u, {self, input});

    const u32 target = call(rt, ctx, 0x089AAC8Cu, {input});
    if (target != 0u) {
        const u32 key = word(rt, event + 0x28u);
        if (key == 0xFF0Du || key == 0xFF1Bu) {
            const u32 build = key == 0xFF0Du ? 0x08A11BF0u : 0x08A0BE48u;
            const u32 class_name = key == 0xFF0Du ? 0x08CA592Cu : 0x08CA593Cu;
            give(ctx, 0xFF1Bu);
            const u32 value = call(rt, ctx, 0x089A3130u, {target});
            call(rt, ctx, build, {frame.at(0u), input, value});
            const u32 object = word(rt, frame.at(0u));
            if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
            call_virtual(rt, ctx, object, 0x108u, {object});
            call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
        }
    }
    give(ctx, 2u);
}

// With an object at self+0x134: builds three strings (empty, one made from `value`, one from the integer self+0x138)
// and passes them to the object's virtual +0xCC.
void func_089B6E88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 target = word(rt, self + 0x134u);
    give(ctx, target);
    if (target == 0u) return;
    const u32 integer = frame.at(0u), source = frame.at(4u), formatted = frame.at(8u);
    const u32 title = frame.at(0xCu), texts = frame.at(0x10u), number = frame.at(0x14u), end = frame.at(0x18u);
    call(rt, ctx, 0x08A76AA0u, {title});
    for (u32 slot = texts; slot != end; slot += 4u) call(rt, ctx, 0x08A76AA0u, {slot});

    put(rt, source, value);
    call(rt, ctx, 0x08A76AACu, {formatted, source});
    call(rt, ctx, guest::holder_reset, {texts, word(rt, formatted)});
    call(rt, ctx, guest::holder_destroy, {formatted});

    call(rt, ctx, guest::new_integer_object, {integer, word(rt, self + 0x138u)});
    call(rt, ctx, guest::holder_reset, {number, word(rt, integer)});
    call(rt, ctx, guest::holder_destroy, {integer});

    const u32 object = word(rt, self + 0x134u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5908u});
    const u32 table = word(rt, object);
    give(ctx, table);
    call(rt, ctx, word(rt, table + 0xCCu), {object, title, 2u, texts});

    for (u32 slot = end; slot != texts;) {
        slot -= 4u;
        call(rt, ctx, guest::holder_destroy, {slot});
    }
    call(rt, ctx, guest::holder_destroy, {title});
}

// Calls virtual +8 of `item` with a small request block on the stack; the byte it writes goes to self+0x15A.
void func_089B7230(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 item = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, item);
    put(rt, frame.at(8u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), frame.at(1u));
    put(rt, frame.at(4u), 0x08CCD9C0u);
    call_pointer(rt, ctx, word(rt, table + 8u), {item, frame.at(4u), table});
    const u32 data = word(rt, frame.at(8u));
    put(rt, frame.at(4u), 0x08CCD990u);
    release_text_068(rt, ctx, data, frame.at(0u));
    const u32 answer = u8_at(rt, frame.at(1u));
    put8(rt, self + 0x15Au, answer);
    give(ctx, answer);
}

// Lays out the children of the object at self+0x124 one after another (skipping flag 0x1000), spaced by that
// object's integer +0x128. f0 gets the total extent.
void func_089B7378(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 position = frame.at(0x10u);
    call(rt, ctx, 0x08A0D048u, {word(rt, self + 0x124u), 0u, 0u, frame.at(8u), frame.at(0xCu)});
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, position, 0u});
    const u32 owner = word(rt, self + 0x124u);
    give(ctx, owner);
    const float start = float_at(rt, position);
    float total = static_cast<float>(s32_at(rt, frame.at(8u)));
    s32 placed = 0;
    for (u32 child = word(rt, owner + 0xF4u); child != 0u; child = call(rt, ctx, 0x08968A38u, {child})) {
        const u32 excluded = word(rt, child + 0xE0u) & 0x1000u;
        give(ctx, excluded);
        if (excluded != 0u) continue;
        call(rt, ctx, 0x0896A824u, {child, 1u});
        call(rt, ctx, 0x089663BCu, {child, 1u});
        put_float(rt, position, start);
        call(rt, ctx, 0x0896A9C4u, {child, 0u, 0u, position, 0u});
        put_float(rt, position, start);
        call(rt, ctx, 0x08966E24u, {child, position, 0u});

        if ((word(rt, self + 0xE0u) & 0x800000u) != 0u) {
            const u32 flags = word(rt, child + 0xE0u);
            if ((flags & 0x800000u) == 0u) {
                put(rt, child + 0xE0u, flags | 0x800000u);
                call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08C8C974u, frame.at(1u)});
                call(rt, ctx, 0x08968F90u, {child, frame.at(4u)});
                const u32 data = word(rt, frame.at(4u));
                give(ctx, data);
                release_text_068(rt, ctx, data, frame.at(0u));
            }
        }

        if (placed > 0) total += static_cast<float>(s32_at(rt, word(rt, self + 0x124u) + 0x128u));
        put_float(rt, position, total);
        call(rt, ctx, 0x0896A9C4u, {child, 0u, position, 0u, 0u});
        call(rt, ctx, 0x0896A35Cu, {child, 0u, 0u, 0u, position});
        total += float_at(rt, position);
        ++placed;
    }
    give_float(ctx, static_cast<float>(s32_at(rt, frame.at(0xCu))) + total);
}

// Takes a handle for (object, value). With byte +0x15A set, builds a child item from it, resets and shows the child and
// hands it to virtuals +0x234 / +0x230. Ends with 0x089B5C4C(object, handle).
void func_089B7A08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 handle = call(rt, ctx, 0x089B5E10u, {object, value});
    if (handle == 0u) return;
    const u32 enabled = u8_at(rt, object + 0x15Au);
    give(ctx, enabled);
    if (enabled != 0u) {
        const u32 text = frame.at(4u), item = frame.at(8u), name = frame.at(0xCu);
        const u32 holder = frame.at(0x10u), child_slot = frame.at(0x14u);
        call(rt, ctx, 0x08969160u, {holder});
        call(rt, ctx, 0x08A69B3Cu, {name, 0x08CA59BCu});
        call(rt, ctx, 0x08A7BFD0u, {object, holder, name});
        call(rt, ctx, 0x08A69D68u, {name});
        call(rt, ctx, 0x08A77444u, {item, handle});
        call(rt, ctx, 0x08969244u, {child_slot, item});
        call(rt, ctx, guest::holder_destroy, {item});

        const u32 labelled = held_child_068(rt, ctx, child_slot);
        const u32 set_text = word(rt, word(rt, labelled) + 0x108u);
        call(rt, ctx, 0x08B85EB8u, {text, 0x08CA59BCu, frame.at(1u)});
        call(rt, ctx, set_text, {labelled, text});
        const u32 data = word(rt, text);
        give(ctx, 0x08D74FD0u);
        release_text_068(rt, ctx, data, frame.at(0u));

        u32 child = held_child_068(rt, ctx, child_slot);
        put(rt, frame.at(0x1Cu), 0u);
        put(rt, frame.at(0x18u), 0u);
        call(rt, ctx, 0x0896A9C4u, {child, frame.at(0x1Cu), frame.at(0x18u), 0u, 0u});
        child = held_child_068(rt, ctx, child_slot);
        call(rt, ctx, 0x089687D8u, {child, 0u});
        child = held_child_068(rt, ctx, child_slot);
        const u32 flags = with_bit_field(word(rt, child + 0xE0u), 0u, 17u, 1u);
        put(rt, child + 0xE0u, flags);
        give(ctx, flags);
        child = held_child_068(rt, ctx, child_slot);
        call(rt, ctx, 0x0896A824u, {child, 1u});
        child = held_child_068(rt, ctx, child_slot);
        call(rt, ctx, 0x089663BCu, {child, 1u});

        const u32 pending = word(rt, holder);
        if (pending != 0u) call_virtual(rt, ctx, object, 0x234u, {object, value, pending});
        const u32 table = word(rt, object);
        give(ctx, table);
        call(rt, ctx, word(rt, table + 0x230u), {object, value, word(rt, child_slot), word(rt, object + 0x120u)});
        call(rt, ctx, 0x089B6344u, {word(rt, child_slot)});
        call(rt, ctx, guest::holder_destroy, {child_slot});
        call(rt, ctx, guest::holder_destroy, {holder});
    }
    call(rt, ctx, 0x089B5C4Cu, {object, handle});
}

} // namespace st_089B4E2C
} // namespace gt::game

GT_DECOMP(0x089B4E2Cu, gt::game::st_089B4E2C::func_089B4E2C, gt::ReturnKind::Word);
GT_DECOMP(0x089B5A3Cu, gt::game::st_089B4E2C::func_089B5A3C, gt::ReturnKind::Word);
GT_DECOMP(0x089B5C4Cu, gt::game::st_089B4E2C::func_089B5C4C, gt::ReturnKind::Word);
GT_DECOMP(0x089B6244u, gt::game::st_089B4E2C::func_089B6244, gt::ReturnKind::Word);
GT_DECOMP(0x089B6344u, gt::game::st_089B4E2C::func_089B6344, gt::ReturnKind::Word);
GT_DECOMP(0x089B6408u, gt::game::st_089B4E2C::func_089B6408, gt::ReturnKind::Word);
GT_DECOMP(0x089B6E88u, gt::game::st_089B4E2C::func_089B6E88, gt::ReturnKind::Word);
GT_DECOMP(0x089B7230u, gt::game::st_089B4E2C::func_089B7230, gt::ReturnKind::Word);
GT_DECOMP(0x089B7378u, gt::game::st_089B4E2C::func_089B7378, gt::ReturnKind::Word);
GT_DECOMP(0x089B7A08u, gt::game::st_089B4E2C::func_089B7A08, gt::ReturnKind::Word);
