// Functions from 088F4000 on, in address order.
#include "gt/functions/088F.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_08B77BFC with other constants:
GT_FUNCTION(0x088F4088u, func_088F4088, Word, (Game &game, u32 a0)) {
    return func_088F3BC4(game, a0, 0u, 4294967295u);
}

// Spawns one particle of the type that spec names, on the given layer, if the type's record has enough weight and spec enough strength.
// The particle comes from the free list of self (or func_088F2D38); its fields come from the random source at self+0x198.
GT_FUNCTION(0x088F4160u, func_088F4160, Void, (Game &game, u32 self, u32 spec, u32 layer)) {
    Frame frame(game, 0x40u);
    const u32 type = word(game, 0x08C8A3A8u + word(game, spec + 4u) * 4u);
    const u32 record = self + type * 0x38u;
    if (float_at(game, record + 0x4Cu) < float_of(0x3C23D70Au)) return;
    const u32 counter = self + type * 4u + 0xCu;
    const u32 next = word(game, counter) + 1u;
    put(game, counter, next);
    if (word(game, record + 0x74u) < next) put(game, counter, 0u);
    const float strength = float_at(game, spec + 0x2Cu);
    if (strength <= float_of(0x3A83126Fu)) return;
    u32 slot;
    const u32 free_head = static_cast<u32>(s16_at(game, self + 0xAu));
    if (signed_of(free_head) >= 0) {
        slot = free_head;
        const u32 link = word(game, self + 4u) + (slot << 6);
        const u32 active = u16_at(game, self + 8u);
        put16(game, self + 0xAu, static_cast<u32>(signed_of(word(game, link) << 19) >> 19));
        put(game, link, (word(game, link) & ~0x1FFFu) | (active & 0x1FFFu));
        put16(game, self + 8u, slot);
    } else {
        slot = func_088F2D38(game, self);
    }
    const u32 particle = word(game, self + 4u) + (slot << 6);
    const u32 random = self + 0x198u;
    const auto roll = [&] { return func_08BB9130(game, random, 0.0f, 1.0f); };
    u32 size_class = truncated_word(psp_mul(roll(), 8.0f));
    if (!(signed_of(size_class) < 8)) size_class = 7u;
    put8(game, particle + 2u, size_class & 0xFFu);
    const float scale = psp_mul(strength, float_at(game, 0x08C8A388u + size_class * 4u));
    if ((u16_at(game, spec + 2u) & 1u) != 0u) put8(game, particle + 2u, (size_class & 0xFFu) | 0x20u);
    put8(game, particle + 2u, ((slot & 3u) << 6) | u8_at(game, particle + 2u));
    put8(game, particle + 3u, type);
    const float base = float_at(game, self + 0x34u);
    const float blend = psp_mul(base + psp_mul(float_at(game, spec + 0x18u), 1.0f - base), float_at(game, self + 0x1A0u));
    const auto channel = [&](u32 offset) {
        const float value = psp_mul(psp_mul(blend, float_at(game, record + offset)), 255.0f);
        const float limit = float_of(0x4F000000u);
        if (!(limit <= value)) return truncated_word(value);
        return truncated_word(value - limit) | 0x80000000u;
    };
    const u32 red = channel(0x40u);
    const u32 green = channel(0x44u);
    const u32 blue = channel(0x48u);
    put(game, particle + 4u,
        (blue < 0x100u ? blue << 16 : 0x00FF0000u) | (green < 0x100u ? green << 8 : 0xFF00u) | (red < 0x100u ? red : 0xFFu));
    put_float(game, particle + 0xCu, scale);
    // With two NaN operands the original keeps the first one, whichever order the host would take them in.
    const auto product = [](float first, float second) { return std::isnan(first) ? first + first : psp_mul(first, second); };
    const auto sum = [](float first, float second) { return std::isnan(first) ? first + first : first + second; };
    const float width = float_at(game, record + 0x50u);
    put_float(game, particle + 8u, product(scale, width));
    const float spin = psp_mul(roll() - float_of(0x3E4CCCCDu), float_of(0x3E99999Au)) + 1.0f;
    put_float(game, particle + 0x18u, product(spin, float_at(game, record + 0x58u)));
    put_float(game, particle + 0x14u, psp_mul(roll(), 360.0f));
    const float growth = psp_mul(1.0f - scale, float_at(game, record + 0x70u));
    put_float(game, particle + 0x10u, sum(scale, growth));
    const float roll_life = roll();
    const u32 limit_word = word(game, record + 0x74u);
    float span = static_cast<float>(signed_of(limit_word));
    if (signed_of(limit_word) < 0) {
        const float half = static_cast<float>(signed_of((limit_word >> 1) | (limit_word & 1u)));
        span = half + half;
    }
    float life = psp_mul(roll_life, span + float_of(0x3E4CCCCDu)) + 1.0f;
    if (u8_at(game, self + 0x197u) != 0u) life = psp_mul(life, float_of(0x40133333u));
    const u32 ticks = 255.0f <= life ? truncated_word(65280.0f) : truncated_word(psp_mul(life, 256.0f));
    put16(game, particle + 0x1Cu, ticks);
    put8(game, particle + 0x1Fu, truncated_word(psp_mul(roll(), 64.0f)));
    const float wobble = psp_mul(psp_mul(roll() - 0.5f, float_of(0x3E4CCCCDu)) + 1.0f, 128.0f);
    const u32 head = (word(game, particle) & ~0xE000u) | ((layer & 7u) << 13);
    put8(game, particle + 0x1Eu, truncated_word(wobble));
    const float x = float_at(game, spec + 8u);
    put_float(game, particle + 0x20u, x);
    put(game, particle + 0x24u, word(game, spec + 0xCu));
    const float z = float_at(game, spec + 0x10u);
    put_float(game, particle + 0x28u, z);
    const float normal_x = float_at(game, spec + 0x1Cu);
    put_float(game, particle + 0x30u, normal_x);
    const float normal_y = float_at(game, spec + 0x20u);
    put_float(game, particle + 0x34u, normal_y);
    const float normal_z = float_at(game, spec + 0x24u);
    put_float(game, particle + 0x38u, normal_z);
    const float distance = float_at(game, spec + 0x28u);
    put(game, particle, head);
    put_float(game, particle + 0x3Cu, distance);
    const float planar = sum(product(normal_x, x), product(z, normal_z));
    put_float(game, particle + 0x2Cu, -sum(planar, distance) / normal_y);
}

