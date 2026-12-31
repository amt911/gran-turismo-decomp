// Structured rewrites of functions from 0886B344 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886B344 {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference-counted string whose characters start at `text` (length at -0xC, count at -4).
// The empty string is shared and never counted; `allocator` is the stack byte handed to the deallocation.
static void release_string_716(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 header = text - 0xCu;
    if (header == data_shared_empty_cell) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {header, allocator});
}

// Shared destructor body: the owner at +0x10 releases the block at +0x0C through its first virtual, then the base vtable is set.
static void destroy_owned_716(Runtime &rt, AllegrexContext &ctx, u32 object, u32 vtable) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, object, vtable);
    const u32 owner = word(rt, object + 0x10u);
    if (owner != 0u) {
        call_virtual(rt, ctx, owner, 0u, {owner, word(rt, object + 0xCu)});
        put(rt, object + 0xCu, 0u);
        put(rt, object + 0x10u, 0u);
    }
    put(rt, object, methods_08CBF428);
    give(ctx, methods_08CBF428);
}

} // namespace

} // namespace st_0886B344
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0886B344;

// Copies the two words at argument 1 to +0x74 and +0x78 of the object held at argument 0 + 4.
GT_FUNCTION(0x0886B344u, func_0886B344, Void, (Game &game, Ptr<Object_0886B344> self, Ptr<Object_0886924C_1> source)) {
    const Ptr<Object_0886B344_object> object = self->f4;
    const u32 second = source->self;
    const u32 first = source->handler;
    object->f78 = second;
    object->f74 = first;
}

// Clears (flag byte 0) or sets (only for bits 0 to 13) bit `index` of the bit table at +0x32C of the object held at argument 0 + 4.
GT_FUNCTION(0x0886B47Cu, set_flag_bit, Word, (Game &game, Ptr<Object_0886B47C> self, s32 index, u32 enable_word)) {
    u32 result = 0u;
    const u32 enable = enable_word & 0xFFu;
    const u32 bit = 1u << (index & 31);
    const u32 offset = static_cast<u32>(index >> 5) * 4u;
    if (enable == 0u) {
        const Ptr<Object_0886B47C_address> address = self->flag_base + 0x32Cu + offset;
        const u32 bits = address->f0 & ~bit;
        result = bits;
        address->f0 = bits;
        return result;
    }
    const u32 holder = self->flag_base;
    if (index < 0 || index >= 14) return holder;
    const Ptr<Object_0886B47C_address_v2> address = holder + 0x32Cu + offset;
    const u32 bits = address->f0 | bit;
    result = bits;
    address->f0 = bits;
    return result;
}

// Forwards to 0x0886B6F0 with (1, 0xFFFF).
GT_FUNCTION(0x0886B7D0u, func_0886B7D0, Word, (Game &game)) {
    return init_or_destroy_static_queues(game, 1u, 0xFFFFu);
}

// Forwards to 0x0886B6F0 with (0, 0xFFFF).
GT_FUNCTION(0x0886B7DCu, func_0886B7DC, Word, (Game &game)) {
    return init_or_destroy_static_queues(game, 0u, 0xFFFFu);
}

