// Functions from 08A6C000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// func_08A6C078(this) -> func_08A9FCD8(the word at +0x14, &local) with the local cleared first.
GT_FUNCTION(0x08A6C078u, func_08A6C078, Word, (Game &game, Ptr<Object_08A6BF88> a0)) {
    const Ptr<Object_08838DA8_1> object = a0->f14.f0[0u];
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0u);
    return func_08A9FCD8(game, object, frame.at(0u));
}

// func_08A6C09C(this) -> func_08A9F9CC(the object +0x14, &out) with *out = 0 first.
GT_FUNCTION(0x08A6C09Cu, func_08A6C09C, Word, (Game &game, Ptr<Object_08A6BF88> a0)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0u);
    return static_cast<u32>(func_08A9F9CC(game, a0->f14.f0[0u], frame.at(0u)));
}

// func_08A6C134(this) -> func_08A9F9CC(the object at +0x14, &local), with the local word cleared. func_08A9F9CC parses a 64-bit integer (v0 low,
// v1 high), so this is DoubleWord: with only v0 taken, callers reading v1 got garbage and `--decomp on` died in the race load (FINDINGS 2026-10-19).
GT_FUNCTION(0x08A6C134u, func_08A6C134, DoubleWord, (Game &game, Ptr<Object_08A6BF88> a0)) {
    const Ptr<Object_08838DA8_1> object = a0->f14.f0[0u];
    Frame frame(game, 0x20u);
    put(game, frame.at(0x0u), 0u);
    const u64 parsed = func_08A9F9CC(game, object, frame.at(0x0u));
    return pair(static_cast<u32>(parsed), static_cast<u32>(parsed >> 32));
}

// func_08A6C158(this) -> func_08B71EC8(the 64-bit func_08B77BF4(the word at +0x14)). The float comes back in $f0 (func_08B71EC8 narrows a double), so this
// is Float: registered DoubleWord and without f0, `--decomp on` drew every parsed float as 0 (black screens, FINDINGS 2026-10-19).
GT_FUNCTION(0x08A6C158u, func_08A6C158, Float, (Game &game, Ptr<Object_08A6BF88> a0)) {
    const Ptr<Object_08838DA8_1> object = a0->f14.f0[0u];
    Frame frame(game, 0x10u);
    const u64 wide = func_08B77BF4(game, pointer_cast<u8>(object));
    const float result = func_08B71EC8(game, static_cast<u32>(wide), static_cast<u32>(wide >> 32));
    return result;
}

GT_FUNCTION(0x08A6C180u, func_08A6C180, DoubleWord, (Game &game, Ptr<Object_08A6BF88> self)) {
    return func_08B77BF4(game, self->f14.f0[0u]);
}

GT_FUNCTION(0x08A6C228u, func_08A6C228, Word, (Game &game, Ptr<Object_08A6C228> a0, u32 a1)) {
    return func_08B7E4CC(game, a0->f14, 0u, a1);
}

GT_FUNCTION(0x08A6C238u, func_08A6C238, Word, (Game &game, Ptr<Object_08A6C238> a0, u32 a1)) {
    return func_08B7E4CC(game, a0->f14, 0u, a1);
}

GT_FUNCTION(0x08A6C248u, func_08A6C248, DoubleWord, (Game &game, Ptr<Object_08A6C248> a0, u32 a1)) {
    return func_08B7E518(game, a0->f14, 0u, a1);
}

// Static constructor/destructor: builds a table and a string (a0 = 1), releases the string (a0 = 0).
GT_FUNCTION(0x08A6C258u, func_08A6C258, Void, (Game &game, u32 construct, u32 priority)) {
    Frame frame(game, 0x20u);
    if (construct == 1u && priority == 0xFFFFu) {
        func_08A92114(game, 0x08CFF34Cu, 0x08CB06ECu, 0x18u, 0x08A6BF48u, 0x08A6F4CCu, 0x08A6BF6Cu);
        func_08B85EB8(game, 0x08CFF348u, 0x08C8EDDCu, frame.at(0x1u));
        return;
    }
    if (construct != 0u || priority != 0xFFFFu) return;
    const u32 text = word(game, 0x08CFF348u);
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 references = func_08B60804(game, text - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) func_08B8542C(game, header);
    }
}

