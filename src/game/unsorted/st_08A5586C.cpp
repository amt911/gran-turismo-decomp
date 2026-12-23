// Structured rewrites of functions from 08A5586C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A5586C {

using namespace gt::game::structured;

// Runs 0x08A55774 on the object held in the global at 0x08CF6DE8.
void func_08A5586C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A55774u, {word(rt, 0x08CF6DE8u)});
}

// Runs 0x08A558BC with the constants (1, 0xFFFF).
void func_08A5590C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A558BCu, {1u, 0xFFFFu});
}

// Runs 0x08A55BB8 on the object held in the global at 0x08CF6E04.
void func_08A55C98(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A55BB8u, {word(rt, 0x08CF6E04u)});
}

// Runs 0x08A561E0 with the constants (1, 0xFFFF).
void func_08A56230(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A561E0u, {1u, 0xFFFFu});
}

// (result, object): if the object's virtual +0x28 answers 0, 0x08A76E0C fills the result. Otherwise 0x08A56884 builds a
// held value from the object and that value's virtual +0x5C writes the result. Returns result.
void func_08A56A24(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (call_virtual(rt, ctx, object, 0x28u, {object}) == 0u) {
        call(rt, ctx, 0x08A76E0Cu, {result, object});
    } else {
        call(rt, ctx, 0x08A56884u, {frame.at(0u), object});
        const u32 value = word(rt, frame.at(0u));
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF778u});
        call_virtual(rt, ctx, value, 0x5Cu, {result, value});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
    give(ctx, result);
}

// (result, owner, source holder): the source's virtual +0x5C builds a temporary, which the virtual +0x148 of the object at
// owner+0x14 receives as (result, object, owner, temporary). The temporary is destroyed; returns result.
void func_08A56F80(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 source_holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 target = word(rt, owner + 0x14u);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF798u});
    const u32 table = word(rt, target);
    const u32 source = word(rt, source_holder);
    const u32 method = word(rt, table + 0x148u);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF778u});
    call_virtual(rt, ctx, source, 0x5Cu, {frame.at(0u), source});
    call(rt, ctx, method, {result, target, owner, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    give(ctx, result);
}

// (result, object): if the object's virtual +0x28 answers 0, 0x08A78490 fills the result. Otherwise 0x08A56884 builds a
// held value from the object and that value's virtual +0xC writes the result. Returns result.
void func_08A5767C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (call_virtual(rt, ctx, object, 0x28u, {object}) == 0u) {
        call(rt, ctx, 0x08A78490u, {result, object});
    } else {
        call(rt, ctx, 0x08A56884u, {frame.at(0u), object});
        const u32 value = word(rt, frame.at(0u));
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF778u});
        call_virtual(rt, ctx, value, 0xCu, {result, value});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
    give(ctx, result);
}

// (holder): puts into the holder a new integer object with the number that virtual +0x7C of the object from
// 0x08A57854 returns.
void func_08A57E50(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 source = frame.at(0u);
    const u32 integer = frame.at(4u);
    call(rt, ctx, 0x08A57854u, {source});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF7ECu});
    const u32 number = call_virtual(rt, ctx, object, 0x7Cu, {object});
    call(rt, ctx, guest::new_integer_object, {integer, number});
    if (holder != integer) call(rt, ctx, guest::holder_reset, {holder, word(rt, integer)});
    call(rt, ctx, guest::holder_destroy, {integer});
    call(rt, ctx, guest::holder_destroy, {source});
}

// Runs 0x08A58118 on the object held in the global at 0x08CF6E24.
void func_08A582C4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A58118u, {word(rt, 0x08CF6E24u)});
}

// (stream, offset, destination, length): copies from the stream's data (+0x1C, else +0xC of the object at +0x18) at
// offset to destination, cutting the length to the size from virtual +0x120 of the object at +0x14.
void func_08A58794(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 offset = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    u32 length = argument(ctx, 3);
    u32 data;
    {
        GuestFrame frame(ctx, 0x20u);
        const auto size = [&] {
            const u32 object = word(rt, stream + 0x14u);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF798u});
            return call_virtual(rt, ctx, object, 0x120u, {object});
        };
        if (offset >= size()) {
            give(ctx, 0u);
            return;
        }
        const u32 end = offset + length;
        if (size() < end) length = size() - offset;
        data = word(rt, stream + 0x1Cu);
        if (data == 0u) {
            const u32 buffer = word(rt, stream + 0x18u);
            if (buffer == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF7A0u});
            data = word(rt, buffer + 0xCu);
        }
    }
    give(ctx, data);
    tail_call(ctx, guest::memcpy, {data + offset, destination, length});
}

// (unused, object): releases one strong reference of the object, if there is one.
void func_08A58910(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object != 0u) tail_call(ctx, guest::object_release, {object});
}

// (owner, value): calls virtual +4 of the object at owner+0x38, if there is one, then stores value there.
void func_08A58928(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, owner + 0x38u);
    if (object != 0u) {
        const u32 table = word(rt, object);
        give(ctx, table);
        call(rt, ctx, word(rt, table + 4u), {object, value});
    } else {
        give(ctx, 0u);
    }
    put(rt, owner + 0x38u, value);
}

} // namespace st_08A5586C
} // namespace gt::game

GT_DECOMP(0x08A5586Cu, gt::game::st_08A5586C::func_08A5586C, gt::ReturnKind::Word);
GT_DECOMP(0x08A5590Cu, gt::game::st_08A5586C::func_08A5590C, gt::ReturnKind::Word);
GT_DECOMP(0x08A55C98u, gt::game::st_08A5586C::func_08A55C98, gt::ReturnKind::Word);
GT_DECOMP(0x08A56230u, gt::game::st_08A5586C::func_08A56230, gt::ReturnKind::Word);
GT_DECOMP(0x08A56A24u, gt::game::st_08A5586C::func_08A56A24, gt::ReturnKind::Word);
GT_DECOMP(0x08A56F80u, gt::game::st_08A5586C::func_08A56F80, gt::ReturnKind::Word);
GT_DECOMP(0x08A5767Cu, gt::game::st_08A5586C::func_08A5767C, gt::ReturnKind::Word);
GT_DECOMP(0x08A57E50u, gt::game::st_08A5586C::func_08A57E50, gt::ReturnKind::Word);
GT_DECOMP(0x08A582C4u, gt::game::st_08A5586C::func_08A582C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A58794u, gt::game::st_08A5586C::func_08A58794, gt::ReturnKind::Word);
GT_DECOMP(0x08A58910u, gt::game::st_08A5586C::func_08A58910, gt::ReturnKind::Word);
GT_DECOMP(0x08A58928u, gt::game::st_08A5586C::func_08A58928, gt::ReturnKind::Word);