// func_088F469C(self, config): nothing when config is null; returns the byte when self->+0x194 is set. Else self->+0x2C /
// +0x30 default to 400.0 / 0.1 and the config object's virtual slot 0xC (name lookup into a frame holder; the holder is
// released through its slot 4) overrides them from the entries 0x08CA0C18 / 0x08CA0C20 (accessor func_08BA0D34) and +0x34
// from 0x08CA0C30 (func_08BB9C24). Then the six 56-byte records at self->+0x40: each looks up its name word of the table at
// 0x08C8A408 (func_08BB9E4C gives four floats, color w kept at least 0.01, else the default from func_08BBA094) and
// converts the 8-byte color row of the table at 0x08C8A320 (row 4 -> 6 when self->+0x195, row 5 -> 7 when self->+0x196) to
// floats (bytes x 0.01 / 0.1 / 0.01 / 1 / 0.01 / 0.01 / 0.01 and the last byte as a word). self->+0x194 = 1, +0x3C = 0x44,
// byte +0x38 = 0.
GT_FUNCTION(0x088F469Cu, func_088F469C, Void, (Game &game, u32 self, u32 config)) {
    Frame frame(game, 0x60u);
    if (config == 0u) return;
    const u32 done = u8_at(game, self + 0x194u);
    if (done != 0u) {
        return;
    }
    const float hundredth = std::bit_cast<float>(0x3C23D70Au);
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);
    put_float(game, self + 0x2Cu, std::bit_cast<float>(0x43C80000u));
    put_float(game, self + 0x30u, tenth);
    const u32 holder = frame.at(4u);
    const auto release_holder = [&]() {
        const u32 object = word(game, holder);
        if (object != 0u) call_virtual(game, object, 4u, {object});
    };
    const auto lookup = [&](u32 name) {
        put(game, holder, 0u);
        return call_virtual(game, config, 0xCu, {config, holder, name}).v0 != 0u;
    };
    float value = 0.0f;
    for (const auto &entry : {std::pair<u32, u32>{0x08CA0C18u, 0x2Cu}, std::pair<u32, u32>{0x08CA0C20u, 0x30u}}) {
        bool found = false;
        if (lookup(entry.first)) {
            const u32 answer = func_08BA0D34(game, holder);
            value = float_at(game, answer);
            found = true;
        }
        release_holder();
        if (found) put_float(game, self + entry.second, value);
    }
    func_08BBA1DC(game);
    bool found = false;
    if (lookup(0x08CA0C30u)) {
        const u32 answer_2 = func_08BB9C24(game, holder);
        put_float(game, frame.at(0u), float_at(game, answer_2));
        found = true;
    }
    release_holder();
    if (found) put_float(game, self + 0x34u, float_at(game, frame.at(0u)));
    u32 name_slot = 0x08C8A408u;
    u32 record = self + 0x40u;
    const u32 values = frame.at(8u);
    for (u32 index = 0u; index != 6u; ++index, name_slot += 4u, record += 0x38u) {
        u32 row = index;
        if (u8_at(game, self + 0x195u) != 0u && index == 4u) row = 6u;
        if (u8_at(game, self + 0x196u) != 0u && index == 5u) row = 7u;
        const u32 colors = 0x08C8A320u + (row << 3);
        func_08BBA094(game);
        bool present = false;
        if (lookup(word(game, name_slot))) {
            const u32 source = func_08BB9E4C(game, holder);
            const u32 fourth = word(game, source + 0xCu);
            put(game, values, word(game, source));
            put(game, values + 4u, word(game, source + 4u));
            put(game, values + 8u, word(game, source + 8u));
            put(game, values + 0xCu, fourth);
            present = true;
        }
        release_holder();
        if (present) {
            const float alpha = float_at(game, values + 0xCu);
            put_float(game, record, float_at(game, values));
            put_float(game, record + 4u, float_at(game, values + 4u));
            put_float(game, record + 8u, float_at(game, values + 8u));
            put_float(game, record + 0xCu, hundredth <= alpha ? alpha : 1.0f);
        }
        put_float(game, record + 0x10u, hot::psp_mul(static_cast<float>(u8_at(game, colors)), hundredth));
        put_float(game, record + 0x14u, hot::psp_mul(static_cast<float>(u8_at(game, colors + 1u)), tenth));
        put_float(game, record + 0x18u, hot::psp_mul(static_cast<float>(u8_at(game, colors + 2u)), hundredth));
        put_float(game, record + 0x1Cu, static_cast<float>(u8_at(game, colors + 3u)));
        put_float(game, record + 0x20u, hot::psp_mul(static_cast<float>(u8_at(game, colors + 4u)), hundredth));
        put_float(game, record + 0x2Cu, hot::psp_mul(static_cast<float>(u8_at(game, colors + 5u)), hundredth));
        put_float(game, record + 0x30u, hot::psp_mul(static_cast<float>(u8_at(game, colors + 6u)), hundredth));
        put(game, record + 0x34u, u8_at(game, colors + 7u));
    }
    put8(game, self + 0x194u, 1u);
    put(game, self + 0x3Cu, 0x44u);
    put8(game, self + 0x38u, 0u);
}

