// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 signed_percent(u32 product) {
    return static_cast<u32>(signed_of(static_cast<u32>((static_cast<s64>(signed_of(product)) * signed_of(0x51EB851Fu)) >> 32)) >> 5) -
           static_cast<u32>(signed_of(product) >> 31);
}

u32 signed_permille(u32 product) {
    return static_cast<u32>(signed_of(static_cast<u32>((static_cast<s64>(signed_of(product)) * signed_of(0x10624DD3u)) >> 32)) >> 6) -
           static_cast<u32>(signed_of(product) >> 31);
}

void scale_limits(Game &game, u32 out, u32 buffer, u32 first) {
    put16(game, out + 0x10Au, signed_percent(u16_at(game, out + 0x10Au) * u16_at(game, buffer + first)));
    put16(game, out + 0x10Cu, signed_percent(u16_at(game, out + 0x10Cu) * u16_at(game, buffer + first + 2u)));
}

void scale_handling(Game &game, u32 out, u32 buffer) {
    put16(game, out + 0xBAu, (static_cast<u32>((static_cast<s64>(signed_of(((u16_at(game, out + 0xBAu) * u8_at(game, buffer + 4u))))) * signed_of(0x51EB851Fu)) >> 32) >> 5));
    put16(game, out + 0xB8u, (static_cast<u32>((static_cast<s64>(signed_of(((u16_at(game, out + 0xB8u) * u8_at(game, buffer + 3u))))) * signed_of(0x51EB851Fu)) >> 32) >> 5));
    put16(game, out + 0x174u, signed_percent(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, out + 0x174u)))) * u8_at(game, buffer + 5u)));
    put16(game, out + 0x176u, signed_percent(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, out + 0x176u)))) * u8_at(game, buffer + 6u)));
}

} // namespace

// scale_and_copy_fields(source, out, buffer): scale_two_fields_by_factors's scaling (with the byte +0x17) and 17 more fields copied from the
// section and from source+0x129 / +0x12A.
GT_FUNCTION(0x0892CE74u, scale_and_copy_fields, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, Ptr<Object_0892CE74_2> buffer)) {
    out->f20 = signed_permille(static_cast<u32>(static_cast<s32>(static_cast<s16>(out->f20))) * buffer->f0);
    out->f24 = (static_cast<u32>((static_cast<s64>(signed_of(((out->f24 * buffer->f17)))) * signed_of(0x51EB851Fu)) >> 32) >> 5);
    out->f42 = buffer->fC;
    out->f1C = buffer->f2;
    out->f1E = buffer->f4;
    out->f43 = u8_at(game, source + 0x129u);
    out->f44 = u8_at(game, source + 0x12Au);
    for (u32 index = 0u; index < 4u; ++index) out->f96[index] = buffer->f13[index];
    for (u32 index = 0u; index < 5u; ++index) out->f4C[index] = buffer->f18[index];
}

// scale_limits_and_add_bonuses(source, out, buffer): the limits scaled by the section's halfwords +4 / +6, the byte +9 to out+0x113,
// its bytes +0x10 / +0x11 added to out+0xBD / +0xBE, and six bytes of source+0x12B.. to out+0x116..+0x11B (in the order
// 0x118, 0x116, 0x11A, 0x119, 0x117, 0x11B).
GT_FUNCTION(0x0892D32Cu, scale_limits_and_add_bonuses, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, Ptr<Object_0892D32C_2> buffer)) {
    const u32 bonus_a = out->bonus_a;
    const u32 bonus_b = out->bonus_b;
    scale_limits(game, out, buffer, 4u);
    out->f113 = buffer->f9;
    out->bonus_a = bonus_a + buffer->bonus_a;
    out->bonus_b = bonus_b + buffer->bonus_b;
    static constexpr u32 kTargets[] = {0x118u, 0x116u, 0x11Au, 0x119u, 0x117u, 0x11Bu};
    for (u32 index = 0u; index < 6u; ++index) put8(game, out + kTargets[index], u8_at(game, source + 0x12Bu + index));
}

// scale_handling_and_set_byte(source, out, buffer): scale_handling_by_percent's scaling, then the section's byte +7 to out+0x161.
GT_FUNCTION(0x0892D47Cu, scale_handling_and_set_byte, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> object, Ptr<Object_0892D47C_2> section)) {
    scale_handling(game, object, section);
    object->f161 = section->f7;
}

GT_FUNCTION(0x0892D5ECu, scale_limits_2, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> destination, u32 buffer)) {
    scale_limits(game, destination, buffer, 0u);
}

} // namespace gt::game
