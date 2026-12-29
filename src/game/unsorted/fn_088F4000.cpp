// Functions from 088F4000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_08B77BFC with other constants:
GT_FUNCTION(0x088F4088u, func_088F4088, Word, (Game &game, Ptr<Object_088F2BA8> a0)) {
    return func_088F3BC4(game, a0, 0u, 4294967295u);
}

// Spawns one particle of the type that spec names, on the given layer, if the type's record has enough weight and spec enough strength.
// The particle comes from the free list of self (or func_088F2D38); its fields come from the random source at self+0x198.
GT_FUNCTION(0x088F4160u, func_088F4160, Void, (Game &game, Ptr<Object_088F2BA8> self, Ptr<Object_088F4160_1> spec, u32 layer)) {
    GT_FRAME(0x40u);
    const u32 type = table_08C8A3A8[spec->f4];
    const u32 record = self + type * 0x38u;
    if (float_at(game, record + 0x4Cu) < float_of(0x3C23D70Au)) return;
    const Ptr<Object_088F4160_counter> counter = address_of(self->fC[type]);
    const u32 next = counter->f0 + 1u;
    counter->f0 = next;
    if (word(game, record + 0x74u) < next) counter->f0 = 0u;
    const float strength = spec->f2C;
    if (strength <= float_of(0x3A83126Fu)) return;
    u32 slot;
    const u32 free_head = static_cast<u32>(s16(self->fA));
    if (signed_of(free_head) >= 0) {
        slot = free_head;
        const Ptr<Object_088F2D38_row> link = address_of(self->f4->f0[slot]);
        const u32 active = self->f8;
        self->fA = static_cast<u32>(signed_of(link->f0 << 19) >> 19);
        link->f0 = (link->f0 & ~0x1FFFu) | (active & 0x1FFFu);
        self->f8 = slot;
    } else {
        slot = func_088F2D38(game, self);
    }
    const Ptr<Object_088F2D38_row> particle = address_of(self->f4->f0[slot]);
    const u32 random = self + 0x198u;
    const auto roll = [&] { return func_08BB9130(game, random, 0.0f, 1.0f); };
    u32 size_class = truncated_word(psp_mul(roll(), 8.0f));
    if (!(signed_of(size_class) < 8)) size_class = 7u;
    put8(game, particle + 2u, size_class & 0xFFu);
    const float scale = psp_mul(strength, table_08C8A388[size_class]);
    if ((spec->f2 & 1u) != 0u) put8(game, particle + 2u, (size_class & 0xFFu) | 0x20u);
    put8(game, particle + 2u, ((slot & 3u) << 6) | u8_at(game, particle + 2u));
    put8(game, particle + 3u, type);
    const float base = self->f34;
    const float blend = psp_mul(base + psp_mul(spec->f18, 1.0f - base), self->f1A0);
    const auto channel = [&](u32 offset) {
        const float value = psp_mul(psp_mul(blend, float_at(game, record + offset)), 255.0f);
        const float limit = float_of(0x4F000000u);
        if (!(limit <= value)) return truncated_word(value);
        return truncated_word(value - limit) | 0x80000000u;
    };
    const u32 red = channel(0x40u);
    const u32 green = channel(0x44u);
    const u32 blue = channel(0x48u);
    particle->f4 = (blue < 0x100u ? blue << 16 : 0x00FF0000u) | (green < 0x100u ? green << 8 : 0xFF00u) | (red < 0x100u ? red : 0xFFu);
    particle->fC = scale;
    // With two NaN operands the original keeps the first one, whichever order the host would take them in.
    const auto product = [](float first, float second) { return std::isnan(first) ? first + first : psp_mul(first, second); };
    const auto sum = [](float first, float second) { return std::isnan(first) ? first + first : first + second; };
    const float width = float_at(game, record + 0x50u);
    particle->f8 = product(scale, width);
    const float spin = psp_mul(roll() - float_of(0x3E4CCCCDu), float_of(0x3E99999Au)) + 1.0f;
    particle->f18 = product(spin, float_at(game, record + 0x58u));
    particle->f14 = psp_mul(roll(), 360.0f);
    const float growth = psp_mul(1.0f - scale, float_at(game, record + 0x70u));
    particle->f10 = sum(scale, growth);
    const float roll_life = roll();
    const u32 limit_word = word(game, record + 0x74u);
    float span = static_cast<float>(signed_of(limit_word));
    if (signed_of(limit_word) < 0) {
        const float half = static_cast<float>(signed_of((limit_word >> 1) | (limit_word & 1u)));
        span = half + half;
    }
    float life = psp_mul(roll_life, span + float_of(0x3E4CCCCDu)) + 1.0f;
    if (self->f197 != 0u) life = psp_mul(life, float_of(0x40133333u));
    const u32 ticks = 255.0f <= life ? truncated_word(65280.0f) : truncated_word(psp_mul(life, 256.0f));
    particle->f1C = ticks;
    particle->f1F = truncated_word(psp_mul(roll(), 64.0f));
    const float wobble = psp_mul(psp_mul(roll() - 0.5f, float_of(0x3E4CCCCDu)) + 1.0f, 128.0f);
    const u32 head = (particle->f0 & ~0xE000u) | ((layer & 7u) << 13);
    particle->f1E = truncated_word(wobble);
    const float x = spec->f8;
    particle->f20 = x;
    bits(particle->f24) = spec->fC;
    const float z = spec->f10;
    particle->f28 = z;
    const float normal_x = spec->f1C;
    particle->f30 = normal_x;
    const float normal_y = spec->f20;
    particle->f34 = normal_y;
    const float normal_z = spec->f24;
    particle->f38 = normal_z;
    const float distance = spec->f28;
    particle->f0 = head;
    particle->f3C = distance;
    const float planar = sum(product(normal_x, x), product(z, normal_z));
    particle->f2C = -sum(planar, distance) / normal_y;
}

