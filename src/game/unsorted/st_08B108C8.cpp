// Structured rewrites of functions from 08B108C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Hands the object at owner+0x54 (owner = a1) on to 0x08B0C3DC, or, when there is none, sets the owner's state at +0xA8 to 2.
GT_FUNCTION(0x08B108C8u, run_attached_callback, Word, (Game &game, u32, Ptr<Object_08B0C3DC_1> owner)) {
    const Ptr<Object_08B0C3DC> object = owner->f54;
    if (object != 0u) {
        return run_callback_and_record_result_2(game, object, owner);
    }
    owner->fA8 = 2u;
    return 2u;
}

// Calls 0x08B1171C with (0, 0xFFFF).
GT_FUNCTION(0x08B1179Cu, func_08B1179C, Void, (Game &game)) {
    init_or_destroy_recursive_lock_group(game, 0u, 0xFFFFu);
}

// Calls 0x08B1171C with (1, 0xFFFF).
GT_FUNCTION(0x08B117A8u, func_08B117A8, Void, (Game &game)) {
    init_or_destroy_recursive_lock_group(game, 1u, 0xFFFFu);
}

// Turns an error code (a0) into a result number: 3 for 0x80A00032, 0 for no error, 2 for anything else.
GT_FUNCTION(0x08B120BCu, convert_error_to_result, Word, (Game &, u32 error)) {
    if (error == 0x80A00032u) {
        return 3u;
    } else {
        return error == 0u ? 0u : 2u;
    }
}

// Calls 0x08B12490 with (0, 0xFFFF).
GT_FUNCTION(0x08B12564u, func_08B12564, Word, (Game &game)) {
    return init_or_destroy_globals_3(game, 0u, 0xFFFFu);
}

// Calls 0x08B12490 with (1, 0xFFFF).
GT_FUNCTION(0x08B12570u, func_08B12570, Word, (Game &game)) {
    return init_or_destroy_globals_3(game, 1u, 0xFFFFu);
}

// Puts value + 1 (value = node) in a local that 0x08B12268 gets by address, and returns that local plus the call's result.
GT_FUNCTION(0x08B1257Cu, skip_length_prefixed_entry, Word, (Game &game, Ptr<Object_08B1257C> node)) {
    const u32 next = node + 1u;
    GT_FRAME(0x20u);
    put(game, frame.at(0u), next);
    const u32 result = read_mapped_varint(game, frame.at(0u));
    return word(game, frame.at(0u)) + result;
}

// For count (a2) > 0 refills the record at source+0x10 (source = a1) through 0x08B11F8C of self (a0). A negative count,
// or a negative result of that call, goes on to 0x08B1297C(self, source).
GT_FUNCTION(0x08B129F4u, reopen_stream_file, Void, (Game &game, Ptr<Object_08B0CE24> self, Ptr<Object_08B1297C_1> source, u32 count)) {
    {
        GT_FRAME(0x20u);
        if (signed_of(count) > 0) {
            const Ptr<Object_08B1297C_state> record = source->state;
            const u32 block = record->handle;
            if (signed_of(block) >= 0) close_handle_with_retry(game, block);
            const s32 flags = signed_of(record->f10);
            u32 length = record->offset;
            if (flags < 0) {
                const u32 cut = word(game, self + 0x254u);
                length -= cut;
                record->offset = length;
            }
            const u32 extra = record->current_offset;
            record->f10 = count;
            const u32 result = open_file_at_offset(game, self, address_of(self->path_buffer), length + extra);
            record->handle = result;
            if (signed_of(result) >= 0) return;
        } else if (count == 0u) {
            return;
        }
    }
    reopen_file_at_next_offset(game, self, source);
}

