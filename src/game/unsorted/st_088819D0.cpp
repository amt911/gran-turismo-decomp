// Structured rewrites of functions from 088819D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088819D0 {

using namespace gt::game::structured;

} // namespace st_088819D0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088819D0;

// While bit 2 of self+0x16EC is set, 0x0886B120 and 0x0886BAEC on the second argument must both return 0, which clears the bit.
// Returns 1 when nothing blocked and the word at self+0x16F0 is not negative, else 0.
GT_FUNCTION(0x088819D0u, func_088819D0, Word, (Game &game, Ptr<Object_088819D0> self, Ptr<Object_0886AF24> owner)) {
    Frame frame(game, 0x10u);
    if (bit_field(self->f16EC, 2u, 1u) != 0u) {
        if (func_0886B120(game, pointer_cast<Object_0886B120>(owner)) != 0u || func_0886BAEC(game, pointer_cast<Object_0886B120>(owner)) != 0u) {
            return 0u;
        }
        self->f16EC = with_bit_field(self->f16EC, 0u, 2u, 1u);
    }
    return signed_of(self->f16F0) >= 0 ? 1u : 0u;
}

// Converts the second argument with 0x0888195C and passes it, with the low byte of the third, on to 0x08881D40 for the same object.
GT_FUNCTION(0x08881D84u, func_08881D84, Void, (Game &game, Ptr<Object_0887E1B0> self, Ptr<u8> a1, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    u32 converted;
    {
        Frame frame(game, 0x10u);
        converted = func_0888195C(game, a1);
    }
    func_08881D40(game, self, converted, flag);
}

// Returns what the virtual at +0x20 of the object at (self+0xC)+0x4C answers (second argument 0), or 0 when there is no object.
GT_FUNCTION(0x08881FF0u, func_08881FF0, Word, (Game &game, Ptr<Object_0887E1B0> self)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0889DD64> object = word(game, self->f0.fC + 0x4Cu);
    u32 result = 0u;
    if (object != 0u) result = call_virtual(game, object, 0x20u, {object, 0u}).v0;
    return result;
}

// (out, unused, plane): builds a 4x4 frame of the plane (a, b, c, d) at `out`: two normalised directions taken from the matrix
// with rows (1, -a/b, 0, 0), (0, -c/b, 1, 0), (0, -d/b, 0, 1), their cross product and the matrix's translation.
GT_FUNCTION(0x08882E34u, func_08882E34, Void, (Game &game, Ptr<Object_0887F37C_1> out, u32 a1, Ptr<Vector4> plane)) {
    Frame frame(game, 0xC0u);
    const u32 point = frame.at(0x0u);
    const u32 along_x = frame.at(0x10u);
    const u32 along_z = frame.at(0x20u);
    const u32 normal = frame.at(0x40u);
    const u32 matrix = frame.at(0x50u);

    const float b = plane->y;
    const float x_slope = -plane->x / b;
    const float z_slope = -plane->z / b;
    const float height = -plane->w / b;
    for (u32 offset = 0u; offset < 0x40u; offset += 4u) put(game, matrix + offset, 0u);
    put_float(game, matrix, 1.0f);
    put_float(game, matrix + 0x4u, x_slope);
    put_float(game, matrix + 0x24u, z_slope);
    put_float(game, matrix + 0x28u, 1.0f);
    put_float(game, matrix + 0x34u, height);
    put_float(game, matrix + 0x3Cu, 1.0f);
    func_08B4E9D4(game, matrix, a1);

    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, point + offset, word(game, matrix + 0x30u + offset));
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) put(game, along_x + offset, word(game, plane + offset));
    put(game, along_x + 0xCu, 0u);
    const float x_length = std::sqrt(func_08B4A744(game, along_x));
    func_08B4A6A0(game, along_x, 1.0f / x_length);

    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, along_z + offset, word(game, matrix + 0x20u + offset));
    const float z_length = std::sqrt(func_08B4A744(game, along_z));
    func_08B4A6A0(game, along_z, 1.0f / z_length);
    func_08B4A82C(game, normal, along_x, along_z);

    for (u32 offset = 0u; offset < 0xCu; offset += 4u) put(game, out + offset, word(game, normal + offset));
    out->f3C = word(game, point + 0xCu);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, out + 0x10u + offset, word(game, along_x + offset));
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, out + 0x20u + offset, word(game, along_z + offset));
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) put(game, out + 0x30u + offset, word(game, point + offset));
    out->fC = 0u;
}