GT_FUNCTION(0x088F4A38u, func_088F4A38, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x088F4A84u, func_088F4A84, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, word(game, a0) + 2080u, a1);
}

// func_088F4A90 / func_088F4A84: the byte +0x824 of the object +0x0 = 1; its +0x820 = v.
GT_FUNCTION(0x088F4A90u, func_088F4A90, Void, (Game &game, u32 a0)) {
    put8(game, word(game, a0) + 2084u, 1u);
}

GT_FUNCTION(0x088F4AA0u, func_088F4AA0, Word, (Game &game, u32 self)) {
    return word(game, self) + 2064u;
}

GT_FUNCTION(0x088F4AACu, func_088F4AAC, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(1032);
}

// ---- 0x088F4B9C: byte-identical body to 0x08862C4C. ----
GT_FUNCTION(0x088F4B9Cu, func_088F4B9C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, self + 4u);
    if (inner == 0u) return;
    const u32 vtable = word(game, inner);
    const u32 target = word(game, vtable);
    call_pointer(game, target, {inner, word(game, self)});
    put(game, self, 0u);
    put(game, self + 4u, 0u);
}

// func_088F4BE0(this): resets the two command lists of *this (counts +0x404 / +0x80C) and, when the flag
// +0x824 is set, appends one 0x20001 command to each (up to 256) and clears the flag.
GT_FUNCTION(0x088F4BE0u, func_088F4BE0, Void, (Game &game, u32 self)) {
    put(game, word(game, self) + 0x404u, 0u);
    put(game, word(game, self) + 0x80Cu, 0u);
    u32 object = word(game, self);
    if (u8_at(game, object + 0x824u) == 0u) return;
    for (const u32 list_offset : {0x0u, 0x408u}) {
        const u32 list = word(game, self) + list_offset;
        const u32 count = word(game, list + 0x404u);
        if (count + 1u < 257u) {
            put(game, list + (count << 2) + 0x4u, 0x20001u);
            put(game, list + 0x404u, count + 1u);
        }
    }
    object = word(game, self);
    put8(game, object + 0x824u, 0u);
}

// func_088F5AFC(this): vtable 0x08CC3E50, +0x170 = 0x12345678, +0x1C = -1, +0x4..+0x10, byte +0x14, +0x18 cleared, func_088F6518(0x08CE9E9C),
// then +0x170 = 0x54321098.
GT_FUNCTION(0x088F5AFCu, func_088F5AFC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC3E50u);
    put(game, self + 368u, 0x12345678u);
    put(game, self + 28u, 0xFFFFFFFFu);
    for (const u32 offset : {4u, 8u, 12u, 16u}) put(game, self + offset, 0u);
    put8(game, self + 20u, 0u);
    put(game, self + 24u, 0u);
    {
        Frame frame(game, 0x10u);
        (void)func_088F6518(game, 0x08CE9E9Cu);
    }
    put(game, self + 368u, 0x54321098u);
}

// func_088F5B6C(this, x): +0x18 = x, +0x1C = func_08AF6EA8(x, the table at 0x08CA0C3C) (-1 without x).
GT_FUNCTION(0x088F5B6Cu, func_088F5B6C, Void, (Game &game, u32 self, u32 x)) {
    u32 answer = 0u;
    put(game, self + 0x1Cu, 0xFFFFFFFFu);
    put(game, self + 0x18u, x);
    if (x == 0u) return;
    {
        Frame frame(game, 0x10u);
        answer = func_08AF6EA8(game, x, 0x08CA0C3Cu);
    }
    put(game, self + 0x1Cu, answer);
}

GT_FUNCTION(0x088F5C8Cu, func_088F5C8C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 group = word(game, self + 8u);
    if (group != 0u) {
        func_088F5C54(game, self, self + 8u, group);
        func_088F5BB8(game, self, self + 4u, group);
    }
    return group;
}

