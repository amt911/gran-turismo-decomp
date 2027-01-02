// Structured rewrites of functions from 08AD6CC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD6CC4 {

using namespace gt::game::structured;

namespace {

// Initial state of the 0x38-byte object with table 0x08CD6F28: scale 1.0 at +0x30 and every other field up to +0x34 zero.
static void initialise_scaled_object_836(Game &game, u32 object) {
    put(game, object, methods_08CD6F28);
    put_float(game, object + 0x30u, 1.0f);
    put16(game, object + 0x34u, 0u);
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 4u) put(game, object + offset, 0u);
    for (u32 offset = 0x1Cu; offset <= 0x23u; ++offset) put8(game, object + offset, 0u);
    put(game, object + 0x24u, 0u);
    put(game, object + 0x28u, 0u);
    put(game, object + 0x2Cu, 0u);
}

} // namespace

} // namespace st_08AD6CC4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AD6CC4;

// Initialises the object in argument 0 (table 0x08CD6F28, scale 1.0, the rest zero); same code as 0x08AD6D28.
GT_FUNCTION(0x08AD6CC4u, Class_08CD6F28_construct, Word, (Game &game, u32 object)) {
    initialise_scaled_object_836(game, object);
    return methods_08CD6F28;
}

// Initialises the object in argument 0: table 0x08CD6F28, scale 1.0 at +0x30, every other field zero. Returns the table.
GT_FUNCTION(0x08AD6D28u, construct_scaled_object, Void, (Game &game, u32 object)) {
    initialise_scaled_object_836(game, object);
}

// Sets the five words of the block in argument 0: 1.0 first, then four zeroes.
GT_FUNCTION(0x08AD7314u, reset_five_words, Void, (Game &game, Ptr<Object_08AD7314> block)) {
    block->f0 = 1.0f;
    block->f10 = 0u;
    block->f4 = 0u;
    block->f8 = 0u;
    block->fC = 0u;
}

// Resets the object in argument 0: bytes +4 and +5 to -1, 1.0 at +8, zero at +0xC. Returns -1.
GT_FUNCTION(0x08AD7CA0u, reset_cd6fc8_subobject, Word, (Game &game, Ptr<Object_08AD7CA0> object)) {
    object->f5 = 0xFFu;
    object->f8 = 1.0f;
    object->fC = 0u;
    object->f4 = 0xFFu;
    return 0xFFFFFFFFu;
}

// Calls 0x08AD9E08 with the address 0x08CDFB48 and returns what it returns.
GT_FUNCTION(0x08AD9E2Cu, get_random_number, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return generate_random_number(game, &g_08CDFB48);
}

// Looks up key 0x08C90C84 for argument 0 (0x08AD9E74): returns the entry's +0x28 plus its +0x38, or 0 without an entry.
GT_FUNCTION(0x08ADA968u, get_write_pointer, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADA968_entry> entry = get_active_entry(game, index, text_08C90C84);
    Ptr<Object_0880D054_2> result = 0u;
    if (entry != 0u) {
        const u32 offset = entry->offset;
        result = entry->base + offset;
    }
    return result;
}

// Looks up key 0x08C90C8C for argument 0 (0x08AD9E74): returns the entry's +0x28 plus its +0x3C, or 0 without an entry.
GT_FUNCTION(0x08ADA9A0u, get_read_pointer, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADA9A0_entry> entry = get_active_entry(game, index, text_08C90C8C);
    u32 result = 0u;
    if (entry != 0u) {
        const u32 offset = entry->offset;
        result = entry->f28 + offset;
    }
    return result;
}

// Looks up key 0x08C90CAC for argument 0 (0x08AD9E74): returns the entry's +0x2C minus its +0x40, or 0 without an entry.
GT_FUNCTION(0x08ADAA90u, get_free_size, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADAA90_entry> entry = get_active_entry(game, index, text_08C90CAC);
    u32 result = 0u;
    if (entry != 0u) {
        const u32 offset = entry->f40;
        result = entry->f2C - offset;
    }
    return result;
}

// Looks up key 0x08C90CCC for argument 0 (0x08AD9E74): returns the signed minimum of (+0x2C - +0x3C) and +0x40, or 0
// without an entry.
GT_FUNCTION(0x08ADAB3Cu, get_contiguous_filled_size, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADB03C> entry = get_active_entry(game, index, text_08C90CCC);
    if (entry == 0u) {
        return 0u;
    }
    const u32 start = entry->position;
    const s32 length = signed_of(entry->size - start);
    const s32 limit = signed_of(entry->limit);
    return static_cast<u32>(length < limit ? length : limit);
}

// 1 when the entry of key 0x08C90CF8 for argument 0 has a non-zero byte at +0x14 and 0x08ADAB0C gives no positive value,
// else 0.
GT_FUNCTION(0x08ADAEECu, is_flagged_entry_empty, Word, (Game &game, u32 object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADAEEC_entry> entry = get_active_entry(game, object, text_08C90CF8);
    u32 result = 0u;
    if (entry != 0u) {
        const s32 enabled = entry->enabled;
        if (enabled != 0) {
            result = signed_of(get_filled_size(game, object)) > 0 ? 0u : 1u;
        }
    }
    return result;
}

// Runs the callback at +0x48 of argument 0 with (+0x50, +0x4C) once +0x54 has reached +0x40, unless the signed depth byte
// at +0x16 shows it is already running. The byte is changed between 0x08AEB808 and 0x08AEB82C.
GT_FUNCTION(0x08ADB03Cu, run_callback_when_reached, Word, (Game &game, Ptr<Object_08ADB03C> self)) {
    GT_FRAME(0x10u);
    const s32 depth = s8(self->depth);
    if (depth > 0) {
        return static_cast<u32>(depth);
    }
    if (self->key == 0u) {
        return 0u;
    }
    const s32 target = signed_of(self->limit);
    if (signed_of(self->count) < target) {
        return 1u;
    }
    call_enter_hook(game);
    const u32 entered = self->depth + 1u;
    self->depth = entered;
    call_leave_hook(game);
    const u32 callback = self->key;
    const u32 context = self->context;
    call_pointer(game, callback, {context, self->f4C});
    call_enter_hook(game);
    const u32 left = self->depth - 1u;
    self->depth = left;
    return call_leave_hook(game);
}

} // namespace gt::game

