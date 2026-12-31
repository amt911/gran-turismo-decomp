// Structured rewrites of functions from 08B15EBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Allocates a 0x138-byte object (0x08B62344), builds it (0x08B15C84) and initialises it with self (0x08B0EA48); on success
// its +0x30 is 0x08B15AC8, byte +0x68 is 1 and +0x34 is 0, otherwise the object is released through virtual +4. v0 = the object or 0.
GT_FUNCTION(0x08B15EBCu, create_and_init_object, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B159BC> object = static_cast<u32>(operator_new(game, 0x138u));
    Class_08CD9088_construct(game, object);
    const u32 ok = func_08B0EA48(game, object, self);
    if (ok != 0u) {
        object->f30 = 0x08B15AC8u;
        object->f68 = 1u;
        object->f34 = 0u;
        return object;
    } else {
        if (object != 0u) call_virtual(game, object, 4u, {object});
        return 0u;
    }
}

// Constructor of the 0xA8-byte object self: runs the base 0x08B11830 with the same arguments, then stores the vtable
// 0x08CD90B8, a3 at +0x10 and a1 / a2 at +0xA0 / +0xA4. Returns the vtable address in v0.
GT_FUNCTION(0x08B165ACu, Class_08CD90B8_construct, Void, (Game &game, Ptr<Object_08B165AC> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x20u);
    Class_08CD7CA8_construct(game, pointer_cast<Object_08B11830>(self));
    self->f10 = third;
    self->method_table = methods_08CD90B8;
    self->fA0 = first;
    self->fA4 = second;
}

// Runs the base constructor 0x08B11830 on self, stores the vtable 0x08CD91C8 and tail-calls 0x08C4C82C on self+0xA0.
GT_FUNCTION(0x08B17C44u, Class_08CD91C8_construct_2, Void, (Game &game, Ptr<Object_08B179F0> self)) {
    {
        GT_FRAME(0x10u);
        Class_08CD7CA8_construct(game, pointer_cast<Object_08B11830>(self));
        self->method_table = methods_08CD91C8;
    }
    Class_08CD7C98_construct(game, address_of(self->fA0.method_table));
}

// Constructor: runs the base 0x08B26AD4, sets the vtable 0x08CD9270, builds the sub-object at +0x182C (0x08B28D34), copies
// source+0/+4 into +0x185C/+0x1860, clears the two 8-byte entries at +0x1864, sets byte +0x28, zeroes +0x1874, derives
// +0x1868/+0x1870 (the word at +0x1860 halved) and +0x186C (the base plus the second entry's); v0 ends as that sum.
GT_FUNCTION(0x08B17F30u, Class_08CD9270_construct, Word, (Game &game, Ptr<Object_08B17F30> self, Ptr<Object_08B17F30_1> source)) {
    GT_FRAME(0x10u);
    Class_08CD9648_construct_2(game, pointer_cast<Object_08B24DA4>(self));
    self->method_table = methods_08CD9270;
    RecursiveLock_reset(game, address_of(self->lock));
    self->lock.node.f0 = 0u;
    const Ptr<Object_08B17F30_cursor> entries = self + 0x1864u;
    self->lock.node.f8.count = source->f4;
    self->lock.node.f4 = source->f0;
    Ptr<Object_08B17F30_cursor> cursor = entries;
    for (u32 remaining = 2u; remaining != 0u; --remaining) {
        cursor->f0 = 0u;
        cursor->f4 = 0u;
        ++cursor;
    }
    const u32 half = self->lock.node.f8.count >> 1;
    self->f28 = 1u;
    put(game, self + 0x1874u, 0u);
    put(game, self + 0x1868u, half);
    put(game, self + 0x1870u, half);
    const u32 base = self->lock.node.f4;
    const u32 sum = base + entries->f4;
    put(game, self + 0x186Cu, sum);
    self->lock.node.f8.interrupt_state = base;
    return sum;
}