// func_08B1FDB0 with other constants:
GT_FUNCTION(0x088F5CE0u, func_088F5CE0, Word, (Game &game, u32 a0)) {
    u32 node = word(game, a0 + 4u);
    u32 count = 0u;
    while (node != 0u) {
        node = word(game, node + 264u);
        ++count;
    }
    return count;
}

GT_FUNCTION(0x088F5D00u, func_088F5D00, Word, (Game &game, u32 a0)) {
    u32 node = word(game, a0 + 8u);
    u32 count = 0u;
    while (node != 0u) {
        node = word(game, node + 264u);
        ++count;
    }
    return count;
}

// func_088F5DF0(this, dt): func_088F65E4 resets the context at 0x08CE9E9C, then each node from +0x4 (next
// +0x108) is stepped (func_088F73EC(node, context, dt)) and, unless bit 8 of +0x100 is set, linked into
// both lists (func_088F5C54 on +0x4, func_088F5BB8 on +0x8).
GT_FUNCTION(0x088F5DF0u, func_088F5DF0, Void, (Game &game, u32 self, float dt)) {
    Frame frame(game, 0x30u);
    u32 node = word(game, self + 0x4u);
    (void)func_088F65E4(game, 0x08CE9E9Cu, 0.0f, 0.0f);
    while (node != 0u) {
        (void)func_088F73EC(game, node, 0x08CE9E9Cu, dt);
        const u32 next = word(game, node + 0x108u);
        if ((word(game, node + 0x100u) & 0x100u) == 0u) {
            (void)func_088F5C54(game, self, self + 0x4u, node);
            (void)func_088F5BB8(game, self, self + 0x8u, node);
        }
        node = next;
    }
}

// func_088F5EA0(this, _, flag): func_088F6FC8(this + 0x20), then func_088F7440(c, this + 0x20, flag) for
// each child c from +0x4 (next +0x108).
GT_FUNCTION(0x088F5EA0u, func_088F5EA0, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    func_088F6FC8(game, self + 0x20u, a1);
    for (u32 child = word(game, self + 0x4u); child != 0u; child = word(game, child + 0x108u))
        func_088F7440(game, child, self + 0x20u, flag);
}

// func_088F5F08(self): one draw pass: builds a 0x150-byte state on the stack (func_088F6FC8), sets the render
// state (func_08B54FB8 / 08B5877C / 08B58A74 / 08B58AD0 / 08B58874 / 08B584D0 / 08B55AAC ... calls with the
// original's constants), runs func_088F7490(node, state) over the list self+4 (next at +0x108), and when self+0x18 is set
// and self+0x1C >= 0 calls func_08AF6CE0(entries + index x 0x98, 0, entries, self+0x18) with entries = (self+0x18)+0x18
// and func_088F74DC over the list; then restores the state.
GT_FUNCTION(0x088F5F08u, func_088F5F08, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x160u);
    const u32 state = frame.at(0u);
    func_088F6FC8(game, state, a1);
    func_08B5711C(game, 0x481u);
    func_08B54FB8(game, 0x6Du);
    func_08B54FB8(game, 0x64u);
    func_08B54FB8(game, 0x78u);
    func_08B5877C(game, 6u, 0.05f);
    func_08B54FB8(game, 0x6Cu);
    func_08B58A74(game, 0u);
    func_08B58AD0(game, 1u, 1u, 1u, 1u);
    func_08B54FB8(game, 0x6Au);
    func_08B58874(game, 0x8002u);
    func_08B584D0(game, 0x400u, 0x302u, 1u);
    func_08B55AAC(game, 0u, 1u);
    func_08B55AAC(game, 2u, 0x8000u);
    func_08B55AAC(game, 1u, 0u);
    func_08B55AAC(game, 5u, 1u);
    func_08B55AAC(game, 6u, 1u);
    func_08B55AAC(game, 4u, 1u);
    func_08B55AAC(game, 3u, 1u);
    func_08B55B90(game);
    func_08B56A00(game, 0u);
    func_08B569A0(game);
    func_08B56510(game);
    func_08B54FB8(game, 2u);
    for (u32 node = word(game, self + 4u); node != 0u; node = word(game, node + 0x108u)) func_088F7490(game, node, state);
    if (word(game, self + 0x18u) != 0u && signed_of(word(game, self + 0x1Cu)) >= 0) {
        func_08B58874(game, 2u);
        const u32 index = word(game, self + 0x1Cu);
        const u32 owner = word(game, self + 0x18u);
        const u32 entries = word(game, owner + 0x18u);
        func_08AF6CE0(game, entries + index * 0x98u);
        for (u32 node = word(game, self + 4u); node != 0u; node = word(game, node + 0x108u)) func_088F74DC(game, node, state);
    }
    func_08B56940(game);
    func_08B54FB8(game, 0x8002u);
    func_08B58A74(game, 1u);
    return func_08B58874(game, 0x6Du);
}

