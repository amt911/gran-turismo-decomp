// Structured rewrites of functions from 089E5B5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E5B5C {

using namespace gt::game::structured;

namespace {

// Empties a vector of 4-byte elements: clears its three pointers, destroys the elements (0x08C02614) and frees the block.
static void clear_word_vector_783(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 tag) {
    const u32 begin = word(rt, vector), end = word(rt, vector + 4u), capacity = word(rt, vector + 8u);
    put(rt, vector, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    give(ctx, begin);
    call(rt, ctx, 0x08C02614u, {begin, end, tag, capacity});
    const s32 count = signed_of(capacity - begin) >> 2;
    give(ctx, static_cast<u32>(count));
    if (begin != 0u) {
        call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(count) * 4u, 4u});
    }
}

} // namespace

// Next value on the way from `current` to `target`: a proportional step (delta * rate), or with flag 0x10 at object+0x150 and
// the gap within `limit`, a constant step of |limit| * rate. Snaps to the target when close enough.
void func_089E5B5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, argument(ctx, 0) + 0x150u);
    const float target = float_argument(ctx, 0);
    const float current = float_argument(ctx, 1);
    const float limit = std::fabs(float_argument(ctx, 2));
    const float rate = float_argument(ctx, 3);
    const float delta = target - current;
    if ((flags & 0x10u) != 0u && !(limit < std::fabs(delta))) {
        const float step = limit * rate;
        float next = 0.0f < delta ? current + step : current - step;
        if (std::fabs(target - next) <= step) next = target;
        give_float(ctx, next);
        return;
    }
    const float step = delta * rate;
    give_float(ctx, std::fabs(step) < float_of(0x3C23D70Au) ? target : current + step);
}

// In mode 2 builds three temporary strings (from `name` and the two words at `source`), hands them to 0x089E63F0 on the object
// of the first, and destroys them. Arguments: a1 = name, a2 = mode, a3 = source.
void func_089E6460(Runtime &rt, AllegrexContext &ctx) {
    const u32 name = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    give(ctx, 2u);
    if (mode != 2u) return;
    const u32 text_a = frame.at(8u);
    const u32 text_b = frame.at(0xCu);
    const u32 text_c = frame.at(0x10u);
    call(rt, ctx, 0x089E5E50u, {text_a, name, mode, source});
    const u32 first = word(rt, source);
    put(rt, frame.at(4u), first);
    give(ctx, first);
    call(rt, ctx, 0x089AB244u, {text_b, frame.at(4u)});
    const u32 second = word(rt, source + 4u);
    put(rt, frame.at(0u), second);
    give(ctx, second);
    call(rt, ctx, 0x08969188u, {text_c, frame.at(0u)});
    const u32 object = word(rt, text_a);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA7A10u});
    call(rt, ctx, 0x089E63F0u, {object, word(rt, text_b), word(rt, text_c)});
    call(rt, ctx, guest::holder_destroy, {text_c});
    call(rt, ctx, guest::holder_destroy, {text_b});
    call(rt, ctx, guest::holder_destroy, {text_a});
}

// Calls 0x0899B180 on the object unless the record returned by 0x08C098CC has a non-zero word at +0x14.
void func_089E6758(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 record = call(rt, ctx, 0x08C098CCu, {object});
        if (word(rt, record + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x0899B180u, {object});
}

// Number of 4-byte elements in the vector of the current entry (index at object+0x180, 12-byte entries from object+0x160).
void func_089E6B00(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = word(rt, object + 0x180u);
    const u32 entry = object + index * 12u + 0x160u;
    const u32 begin = word(rt, entry + 8u);
    give(ctx, static_cast<u32>(signed_of(word(rt, entry + 0xCu) - begin) >> 2));
}

// Calls 0x089E8CF4 on the object held in the global at 0x08CF564C.
void func_089E94F8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089E8CF4u, {word(rt, 0x08CF564Cu)});
}

