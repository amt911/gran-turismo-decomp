// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

float sine_polynomial(float x) {
    float f2 = hot::psp_mul(x, x);
    float f1 = hot::psp_mul(f2, float_of(0x362E9C4Au));
    float f0 = hot::psp_mul(x, f2);
    f1 = f1 - float_of(0x394FB221u);
    f1 = hot::psp_mul(f2, f1);
    f1 = f1 + float_of(0x3C08873Eu);
    f2 = hot::psp_mul(f2, f1);
    f2 = f2 - float_of(0x3E2AAAA4u);
    f0 = hot::psp_mul(f0, f2);
    return x + f0;
}

void release_string(Game &game, u32 chars, u32 scratch, u32 skipped_v0) {
    constexpr u32 kStringEmpty = &g_empty_string_sentinel;
    const u32 rep = chars - 0xCu;
    if (rep == kStringEmpty) return;
    const u32 count = exchange_and_add(game, chars - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(count) <= 0) (void)String_free_block(game, rep);
}

u32 ptmf_function(Runtime &rt, u32 object, u32 pointer, u32 adjust) {
    return (adjust & 1u) != 0u ? word(rt, word(rt, object) + pointer) : pointer;
}

} // namespace

// compute_sine(x): sin(x) for a float x: |x| reduced modulo 2 pi (trunc(|x| / 2 pi) periods subtracted), folded to |.. - pi| - pi/2 and the polynomial above. Result in angle (f12 = the reduced angle).
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B499B8u, compute_sine, Float, (Game &, float angle)) {
    float x = std::bit_cast<float>(std::bit_cast<u32>((angle)) & 0x7FFFFFFFu);
    const float scaled = hot::psp_mul(x, float_of(0x3E22F983u));
    const u32 periods = truncated_word(scaled);
    x = x + hot::psp_mul(static_cast<float>(static_cast<s32>(periods)), float_of(0xC0C90FDBu));
    x = x - float_of(0x40490FDBu);
    x = std::bit_cast<float>(std::bit_cast<u32>(x) & 0x7FFFFFFFu);
    x = x - float_of(0x3FC90FDBu);
    return sine_polynomial(x);
}

// compute_cosine(x): cos(x): the same reduction of |x - pi/2|. Result in angle (f12 = the reduced angle).
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B49CC8u, compute_cosine, Float, (Game &, float angle)) {
    const float half_pi = float_of(0x3FC90FDBu);
    float x = std::bit_cast<float>(std::bit_cast<u32>((angle - half_pi)) & 0x7FFFFFFFu);
    const float scaled = hot::psp_mul(x, float_of(0x3E22F983u));
    const u32 periods = truncated_word(scaled);
    x = x + hot::psp_mul(static_cast<float>(static_cast<s32>(periods)), float_of(0xC0C90FDBu));
    x = x - float_of(0x40490FDBu);
    x = std::bit_cast<float>(std::bit_cast<u32>(x) & 0x7FFFFFFFu);
    x = x - half_pi;
    return sine_polynomial(x);
}

// Class_08CD0080_get_through_member_chain(out, descriptor, object): r1 = the pointer to member function {descriptor[5], descriptor[6]} called on `object` (a0 = object + adjust >> 1, a1 = the function word); r2 = the pointer to member function
// {descriptor[7], descriptor[8]} called on r1 (a0 = r1 + adjust >> 1, a1 = r1); copy_color_array_storage(out, r2). v0 = out.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): both virtual forms (adjust bit 0: the `bnez` / `beqz` land on the vtable loads, *(*receiver + word)).
GT_FUNCTION(0x08C137D4u, Class_08CD0080_get_through_member_chain, Word, (Game &game, Ptr<Object_089F9B34> out, Ptr<Object_08C137D4_1> descriptor, u32 object)) {
    GT_FRAME(0x10u);
    const u32 adjust = descriptor->adjust;
    const Ptr<Object_08C137D4_receiver> receiver = object + static_cast<u32>((static_cast<s32>(adjust) >> 1));
    const u32 pointer = descriptor->f14;
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->base + pointer) : pointer), {receiver, pointer}).v0;
    const u32 adjust2 = descriptor->adjust2;
    const u32 receiver2 = first + static_cast<u32>((static_cast<s32>(adjust2) >> 1));
    const Ptr<Object_089F9B34> second = call_pointer(game, ptmf_function(game, receiver2, descriptor->f1C, adjust2), {receiver2, first}).v0;
    copy_color_array_storage(game, out, second);
    return out;
}

// Class_08CD3260_push_new_void_object(this, object): s = a string built from object[5] (the C string at that pointer; a null pointer uses the string at 0x08CB02B4) by String_from_text(&s, text, &frame + 1); a holder h is filled by
// assign_new_void_object(&h, &s, object[6]), handed over with func_08A61584(object, &h) and released; s loses its reference (as in Class_08CD36C0_destroy_and_free). v0 = the last call's, or 0x08D74FD0 when s is the shared empty string.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null text pointer (the default string) and the shared empty string.
GT_FUNCTION(0x08C21118u, Class_08CD3260_push_new_void_object, Void, (Game &game, u32, Ptr<Object_08A61584> object)) {
    constexpr u32 kStringEmpty = &g_empty_string_sentinel;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A61584_1, local_8, 8u);
    u32 text = object->text;
    if (text == 0u) text = text_08CB02B4;
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), text, frame.at(1u));
    assign_new_void_object(game, &local_8.holder, address_of(local_4), object->tag);
    func_08A61584(game, object, &local_8);
    gt_core_holder_destroy(game, &local_8.holder);
    release_string(game, local_4, frame.at(0u), kStringEmpty);
}

// Class_08CD36C0_destroy_and_free(this): this[0] = vtable; the strings at this[7] and this[6] are released (a representation other than the shared empty one loses a reference, exchange_and_add(data - 4, -1),
// and is freed with String_free_block(rep, &frame + 1 / &frame) when the count is not positive); this[0] = the base vtable and the block is freed with free_memory(this, 0x24, 4). v0 = the free's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the shared empty strings (the `beq` lands on the next step).
GT_FUNCTION(0x08C2273Cu, Class_08CD36C0_destroy_and_free, Void, (Game &game, Ptr<Object_08C1F654> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CD36C0;
    release_string(game, self->f1C, frame.at(1u), methods_08CD36C0);
    release_string(game, self->string_data, frame.at(0u), self->string_data);
    self->method_table = methods_08CD3680;
    free_memory(game, self);
}

} // namespace gt::game