// Returns the word that 0x08B1FE38 points at for the object held at argument 0 + 4.
GT_FUNCTION(0x0886BC5Cu, get_node_value_at_index_2, Word, (Game &game, Ptr<Object_0886BC5C> self, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0886BC5C_result_v2> result = get_node_at_index_2(game, self->f4, index);
    return result->f0;
}

// (target, out, text): splits "before.after:rest" and asks 0x0886B9A4(target, before, after) for an object, whose virtual +0x28
// gets (object, out, rest or 0 when there is no ':'). Returns that answer, or 0 without text or object.
GT_FUNCTION(0x0886CBE8u, invoke_method_by_dotted_path, Word, (Game &game, Ptr<Object_0886AF24> target, Ptr<Object_0886CBE8_1> out, u32 text)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_C, 0xCu);
    u32 result = 0u;
    if (text == 0u) {
        return result;
    }
    GT_LOCAL(Object_08B93BCC, whole, 8u);
    String_construct_characters(game, pointer_cast<Object_08B93CD8>(&whole), text, frame.at(4u));
    u32 colon = find_byte_in_string(game, &whole, 0x3Au, 0u);
    const u32 dot = find_byte_in_string(game, &whole, 0x2Eu, 0u);
    bool has_colon = true;
    if (colon == 0xFFFFFFFFu) {
        has_colon = false;
        colon = word(game, whole.string_data - 0xCu);
    }
    u32 object;
    if (dot == 0xFFFFFFFFu || dot >= colon) {
        copy_source_substring_range(game, address_of(local_C), address_of(whole), 0u, colon);
        object = func_0886B9A4(game, pointer_cast<Object_0886B920>(target), local_C, 0u);
        release_string_716(game.rt, game.ctx, local_C, frame.at(3u));
    } else {
        copy_source_substring_range(game, address_of(local_C), address_of(whole), 0u, dot);
        const u32 start = dot + 1u;
        const u32 count = colon - dot - 1u;
        if (word(game, whole.string_data - 0xCu) < start) {
            func_08B5AEDC(game, text_08C9F728);
        }
        copy_source_substring_range(game, frame.at(0x10u), address_of(whole), start, count);
        object = func_0886B9A4(game, pointer_cast<Object_0886B920>(target), local_C, word(game, frame.at(0x10u)));
        release_string_716(game.rt, game.ctx, word(game, frame.at(0x10u)), frame.at(2u));
        release_string_716(game.rt, game.ctx, local_C, frame.at(1u));
    }
    if (object != 0u) {
        const Ptr<Object_0886CBE8_vtable> vtable = Ptr<Object_0886CBE8_object>(object)->f0;
        const u32 method = vtable->method;
        u32 rest = 0u;
        if (has_colon) {
            rest = text + colon + 1u;
        }
        low_word_before(game, has_colon ? text + colon : vtable.address);
        high_word_before(game, method);
        result = call_address(game, method, {object, out, rest}).v0;
    }
    release_string_716(game.rt, game.ctx, whole.string_data, frame.at(0u));
    return result;
}

// Updates the range block at argument 0 + 0x24 for the step in float argument 0. While lower (+0x14) <= upper (+0x1C) the value
// takes +0x10; otherwise it is interpolated from +8 to +0x10 by the (optionally cosine-eased) ratio raised through 0x08B67720.
GT_FUNCTION(0x08872054u, update_eased_value, Void, (Game &game, Ptr<Object_08872054> self, float step)) {
    const Ptr<Object_08872054_block> block = address_of(self->easing);
    GT_FRAME(0x20u);
    const float upper = block->upper_bound;
    const float lower = block->lower_bound;
    if (lower <= upper) {
        const u32 flags = block->flags;
        const float target = block->target_value;
        block->current_value = target;
        block->flags = with_bit_field(with_bit_field(flags, flags, 1u, 1u), 0u, 0u, 1u);
        return;
    }
    const u32 flags = block->flags;
    float ratio = upper / lower;
    if (bit_field(flags, 2u, 1u) != 0u) {
        const float angle = (ratio - 0.5f) * float_of(0x40490FDBu);
        const float wave = compute_sine_2(game, angle);
        ratio = (wave + 1.0f) * 0.5f;
    }
    const float exponent = block->exponent;
    const float start = block->start_value;
    const float weight = raise_to_power_checked(game, ratio, exponent);
    const float span = block->target_value - start;
    const u32 marked = flags | 2u;
    block->flags = marked;
    const float next_upper = step + upper;
    block->current_value = start + psp_mul(weight, span);
    if ((marked & 1u) != 0u) block->flags = marked & ~1u;
    else block->upper_bound = next_upper;
}

// Destructor (vtable 0x08CBFA98): 0x088740A8 on the block at +0x0C, the owner at +0x10 releases it, then 0x08B64654(object).
GT_FUNCTION(0x088741E4u, Class_08CBFA98_destroy_and_free, Void, (Game &game, Ptr<Object_088738E8> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088737EC> held = object->held_object;
        object->method_table = methods_08CBFA98;
        clear_record_holders(game, held);
        const u32 owner = object->f10;
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, object->held_object});
            object->f10 = 0u;
            object->held_object = 0u;
        }
        object->method_table = methods_08CBF428;
    }
    operator_delete(game, object);
}

} // namespace gt::game