GT_FUNCTION(0x08A6C340u, func_08A6C340, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A6C348u, func_08A6C348, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A6C350u, func_08A6C350, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A6C358u, func_08A6C358, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A6C360u, func_08A6C360, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A6C360_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A6BF40(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08AA2F1C(game, made, source);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A6C410u, func_08A6C410, Void, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08808608> source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A6C360(game, out, pointer_cast<Object_08A6C360_1>(source));
}

GT_FUNCTION(0x08A6C450u, func_08A6C450, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A6C360(game, self, argument_value);
}

GT_FUNCTION(0x08A6C490u, func_08A6C490, Word, (Game &game, u32 self, Ptr<Object_08A6C490_1> arg)) {
    Frame frame(game, 0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A6BF40(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

// func_08A6C4FC(out, object) -> out, after func_08B88F44(out, &object->name14).
GT_FUNCTION(0x08A6C4FCu, func_08A6C4FC, Word, (Game &game, Ptr<Object_08A6BF88> out, Ptr<Object_08A6C4FC_1> a1)) {
    Frame frame(game, 0x10u);
    (void)func_08B88F44(game, pointer_cast<Object_08B88F44>(out), address_of(a1->f14));
    return out;
}

// 0x08A6C528 (a0 = vector, a1 = offset, a2 = source, a3 = length): grow the a0+0x14 vector when needed
// and tail-call 0x08B79A88(data + a1, source, length).
GT_FUNCTION(0x08A6C528u, func_08A6C528, Word, (Game &game, Ptr<Object_08A6BF88> self, u32 offset, Ptr<u8> source, u32 length)) {
    Frame frame(game, 0x20u);
    const u32 end = offset + length;
    Ptr<Object_08838DA8_1> table = self->f14.f0[0u];
    if (end > word(game, table - 0xCu)) {
        func_08B86674(game, address_of(self->f14.f0[0u]), end, 0u);   // a1 = offset + length, a2 = 0 (the asm sets both)
        table = self->f14.f0[0u];
    }
    if (static_cast<s32>(word(game, table - 4u)) >= 0) {
        func_08B88FF8(game, address_of(self->f14));
        table = self->f14.f0[0u];
    }
    frame.close();
    return gt_libc_memcpy(game, table + offset, source, length);
}

GT_FUNCTION(0x08A6C5C8u, func_08A6C5C8, Void, (Game &game, Ptr<Object_08A6C5C8> a0, Ptr<Object_08808608> a1)) {
    func_08B855E0(game, address_of(a0->f14), a1);
}

// func_089FCA20 with other constants:
GT_FUNCTION(0x08A6C5D0u, func_08A6C5D0, Void, (Game &game, Ptr<Object_08A6BF88> self, Ptr<Object_0896E9F4_1> other)) {
    {
        Frame frame(game, 0x10u);
        func_08A7A3D4(game, pointer_cast<Object_08A7A3D4>(self), other);
    }
    if (other != 0u) func_08B855E0(game, address_of(self->f14), address_of(other->f14));
}

// Vtable 0x08CB7328 at +0, v0 = it, then the tail call on this+0x14 with a1.
GT_FUNCTION(0x08A6D24Cu, func_08A6D24C, Word, (Game &game, Ptr<Object_08A6BF88> self, Ptr<Object_08808608> arg)) {
    {
        Frame frame(game, 0x10u);
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->f0 = 0x08CB7328u;
    return func_08B88F44(game, self + 0x14u, arg);
}

GT_FUNCTION(0x08A6D290u, func_08A6D290, Void, (Game &game, Ptr<Object_08A6BF88> self, Ptr<Object_08808608> argument_value)) {
    {
        Frame frame(game, 0x10u);
        {
            func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
            self->f0 = 0x08CB7328u;
        }
    }
    func_08B88F44(game, self + 0x14u, argument_value);
}

GT_FUNCTION(0x08A6D2D4u, func_08A6D2D4, Void, (Game &game, Ptr<Object_08808608> self, Ptr<Object_08808608> a1)) {
    const Ptr<Object_08808608> x = false ? Ptr<Object_08808608>(static_cast<u32>(static_cast<s32>(static_cast<s8>(a1)))) : a1;
    Frame frame(game, 0x20u);
    const Ptr<Object_08A6BF88> object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A6D290(game, object, x);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, self, frame.at(0u));
}

// 0x08A6D2D4(slot, 0x08CFF348) fills the frame slot; then out is rebuilt from the slot (unless it is the slot) and
// the slot released.
GT_FUNCTION(0x08A6D378u, func_08A6D378, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    func_08A6D2D4(game, slot, 0x08CFF348u);
    if (self != slot) gt_core_holder_reset(game, self, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// 0x08A6D3C0: the same shape with a 0x18 block, construct 0x08A6D290 and init 0x08A76AB4.
GT_FUNCTION(0x08A6D3C0u, func_08A6D3C0, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08808608> holder)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A6BF88> object = func_08A5BC20(game, 0x18u, 4u);
    func_08A6D290(game, object, holder);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A6D420u, func_08A6D420, Word, (Game &game, Ptr<Object_08A6BF88> self)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_08838DA8_1> link = self->f14.f0[0u];
        const u32 node = link - 0xCu;
        self->f0 = 0x08CB7328u;
        if (node != 0x08D74FD0u) {
            const s32 status = static_cast<s32>(func_08B60804(game, link - 4u, 0xFFFFFFFFu));
            if (status <= 0) func_08B8542C(game, node);
        }
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// 0x08A6D494: stores the vtable 0x08CB7328, releases the shared string at +0x14, then calls 0x08A780B0(self).
GT_FUNCTION(0x08A6D494u, func_08A6D494, Word, (Game &game, Ptr<Object_08A6BF88> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_08A6BF88> self = a0;
        const Ptr<Object_08838DA8_1> characters = self->f14.f0[0u];
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CB7328u;
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    }
}

// 0x08A6E5B0 (a0 = out, a1 = a, a2 = count, a3 = b): compares two sequences obtained by virtual +0x0C into the frame;
// stores whether the shorter prefix matches into out as a string (0x08A97A6C), releasing temporaries.
GT_FUNCTION(0x08A6E5B0u, adhoc_init_26B010_endWith, Void, (Game &game, u32 out, Ptr<Object_08A6E5B0_1> a, s32 count, Ptr<Object_08A6E5B0_3> b)) {
    Frame gframe(game, 0x40u);
    u32 flag = 0u;
    if (count > 0) {
        Ptr<Object_08A6E5B0_x> x = a->f0;
        if (x == 0u) gt_core_null_object_check(game);
        call_pointer(game, x->f0->fC, {gframe.at(8), x});
        Ptr<Object_08A6E5B0_y> y = b->f0;
        if (y == 0u) gt_core_null_object_check(game);
        call_pointer(game, y->f0->fC, {gframe.at(0x0Cu), y});
        Ptr<s8> p1 = word(game, gframe.at(0x0Cu));
        u32 n1 = word(game, p1 - 0x0Cu);
        if (n1 == 0u) {
            flag = 1u;
        } else {
            Ptr<s8> p2 = word(game, gframe.at(8));
            u32 n2 = word(game, p2 - 0x0Cu);
            if (n2 == 0u) {
                flag = 0u;
            } else if (static_cast<s32>(n2) < static_cast<s32>(n1)) {
                flag = 0u;
            } else if (static_cast<s32>(n1) <= 0) {
                flag = 1u;
            } else {
                u32 i = 0u;
                s32 off2 = static_cast<s32>(n2) - 1;
                s32 off1 = static_cast<s32>(n1) - 1;
                for (;;) {
                    u32 w = word(game, p2 - 4);
                    i += 1u;
                    if (static_cast<s32>(w) >= 0) {
                        func_08B88FF8(game, gframe.at(8));
                        p1 = word(game, gframe.at(0x0Cu));
                        p2 = word(game, gframe.at(8));
                    }
                    u32 w2 = word(game, p1 - 4);
                    const s32 ch1 = p2[off2];
                    off2 -= 1;
                    if (static_cast<s32>(w2) >= 0) {
                        func_08B88FF8(game, gframe.at(0x0Cu));
                        p1 = word(game, gframe.at(0x0Cu));
                    }
                    const s32 ch2 = p1[off1];
                    off1 -= 1;
                    if (ch1 != ch2) { flag = 0u; break; }
                    if (n1 == i) { flag = 1u; break; }
                    p2 = word(game, gframe.at(8));
                }
            }
        }
        const u32 p1b = word(game, gframe.at(0x0Cu));
        if (p1b - 0x0Cu != 0x08D74FD0u) {
            if (signed_of(func_08B60804(game, p1b - 4, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, p1b - 0x0Cu);
        }
        const u32 p2b = word(game, gframe.at(8));
        if (p2b - 0x0Cu != 0x08D74FD0u) {
            if (signed_of(func_08B60804(game, p2b - 4, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, p2b - 0x0Cu);
        }
    }
    adhoc_new_bool_object(game, gframe.at(4), flag);
    if (out != gframe.at(4)) gt_core_holder_reset(game, out, word(game, gframe.at(4)));
    gt_core_holder_destroy(game, gframe.at(4));
}

// Copies a shared string (unless it is the destination) and, for kind 1, rebuilds it from the objects' text.
GT_FUNCTION(0x08A6E7B8u, adhoc_init_26B010_removeLastOf, Void, (Game &game, u32 destination, Ptr<Object_08A6E7B8_1> source, u32 kind, Ptr<Object_08A6E7B8_3> other)) {
    const Frame frame(game, 0x40u);
    if (destination != source) gt_core_holder_reset(game, destination, source->f0);
    if (kind != 1u) return;
    u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    u32 table = Ptr<Object_08A6E7B8_object>(object)->f0;
    const u32 first = frame.at(0xCu);
    call_address(game, Ptr<Object_08A6E7B8_table>(table)->fC, {first, object});
    object = other->f0;
    if (object == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_08A6E7B8_object_v2>(object)->f0;
    call_address(game, Ptr<Object_08A6E7B8_table_v2>(table)->fC, {frame.at(0x10u), object});
    const Ptr<u8> needle = word(game, frame.at(0x10u));
    const u32 position = func_08C246E4(game, first, needle, 0xFFFFFFFFu, word(game, needle - 0xCu));
    if (position != 0xFFFFFFFFu) {
        const u32 cut = frame.at(0x4u);
        const u32 joined = frame.at(0x8u);
        func_08B8D96C(game, cut, first, 0u, position + 1u);
        func_08A6D2D4(game, joined, cut);
        const u32 text = word(game, frame.at(0x8u));
        if (destination != joined) gt_core_holder_reset(game, destination, text);
        gt_core_holder_destroy(game, joined);
        const u32 cut_data = word(game, frame.at(0x4u));
        const u32 cut_header = cut_data - 0xCu;
        if (cut_header != 0x08D74FD0u) {
            const u32 count = func_08B60804(game, cut_data - 0x4u, 0xFFFFFFFFu);
            if (static_cast<s32>(count) <= 0) func_08B8542C(game, cut_header);
        }
    }
    const u32 second_data = word(game, frame.at(0x10u));
    const u32 second_header = second_data - 0xCu;
    if (second_header != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, second_data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, second_header);
    }
    const u32 first_data = word(game, frame.at(0xCu));
    const u32 first_header = first_data - 0xCu;
    if (first_header != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, first_data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, first_header);
    }
}

// Registers the script class of `self`: its name, the handle of its type (held weakly at +0x38), its methods and its named constants.
GT_FUNCTION(0x08A6F010u, func_08A6F010, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x60u);
    const u32 name = frame.at(4u);
    const u32 set_name = self->f0->f108;
    func_08B85EB8(game, name, 0x08CB07CCu, frame.at(1u));
    call_address(game, set_name, {self, name});
    const u32 data = word(game, name);
    const u32 representation = data - 0xCu;
    if (representation != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, representation);
    }
    const Ptr<Object_08808D54> handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08A6D378u);
    func_08B8A004(game, self, 0x08CF6F24u, 0x08A6DE64u);
    func_08B878E8(game, self, 0x08CB07D4u, 0x08A6BF78u, 0x08A6BF78u);
    func_08B8D51C(game, self, 0x08CB07DCu, 0x08A6C620u, 0u);
    func_08B87108(game, self, 0x08CB07E4u, 0x08A6DF48u);
    func_08B87108(game, self, 0x08CB07E8u, 0x08A6F704u);
    func_08B87108(game, self, 0x08CB07F0u, 0x08A6E0DCu);
    func_08B87108(game, self, 0x08CB07F8u, 0x08A6CFC0u);
    func_08B87108(game, self, 0x08CB0800u, 0x08A6F9ECu);
    func_08B87108(game, self, 0x08CB0808u, 0x08A6FBD0u);
    func_08B87108(game, self, 0x08CB0814u, 0x08A6D10Cu);
    func_08B87108(game, self, 0x08CB081Cu, 0x08A6E3D0u);
    func_08B87108(game, self, 0x08CB0828u, 0x08A6E3D0u);
    func_08B87108(game, self, 0x08CB0834u, 0x08A6E5B0u);
    func_08B87108(game, self, 0x08CB083Cu, 0x08A6E5B0u);
    func_08B87108(game, self, 0x08CB0848u, 0x08A6C6B0u);
    func_08B87108(game, self, 0x08CB0850u, 0x08A6C7D0u);
    func_08B87108(game, self, 0x08CB0858u, 0x08A6C8F0u);
    func_08B87108(game, self, 0x08CB0860u, 0x08A6CA10u);
    func_08B87108(game, self, 0x08CB086Cu, 0x08A6CB30u);
    func_08B87108(game, self, 0x08CB0874u, 0x08A6CC50u);
    func_08B87108(game, self, 0x08CB087Cu, 0x08A6CD70u);
    func_08B87108(game, self, 0x08CB0884u, 0x08A6CE98u);
    func_08B87108(game, self, 0x08CB088Cu, 0x08A6E7B8u);
    func_08B87108(game, self, 0x08CB089Cu, 0x08A6E974u);
    func_08B87108(game, self, 0x08CB08A4u, 0x08A6EB58u);
    func_08B87108(game, self, 0x08CB08ACu, 0x08A6ED00u);
    func_08B87108(game, self, 0x08CB08B4u, 0x08A6EE88u);
    // Each named constant is an 8-byte value copied from the data to the frame and passed by address.
    const auto constant = [&](u32 offset, u32 symbol) {
        const Ptr<Object_08A6F010_value> value = 0x08C8EE00u + offset;
        const u32 copy = frame.at(offset);
        const u32 low = value->f0;
        const u32 high = value->f4;
        put(game, copy, low);
        put(game, copy + 4u, high);
        return func_08C249B0(game, self, symbol, copy);
    };
    constant(0x40u, 0x08CF6FD0u);
    constant(0x38u, 0x08CF6F78u);
    constant(0x30u, 0x08CF6FC0u);
    constant(0x28u, 0x08CF6F9Cu);
    constant(0x20u, 0x08CF6FB8u);
    constant(0x18u, 0x08CF6FBCu);
    constant(0x10u, 0x08CF6FA8u);
    return constant(0x08u, 0x08CF6FB0u);
}

} // namespace gt::game
