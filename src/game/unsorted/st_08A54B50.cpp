// Structured rewrites of functions from 08A54B50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A54B50 {

using namespace gt::game::structured;

// Builds the Ref answered in a0 = result from object (a1) and description (a2): when the flag byte +0x58 of the
// object is set, a buffer (0x08A950D0) is made from the description's data and length and its virtual +0xDC/+0xD8
// pieces fill a new record (0x08A56018) that goes with the object into a wrapper (0x08A57B54, run by 0x08A56974);
// otherwise a Dictionary (0x08A813F4) receives one entry per node of the tree at object+0x3C, each keyed by the
// node's member object and stored through the wrapper's +0xF0 and the dictionary's +0xA0. Returns result (a0).
void func_08A54B50(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 result = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 description = argument(ctx, 2);
    if (u8_at(rt, object + 0x58u) != 0u) {
        u32 data = word(rt, description + 0x1Cu);
        if (data == 0u) {
            const u32 source = word(rt, description + 0x18u);
            if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF540u});
            data = word(rt, source + 0x0Cu);
        }
        u32 owner = word(rt, description + 0x14u);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF548u});
        const u32 length = call_virtual(rt, ctx, owner, 0x120u, {owner, object, description});
        const u32 buffer = frame.at(0x20u);
        call(rt, ctx, 0x08A950D0u, {buffer, data, length, 0x10u});

        u32 held = word(rt, buffer);
        if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF5F8u});
        const u32 head = call_virtual(rt, ctx, held, 0xDCu, {held, 0u});

        held = word(rt, buffer);
        if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF5F8u});
        const u32 size = call_virtual(rt, ctx, held, 0xD8u, {held});

        const u32 record = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
        call(rt, ctx, 0x08A56018u, {record, head, size, 0u, 0u});
        put(rt, frame.at(4u), record);
        call(rt, ctx, guest::holder_copy_2, {frame.at(0x1Cu), frame.at(4u)});
        put(rt, frame.at(0x14u), object);
        call(rt, ctx, 0x08A52AA8u, {frame.at(0x18u), frame.at(0x14u)});
        call(rt, ctx, 0x08A57B54u, {frame.at(0x10u), frame.at(0x18u), frame.at(0x1Cu), head});
        const u32 wrapper = word(rt, frame.at(0x10u));
        if (wrapper == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF5E0u});
        call(rt, ctx, 0x08A56974u, {wrapper});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x10u)});
        call(rt, ctx, 0x08A76ABCu, {result, buffer});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x18u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x1Cu)});
        call(rt, ctx, guest::holder_destroy, {buffer});
        give(ctx, result);
        return;
    }

    const u32 dictionary = frame.at(0x18u);
    call(rt, ctx, 0x08A813F4u, {dictionary});
    const u32 header = object + 0x3Cu;
    u32 node = word(rt, object + 0x44u);
    put(rt, frame.at(0x30u), header);
    if (header != node) {
        const u32 description_tail = description + 0x18u;
        put(rt, frame.at(0x34u), description_tail);
        const u32 key_ref = frame.at(0x1Cu);
        const u32 value_ref = frame.at(0x20u);
        do {
            const u32 entry = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
            call(rt, ctx, 0x08A76ACCu, {entry});
            put(rt, entry, 0x08CB6B88u);
            call(rt, ctx, 0x08A6972Cu, {entry + 0x14u, node + 0x10u});
            put(rt, frame.at(0u), entry);
            call(rt, ctx, 0x08A76AB4u, {frame.at(0x0Cu), frame.at(0u)});
            call(rt, ctx, 0x08A76ABCu, {key_ref, frame.at(0x0Cu)});
            call(rt, ctx, guest::holder_destroy, {frame.at(0x0Cu)});

            u32 member = word(rt, node + 0x14u);
            if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF594u});
            const u32 offset = word(rt, member + 0x10u);
            u32 base = word(rt, description + 0x1Cu);
            if (base == 0u) {
                const u32 source = word(rt, description + 0x18u);
                if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF540u});
                base = word(rt, source + 0x0Cu);
            }
            const u32 address = base + offset;
            member = word(rt, node + 0x14u);
            if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF594u});
            call(rt, ctx, 0x08A57B54u, {frame.at(8u), member + 0x0Cu, word(rt, frame.at(0x34u)), address});

            const u32 wrapper = word(rt, frame.at(8u));
            if (wrapper == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF5E0u});
            call_virtual(rt, ctx, wrapper, 0xF0u, {value_ref, wrapper});
            call(rt, ctx, guest::holder_destroy, {frame.at(8u)});

            const u32 target = word(rt, dictionary);
            if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF604u});
            call_virtual(rt, ctx, target, 0xA0u, {target, key_ref, value_ref});

            node = call(rt, ctx, 0x08B5F16Cu, {node});
            call(rt, ctx, guest::holder_destroy, {value_ref});
            call(rt, ctx, guest::holder_destroy, {key_ref});
        } while (word(rt, frame.at(0x30u)) != node);
    }
    call(rt, ctx, 0x08A76ABCu, {result, dictionary});
    call(rt, ctx, guest::holder_destroy, {dictionary});
    give(ctx, result);
}