// (self, holder): after 0x08B4E648, a non-null holder of kind 3 (0x0886F8C4) goes on to 0x0888329C(self, holder, holder),
// any other kind to 0x08882030(self, self, holder).
GT_FUNCTION(0x08883AE0u, func_08883AE0, Void, (Game &game, Ptr<Object_088737EC> self, u32 holder)) {
    u32 kind;
    {
        Frame frame(game, 0x10u);
        func_08B4E648(game, self);
        if (holder == 0u) return;
        func_0886F8CC(game);
        func_0886F8E4(game);
        func_0886F8DC(game);
        kind = func_0886F8C4(game);
    }
    if (kind == 3u) {
        func_0888329C(game, self, holder);
    } else {
        func_08882030(game, self, self, holder);
    }
}

// (self, owner, name, flag): once only (self+0x16F4), looks `name` up in the owner's handler, creates the 0x48-byte item object
// as the shared pointer at self+0x4C/+0x50 and tells the handler. Returns self+0x16F4, or 0 when nothing was started.
GT_FUNCTION(0x08883E74u, func_08883E74, Word, (Game &game, Ptr<Object_0888244C> self, Ptr<Object_0886AF24> owner, Ptr<Object_0887EE40_1> name, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x50u);
    if (self->f16F4 != 0u) {
        return 0u;
    }
    const u32 text = frame.at(0x10u);
    func_08B7C830(game, text, address_of(name->f0), 8u);
    put8(game, frame.at(0x18u), 0u);
    u32 width = 0u;
    if (static_cast<u32>(func_08B7B8C4(game, text, 0x08CA0634u)) == 0u) {
        func_08B7BB6C(game, text, address_of(name->f8));
        width = func_08B77BFC(game, text);
        name = func_0886C638(game, owner, width);
    }
    if (name == 0u || s8(name->f0) == 0) {
        return 0u;
    }
    const Ptr<Object_08883E74_handler> handler = func_0886B080(game, owner);
    const s32 index = signed_of(call_virtual(game, handler, 0x18u, {handler, name}).v0);
    if (index < 0) {
        return 0u;
    }
    const u32 item = call_virtual(game, handler, 0x28u, {handler, static_cast<u32>(index)}).v0;
    if (item == 0u) {
        call_virtual(game, handler, 0x24u, {handler, static_cast<u32>(index)});
        return 0u;
    }
    self->f16F0 = static_cast<u32>(index);
    call_virtual(game, handler, 0x2Cu, {handler, static_cast<u32>(index), 0u});
    const Ptr<Object_0889C2C0_2> first = call_virtual(game, handler, 0x20u, {handler, self->f16F0, 0u}).v0;
    const Ptr<Object_0889C2C0_2> second = call_virtual(game, handler, 0x20u, {handler, self->f16F0, 1u}).v0;

    const Ptr<Object_0889DB2C> memory = static_cast<u32>(func_08B62344(game, 0x48u));
    func_0889F1DC(game, memory, item, first, second, flag, 1u);
    put(game, frame.at(0x0u), memory);
    const Ptr<Object_08B8EB80> control = static_cast<u32>(func_08B62344(game, 0x10u));
    control->f0 = 0x08CBF458u;
    control->f4 = 1u;
    control->fC = memory;
    control->f8 = 1u;
    put(game, frame.at(0x4u), control);
    func_08B8E380(game, frame.at(0x4u), memory, memory, 1u);

    // Swap the new pointer into self+0x4C/+0x50 and release the old one.
    const Ptr<Object_0889DD64> old_object = self->f4C;
    const Ptr<Object_0889DD64> new_object = word(game, frame.at(0x0u));
    const u32 old_block = self->f50;
    const u32 new_block = word(game, frame.at(0x4u));
    put(game, frame.at(0x0u), old_object);
    self->f50 = new_block;
    self->f4C = new_object;
    put(game, frame.at(0x4u), old_block);
    release_block(game, old_block);

    put(game, frame.at(0x8u), 0u);
    put(game, frame.at(0xCu), 0u);
    func_0889E258(game, self->f4C, frame.at(0x8u));
    release_block(game, word(game, frame.at(0xCu)));
    self->f16F4 = 1u;

    const Ptr<Object_08883E74_table> table = handler->f0;
    const u32 current = self->f16F0;
    const u32 notify = table->f30;
    const u32 label = func_0886C31C(game, owner, width);
    call_address(game, notify, {handler, current, label});
    const u32 started = self->f16F4;
    if (started == 0u) {
        return 0u;
    }
    func_0886BC14(game, owner);
    const u32 flags = self->f16EC;
    const u32 result = self->f16F4;
    self->f16EC = flags | 4u;
    return result;
}

