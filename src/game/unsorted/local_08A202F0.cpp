// Functions that share the helpers of this file.
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Destructor of a 28-byte script value: sets its own table, releases the members, then the base table and frees it.
template <typename Release>
void delete_value28(Game &game, u32 object, u32 table, Release release_members) {
    put(game, object, table);
    {
        GT_FRAME(0x10u);
        release_members();
    }
    put(game, object, methods_08CD3638);
    free_memory_2(game, object);
}

// Moves the object of a temporary holder into the target holder and destroys the temporary.
u32 move_holder_359(Game &game, u32 target, u32 holder) {
    if (target != holder) gt_core_holder_reset(game, target, word(game, holder));
    return gt_core_holder_destroy(game, holder);
}

} // namespace

// Looks up an object with 0x08AC32A4, asks it for a flag through 0x08AC3360(object, key) (0 without an object) and stores a
// new boolean object holding it into the holder at target.
GT_FUNCTION(0x08A202F0u, get_flag_as_bool_object, Word, (Game &game, u32 target, Ptr<Object_08A202F0_1>, Ptr<Object_08A202F0_1>, u32 key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AC3360> found = func_08AC32A4(game);
    u32 flag = 0u;
    if (found != 0u) flag = get_flag_from_held_object(game, found, key);
    adhoc_new_bool_object(game, address_of(local_0), flag);
    return move_holder_359(game, target, address_of(local_0));
}

// Stores into the holder at target a new boolean object made from 0x08AC3308 of the object 0x08AC32A4 finds.
GT_FUNCTION(0x08A2055Cu, MSystemBGM_initialize, Word, (Game &game, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AC3308> found = func_08AC32A4(game);
    const u32 flag = ensure_member_thread_started(game, found);
    adhoc_new_bool_object(game, address_of(local_0), flag);
    return move_holder_359(game, target, address_of(local_0));
}

// Stores into the holder at target the object 0x08A983D8 makes from 0x08CF6ED8.
GT_FUNCTION(0x08A21A04u, MSoundEffect_getEffectCodeList, Word, (Game &game, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    func_08A983D8(game, &local_0, &g_empty_holder);
    return move_holder_359(game, target, address_of(local_0));
}

// Deletes a script value with members at +0x18, +0xC and +0x8.
GT_FUNCTION(0x08A654E4u, Class_08CD29A8_destroy_and_free, Void, (Game &game, Ptr<Object_08A62518> object)) {
    delete_value28(game, object, methods_08CD29A8, [&] {
        gt_core_holder_destroy(game, address_of(object->core_holder));
        destroy_symbol_vector(game, object + 0xCu);
        Symbol_release(game, address_of(object->symbol));
    });
}

// Deletes a script value with members at +0x18, +0x14 and +0x8.
GT_FUNCTION(0x08A658E4u, Class_08CD2A48_destroy_and_free, Void, (Game &game, Ptr<Object_08A625E8> object)) {
    delete_value28(game, object, methods_08CD2A48, [&] {
        Symbol_release(game, object + 0x18u);
        Symbol_release(game, object + 0x14u);
        destroy_symbol_vector(game, address_of(object->symbols));
    });
}

// Stream read into a buffer: copies the readable part of the stream's window (fill pointer +0x14, end +0x18), then passes one
// byte to the stream's vtable slot +0x34; a result of -1 ends it. Returns the number of bytes delivered.
GT_FUNCTION(0x08C73160u, Streambuf_xsputn, Word, (Game &game, Ptr<Object_08C5457C> stream, Ptr<u8> buffer, u32 count)) {
    GT_FRAME(0x30u);
    u32 total = 0u;
    if (static_cast<s32>(count) <= 0) return total;
    for (;;) {
        const Ptr<Object_0880D054_2> position = stream->write_position;
        const u32 available = stream->write_end - position;
        const u32 remaining = count - total;
        const Ptr<Object_08C73160_smaller> smaller = remaining < available ? frame.at(4u) : frame.at(0u);
        put(game, frame.at(0u), available);
        if (available != 0u) {
            put(game, frame.at(4u), remaining);
            const u32 chunk = smaller->f0;
            gt_libc_memcpy(game, position, buffer, chunk);
            total += chunk;
            stream->write_position = stream->write_position + chunk;
            buffer += chunk;
            if (static_cast<s32>(total) >= static_cast<s32>(count)) break;
        }
        const u32 byte = *buffer;
        ++buffer;
        if (call_virtual(game, stream, 0x34u, {stream, byte}).v0 == 0xFFFFFFFFu) break;
        total += 1u;
        if (static_cast<s32>(total) >= static_cast<s32>(count)) break;
    }
    return total;
}

// Stream write from a buffer, the mirror of 0x08C73160: copies into the stream's window (fill pointer +0x08, end +0x0C), then
// takes one byte from the vtable slot +0x28; a result of -1 ends it. Returns the number of bytes written.
GT_FUNCTION(0x08C7327Cu, Streambuf_xsgetn, Word, (Game &game, Ptr<Object_08C5457C> stream, Ptr<u8> buffer, u32 count)) {
    GT_FRAME(0x30u);
    u32 total = 0u;
    if (static_cast<s32>(count) <= 0) return total;
    for (;;) {
        const Ptr<Object_0880D054_2> position = stream->f8;
        const u32 available = stream->read_end - position;
        const u32 remaining = count - total;
        const Ptr<Object_08C7327C_smaller> smaller = remaining < available ? frame.at(4u) : frame.at(0u);
        put(game, frame.at(0u), available);
        if (available != 0u) {
            put(game, frame.at(4u), remaining);
            const u32 chunk = smaller->chunk_size;
            gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(buffer), address_of(position->buffer[0u]), chunk);
            total += chunk;
            stream->f8 = stream->f8 + chunk;
            buffer += chunk;
            if (static_cast<s32>(total) >= static_cast<s32>(count)) break;
        }
        const u32 result = call_virtual(game, stream, 0x28u, {stream}).v0;
        if (result == 0xFFFFFFFFu) break;
        *buffer = result;
        total += 1u;
        ++buffer;
        if (static_cast<s32>(total) >= static_cast<s32>(count)) break;
    }
    return total;
}

} // namespace gt::game