// Gives object (a2, or a new one from 0x08B17B84) its owner self (a0) at +0x38, attaches to it a buffer named from
// name (a1), and registers it with self. Returns the object, or 0 when none could be made.
GT_FUNCTION(0x08B13278u, Class_08CD7D60_enqueue_path_request, Word, (Game &game, Ptr<Object_08B0CE24> self, Ptr<u8> name, Ptr<Object_08B10BB4_1> object)) {
    GT_FRAME(0x30u);
    if (object == 0u) {
        object = allocate_request(game);
        if (object == 0u) {
            return object;
        }
    } else {
        func_08B17A20(game, object);
    }
    object->request.node.f8.count = self;
    const u32 size = gt_libc_strlen(game, name) + 2u;
    const u32 buffer = func_08B17A88(game, size);
    func_08B17AE4(game, object, buffer);
    const Ptr<u8> text = func_08B17A98(game, buffer);
    put(game, frame.at(0u), text);
    put(game, frame.at(4u), size);
    put(game, frame.at(8u), 0u);
    *text = 0u;
    const Ptr<u8> found = skip_common_path_components(game, self->base_path, name);
    copy_normalized_path(game, frame.at(0u), found);
    func_08B17AA8(game, buffer);
    enqueue_request(game, self, object);
    return object;
}

// Checks the 0x40-byte key block of object (a0): reads it back, unfolds it, and compares its CRC and fields with what
// 0x08B136A8 derives from the object's id (virtual +0x24). Returns 1 when all match, else 0.
GT_FUNCTION(0x08B144F0u, is_key_block_valid, Word, (Game &game, Ptr<Object_08B0CE24> object)) {
    GT_FRAME(0x1D0u);
    GT_LOCAL(Object_08B33F44_6, local_0, 0u);
    const GuestResult both = call_virtual(game, object, 0x24u, {object});
    const u32 id_low = both.v0;
    const u32 id_high = both.v1;
    if (build_sealed_status_record(game, frame.at(8u), 0u, id_low, id_high) == 0u) {
        return 0u;
    }
    const u32 path = frame.at(0x120u);
    put(game, frame.at(0x124u), 0x80u);
    put(game, frame.at(0x120u), frame.at(0x12Cu));
    put(game, frame.at(0x128u), 0u);
    put8(game, frame.at(0x12Cu), 0u);
    const Ptr<Object_08B1262C> save_path = build_default_path(game, path);
    append_path_components(game, save_path, text_08CB4BF4);
    const u32 status = platform::getstat(game, word(game, frame.at(0x120u)), frame.at(0x48u));
    local_0.f0 = status;
    if (status != 0u) {
        return 0u;
    }
    const u32 length_high = word(game, frame.at(0x54u));
    if (signed_of(length_high) <= 0 && (length_high != 0u || word(game, frame.at(0x50u)) < 0x40u)) {
        return 0u;
    }
    const Ptr<Object_08B1262C> key_path = build_default_path(game, path);
    append_path_components(game, key_path, text_08CB4BE4);
    const u32 block = frame.at(0xDFu) & ~63u;
    const u32 read = read_file_at_offset(game, word(game, frame.at(0x120u)), 0u, 0u, 0u, block, 0x40u, &local_0);
    if (s32_at(game, address_of(local_0)) < 0 || read != 0x40u) {
        return 0u;
    }
    u32 key = 0xCCu;
    for (u32 i = 0u; i < 0x40u; ++i) {
        key ^= u8_at(game, block + i);
        put8(game, block + i, key);
    }
    xor_with_keystream(game, 0u, block, 0x40u);
    u32 crc = 0u;
    for (u32 i = 0u; i < 0x40u; ++i) {
        const u32 index = u8_at(game, block + i) ^ (crc >> 24);
        crc = table_crc_lookup[index] ^ (crc << 8);
    }
    if (crc != 0u || gt_libc_memcmp(game, frame.at(8u), block, 0x10u) != 0u ||
        gt_libc_memcmp(game, frame.at(0x18u), block + 0x10u, 0x10u) != 0u ||
        word(game, frame.at(0x28u)) != word(game, block + 0x20u) || word(game, frame.at(0x2Cu)) != word(game, block + 0x24u)) {
        return 0u;
    }
    const u32 expected_low = word(game, block + 0x28u);
    const u32 expected_high = word(game, block + 0x2Cu);
    const GuestResult both_2 = call_virtual(game, object, 0x24u, {object});
    return both_2.v0 == expected_low && both_2.v1 == expected_high ? 1u : 0u;
}

// Calls 0x08B154D4 with (1, 0xFFFF).
GT_FUNCTION(0x08B15518u, func_08B15518, Word, (Game &game)) {
    return init_or_delete_mutex(game, 1u, 0xFFFFu);
}

} // namespace gt::game