// func_088F469C(self, config): nothing when config is null; returns the byte when self->+0x194 is set. Else self->+0x2C /
// +0x30 default to 400.0 / 0.1 and the config object's virtual slot 0xC (name lookup into a frame holder; the holder is
// released through its slot 4) overrides them from the entries 0x08CA0C18 / 0x08CA0C20 (accessor func_08BA0D34) and +0x34
// from 0x08CA0C30 (func_08BB9C24). Then the six 56-byte records at self->+0x40: each looks up its name word of the table at
// 0x08C8A408 (func_08BB9E4C gives four floats, color w kept at least 0.01, else the default from func_08BBA094) and
// converts the 8-byte color row of the table at 0x08C8A320 (row 4 -> 6 when self->+0x195, row 5 -> 7 when self->+0x196) to
// floats (bytes x 0.01 / 0.1 / 0.01 / 1 / 0.01 / 0.01 / 0.01 and the last byte as a word). self->+0x194 = 1, +0x3C = 0x44,
// byte +0x38 = 0.
GT_FUNCTION(0x088F469Cu, func_088F469C, Void, (Game &game, Ptr<Object_088F2BA8> self, u32 config)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float, local_0, 0u);
    if (config == 0u) return;
    const u32 done = self->f194;
    if (done != 0u) {
        return;
    }
    const float hundredth = std::bit_cast<float>(0x3C23D70Au);
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);
    self->f2C = std::bit_cast<float>(0x43C80000u);
    self->f30 = tenth;
    GT_LOCAL(Object_08BA0D34, holder, 4u);
    const auto release_holder = [&]() {
        const u32 object = holder.f0;
        if (object != 0u) call_virtual(game, object, 4u, {object});
    };
    const auto lookup = [&](u32 name) {
        holder.f0 = 0u;
        return call_virtual(game, config, 0xCu, {config, address_of(holder), name}).v0 != 0u;
    };
    float value = 0.0f;
    for (const auto &entry : {std::pair<u32, u32>{text_08CA0C18, 0x2Cu}, std::pair<u32, u32>{text_08CA0C20, 0x30u}}) {
        bool found = false;
        if (lookup(entry.first)) {
            const Ptr<float> answer = func_08BA0D34(game, &holder);
            value = *answer;
            found = true;
        }
        release_holder();
        if (found) put_float(game, self + entry.second, value);
    }
    func_08BBA1DC(game);
    bool found = false;
    if (lookup(text_08CA0C30)) {
        const Ptr<float> answer_2 = func_08BB9C24(game, address_of(holder));
        local_0 = *answer_2;
        found = true;
    }
    release_holder();
    if (found) self->f34 = local_0;
    Ptr<u32> name_slot = table_08C8A408;
    Ptr<Object_088F469C_record> record = address_of(self->f40);
    const u32 values = frame.at(8u);
    for (u32 index = 0u; index != 6u; ++index, ++name_slot, ++record) {
        u32 row = index;
        if (self->f195 != 0u && index == 4u) row = 6u;
        if (self->f196 != 0u && index == 5u) row = 7u;
        const Ptr<Object_088F469C_colors> colors = data_08C8A320 + (row << 3);
        func_08BBA094(game);
        bool present = false;
        if (lookup(*name_slot)) {
            const Ptr<Object_088F469C_source> source = func_08BB9E4C(game, address_of(holder));
            const u32 fourth = source->fC;
            put(game, values, source->f0);
            put(game, values + 4u, source->f4);
            put(game, values + 8u, source->f8);
            put(game, values + 0xCu, fourth);
            present = true;
        }
        release_holder();
        if (present) {
            const float alpha = float_at(game, values + 0xCu);
            record->f0 = float_at(game, values);
            record->f4 = float_at(game, values + 4u);
            record->f8 = float_at(game, values + 8u);
            record->fC = hundredth <= alpha ? alpha : 1.0f;
        }
        record->f10 = hot::psp_mul(static_cast<float>(colors->f0), hundredth);
        record->f14 = hot::psp_mul(static_cast<float>(colors->f1), tenth);
        record->f18 = hot::psp_mul(static_cast<float>(colors->f2), hundredth);
        record->f1C = static_cast<float>(colors->f3);
        record->f20 = hot::psp_mul(static_cast<float>(colors->f4), hundredth);
        record->f2C = hot::psp_mul(static_cast<float>(colors->f5), hundredth);
        record->f30 = hot::psp_mul(static_cast<float>(colors->f6), hundredth);
        record->f34 = colors->f7;
    }
    self->f194 = 1u;
    self->f3C = 0x44u;
    self->f38 = 0u;
}