// Resets the object: its two sub-blocks, the flags at +0x16EC, sixteen 38-byte records at +0x171C (ids -1) and four slots.
GT_FUNCTION(0x08884314u, func_08884314, Void, (Game &game, Ptr<Object_088737EC> self)) {
    const u32 block = self + 0x130u;
    Frame frame(game, 0x10u);
    self->f48.f4 = 0u;
    self->f48.f8[0u] = 0u;
    func_088A0BD8(game, self + 0x54u, block, 0u, 0.0f);
    func_0889FBA0(game, block);
    func_0889FBA0(game, address_of(self->fC08));

    const u32 flags = self->f16EC;
    self->f16E8 = 1.0f;
    self->f16EC = with_bit_field(flags, 0u, 0u, 2u) | 4u;
    self->f16F0 = 0xFFFFFFFFu;
    self->f16E0 = 0u;
    self->f16E4 = 0u;
    self->f16F4 = 0u;
    self->f16F8 = 0.0f;

    for (u32 row = 0u; row < 16u; ++row) {
        const Ptr<Object_08882030_out> record = self + 0x171Cu + row * 38u;
        record->f0 = 0u;
        for (u32 i = 0u; i < 18u; ++i) record->f2[i] = 0xFFFFu;
    }
    for (u32 i = 0u; i < 3u; ++i) self->f38.f8[i] = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        put8(game, self + 0xDC4u + i * 0xB8u, 1u);
        self->f16FC[i] = 0.0f;
        self->f170C[i] = 0.0f;
    }
}

// (self, step): advances the time at +0x15C (wrapped by 0x08B6728C with the rate at +0x160), keeps the step, the fraction and the
// milliseconds, and when there is an object at +0x44 goes on to 0x08AF8214 for it.
GT_FUNCTION(0x08884C80u, func_08884C80, Void, (Game &game, Ptr<Object_088737EC> self, float step)) {
    u32 object;
    {
        Frame frame(game, 0x20u);
        const float sum = float_at(game, self + 0x15Cu) + step;
        const float rate = float_at(game, self + 0x160u);
        put_float(game, self + 0x15Cu, sum);
        const float time = func_08B6728C(game, sum, rate);
        const float scale = 1.0f / rate;
        put_float(game, self + 0x15Cu, time);
        object = bits(self->f38.fC);
        put_float(game, self + 0x168u, step);
        put_float(game, self + 0x164u, psp_mul(time, scale));
    }
    if (object == 0u) return;
    const u32 milliseconds = word(game, self + 0x16Cu) + static_cast<u32>(gt::trunc_word(step * 1000.0f));
    put(game, self + 0x16Cu, milliseconds);
    func_08AF8214(game, Ptr<Object_08AF7FF8_1>(object)->f0, object, self);
}

// Clears +0x15C and +0x164; when the members at +0x40 and +0x44 are both set, goes on to 0x08AF80BC(first, 0, second).
GT_FUNCTION(0x08884D38u, func_08884D38, Void, (Game &game, Ptr<Object_088737EC> self)) {
    const Ptr<Object_088853F0_1> member = self->f38.f8[0u];
    put(game, self + 0x15Cu, 0u);
    put(game, self + 0x164u, 0u);
    if (member == 0u) return;
    const Ptr<Object_08AF7FF8_1> object = bits(self->f38.fC);
    if (object != 0u) func_08AF80BC(game, member, 0u, object);
}

// (self, value): puts the low 12 bits of `value` into the word at +0x78 and, with an object at +0x44, passes them sign-extended
// to 0x08AF8FF0. Returns the new word.
GT_FUNCTION(0x08884EB4u, func_08884EB4, Void, (Game &game, Ptr<Object_088737EC> self, u32 a1)) {
    const u32 packed = with_bit_field(word(game, self + 0x78u), a1, 0u, 12u);
    const Ptr<Object_08AF7FF8_1> object = bits(self->f38.fC);
    put(game, self + 0x78u, packed);
    if (object != 0u) func_08AF8FF0(game, object, static_cast<u32>(signed_of(packed << 20u) >> 20));
}

// Looks through the entries of resource 0x1F4 of the archive at +0x40 for the one named like the string at +0x188 and keeps
// it at +0x18C. Returns 0 (untouched v0 without an archive).
GT_FUNCTION(0x0888531Cu, func_0888531C, Void, (Game &game, Ptr<Object_088737EC> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_088853F0_1> archive = self->f38.f8[0u];
    if (archive == 0u) return;
    const Ptr<Object_089F09EC_1> wanted = address_of(self->f188);
    if (word(game, wanted->f0 - 0xCu) == 0u) {
        return;
    }
    const Ptr<Object_0888531C_header> header = func_08AF8C54(game, archive, 0x1F4u);
    if (header == 0u) return;
    if (header->f6 != 0) {
        u32 index = 0u;
        do {
            const Ptr<Object_0888531C_node> node = func_08AF8C54(game, self->f38.f8[0u], header->f8[index]);
            ++index;
            if (node != 0u && static_cast<u32>(func_08B7B8C4(game, node->f0, wanted->f0)) == 0u) {
                put(game, self + 0x18Cu, node);
                break;
            }
        } while (index < static_cast<u32>(header->f6));
    }
}

} // namespace gt::game

