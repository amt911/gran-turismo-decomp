// Structured rewrites of functions from 08AC2910 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CFF.hpp"
#include "gt/types/08AC.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Stores the byte value at *out, calls 0x08AC287C(owner, out); when that returns 0, calls 0x08AC2894(owner) and stores its
// byte at *out. Returns 1 when the second call ran, else 0.
GT_FUNCTION(0x08AC2910u, store_value_with_fallback, Void, (Game &game, u32 owner, Ptr<u8> out, u32 value)) {
    GT_FRAME(0x10u);
    *out = value;
    if (func_08AC287C(game, owner) == 0u) {
        const u32 answer = has_nonzero_target_word(game, owner);
        *out = answer;
    }
}

// Stores the halfword value at *out, calls 0x08AC287C(owner, out); when that returns 1, calls 0x08AC28B8(owner, 0) and
// stores the halfword at *out. Returns 1 when the second call ran, else 0.
GT_FUNCTION(0x08AC29DCu, read_halfword_or_default, Word, (Game &game, u32 owner, Ptr<u16> out, u32 value)) {
    GT_FRAME(0x10u);
    *out = value;
    if (func_08AC287C(game, owner) == 1u) {
        const u32 answer = func_08AC28B8(game, owner);
        *out = answer;
        return 1u;
    } else {
        return 0u;
    }
}

// Stores the float f12 at *out, calls 0x08AC287C(owner, out); when that returns 3, calls 0x08AC28E8(owner, 0) and stores
// its float result at *out. Returns 1 when the second call ran, else 0.
GT_FUNCTION(0x08AC2A34u, read_float_or_default, Word, (Game &game, u32 owner, Ptr<float> out, float value)) {
    GT_FRAME(0x10u);
    *out = value;
    if (func_08AC287C(game, owner) == 3u) {
        *out = func_08AC28E8(game, owner);
        return 1u;
    } else {
        return 0u;
    }
}

// Calls slot 0x5C of the singleton object's vtable with (singleton, argument). Returns 0 when the singleton word is null.
GT_FUNCTION(0x08AC2BACu, call_global_virtual_with_value, Void, (Game &game, u32 value)) {
    const Ptr<Object_08AC2BAC_instance> instance = g_08CFFCA0;
    if (instance == 0u) return;
    const Ptr<Object_08AC2BAC_table> table = instance->method_table;
    call_address(game, table->callback, {instance, value});
}

// Initialises the 12-byte header at object (words -1, -1, 0) and tail-calls guest::memset(object + 12, 0, 0x180).
GT_FUNCTION(0x08AC2C94u, reset_header_and_clear_body, Word, (Game &game, Ptr<Object_08AC2C94> object)) {
    object->f0 = 0xFFFFFFFFu;
    object->f4 = 0xFFFFFFFFu;
    object->f8 = 0u;
    return gt_libc_memset(game, address_of(object->fC), 0u, 0x180u);
}

// Initialises the 12-byte header at object (words -1, -1, 0) and tail-calls guest::memset(object + 12, 0, 0x180).
GT_FUNCTION(0x08AC2CB8u, reset_header_and_clear_body_alt, Void, (Game &game, Ptr<Object_08AC2CB8> object)) {
    object->f0 = 0xFFFFFFFFu;
    object->f4 = 0xFFFFFFFFu;
    object->f8 = 0u;
    gt_libc_memset(game, address_of(object->body), 0u, 0x180u);
}

// Takes the s32 handle at *holder: a negative one is returned unchanged; otherwise it is cleared to -1 and
// platform::dclose(handle) is tail-called.
GT_FUNCTION(0x08AC2CDCu, close_directory_handle, Word, (Game &game, Ptr<Object_08AC2CDC> holder)) {
    const u32 handle = holder->directory_handle;
    if (signed_of(holder->directory_handle) < 0) return handle;
    holder->directory_handle = 0xFFFFFFFFu;
    return platform::dclose(game, handle);
}

// When holder+4 is null returns it; otherwise tail-calls slot 0x34 of holder[0]'s vtable with (holder[0], holder[4]).
GT_FUNCTION(0x08AC2F90u, set_handle_float, Void, (Game &game, Ptr<Object_08AC2F90> holder, float f0)) {
    const u32 child = holder->f4;
    if (child == 0u) return;
    const Ptr<Object_08AC2F90_object> object = holder->f0;
    const Ptr<Object_08AC2F90_table> table = object->method_table;
    call_address(game, table->callback, {object, child}, {f0});
}

// Copies the 0x120-byte block at base + 0xC94 to destination when length >= 0x118, word-wise when both are aligned, else
// byte-wise. Returns 1 when copied, else 0.
GT_FUNCTION(0x08AC3490u, copy_block_if_fits, Word, (Game &game, Ptr<Object_08AC3490> base, Ptr<Object_08AC3490_1> destination, u32 length)) {
    if (signed_of(length) < 0x118) {
        return 0u;
    }
    const Ptr<Object_08AC3490_end> end = address_of(base->block_end);
    Ptr<Object_08AC3490_in> in = address_of(base->block_start);
    Ptr<Object_08AC3490_1> out = destination;
    if (((in | out) & 3u) == 0u) {
        do {
            const u32 w0 = in->f0;
            const u32 w1 = in->f4;
            const u32 w2 = in->f8;
            const u32 w3 = in->fC;
            out->f0 = w0;
            out->f4 = w1;
            out->f8 = w2;
            out->fC = w3;
            ++in;
            ++out;
        } while (in != end);
        out->f0 = end->f0;
        out->f4 = end->f4;
    } else {
        do {
            const u32 w0 = in->f0;
            const u32 w1 = in->f4;
            const u32 w2 = in->f8;
            const u32 w3 = in->fC;
            put_unaligned(game, out, w0);
            put_unaligned(game, out + 4u, w1);
            put_unaligned(game, out + 8u, w2);
            put_unaligned(game, out + 0xCu, w3);
            ++in;
            ++out;
        } while (in != end);
        put_unaligned(game, out, end->f0);
        put_unaligned(game, out + 4u, end->f4);
    }
    return 1u;
}

// Tail-calls 0x08AC46B8(1, 0xFFFF).
GT_FUNCTION(0x08AC476Cu, func_08AC476C, Word, (Game &game)) {
    return manage_three_script_objects(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AC46B8(0, 0xFFFF).
GT_FUNCTION(0x08AC4778u, func_08AC4778, Word, (Game &game)) {
    return manage_three_script_objects(game, 0u, 0xFFFFu);
}

} // namespace gt::game