// Resets the object (a0; a1 is passed on to its builders): empties the vectors at +0x168 and +0x174, runs two builders with
// temporary strings, reloads the strings at +0x184/+0x188/+0x18C and releases a string made from object+0x1E0.
void func_089E9F90(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    constexpr u32 source_text = 0x08CF6ED8u;
    GuestFrame frame(ctx, 0x60u);
    call(rt, ctx, 0x08994B6Cu, {object, extra});
    const u32 field_19C = word(rt, object + 0x19Cu);
    put(rt, object + 0x1A8u, field_19C);
    give(ctx, field_19C);
    call(rt, ctx, 0x089E8408u, {object, extra, 0u, 0u});
    clear_word_vector_783(rt, ctx, object + 0x168u, frame.at(2u));
    clear_word_vector_783(rt, ctx, object + 0x174u, frame.at(1u));

    const u32 first = frame.at(0x18u);
    call(rt, ctx, 0x08969188u, {first, source_text});
    call(rt, ctx, 0x089E5E90u, {object, extra, first});
    call(rt, ctx, guest::holder_destroy, {first});
    const u32 second = frame.at(0x14u);
    call(rt, ctx, 0x08969188u, {second, source_text});
    call(rt, ctx, 0x089E6218u, {object, extra, second});
    call(rt, ctx, guest::holder_destroy, {second});

    for (u32 i = 0u; i < 3u; ++i) {
        const u32 slot = object + 0x184u + i * 4u;
        const u32 temporary = frame.at(0x10u - i * 4u);
        call(rt, ctx, 0x08A76AACu, {temporary, source_text});
        const u32 value = word(rt, temporary);
        if (slot != temporary) call(rt, ctx, guest::holder_reset, {slot, value});
        call(rt, ctx, guest::holder_destroy, {temporary});
    }

    constexpr u32 empty_cell = 0x08D74FD0u;
    put(rt, frame.at(4u), empty_cell + 0xCu);
    give(ctx, empty_cell + 0xCu);
    call(rt, ctx, 0x08BEEF60u, {frame.at(4u), object + 0x1E0u});
    const u32 text = word(rt, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != empty_cell && signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

// Constructor step: runs 0x08993DEC(object, 0), then sets the vtables at +0x38 and +0.
void func_089ECFE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08993DECu, {object, 0u});
    put(rt, object + 0x38u, 0x08CC8EA0u);
    put(rt, object, 0x08CC8C48u);
    give(ctx, 0x08CC8EA0u);
}

// Calls 0x089ED060(1, 0xFFFF).
void func_089ED0B0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089ED060u, {1u, 0xFFFFu});
}

// Calls 0x089ED3D4 on the object held in the global at 0x08CF579C.
void func_089ED4B4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089ED3D4u, {word(rt, 0x08CF579Cu)});
}

// Calls 0x089ED584(1, 0xFFFF).
void func_089ED5D4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089ED584u, {1u, 0xFFFFu});
}

// Calls 0x089ED8F8 on the object held in the global at 0x08CF57B8.
void func_089ED9D8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089ED8F8u, {word(rt, 0x08CF57B8u)});
}

// Calls 0x089EDC38(1, 0xFFFF).
void func_089EDEC4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089EDC38u, {1u, 0xFFFFu});
}

} // namespace st_089E5B5C
} // namespace gt::game

GT_DECOMP(0x089E5B5Cu, gt::game::st_089E5B5C::func_089E5B5C, gt::ReturnKind::Float);
GT_DECOMP(0x089E6460u, gt::game::st_089E5B5C::func_089E6460, gt::ReturnKind::Word);
GT_DECOMP(0x089E6758u, gt::game::st_089E5B5C::func_089E6758, gt::ReturnKind::Word);
GT_DECOMP(0x089E6B00u, gt::game::st_089E5B5C::func_089E6B00, gt::ReturnKind::Word);
GT_DECOMP(0x089E94F8u, gt::game::st_089E5B5C::func_089E94F8, gt::ReturnKind::Word);
GT_DECOMP(0x089E9F90u, gt::game::st_089E5B5C::func_089E9F90, gt::ReturnKind::Word);
GT_DECOMP(0x089ECFE0u, gt::game::st_089E5B5C::func_089ECFE0, gt::ReturnKind::Word);
GT_DECOMP(0x089ED0B0u, gt::game::st_089E5B5C::func_089ED0B0, gt::ReturnKind::Word);
GT_DECOMP(0x089ED4B4u, gt::game::st_089E5B5C::func_089ED4B4, gt::ReturnKind::Word);
GT_DECOMP(0x089ED5D4u, gt::game::st_089E5B5C::func_089ED5D4, gt::ReturnKind::Word);
GT_DECOMP(0x089ED9D8u, gt::game::st_089E5B5C::func_089ED9D8, gt::ReturnKind::Word);
GT_DECOMP(0x089EDEC4u, gt::game::st_089E5B5C::func_089EDEC4, gt::ReturnKind::Word);