GT_FUNCTION(0x088F4A38u, func_088F4A38, Word, (Game &game, Ptr<Object_088F4A38> self)) {
    return self->f0;
}

GT_FUNCTION(0x088F4A84u, func_088F4A84, Void, (Game &game, Ptr<Object_088F4A38> a0, u32 a1)) {
    a0->f0->f820 = a1;
}

// func_088F4A90 / func_088F4A84: the byte +0x824 of the object +0x0 = 1; its +0x820 = v.
GT_FUNCTION(0x088F4A90u, func_088F4A90, Void, (Game &game, Ptr<Object_088F4A38> a0)) {
    a0->f0->f824 = 1u;
}

GT_FUNCTION(0x088F4AA0u, func_088F4AA0, Word, (Game &game, Ptr<Object_088F4A38> self)) {
    return self->f0 + 2064u;
}

GT_FUNCTION(0x088F4AACu, func_088F4AAC, Word, (Game &game, Ptr<Object_088F4A38> self)) {
    return self->f0 + static_cast<std::uint32_t>(1032);
}

// ---- 0x088F4B9C: byte-identical body to 0x08862C4C. ----
GT_FUNCTION(0x088F4B9Cu, func_088F4B9C, Void, (Game &game, Ptr<Object_088F4B9C> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088F4B9C_inner> inner = self->f4;
    if (inner == 0u) return;
    const Ptr<Object_088F4B9C_vtable> vtable = inner->f0;
    const u32 target = vtable->f0;
    call_pointer(game, target, {inner, self->f0});
    self->f0 = 0u;
    self->f4 = 0u;
}

// func_088F4BE0(this): resets the two command lists of *this (counts +0x404 / +0x80C) and, when the flag
// +0x824 is set, appends one 0x20001 command to each (up to 256) and clears the flag.
GT_FUNCTION(0x088F4BE0u, func_088F4BE0, Void, (Game &game, Ptr<Object_088F4A38> self)) {
    self->f0->f404 = 0u;
    self->f0->f80C = 0u;
    Ptr<Object_088CE7F8_result> object = self->f0;
    if (object->f824 == 0u) return;
    for (const u32 list_offset : {0x0u, 0x408u}) {
        const Ptr<Object_088F4BE0_list> list = self->f0 + list_offset;
        const u32 count = list->f404;
        if (count + 1u < 257u) {
            list->f4[count] = 0x20001u;
            list->f404 = count + 1u;
        }
    }
    object = self->f0;
    object->f824 = 0u;
}

// func_088F5AFC(this): vtable 0x08CC3E50, +0x170 = 0x12345678, +0x1C = -1, +0x4..+0x10, byte +0x14, +0x18 cleared, func_088F6518(0x08CE9E9C),
// then +0x170 = 0x54321098.
GT_FUNCTION(0x088F5AFCu, func_088F5AFC, Void, (Game &game, Ptr<Object_088F5AFC> self)) {
    self->f0 = methods_08CC3E50;
    self->f170 = 0x12345678u;
    self->f1C = 0xFFFFFFFFu;
    for (const u32 offset : {4u, 8u, 12u, 16u}) put(game, self + offset, 0u);
    self->f14 = 0u;
    self->f18 = 0u;
    {
        GT_FRAME(0x10u);
        (void)func_088F6518(game, &g_08CE9E9C);
    }
    self->f170 = 0x54321098u;
}

// func_088F5B6C(this, x): +0x18 = x, +0x1C = func_08AF6EA8(x, the table at 0x08CA0C3C) (-1 without x).
GT_FUNCTION(0x088F5B6Cu, func_088F5B6C, Void, (Game &game, Ptr<Object_088F5AFC> self, Ptr<Object_088C7844_1> x)) {
    u32 answer = 0u;
    self->f1C = 0xFFFFFFFFu;
    self->f18 = x;
    if (x == 0u) return;
    {
        GT_FRAME(0x10u);
        answer = func_08AF6EA8(game, x, text_08CA0C3C);
    }
    self->f1C = answer;
}

GT_FUNCTION(0x088F5C8Cu, func_088F5C8C, Word, (Game &game, Ptr<Object_088F5AFC> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088F5BB8_2> group = self->f8.f0;
    if (group != 0u) {
        func_088F5C54(game, self, address_of(self->f8), group);
        func_088F5BB8(game, self, address_of(self->f4), group);
    }
    return group;
}

// func_08B1FDB0 with other constants:
GT_FUNCTION(0x088F5CE0u, func_088F5CE0, Word, (Game &game, Ptr<Object_088F5CE0> a0)) {
    Ptr<Object_088F5CE0_node> node = a0->f4;
    u32 count = 0u;
    while (node != 0u) {
        node = node->f108;
        ++count;
    }
    return count;
}

GT_FUNCTION(0x088F5D00u, func_088F5D00, Word, (Game &game, Ptr<Object_088F5D00> a0)) {
    Ptr<Object_088F5D00_node> node = a0->f8;
    u32 count = 0u;
    while (node != 0u) {
        node = node->f108;
        ++count;
    }
    return count;
}

// func_088F5DF0(this, dt): func_088F65E4 resets the context at 0x08CE9E9C, then each node from +0x4 (next
// +0x108) is stepped (func_088F73EC(node, context, dt)) and, unless bit 8 of +0x100 is set, linked into
// both lists (func_088F5C54 on +0x4, func_088F5BB8 on +0x8).
GT_FUNCTION(0x088F5DF0u, func_088F5DF0, Void, (Game &game, Ptr<Object_088F5AFC> self, float dt)) {
    GT_FRAME(0x30u);
    Ptr<Object_088F5BB8_2> node = self->f4.f0;
    (void)func_088F65E4(game, pointer_cast<Object_088F65E4>(&g_08CE9E9C), 0.0f, 0.0f);
    while (node != 0u) {
        (void)func_088F73EC(game, node, &g_08CE9E9C, dt);
        const Ptr<Object_088F5BB8_2> next = node->f108;
        if ((node->f100 & 0x100u) == 0u) {
            (void)func_088F5C54(game, self, address_of(self->f4), node);
            (void)func_088F5BB8(game, self, address_of(self->f8), node);
        }
        node = next;
    }
}

// func_088F5EA0(this, _, flag): func_088F6FC8(this + 0x20), then func_088F7440(c, this + 0x20, flag) for
// each child c from +0x4 (next +0x108).
GT_FUNCTION(0x088F5EA0u, func_088F5EA0, Void, (Game &game, Ptr<Object_088F5AFC> self, u32 a1, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    GT_FRAME(0x10u);
    func_088F6FC8(game, address_of(self->f20), a1);
    for (Ptr<Object_088F5BB8_2> child = self->f4.f0; child != 0u; child = child->f108)
        func_088F7440(game, child, address_of(self->f20), flag);
}

// func_088F5F08(self): one draw pass: builds a 0x150-byte state on the stack (func_088F6FC8), sets the render
// state (render::disable / 08B5877C / 08B58A74 / 08B58AD0 / 08B58874 / 08B584D0 / 08B55AAC ... calls with the
// original's constants), runs func_088F7490(node, state) over the list self+4 (next at +0x108), and when self+0x18 is set
// and self+0x1C >= 0 calls func_08AF6CE0(entries + index x 0x98, 0, entries, self+0x18) with entries = (self+0x18)+0x18
// and func_088F74DC over the list; then restores the state.
GT_FUNCTION(0x088F5F08u, func_088F5F08, Word, (Game &game, Ptr<Object_088F5AFC> self, u32 a1)) {
    GT_FRAME(0x160u);
    GT_LOCAL(Object_088F6FC8, state, 0u);
    func_088F6FC8(game, &state, a1);
    render::leave_switches(game, 0x481u);
    render::disable(game, 0x6Du);
    render::disable(game, 0x64u);
    render::disable(game, 0x78u);
    render::set_alpha_test_scaled(game, 6u, 0.05f);
    render::disable(game, 0x6Cu);
    render::set_depth_written(game, 0u);
    render::set_colour_written(game, 1u, 1u, 1u, 1u);
    render::disable(game, 0x6Au);
    render::enable(game, 0x8002u);
    render::set_blend(game, 0x400u, 0x302u, 1u);
    render::set_texture_option(game, 0u, 1u);
    render::set_texture_option(game, 2u, 0x8000u);
    render::set_texture_option(game, 1u, 0u);
    render::set_texture_option(game, 5u, 1u);
    render::set_texture_option(game, 6u, 1u);
    render::set_texture_option(game, 4u, 1u);
    render::set_texture_option(game, 3u, 1u);
    render::flush_texture(game);
    render::select_matrices(game, 0u);
    render::push_matrix(game);
    render::load_identity(game);
    render::disable(game, 2u);
    for (Ptr<Object_088F5BB8_2> node = self->f4.f0; node != 0u; node = node->f108) func_088F7490(game, node, address_of(state));
    if (self->f18 != 0u && signed_of(self->f1C) >= 0) {
        render::enable(game, 2u);
        const u32 index = self->f1C;
        const Ptr<Object_088C7844_1> owner = self->f18;
        const Ptr<Object_08AF6CE0> entries = owner->f18;
        func_08AF6CE0(game, entries + index * 0x98u);
        for (Ptr<Object_088F5BB8_2> node = self->f4.f0; node != 0u; node = node->f108) func_088F74DC(game, node, address_of(state));
    }
    render::pop_matrix(game);
    render::disable(game, 0x8002u);
    render::set_depth_written(game, 1u);
    return render::enable(game, 0x6Du);
}

// The parent gets this, a1 and a2; the count in a2 is divided by 2147483648/... (multu by 0x07A44C6B, high word >> 3)
// into +0x10, a1 goes to +0xC, the byte at +0x14 is cleared, and the object goes on to its own init as a tail call.
GT_FUNCTION(0x088F6160u, func_088F6160, Word, (Game &game, Ptr<Object_088F6160> self, u32 argument_value, u32 count)) {
    GT_FRAME(0x10u);
    func_088F60DC(game, pointer_cast<Object_088F60DC>(self));
    self->fC = argument_value;
    const u32 quotient = static_cast<u32>((static_cast<u64>(count) * 0x07A44C6Bu) >> 32) >> 3;
    self->f10 = quotient;
    self->f14 = 0u;
    frame.close();
    return func_088F5BD8(game, pointer_cast<Object_088F5AFC>(self));
}

// func_088F61C0(this, n) -> 1 after func_088F60DC(...), +0xC = func_08B6461C(268 n + 4) + 4 (its first word n), +0x10 = n, byte +0x14 = 1,
// func_088F5BD8(this).
GT_FUNCTION(0x088F61C0u, func_088F61C0, Word, (Game &game, Ptr<Object_088F5AFC> self, u32 n)) {
    GT_FRAME(0x10u);
    (void)func_088F60DC(game, pointer_cast<Object_088F60DC>(self));
    const Ptr<Object_088F61C0_block> block = static_cast<u32>(func_08B6461C(game, n * 268u + 4u));
    block->f0 = n;
    self->fC = address_of(block->f4);
    if (block + 4u == 0u) return 0u;
    self->f10 = n;
    self->f14 = 1u;
    (void)func_088F5BD8(game, self);
    return 1u;
}

GT_FUNCTION(0x088F6250u, func_088F6250, Void, (Game &game, Ptr<Object_088F5AFC> self)) {
    self->f0 = methods_08CC3E50;
    {
        GT_FRAME(0x10u);
        func_088F60DC(game, pointer_cast<Object_088F60DC>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x088F6284u, func_088F6284, Void, (Game &game, Ptr<Object_088F5AFC> self)) {
    self->f0 = methods_08CC3E50;
    func_088F60DC(game, pointer_cast<Object_088F60DC>(self));
}

GT_FUNCTION(0x088F6294u, func_088F6294, Void, (Game &game, Ptr<Object_088F5AFC> self)) {
    self->f0 = methods_08CC3E50;
    func_088F60DC(game, pointer_cast<Object_088F60DC>(self));
}

// func_088F5AFC with other constants:
GT_FUNCTION(0x088F62A4u, func_088F62A4, Void, (Game &game, Ptr<Object_088F5AFC> self)) {
    self->f0 = methods_08CC3E50;
    self->f170 = 0x12345678u;
    self->f1C = 0xFFFFFFFFu;
    for (const u32 offset : {4u, 8u, 12u, 16u}) put(game, self + offset, 0u);
    self->f14 = 0u;
    self->f18 = 0u;
    {
        GT_FRAME(0x10u);
        (void)func_088F6518(game, &g_08CE9E9C);
    }
    self->f170 = 0x54321098u;
}

// func_08BAE330 with other constants:
GT_FUNCTION(0x088F6314u, func_088F6314, Void, (Game &game, u32 dst, u32 src)) {
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) {
        put(game, dst + offset, bits_of(float_at(game, dst + offset) - float_at(game, src + offset)));
    }
}

// func_088F6804 with other constants:
GT_FUNCTION(0x088F6348u, func_088F6348, Void, (Game &game, Ptr<Vector3> dst, Ptr<Vector3> src, float scale)) {
    float kept_f0 = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    const float dx = dst->x;
    const float dy = dst->y;
    const float dz = dst->z;
    kept_f0 = hot::psp_mul(src->x, scale);
    kept_f1 = dx + kept_f0;
    bits(dst->x) = bits_of(kept_f1);
    kept_f0 = hot::psp_mul(scale, src->y);
    kept_f2 = dy + kept_f0;
    bits(dst->y) = bits_of(kept_f2);
    kept_f0 = src->z;
    const float next_f0 = hot::psp_mul(scale, kept_f0);
    kept_f3 = dz + next_f0;
    bits(dst->z) = bits_of(kept_f3);
}

// a -= b * scale, three components.
GT_FUNCTION(0x088F6388u, func_088F6388, Void, (Game &game, Ptr<Vector3> out, Ptr<Vector3> other, float scale)) {
    const float first = other->x;
    const float x = out->x;
    const float y = out->y;
    const float z = out->z;
    out->x = x - hot::psp_mul(first, scale);
    out->y = y - hot::psp_mul(scale, other->y);
    out->z = z - hot::psp_mul(scale, other->z);
}

GT_FUNCTION(0x088F64D4u, func_088F64D4, Void, (Game &game, u32 a0, float f0)) {
    float kept_f0 = 0.0f;
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) { kept_f0 = float_at(game, a0 + offset); if (f0 < kept_f0) put(game, a0 + offset, bits_of(f0)); }
}

// 0x088F6518: fills the parameter block at a0 with the constants of the original (bit patterns: 9.8 at +0, then +4..+0x20), then calls
// 0x08B662C4 and 0x08B66524 with f12 = 0x3F860A92 each; their results go to +0x24 and +0x28.
GT_FUNCTION(0x088F6518u, func_088F6518, Void, (Game &game, Ptr<Object_088F6518> self)) {
    float answer_2 = 0.0f;
    float answer = 0.0f;
    GT_FRAME(0x10u);
    self->f0 = 0x411CCCCDu;
    self->f4 = 0x3F978D50u;
    self->f8 = 0x3798AC34u;
    self->fC = 0x37812F40u;
    self->f10 = 0x43929333u;
    self->f14 = 0x3E051EB8u;
    self->f18 = 0x40000000u;
    self->f1C = 0x3F800000u;
    self->f20 = 0x42700000u;
    const float next_f0 = std::bit_cast<float>(0x3F860A92u);
    {
        const float result = func_08B662C4(game, next_f0);
        answer = result;
    }
    self->f24 = answer;
    const float next_f0_2 = std::bit_cast<float>(0x3F860A92u);
    {
        const float result = func_08B66524(game, next_f0_2);
        answer_2 = result;
    }
    self->f28 = answer_2;
}

GT_FUNCTION(0x088F6678u, func_088F6678, Word, (Game &game, Ptr<Vector4> point, Ptr<Vector3> vector, Ptr<Vector3> other, Ptr<float> out)) {
    const float px = point->x;
    const float py = point->y;
    const float pz = point->z;
    const float dot = other->x * px + other->y * py + other->z * pz;
    if (dot == 0.0f) return 0u;
    const float sum = vector->x * px + vector->y * py + vector->z * pz
                    + point->w;
    const float value = -sum / dot;
    *out = value;
    return 1u;
}

// 0x088F66F8 (a0 = a 3-float vector p, a1 = a 3-float vector q, written in place): q = 2 (p . q) p - q, a reflection of q about p.
GT_FUNCTION(0x088F66F8u, func_088F66F8, Void, (Game &game, Ptr<Vector3> a, Ptr<Vector3> b)) {
    const float a0 = a->x;
    const float a1 = a->y;
    const float b0 = b->x;
    const float b1 = b->y;
    const float a2 = a->z;
    const float b2 = b->z;
    const float dot = hot::psp_mul(b0, a0) + hot::psp_mul(b1, a1) + hot::psp_mul(b2, a2);
    const float twice = dot + dot;
    const float o0 = hot::psp_mul(a0, twice) - b0;
    b->x = o0;
    const float o1 = hot::psp_mul(twice, a->y) - b1;
    b->y = o1;
    const float o2 = hot::psp_mul(twice, a->z) - b2;
    b->z = o2;
}

// Reflects a vector about a normal.
GT_FUNCTION(0x088F6758u, func_088F6758, Void, (Game &game, Ptr<Vector3> normal, Ptr<Vector3> out, Ptr<Vector3> v)) {
    const float v0 = v->x;
    const float n0 = normal->x;
    const float v1 = v->y;
    const float n1 = normal->y;
    const float v2 = v->z;
    const float n2 = normal->z;
    const float half = (hot::psp_mul(v0, n0) + hot::psp_mul(v1, n1)) + hot::psp_mul(v2, n2);
    const float twice = half + half;
    out->x = hot::psp_mul(n0, twice) - v0;
    const float y = normal->y;
    const float vy = v->y;
    out->y = hot::psp_mul(twice, y) - vy;
    const float z = normal->z;
    const float vz = v->z;
    out->z = hot::psp_mul(twice, z) - vz;
}

GT_FUNCTION(0x088F67C0u, func_088F67C0, Float, (Game &game, Ptr<Object_088F67C0> a0, float f0, float f1)) {
    float answer_5 = 0.0f;
    float answer_4 = 0.0f;
    float answer_3 = 0.0f;
    float answer_2 = 0.0f;
    float answer = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f3 = a0->f4;
    if (kept_f3 == (0.0f)) return 0.0f;
    answer = a0->f0;
    kept_f1 = a0->f8;
    kept_f2 = a0->fC;
    answer_2 = hot::psp_mul(answer, f0);
    kept_f1 = hot::psp_mul(kept_f1, f1);
    answer_3 = answer_2 + kept_f1;
    answer_4 = answer_3 + kept_f2;
    answer_5 = -answer_4;
    return answer_5 / kept_f3;
}

// Adds f12 times the vector at a1 to the vector at a0 (x, y, z floats). f12 ends as f12 * z of the source.
GT_FUNCTION(0x088F6804u, func_088F6804, Void, (Game &game, Ptr<Vector3> dst, Ptr<Vector3> src, float scale)) {
    float kept_f0 = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    const float dx = dst->x;
    const float dy = dst->y;
    const float dz = dst->z;
    kept_f0 = hot::psp_mul(src->x, scale);
    kept_f1 = dx + kept_f0;
    bits(dst->x) = bits_of(kept_f1);
    kept_f0 = hot::psp_mul(scale, src->y);
    kept_f2 = dy + kept_f0;
    bits(dst->y) = bits_of(kept_f2);
    kept_f0 = src->z;
    const float next_f0 = hot::psp_mul(scale, kept_f0);
    kept_f3 = dz + next_f0;
    bits(dst->z) = bits_of(kept_f3);
}

// func_08C46508 with other constants:
GT_FUNCTION(0x088F6844u, func_088F6844, Void, (Game &game, Ptr<Vector3> a, Ptr<Vector3> b)) {
    const float f1 = b->x;
    const float f0 = a->x;
    float f2 = a->y;
    float f3 = a->z;
    a->x = f0 + f1;
    const float g1 = b->y;
    f2 += g1;
    a->y = f2;
    const float g0 = b->z;
    f3 += g0;
    a->z = f3;
}

// Scales a colour down so that no channel exceeds 1.
GT_FUNCTION(0x088F6A0Cu, func_088F6A0C, Void, (Game &game, Ptr<Vector3> colour)) {
    const float x = colour->x;
    const float y = colour->y;
    float largest = x < y ? y : x;
    const float z = colour->z;
    if (largest < z) largest = z;
    if (1.0f < largest) {
        const float nz = z / largest;
        const float nx = x / largest;
        const float ny = y / largest;
        colour->z = nz;
        colour->x = nx;
        colour->y = ny;
    }
}

// Plane from a normal and a point: copies the normal, stores -dot, then validates it.
GT_FUNCTION(0x088F6C10u, func_088F6C10, Void, (Game &game, Ptr<Object_088F6AE4> out, Ptr<Vector3> normal, Ptr<Vector3> point)) {
    const float x = normal->x;
    out->f0 = x;
    const float y = normal->y;
    out->f4 = y;
    const float z = normal->z;
    out->f8 = z;
    const float px = point->x;
    const float py = point->y;
    const float pz = point->z;
    const float dot = hot::psp_mul(x, px) + hot::psp_mul(y, py) + hot::psp_mul(z, pz);
    out->fC = -dot;
    func_088F6AE4(game, out);
}

// Copy four floats from source to dest, then tail-jump to func_088F6AE4.
GT_FUNCTION(0x088F6C54u, func_088F6C54, Void, (Game &game, Ptr<Object_088F6AE4> dest, Ptr<Vector4> source)) {
    bits(dest->f0) = bits_of(source->x);
    bits(dest->f4) = bits_of(source->y);
    bits(dest->f8) = bits_of(source->z);
    const float w = source->w;
    bits(dest->fC) = bits_of(w);
    func_088F6AE4(game, dest);
}

// 0x088F7528: consumes one unit of the byte counter at a0 + 0xFD; when it was non-zero, advances the byte at
// a0 + 0xFC and zeroes it once it reaches a1. v0 is the byte that was stored (0 when the counter was/emptied).
GT_FUNCTION(0x088F7528u, func_088F7528, Void, (Game &game, Ptr<Object_088F6F04> self, u32 a1)) {
    const u32 count = self->fFD;
    if (count == 0u) {  return; }
    const u32 next = (self->fFC + 1u) & 0xFFu;
    const u32 stored = static_cast<s32>(next) < static_cast<s32>(a1) ? next : 0u;
    self->fFD = count - 1u;
    self->fFC = stored;
}

// 0x088F7558: sizes a rectangle into a2 from a1[4] and a3's scale fields, then writes a1 as its position plus a scaled step.
GT_FUNCTION(0x088F7558u, func_088F7558, Void, (Game &game, u32, Ptr<Vector4> position, Ptr<Vector3> size, Ptr<Object_088F7558_3> scale, float step_scale)) {
    GT_FRAME(0x20u);
    const float level = position->y;
    float offset = 0.0f;
    if (0.1f <= level) {
        const float denominator = scale->f1C;
        const float answer = func_08B67720(game, level / denominator, scale->f14);
        offset = scale->f18 * answer;
    }
    const float scale_z = scale->f28;
    const float scale_x = scale->f24;
    float x = size->x;
    float z = size->z;
    const float sx = offset * scale_x;
    const float sz = offset * scale_z;
    const float zone = 0.15f;
    float y = size->y;
    z = (z - sz) * zone;
    x = (x - sx) * zone;
    y = y * zone;
    size->y = y;
    const float y_step = y * step_scale;
    const float sum_z = sz + z;
    const float sum_x = sx + x;
    size->z = sum_z;
    const float x_step = sum_x * step_scale;
    const float z_step = sum_z * step_scale;
    size->x = sum_x;
    const float base_y = position->y;
    const float base_z = position->z;
    const float base_x = position->x;
    const float out_y = base_y + y_step;
    const float out_z = base_z + z_step;
    const float out_x = base_x + x_step;
    position->w = 1.0f;
    position->x = out_x;
    position->y = out_y;
    position->z = out_z;
}

// 0x088F7660: scales a0's scrolling step (+0x18) by its rate pair (+0x1C..+0x28) and a1's fields, nudges a0's +0x10 run
// pointer and the +0x14/+0x18 pair, then tails into 0x088F6804 with a0, a1 and f12.
GT_FUNCTION(0x088F7660u, func_088F7660, Void, (Game &game, Ptr<Object_088F7660> self, Ptr<Object_088F7660_1> params, float step_scale)) {
    GT_FRAME(0x30u);
    const Ptr<Vector3> pair_value = address_of(self->f10);
    const float level = params->f4;
    const float rate = level / self->f1C;
    const float span = (self->f28 * 0.5f) * self->f20;
    const float width = params->f0;
    const float amount = (span * level) / self->f24;
    float extra = 0.0f;
    const float one_minus = 1.0f - rate;
    const float offset = width * one_minus;
    if (0.1f <= self->f0.y) {
        const float denominator = params->f1C;
        const float answer = func_08B67720(game, self->f0.y / denominator, params->f14);
        extra = params->f18 * answer;
    }
    const float scaled_a = extra * params->f24;
    const float scaled_b = extra * params->f28;
    const float moved = self->f10.x - scaled_a;
    self->f10.x = moved;
    const float moved_z = pair_value->z - scaled_b;
    pair_value->z = moved_z;
    func_088F6A74(game, pair_value, amount, offset, step_scale);
    const float run = scaled_a + self->f10.x;
    self->f10.x = run;
    pair_value->y += 0.0f;
    pair_value->z = scaled_b + pair_value->z;
    frame.close();
    func_088F6804(game, address_of(self->f0), pair_value, step_scale);
}

// a0 = point (x, y, z floats at +0/+4/+8), f12, f13, f14 = parameters. x and z are negated and scaled by f12 (z also written
// back); y is compared to 0 and the result (+-(y +- f14) or -0.0) times f13 is written to +4. v0 = 1 when that result is -0.0,
// otherwise 0.
GT_FUNCTION(0x088F77F4u, func_088F77F4, Word, (Game &game, Ptr<Vector3> self, float f0, float f1, float f2)) {
    const float y = self->y;
    const float x_out = -self->x * f0;
    const float z_out = f0 * -self->z;
    self->x = x_out;
    const float y_plus = y + f2;
    const float y_minus = y - f2;
    self->z = z_out;
    const float neg_zero = std::bit_cast<float>(0x80000000u);
    float result = neg_zero;
    u32 flag = 1u;
    if (y < 0.0f) {
        if (!(0.0f < y_plus)) {
            result = -y_plus;
            flag = 0u;
        }
    } else {
        if (!(y_minus < 0.0f)) {
            result = -y_minus;
            flag = 0u;
        }
    }
    self->y = f1 * result;
    return flag;
}

// 0x088F7878: wraps the angle f12 - f13 into [-180, 180) by 360 (f0 and f12 both carry it on exit).
GT_FUNCTION(0x088F7878u, func_088F7878, Float, (Game &, float f0, float f1)) {
    float angle = f0 - f1;
    if (180.0f < angle) angle -= 360.0f;
    if (angle < -180.0f) angle += 360.0f;
    return angle;
}

// 0x088F78CC (f12 = x, f13 = offset, f14 = scale): calls 0x088F7878 with f12, then reduces
// offset + scale * result into [0, 360) by adding or subtracting 360 until it lies there; f0 = the result.
GT_FUNCTION(0x088F78CCu, func_088F78CC, Float, (Game &game, float x, float offset, float scale)) {
    GT_FRAME(0x20u);
    const float period = std::bit_cast<float>(0x43B40000u);
    const float zero = 0.0f;
    const float r = call_pointer(game, 0x088F7878u, {}, {x, offset, scale}).f0;
    float y = offset + hot::psp_mul(r, scale);
    if (y < zero) {
        y = y + period;
        while (y < zero) y = y + period;
    }
    if (period < y) {
        y = y - period;
        while (period < y) y = y - period;
    }
    return y;
}

// Dot product of the vector at a1 with the plane at a2 (normal +0 / +4 / +8, offset +0xC) against the point at a0: answers 1 when
// the plane value and the point value pass the sign tests of asm 088F7B48, else 0.
GT_FUNCTION(0x088F7B48u, func_088F7B48, Word, (Game &game, Ptr<Vector3> point, Ptr<Vector3> vector, Ptr<Vector4> plane)) {
    const float n0 = plane->x;
    const float n1 = plane->y;
    const float n2 = plane->z;
    const float offset = plane->w;
    const float q0 = vector->x;
    const float q1 = vector->y;
    const float q2 = vector->z;
    const float p0 = point->x;
    const float p1 = point->y;
    const float p2 = point->z;
    const float plane_value = offset + (n0 * q0 + n1 * q1 + n2 * q2);
    const float point_value = p0 * n0 + p1 * n1 + p2 * n2 + offset;
    if (plane_value < 0.0f && point_value < plane_value) return 1u;
    if (!(0.0f < plane_value)) {
        return 0u;
    }
    if (!(point_value <= 0.0f)) return 0u;
    return 1u;
}

GT_FUNCTION(0x088F7BE8u, func_088F7BE8, Word, (Game &game, Ptr<Object_088F7BE8> self, Ptr<Object_088F7BE8_1> argument_value, u32 a2)) {
    GT_FRAME(0x10u);
    if ((a2 & 0xFFu) != 0u) self->fFD = 0u;
    func_088F8734(game, self, address_of(self->fEC), argument_value);
    const u32 flags = self->f100 | 0x800u;
    self->f100 = flags;
    return flags;
}

} // namespace gt::game