// The parent gets this, a1 and a2; the count in a2 is divided by 2147483648/... (multu by 0x07A44C6B, high word >> 3)
// into +0x10, a1 goes to +0xC, the byte at +0x14 is cleared, and the object goes on to its own init as a tail call.
GT_FUNCTION(0x088F6160u, func_088F6160, Word, (Game &game, u32 self, u32 argument_value, u32 count)) {
    Frame frame(game, 0x10u);
    func_088F60DC(game, self);
    put(game, self + 0xCu, argument_value);
    const u32 quotient = static_cast<u32>((static_cast<u64>(count) * 0x07A44C6Bu) >> 32) >> 3;
    put(game, self + 0x10u, quotient);
    put8(game, self + 0x14u, 0u);
    frame.close();
    return func_088F5BD8(game, self);
}

// func_088F61C0(this, n) -> 1 after func_088F60DC(...), +0xC = func_08B6461C(268 n + 4) + 4 (its first word n), +0x10 = n, byte +0x14 = 1,
// func_088F5BD8(this).
GT_FUNCTION(0x088F61C0u, func_088F61C0, Word, (Game &game, u32 self, u32 n)) {
    Frame frame(game, 0x10u);
    (void)func_088F60DC(game, self);
    const u32 block = static_cast<u32>(func_08B6461C(game, n * 268u + 4u));
    put(game, block, n);
    put(game, self + 12u, block + 4u);
    if (block + 4u == 0u) return 0u;
    put(game, self + 16u, n);
    put8(game, self + 20u, 1u);
    (void)func_088F5BD8(game, self);
    return 1u;
}

GT_FUNCTION(0x088F6250u, func_088F6250, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC3E50u);
    {
        Frame frame(game, 0x10u);
        func_088F60DC(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x088F6284u, func_088F6284, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC3E50u);
    func_088F60DC(game, self);
}

GT_FUNCTION(0x088F6294u, func_088F6294, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC3E50u);
    func_088F60DC(game, self);
}

// func_088F5AFC with other constants:
GT_FUNCTION(0x088F62A4u, func_088F62A4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC3E50u);
    put(game, self + 368u, 0x12345678u);
    put(game, self + 28u, 0xFFFFFFFFu);
    for (const u32 offset : {4u, 8u, 12u, 16u}) put(game, self + offset, 0u);
    put8(game, self + 20u, 0u);
    put(game, self + 24u, 0u);
    {
        Frame frame(game, 0x10u);
        (void)func_088F6518(game, 0x08CE9E9Cu);
    }
    put(game, self + 368u, 0x54321098u);
}

// func_08BAE330 with other constants:
GT_FUNCTION(0x088F6314u, func_088F6314, Void, (Game &game, u32 dst, u32 src)) {
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) {
        put(game, dst + offset, bits_of(float_at(game, dst + offset) - float_at(game, src + offset)));
    }
}

// func_088F6804 with other constants:
GT_FUNCTION(0x088F6348u, func_088F6348, Void, (Game &game, u32 dst, u32 src, float scale)) {
    float kept_f0 = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    const float dx = float_at(game, dst);
    const float dy = float_at(game, dst + 4u);
    const float dz = float_at(game, dst + 8u);
    kept_f0 = hot::psp_mul(float_at(game, src), scale);
    kept_f1 = dx + kept_f0;
    put(game, dst, bits_of(kept_f1));
    kept_f0 = hot::psp_mul(scale, float_at(game, src + 4u));
    kept_f2 = dy + kept_f0;
    put(game, dst + 4u, bits_of(kept_f2));
    kept_f0 = float_at(game, src + 8u);
    const float next_f0 = hot::psp_mul(scale, kept_f0);
    kept_f3 = dz + next_f0;
    put(game, dst + 8u, bits_of(kept_f3));
}

// a -= b * scale, three components.
GT_FUNCTION(0x088F6388u, func_088F6388, Void, (Game &game, u32 out, u32 other, float scale)) {
    const float first = float_at(game, other);
    const float x = float_at(game, out);
    const float y = float_at(game, out + 0x4u);
    const float z = float_at(game, out + 0x8u);
    put_float(game, out, x - hot::psp_mul(first, scale));
    put_float(game, out + 0x4u, y - hot::psp_mul(scale, float_at(game, other + 0x4u)));
    put_float(game, out + 0x8u, z - hot::psp_mul(scale, float_at(game, other + 0x8u)));
}

GT_FUNCTION(0x088F64D4u, func_088F64D4, Void, (Game &game, u32 a0, float f0)) {
    float kept_f0 = 0.0f;
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) { kept_f0 = float_at(game, a0 + offset); if (f0 < kept_f0) put(game, a0 + offset, bits_of(f0)); }
}