// Constructor: runs the base 0x08B26AD4, sets the vtable 0x08CD9270, builds the sub-object at +0x182C (0x08B28D34), copies
// source+0/+4 into +0x185C/+0x1860, clears the two 8-byte entries at +0x1864, sets byte +0x28, zeroes +0x1874, derives
// +0x1868/+0x1870 (the word at +0x1860 halved) and +0x186C (the base plus the second entry's); v0 ends as that sum.
GT_FUNCTION(0x08B18264u, Class_08CD9270_construct_2, Void, (Game &game, Ptr<Object_08B17F30> self, Ptr<Object_08B18264_1> source)) {
    GT_FRAME(0x10u);
    Class_08CD9648_construct_2(game, pointer_cast<Object_08B24DA4>(self));
    self->method_table = methods_08CD9270;
    RecursiveLock_reset(game, address_of(self->lock));
    self->lock.node.f0 = 0u;
    const Ptr<Object_08B17F30_cursor> entries = self + 0x1864u;
    self->lock.node.f8.count = source->f4;
    self->lock.node.f4 = source->f0;
    Ptr<Object_08B17F30_cursor> cursor = entries;
    for (u32 remaining = 2u; remaining != 0u; --remaining) {
        cursor->f0 = 0u;
        cursor->f4 = 0u;
        ++cursor;
    }
    const u32 half = self->lock.node.f8.count >> 1;
    self->f28 = 1u;
    put(game, self + 0x1874u, 0u);
    put(game, self + 0x1868u, half);
    put(game, self + 0x1870u, half);
    const u32 base = self->lock.node.f4;
    const u32 sum = base + entries->f4;
    put(game, self + 0x186Cu, sum);
    self->lock.node.f8.interrupt_state = base;
}

// Fills the 0x20-byte record a0 for the path a1: after 0x08B0CE58, platform::getstat stats the path into a frame block (mode at +0,
// 64-bit size at +8/+0xC). A negative status stores 0x08B1830C(status) at +0 and ends. Otherwise the record gets kind at +4
// (0 on an error, 3 for a FIFO, 1 for a directory or a short file, 2 for a recognised header), flag at +8 (1 for a header),
// value at +0x10 (negated second header word), 0 at +0x14, size at +0x18/+0x1C and 0 at +0. v0 = the record.
GT_FUNCTION(0x08B1837Cu, read_file_info, Void, (Game &game, Ptr<Object_08B1837C> record, Ptr<u8> path)) {
    GT_FRAME(0x100u);
    reset_fields_and_records(game, pointer_cast<Object_08B0CE58>(record));
    const s32 status = platform::getstat(game, path, frame.at(0u));
    u32 size_low = word(game, frame.at(8u));
    u32 size_high = word(game, frame.at(0xCu));
    u32 value = size_low;
    u32 kind;
    u32 flag;
    if (status != 0) {
        if (status < 0) {
            const u32 error = classify_status_code(game, status);
            record->error = error;
            return;
        }
        kind = 0u;
        flag = 0u;
    } else if ((word(game, frame.at(0u)) & 0xF000u) == 0x1000u) {
        kind = 3u;
        flag = 0u;
    } else if ((static_cast<s32>(size_high) <= 0 && size_high != 0u) || (size_high == 0u && size_low < 9u)) {
        kind = 1u;
        flag = 0u;
    } else {
        kind = 1u;
        flag = 0u;
        const u32 descriptor = open_tracked_file(game, path, 1u, 0u);
        const u32 buffer = (frame.at(0x97u)) & ~0x3Fu;
        if (static_cast<s32>(descriptor) < 0) {
            size_low = word(game, frame.at(8u));
            size_high = word(game, frame.at(0xCu));
        } else {
            bool recognised = false;
            if (read_file_3(game, descriptor, buffer, 8u) == 8u) {
                const u32 first = unaligned_word(game, buffer);
                if (first == 0xFFF7EEC5u || first == 0xFEFDDB45u) {
                    const u32 second = unaligned_word(game, buffer + 4u);
                    value = 0u - second;
                    recognised = true;
                }
            }
            close_handle_with_retry(game, descriptor);
            size_low = word(game, frame.at(8u));
            if (recognised) {
                kind = 2u;
                flag = 1u;
            }
            size_high = word(game, frame.at(0xCu));
        }
    }
    record->kind = kind;
    record->f8 = flag;
    record->f10 = value;
    record->f14 = 0u;
    record->size_low = size_low;
    record->size_high = size_high;
    record->error = 0u;
}

} // namespace gt::game
