// Functions that share the helpers of this file.
#include "gt/globals/08CCF.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Sets self's vtable (a0) to 0x08CCFA50, calls the destructor 0x08B0B0FC on self+0xC, then tail-calls
// 0x08A5BB5C(self) and returns its result.
GT_FUNCTION(0x089F0B80u, func_089F0B80, Word, (Game &game, Ptr<Object_089F09F4> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CCFA50;
    func_08B0B0FC(game);
    frame.close();
    return func_08A5BB5C(game, address_of(self->method_table));
}

// Calls 0x08AE34A8 on every node of the list at object (a0) +0x18; the next node is read before each call.
// Nodes with a negative word at +8 end the list. Returns the last call's v0/v1 pair, or for an empty list
// the ended flag in v0 and the first node in v1.
GT_FUNCTION(0x08AE3568u, free_all_voices, DoubleWord, (Game &game, Ptr<Object_08AE3568> object, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE34A8> first = object->first_voice;
    const bool first_ended = signed_of(first->f8) < 0;
    if (first_ended || first == 0u) return pair(first_ended ? 1u : 0u, first);
    Ptr<Object_08AE34A8> node = first;
    u64 result = 0u;
    while (node != 0u) {
        const Ptr<Object_08AE34A8> next = node->link;
        const bool next_ended = signed_of(next->f8) < 0;
        result = free_voice(game, node);
        node = next_ended ? nullptr : next;
    }
    return result;
}

// Initializes the object at self (a0): calls 0x08B28DCC(self), 0x08B1BB00(self+0x28) and 0x08B1BC10(self+0x78),
// clears the words at +0x84..+0x90, calls 0x08B1AFB8(self+0x98), then tail-calls 0x08B1AFF4(self+0x98, 0, 0x411A, 0).
GT_FUNCTION(0x08B1BFD8u, func_08B1BFD8, Void, (Game &game, Ptr<Object_08B1BFD8> self)) {
    GT_FRAME(0x10u);
    LightMutex_create(game, address_of(self->mutex));
    reset_ring_state_2(game, self + 0x28u);
    func_08B1BC10(game, self + 0x78u);
    put(game, self + 0x84u, 0u);
    put(game, self + 0x88u, 0u);
    put(game, self + 0x8Cu, 0u);
    put(game, self + 0x90u, 0u);
    func_08B1AFB8(game, self + 0x98u);
    frame.close();
    func_08B1AFF4(game, self + 0x98u, 0u, 0x411Au, 0u);
}

// Copies the 0x10-byte record at source (a2) into the one at record (a0): 0x08A6972C(record, a1) first, then the words
// at +0 and +4, the 0x08B88F44(record+0xC, source+8) copy, and the word at source+0xC into record+0x10.
GT_FUNCTION(0x08C2BB2Cu, construct_record_2, Void, (Game &game, Ptr<Object_08C2BB2C> record, Ptr<u32> extra, Ptr<Object_08C2BB2C_2> source)) {
    GT_FRAME(0x10u);
    Symbol_copy(game, address_of(record->symbol), extra);
    const u32 first = source->f0;
    const u32 second = source->f4;
    record->f4 = first;
    record->f8 = second;
    String_copy(game, record + 0xCu, address_of(source->string_value));
    const u32 tail_word = source->tail_word;
    put(game, record + 0x10u, tail_word);
}

// Fills count (a1) records of 0x70 bytes from record (a0): each non-null record becomes a copy of the 0x70-byte
// template at source (a2), copied 16 bytes at a time (the four words of a chunk are read before they are written).
GT_FUNCTION(0x08C4AE48u, fill_112_byte_records, Void, (Game &game, u32 record, u32 count, u32 source)) {
    if (count == 0u) return;
    for (u32 index = 0u; index != count; ++index, record += 0x70u) {
        if (record == 0u) continue;
        for (u32 block = 0u; block != 0x70u; block += 0x10u) {
            const u32 first = word(game, source + block);
            const u32 second = word(game, source + block + 4u);
            const u32 third = word(game, source + block + 8u);
            const u32 fourth = word(game, source + block + 12u);
            put(game, record + block, first);
            put(game, record + block + 4u, second);
            put(game, record + block + 8u, third);
            put(game, record + block + 12u, fourth);
        }
    }
}

// Fills count (a1) records of 0x70 bytes from dest (a0): each non-null record becomes a copy of the 0x70-byte
// template at source (a2), copied 16 bytes at a time (the four words of a chunk are read before they are written).
GT_FUNCTION(0x08C4B35Cu, fill_112_byte_records_2, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    if (count == 0u) return;
    for (u32 index = 0u; index != count; ++index, dest += 0x70u) {
        if (dest == 0u) continue;
        for (u32 block = 0u; block != 0x70u; block += 0x10u) {
            const u32 first = word(game, source + block);
            const u32 second = word(game, source + block + 4u);
            const u32 third = word(game, source + block + 8u);
            const u32 fourth = word(game, source + block + 12u);
            put(game, dest + block, first);
            put(game, dest + block + 4u, second);
            put(game, dest + block + 8u, third);
            put(game, dest + block + 12u, fourth);
        }
    }
}

} // namespace gt::game