// 0x088F6518: fills the parameter block at a0 with the constants of the original (bit patterns: 9.8 at +0, then +4..+0x20), then calls
// 0x08B662C4 and 0x08B66524 with f12 = 0x3F860A92 each; their results go to +0x24 and +0x28.
GT_FUNCTION(0x088F6518u, func_088F6518, Void, (Game &game, u32 self)) {
    float answer_2 = 0.0f;
    float answer = 0.0f;
    Frame frame(game, 0x10u);
    put(game, self + 0x00u, 0x411CCCCDu);
    put(game, self + 0x04u, 0x3F978D50u);
    put(game, self + 0x08u, 0x3798AC34u);
    put(game, self + 0x0Cu, 0x37812F40u);
    put(game, self + 0x10u, 0x43929333u);
    put(game, self + 0x14u, 0x3E051EB8u);
    put(game, self + 0x18u, 0x40000000u);
    put(game, self + 0x1Cu, 0x3F800000u);
    put(game, self + 0x20u, 0x42700000u);
    const float next_f0 = std::bit_cast<float>(0x3F860A92u);
    {
        const float result = func_08B662C4(game, next_f0);
        answer = result;
    }
    put_float(game, self + 0x24u, answer);
    const float next_f0_2 = std::bit_cast<float>(0x3F860A92u);
    {
        const float result = func_08B66524(game, next_f0_2);
        answer_2 = result;
    }
    put_float(game, self + 0x28u, answer_2);
}

GT_FUNCTION(0x088F6678u, func_088F6678, Word, (Game &game, u32 point, u32 vector, u32 other, u32 out)) {
    const float px = float_at(game, point);
    const float py = float_at(game, point + 4u);
    const float pz = float_at(game, point + 8u);
    const float dot = float_at(game, other) * px + float_at(game, other + 4u) * py + float_at(game, other + 8u) * pz;
    if (dot == 0.0f) return 0u;
    const float sum = float_at(game, vector) * px + float_at(game, vector + 4u) * py + float_at(game, vector + 8u) * pz
                    + float_at(game, point + 0xCu);
    const float value = -sum / dot;
    put_float(game, out, value);
    return 1u;
}

// 0x088F66F8 (a0 = a 3-float vector p, a1 = a 3-float vector q, written in place): q = 2 (p . q) p - q, a reflection of q about p.
GT_FUNCTION(0x088F66F8u, func_088F66F8, Void, (Game &game, u32 a, u32 b)) {
    const float a0 = float_at(game, a);
    const float a1 = float_at(game, a + 4u);
    const float b0 = float_at(game, b);
    const float b1 = float_at(game, b + 4u);
    const float a2 = float_at(game, a + 8u);
    const float b2 = float_at(game, b + 8u);
    const float dot = hot::psp_mul(b0, a0) + hot::psp_mul(b1, a1) + hot::psp_mul(b2, a2);
    const float twice = dot + dot;
    const float o0 = hot::psp_mul(a0, twice) - b0;
    put_float(game, b, o0);
    const float o1 = hot::psp_mul(twice, float_at(game, a + 4u)) - b1;
    put_float(game, b + 4u, o1);
    const float o2 = hot::psp_mul(twice, float_at(game, a + 8u)) - b2;
    put_float(game, b + 8u, o2);
}

// Reflects a vector about a normal.
GT_FUNCTION(0x088F6758u, func_088F6758, Void, (Game &game, u32 normal, u32 out, u32 v)) {
    const float v0 = float_at(game, v);
    const float n0 = float_at(game, normal);
    const float v1 = float_at(game, v + 0x4u);
    const float n1 = float_at(game, normal + 0x4u);
    const float v2 = float_at(game, v + 0x8u);
    const float n2 = float_at(game, normal + 0x8u);
    const float half = (hot::psp_mul(v0, n0) + hot::psp_mul(v1, n1)) + hot::psp_mul(v2, n2);
    const float twice = half + half;
    put_float(game, out, hot::psp_mul(n0, twice) - v0);
    const float y = float_at(game, normal + 0x4u);
    const float vy = float_at(game, v + 0x4u);
    put_float(game, out + 0x4u, hot::psp_mul(twice, y) - vy);
    const float z = float_at(game, normal + 0x8u);
    const float vz = float_at(game, v + 0x8u);
    put_float(game, out + 0x8u, hot::psp_mul(twice, z) - vz);
}

GT_FUNCTION(0x088F67C0u, func_088F67C0, Float, (Game &game, u32 a0, float f0, float f1)) {
    float answer_5 = 0.0f;
    float answer_4 = 0.0f;
    float answer_3 = 0.0f;
    float answer_2 = 0.0f;
    float answer = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f3 = float_at(game, a0 + 4u);
    if (kept_f3 == (0.0f)) return 0.0f;
    answer = float_at(game, a0);
    kept_f1 = float_at(game, a0 + 8u);
    kept_f2 = float_at(game, a0 + 0xCu);
    answer_2 = hot::psp_mul(answer, f0);
    kept_f1 = hot::psp_mul(kept_f1, f1);
    answer_3 = answer_2 + kept_f1;
    answer_4 = answer_3 + kept_f2;
    answer_5 = -answer_4;
    return answer_5 / kept_f3;
}

// Adds f12 times the vector at a1 to the vector at a0 (x, y, z floats). f12 ends as f12 * z of the source.
GT_FUNCTION(0x088F6804u, func_088F6804, Void, (Game &game, u32 dst, u32 src, float scale)) {
    float kept_f0 = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    const float dx = float_at(game, dst);
    const float dy = float_at(game, dst + 4u);
    const float dz = float_at(game, dst + 8u);
    kept_f0 = hot::psp_mul(float_at(game, src), scale);
    kept_f1 = dx + kept_f0;
    put(game, dst, bits_of(kept_f1));
    kept_f0 = hot::psp_mul(scale, float_at(game, src + 4u));
    kept_f2 = dy + kept_f0;
    put(game, dst + 4u, bits_of(kept_f2));
    kept_f0 = float_at(game, src + 8u);
    const float next_f0 = hot::psp_mul(scale, kept_f0);
    kept_f3 = dz + next_f0;
    put(game, dst + 8u, bits_of(kept_f3));
}