// Initialiser (object): formats its title text through 0x08B85EB8 and the virtual +0x108, releases the text, takes a new handle
// from 0x08A5261C, swaps it into +0x38, then registers two callbacks with 0x08BFD550 and 0x08B8A004.
void func_08A58CE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(0x4u);
    const u32 set_title = word(rt, word(rt, object) + 0x108u);  // read before the text is formatted
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CAF8D8u, frame.at(0x1u)});
    call(rt, ctx, set_title, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A5261Cu, {});
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08BFD550u, {object, 0x08CF6F14u, 0x08A59014u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A58C2Cu});
}

// Initialiser (object): formats the title text and passes it to virtual +0x108, releases the text, takes a new handle from
// 0x08A5261C and swaps it into +0x38, registers two callbacks and registers the two 8-byte pairs copied from 0x08C8EA64 and 0x08C8EA5C.
void func_08A5AA18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(0x4u);
    const u32 set_title = word(rt, word(rt, object) + 0x108u);  // read before the text is formatted
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CAFB60u, frame.at(0x1u)});
    call(rt, ctx, set_title, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A5261Cu, {});
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A5B788u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A5A828u});
    put(rt, frame.at(0x10u), word(rt, 0x08C8EA64u));
    put(rt, frame.at(0x14u), word(rt, 0x08C8EA64u + 4u));
    put(rt, frame.at(0x8u), word(rt, 0x08C8EA5Cu));
    put(rt, frame.at(0xCu), word(rt, 0x08C8EA5Cu + 4u));
    call(rt, ctx, 0x08C1EAC0u, {object, 0x08CAFB88u, frame.at(0x10u), frame.at(0x8u)});
}

// Variant dispatch (self, -, kind, cell): when kind == 1, fetches a handle into frame+0, calls the object [cell]'s virtual +0x50,
// passes the handle, the call's two result words to 0x08A5D8D4 and releases the scratch slot. Otherwise v0 = 1.
void func_08A5DD38(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = argument(ctx, 2);
    const u32 cell = argument(ctx, 3);
    give(ctx, 1u);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 scratch = frame.at(0u);
        if (kind == 1u) {
            call(rt, ctx, 0x08A5DCF8u, {scratch});
            const u32 handle = word(rt, scratch);
            if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB00B4u});
            const u32 inner = word(rt, cell);
            if (inner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0080u});
            const u32 result = call_virtual(rt, ctx, inner, 0x50u, {inner});
            call(rt, ctx, 0x08A5D8D4u, {handle, argument(ctx, 1), result, given_high(ctx)});
            call(rt, ctx, 0x08A5B9ECu, {scratch});
        }
    }
}

// Object initialiser for self: formats 0x08CB01F0 into a text on the frame, passes it to self's virtual +0x108,
// releases the text's header, replaces the handle at self+0x38 with 0x08A76A94's result and registers the callbacks.
void func_08A61310(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 set_title = word(rt, word(rt, self) + 0x108u);  // read before the text is formatted
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB01F0u, frame.at(1u)});
    call(rt, ctx, set_title, {self, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A60F70u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB01FCu, 0x08A60FB0u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0208u, 0x08A614A8u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0210u, 0x08A611C0u});
}

// Object initialiser for self: formats 0x08CB033C into a text on the frame, passes it to self's virtual +0x108,
// releases the text's header, replaces the handle at self+0x38 and registers the callbacks on self.
void func_08A62010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 set_title = word(rt, word(rt, self) + 0x108u);  // read before the text is formatted
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB033Cu, frame.at(1u)});
    call(rt, ctx, set_title, {self, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A62B08u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x08A64340u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F34u, 0x08A64198u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CB0344u, 0x08A61E58u, 0u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0350u, 0x08A64198u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0358u, 0x08A642C8u});
}

} // namespace st_08A54B50
} // namespace gt::game

GT_DECOMP(0x08A54B50u, gt::game::st_08A54B50::func_08A54B50, gt::ReturnKind::Word);
GT_DECOMP(0x08A58CE8u, gt::game::st_08A54B50::func_08A58CE8, gt::ReturnKind::Word);
GT_DECOMP(0x08A5AA18u, gt::game::st_08A54B50::func_08A5AA18, gt::ReturnKind::Word);
GT_DECOMP(0x08A5DD38u, gt::game::st_08A54B50::func_08A5DD38, gt::ReturnKind::Word);
GT_DECOMP(0x08A61310u, gt::game::st_08A54B50::func_08A61310, gt::ReturnKind::Word);
GT_DECOMP(0x08A62010u, gt::game::st_08A54B50::func_08A62010, gt::ReturnKind::Word);
