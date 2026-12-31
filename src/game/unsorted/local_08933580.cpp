// Functions that share the helpers of this file.
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kScratch = 0x00u;
constexpr u32 kFirst = 0x01u;
constexpr u32 kSecond = 0x02u;
constexpr u32 kScale = 0x03u;
constexpr u32 kThird = 0x05u;  // C000 C010 C020 C030 C110
// Moves the quad `from` towards the quad `to` by the scale held in C030's first lane (from += (to - from) * S030), using C000 as scratch.
void approach(Game &game, u32 from, u32 to, u32 length) {
    vfpu::binary(game.ctx, vfpu::Binary::Sub, kScratch, to, from, length);
    vfpu::scale(game.ctx, kScratch, kScratch, kScale, length);
    vfpu::binary(game.ctx, vfpu::Binary::Add, from, from, kScratch, length);
}

} // namespace

// Looks up the 64-bit id at object+0x100 and returns byte 6 of the 16-byte record that 0x08936584 fills; -1 when the id is
// all ones.
GT_FUNCTION(0x08933580u, get_other_record_seventh_byte, Word, (Game &game, Ptr<Object_08933580> object)) {
    GT_FRAME(0x20u);
    if (object->f100 == 0xFFFFFFFFu && object->f104 == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    const Ptr<Object_089364AC> table = SpecDB_instance(game);
    load_record_by_key(game, table, 0u, object->f100, object->f104, frame.at(0u));
    return u8_at(game, frame.at(6u));
}

// Passes each of the two signed bytes at +0x168 and +0x169 of `self` to 0x0895064C and stores the answer's low byte back.
GT_FUNCTION(0x08950688u, translate_two_bytes_by_table, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    u32 answer = 0u;
    for (u32 i = 0u; i < 2u; ++i) {
        const Ptr<s8> field = self + i + 0x168u;
        answer = find_byte_in_table(game, static_cast<u32>(*field));
        *field = answer;
    }
    return answer;
}

// The point (s, t) of a quad of four 4-component corners, written to `result`: by s along the edges from corner 0 to 1 and from
// corner 3 to 2, then by t between those two points.
GT_FUNCTION(0x089A9064u, interpolate_quad_vector, Void, (Game &game, u32 result, u32 corners, float s, float t)) {
    vfpu::move_to(game.ctx, bits_of(s), kScale);
    vfpu::load_quad(game.rt, game.ctx, kFirst, corners);
    vfpu::load_quad(game.rt, game.ctx, kSecond, corners + 0x10u);
    approach(game, kFirst, kSecond, 4u);
    vfpu::load_quad(game.rt, game.ctx, kThird, corners + 0x30u);
    vfpu::load_quad(game.rt, game.ctx, kSecond, corners + 0x20u);
    approach(game, kThird, kSecond, 4u);
    vfpu::move_to(game.ctx, bits_of(t), kScale);
    approach(game, kFirst, kThird, 4u);
    vfpu::store_quad(game.rt, game.ctx, kFirst, result);
}

// Formats "%s/%s/rtext.rt2" into a stack buffer with the 64-bit value 0x08B70F28 gives for `scale`, applies the text to
// `self` through 0x08BEED1C and returns self.
GT_FUNCTION(0x08AAB9D8u, append_rtext_path, Word, (Game &game, u32 self, float scale)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    const u64 value = float_to_double(game, scale);
    gt_libc_snprintf(game, address_of(local_0), 0x20u, text_08CB31A8, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32));
    const u32 length = gt_libc_strlen(game, address_of(local_0));
    String_append_text(game, self, &local_0, length);
    return self;
}

// An initializer: platform::mp3_term_resource(), 0x08B2EE2C(0x08CFFCB8), then frees what 0x08B2B6F4(0x08CFFCF4) gives.
GT_FUNCTION(0x08AC4658u, Class_08CD66B8_terminate_mp3_resources, Void, (Game &game)) {
    GT_FRAME(0x10u);
    platform::mp3_term_resource(game);
    unload_module_2(game, &g_mp3_module_entry);
    const u32 found = func_08B2B6F4(game, pointer_cast<Object_08AD68C8>(&g_mp3_pool));
    frame.close();
    gt_libc_free(game, found);
}

// printf-like: spills the seven variadic words to the stack, formats them with `fmt` into a stack buffer and passes the text
// to 0x08ADF94C with `f`.
GT_FUNCTION(0x08ADFA70u, stop_formatted_name_with_value, Void, (Game &game, u32 fmt, u32 w1, u32 w2, u32 w3, u32 w4, u32 w5, u32 w6, u32 w7, float f)) {
    GT_SHARED_FRAME(0x440u);
    GT_LOCAL(s8, local_0, 0u);
    GT_LOCAL(u32[7], local_424, 0x424u);
    local_424[0] = w1;
    local_424[1] = w2;
    local_424[2] = w3;
    local_424[3] = w4;
    local_424[4] = w5;
    local_424[5] = w6;
    local_424[6] = w7;
    gt_libc_vsprintf(game, address_of(local_0), fmt, address_of(local_424[0]));
    stop_entries_by_name(game, &local_0, 0u, f);
}

// The 64-bit result of a virtual method (slot 0x1C) of the object at +0xB0, plus the 64-bit value at +0x920.
GT_FUNCTION(0x08B400F0u, Class_08CDA9A0_get_adjusted_time, DoubleWord, (Game &game, Ptr<Object_08B08450> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B46270> object = self->owner;
    const Ptr<Object_08B400F0_table> table = object->method_table;
    high_word_before(game, table);
    const GuestResult result = call_pointer(game, table->adjusted_time_getter, {object});
    const u32 add_low = self->timestamps[4u];
    const u32 add_high = self->timestamps[5u];
    return pair(result.v0, result.v1) + pair(add_low, add_high);
}

// Copies the 5-byte value at `source` into a local and passes it to 0x08C677D4; returns that call's v0, with the low byte of
// its v1 (stored through the stack) as the high word.
GT_FUNCTION(0x08C67B7Cu, NumPut_do_put_long_long, DoubleWord, (Game &game, Ptr<Object_08C59E90> self, Ptr<Object_08C67B7C_1> source, Ptr<Object_08B659B4> other, u32 mode, u32 fifth, u32 sixth)) {
    GT_FRAME(0x30u);
    const u32 last_byte = source->last_byte;
    const u32 first_word = source->f0;
    put8(game, frame.at(0xCu), last_byte);
    put(game, frame.at(0x8u), first_word);
    const u32 signed_mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(mode)));
    const u64 result = put_signed_long_long(game, self, frame.at(0x8u), other, signed_mode, fifth, sixth);
    put(game, frame.at(0x14u), static_cast<u32>(result >> 32));
    put8(game, frame.at(0x4u), u8_at(game, frame.at(0x14u)));
    return pair(static_cast<u32>(result), word(game, frame.at(0x4u)));
}

} // namespace gt::game