// func_08C46508 with other constants:
GT_FUNCTION(0x088F6844u, func_088F6844, Void, (Game &game, u32 a, u32 b)) {
    const float f1 = float_at(game, b);
    const float f0 = float_at(game, a);
    float f2 = float_at(game, a + 4u);
    float f3 = float_at(game, a + 8u);
    put_float(game, a, f0 + f1);
    const float g1 = float_at(game, b + 4u);
    f2 += g1;
    put_float(game, a + 4u, f2);
    const float g0 = float_at(game, b + 8u);
    f3 += g0;
    put_float(game, a + 8u, f3);
}

// Scales a colour down so that no channel exceeds 1.
GT_FUNCTION(0x088F6A0Cu, func_088F6A0C, Void, (Game &game, u32 colour)) {
    const float x = float_at(game, colour);
    const float y = float_at(game, colour + 0x4u);
    float largest = x < y ? y : x;
    const float z = float_at(game, colour + 0x8u);
    if (largest < z) largest = z;
    if (1.0f < largest) {
        const float nz = z / largest;
        const float nx = x / largest;
        const float ny = y / largest;
        put_float(game, colour + 0x8u, nz);
        put_float(game, colour, nx);
        put_float(game, colour + 0x4u, ny);
    }
}

// Plane from a normal and a point: copies the normal, stores -dot, then validates it.
GT_FUNCTION(0x088F6C10u, func_088F6C10, Void, (Game &game, u32 out, u32 normal, u32 point)) {
    const float x = float_at(game, normal);
    put_float(game, out, x);
    const float y = float_at(game, normal + 0x4u);
    put_float(game, out + 0x4u, y);
    const float z = float_at(game, normal + 0x8u);
    put_float(game, out + 0x8u, z);
    const float px = float_at(game, point);
    const float py = float_at(game, point + 0x4u);
    const float pz = float_at(game, point + 0x8u);
    const float dot = hot::psp_mul(x, px) + hot::psp_mul(y, py) + hot::psp_mul(z, pz);
    put_float(game, out + 0xCu, -dot);
    func_088F6AE4(game, out);
}

// Copy four floats from source to dest, then tail-jump to func_088F6AE4.
GT_FUNCTION(0x088F6C54u, func_088F6C54, Void, (Game &game, u32 dest, u32 source)) {
    put(game, dest, bits_of(float_at(game, source)));
    put(game, dest + 4u, bits_of(float_at(game, source + 4u)));
    put(game, dest + 8u, bits_of(float_at(game, source + 8u)));
    const float w = float_at(game, source + 0xCu);
    put(game, dest + 0xCu, bits_of(w));
    func_088F6AE4(game, dest);
}

// 0x088F7528: consumes one unit of the byte counter at a0 + 0xFD; when it was non-zero, advances the byte at
// a0 + 0xFC and zeroes it once it reaches a1. v0 is the byte that was stored (0 when the counter was/emptied).
GT_FUNCTION(0x088F7528u, func_088F7528, Void, (Game &game, u32 self, u32 a1)) {
    const u32 count = u8_at(game, self + 0xFDu);
    if (count == 0u) {  return; }
    const u32 next = (u8_at(game, self + 0xFCu) + 1u) & 0xFFu;
    const u32 stored = static_cast<s32>(next) < static_cast<s32>(a1) ? next : 0u;
    put8(game, self + 0xFDu, count - 1u);
    put8(game, self + 0xFCu, stored);
}

// 0x088F7558: sizes a rectangle into a2 from a1[4] and a3's scale fields, then writes a1 as its position plus a scaled step.
GT_FUNCTION(0x088F7558u, func_088F7558, Void, (Game &game, u32, u32 position, u32 size, u32 scale, float step_scale)) {
    Frame frame(game, 0x20u);
    const float level = float_at(game, position + 0x4u);
    float offset = 0.0f;
    if (0.1f <= level) {
        const float denominator = float_at(game, scale + 0x1Cu);
        const float answer = func_08B67720(game, level / denominator, float_at(game, scale + 0x14u));
        offset = float_at(game, scale + 0x18u) * answer;
    }
    const float scale_z = float_at(game, scale + 0x28u);
    const float scale_x = float_at(game, scale + 0x24u);
    float x = float_at(game, size);
    float z = float_at(game, size + 0x8u);
    const float sx = offset * scale_x;
    const float sz = offset * scale_z;
    const float zone = 0.15f;
    float y = float_at(game, size + 0x4u);
    z = (z - sz) * zone;
    x = (x - sx) * zone;
    y = y * zone;
    put_float(game, size + 0x4u, y);
    const float y_step = y * step_scale;
    const float sum_z = sz + z;
    const float sum_x = sx + x;
    put_float(game, size + 0x8u, sum_z);
    const float x_step = sum_x * step_scale;
    const float z_step = sum_z * step_scale;
    put_float(game, size, sum_x);
    const float base_y = float_at(game, position + 0x4u);
    const float base_z = float_at(game, position + 0x8u);
    const float base_x = float_at(game, position);
    const float out_y = base_y + y_step;
    const float out_z = base_z + z_step;
    const float out_x = base_x + x_step;
    put_float(game, position + 0xCu, 1.0f);
    put_float(game, position, out_x);
    put_float(game, position + 0x4u, out_y);
    put_float(game, position + 0x8u, out_z);
}

// 0x088F7660: scales a0's scrolling step (+0x18) by its rate pair (+0x1C..+0x28) and a1's fields, nudges a0's +0x10 run
// pointer and the +0x14/+0x18 pair, then tails into 0x088F6804 with a0, a1 and f12.
GT_FUNCTION(0x088F7660u, func_088F7660, Void, (Game &game, u32 self, u32 params, float step_scale)) {
    Frame frame(game, 0x30u);
    const u32 pair_value = self + 0x10u;
    const float level = float_at(game, params + 0x4u);
    const float rate = level / float_at(game, self + 0x1Cu);
    const float span = (float_at(game, self + 0x28u) * 0.5f) * float_at(game, self + 0x20u);
    const float width = float_at(game, params);
    const float amount = (span * level) / float_at(game, self + 0x24u);
    float extra = 0.0f;
    const float one_minus = 1.0f - rate;
    const float offset = width * one_minus;
    if (0.1f <= float_at(game, self + 0x4u)) {
        const float denominator = float_at(game, params + 0x1Cu);
        const float answer = func_08B67720(game, float_at(game, self + 0x4u) / denominator, float_at(game, params + 0x14u));
        extra = float_at(game, params + 0x18u) * answer;
    }
    const float scaled_a = extra * float_at(game, params + 0x24u);
    const float scaled_b = extra * float_at(game, params + 0x28u);
    const float moved = float_at(game, self + 0x10u) - scaled_a;
    put_float(game, self + 0x10u, moved);
    const float moved_z = float_at(game, pair_value + 0x8u) - scaled_b;
    put_float(game, pair_value + 0x8u, moved_z);
    func_088F6A74(game, pair_value, amount, offset, step_scale);
    const float run = scaled_a + float_at(game, self + 0x10u);
    put_float(game, self + 0x10u, run);
    put_float(game, pair_value + 0x4u, float_at(game, pair_value + 0x4u) + 0.0f);
    put_float(game, pair_value + 0x8u, scaled_b + float_at(game, pair_value + 0x8u));
    frame.close();
    func_088F6804(game, self, pair_value, step_scale);
}

// a0 = point (x, y, z floats at +0/+4/+8), f12, f13, f14 = parameters. x and z are negated and scaled by f12 (z also written
// back); y is compared to 0 and the result (+-(y +- f14) or -0.0) times f13 is written to +4. v0 = 1 when that result is -0.0,
// otherwise 0.
GT_FUNCTION(0x088F77F4u, func_088F77F4, Word, (Game &game, u32 self, float f0, float f1, float f2)) {
    const float y = float_at(game, self + 0x4u);
    const float x_out = -float_at(game, self) * f0;
    const float z_out = f0 * -float_at(game, self + 0x8u);
    put_float(game, self, x_out);
    const float y_plus = y + f2;
    const float y_minus = y - f2;
    put_float(game, self + 0x8u, z_out);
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
    put_float(game, self + 0x4u, f1 * result);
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
    Frame frame(game, 0x20u);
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
GT_FUNCTION(0x088F7B48u, func_088F7B48, Word, (Game &game, u32 point, u32 vector, u32 plane)) {
    const float n0 = float_at(game, plane);
    const float n1 = float_at(game, plane + 4u);
    const float n2 = float_at(game, plane + 8u);
    const float offset = float_at(game, plane + 0xCu);
    const float q0 = float_at(game, vector);
    const float q1 = float_at(game, vector + 4u);
    const float q2 = float_at(game, vector + 8u);
    const float p0 = float_at(game, point);
    const float p1 = float_at(game, point + 4u);
    const float p2 = float_at(game, point + 8u);
    const float plane_value = offset + (n0 * q0 + n1 * q1 + n2 * q2);
    const float point_value = p0 * n0 + p1 * n1 + p2 * n2 + offset;
    if (plane_value < 0.0f && point_value < plane_value) return 1u;
    if (!(0.0f < plane_value)) {
        return 0u;
    }
    if (!(point_value <= 0.0f)) return 0u;
    return 1u;
}

GT_FUNCTION(0x088F7BE8u, func_088F7BE8, Word, (Game &game, u32 self, u32 argument_value, u32 a2)) {
    Frame frame(game, 0x10u);
    if ((a2 & 0xFFu) != 0u) put8(game, self + 0xFDu, 0u);
    func_088F8734(game, self, self + 0xECu, argument_value);
    const u32 flags = word(game, self + 0x100u) | 0x800u;
    put(game, self + 0x100u, flags);
    return flags;
}

} // namespace gt::game
