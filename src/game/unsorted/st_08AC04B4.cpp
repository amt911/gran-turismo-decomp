// Structured rewrites of functions from 08AC04B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Prepares a request for (kind, key) on this (self), giving its handler the flag and the request the extra source; does nothing more when it has no handler.
GT_FUNCTION(0x08AC04B4u, start_keyed_request, Void, (Game &game, Ptr<Object_08AC032C> self, u32 kind, u32 key, u32 flag_argument, Ptr<Object_08AC04B4_4> source)) {
    const u32 flag = flag_argument & 0xFFu;
    self->fC = 0u;
    self->fD = 0u;
    GT_FRAME(0x20u);
    const Ptr<Object_08AC0248_1> request = func_08B0EA48(game, 0u, key);
    if (request == 0u) {
        self->request = request;
        return;
    }
    self->request = request;
    const Ptr<Object_08C3C65C> handler = word(game, request + 84u);
    if (handler == 0u) {
        func_08B0EA58(game, request);
        self->request = 0u;
        return;
    }
    handler->flags = flag;
    put8(game, self->request + 104u, 1u);
    put(game, self->request + 124u, kind);
    set_optional_three_words(game, self->request, source);
    call_virtual(game, self, 0x8u, {self, 1u});
    self->fE = 1u;
}

// Stores the request value from first/flag at this+0x1C (via 08B1554C or 08B0C650) and returns whether it is non-negative.
GT_FUNCTION(0x08AC0584u, read_member_sized_data, Void, (Game &game, Ptr<Object_08AC032C> self, Ptr<u32> first, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_08AC0584_object> object = self->f18;
    const u32 field = object->f14->fC;
    if (flag != 0u) {
        self->f1C = read_in_aligned_chunks(game, object->f0, first, field);
    } else {
        put(game, frame.at(0u), first);
        put(game, frame.at(4u), field);
        self->f1C = forward_value_with_flag(game, object->f0, frame.at(0u));
    }
}

// Opens a voice for (first, key) on `self`; sets it up or releases it, then tail-calls the stream's +8.
GT_FUNCTION(0x08AC0764u, start_voice, Word, (Game &game, Ptr<Object_088AFBA4> self, u32 first, u32 key, u32 option, Ptr<Object_08AC04B4_4> source, u32 setting)) {
    const u32 option_byte = option & 0xFFu;
    self->shutdown_flag = 0u;
    self->fD = 0u;
    {
        GT_FRAME(0x20u);
        const u32 opened = call_virtual(game, self, 0x14u, {self, first, key, option}).v0;
        const Ptr<Object_08AC0248_1> stream = create_and_open_object(game, key, opened, self);
        Ptr<Object_08AC0248_1> result = stream;
        if (stream == 0u) {
            self->child = stream;
            return result;
        }
        self->child = stream;
        const Ptr<Object_08C3C65C> voice = word(game, stream + 84u);
        if (voice == 0u) {
            result = func_08B0EA58(game, stream);
            self->child = 0u;
            return result;
        }
        voice->flags = option_byte;
        put(game, self->child + 124u, first);
        set_optional_three_words(game, self->child, source);
        call_virtual(game, self, 0x8u, {self, 0u});
        self->voice_active = 1u;
        call_virtual(game, self, 0xCu, {self, setting});
    }
    const Ptr<Object_08AC0248_1> stream = self->child;
    return call_slot(game, stream, 8u, {stream}).v0;
}

// Calls 08AC0A14 with a 16-byte block on the stack: two zeroes, then the two words of the pair.
GT_FUNCTION(0x08AC0A44u, submit_request_with_end_pair, Word, (Game &game, u32 first, Ptr<Object_08AC04B4_4> second, u32 third, Ptr<Object_08AC0A44_3> pair, u32 flag_argument)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AC0880_2, block, 0u);
    const u32 flags = flag_argument & 0xFFu;
    block.upper_second = pair->f4;
    block.upper_first = pair->f0;
    block.lower_first = 0u;
    block.lower_second = 0u;
    return submit_global_request(game, first, second, third, &block, flags);
}

// Calls 08AC0A14 with zero as its second argument and the low byte of the flag.
GT_FUNCTION(0x08AC0AACu, func_08AC0AAC, Word, (Game &game, u32 first, u32 second, Ptr<Object_08AC0880_2> block, u32 flag_argument)) {
    return submit_global_request(game, first, 0u, second, block, flag_argument & 0xFFu);
}

// Calls 08AC0A14 with a 16-byte block on the stack: the two words of the pair, then two zeroes.
GT_FUNCTION(0x08AC0BB8u, submit_request_with_start_pair, Word, (Game &game, u32 first, Ptr<Object_08AC04B4_4> second, u32 third, Ptr<Object_08AC0BB8_3> pair, u32 flag_argument)) {
    GT_FRAME(0x20u);
    const u32 flags = flag_argument & 0xFFu;
    GT_LOCAL(Object_08AC0880_2, block, 0u);
    block.lower_second = pair->f4;
    block.lower_first = pair->f0;
    block.upper_first = 0u;
    block.upper_second = 0u;
    return submit_global_request(game, first, second, third, &block, flags);
}

// Builds a 16-byte block from the pair `source` (at +8/+0xC, zeros at +0/+4) and calls 08AC0F08 with it.
GT_FUNCTION(0x08AC1028u, submit_request_with_trailing_pair, Word, (Game &game, Ptr<Object_08AC0248_1> self, u32 first, Ptr<Object_08AC04B4_4> value, u32 pair, Ptr<Object_08AC1028_4> source, u32 flags)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AC0880_2, block, 0u);
    block.upper_second = source->f4;
    block.upper_first = source->f0;
    block.lower_first = 0u;
    block.lower_second = 0u;
    return submit_request(game, self, first, value, pair, &block, flags & 0xFFu);
}

// Tail-calls 08AC0F08 with a zero third argument and the low byte of `flags`.
GT_FUNCTION(0x08AC1060u, func_08AC1060, Word, (Game &game, Ptr<Object_08AC0248_1> self, u32 first, u32 pair, Ptr<Object_08AC0880_2> block, u32 flags)) {
    return submit_request(game, self, first, 0u, pair, block, flags & 0xFFu);
}

// Builds a zero 16-byte block and calls 08AC0F08 with it.
GT_FUNCTION(0x08AC10FCu, submit_request_with_zero_block, Word, (Game &game, Ptr<Object_08AC0248_1> self, u32 first, Ptr<Object_08AC04B4_4> value, u32 pair, u32 flags)) {
    GT_FRAME(0x20u);
    const u32 flag = flags & 0xFFu;
    GT_LOCAL(Object_08AC0880_2, block, 0u);
    block.lower_first = 0u;
    block.lower_second = 0u;
    block.upper_first = 0u;
    block.upper_second = 0u;
    return submit_request(game, self, first, value, pair, &block, flag);
}

// Builds a 16-byte block from the pair `source` (at +0/+4, zeros at +8/+0xC) and calls 08AC0F08 with it.
GT_FUNCTION(0x08AC1164u, submit_request_with_leading_pair, Word, (Game &game, Ptr<Object_08AC0248_1> self, u32 first, Ptr<Object_08AC04B4_4> value, u32 pair, Ptr<Object_08AC1164_4> source, u32 flags)) {
    GT_FRAME(0x20u);
    const u32 flag = flags & 0xFFu;
    GT_LOCAL(Object_08AC0880_2, block, 0u);
    block.lower_second = source->f4;
    block.lower_first = source->f0;
    block.upper_first = 0u;
    block.upper_second = 0u;
    return submit_request(game, self, first, value, pair, &block, flag);
}

// Calls 08AC1060 with a 16-byte block on the stack: two zeroes, then the two words of the pair.
GT_FUNCTION(0x08AC11E4u, forward_with_pair_in_high_half, Word, (Game &game, Ptr<Object_08AC0248_1> self, u32 first, u32 second, Ptr<Object_08AC11E4_3> pair, u32 flag_argument)) {
    GT_FRAME(0x20u);
    const u32 flags = flag_argument & 0xFFu;
    GT_LOCAL(Object_08AC0880_2, block, 0u);
    block.upper_second = pair->f4;
    block.upper_first = pair->f0;
    block.lower_first = 0u;
    block.lower_second = 0u;
    return func_08AC1060(game, self, first, second, &block, flags);
}

// Calls 08AC0F08 with a zeroed pair and a 16-byte block on the stack: two zeroes, then the two words of the pair.
GT_FUNCTION(0x08AC121Cu, submit_unpaired_with_trailing_pair, Word, (Game &game, Ptr<Object_08AC0248_1> self, u32 first, Ptr<Object_08AC04B4_4> value, Ptr<Object_08AC121C_3> pair, u32 flag_argument)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AC0F08_3, zero_pair, 0u);
    GT_LOCAL(Object_08AC0880_2, block, 8u);
    const u32 flag = flag_argument & 0xFFu;
    block.upper_first = pair->f0;
    block.upper_second = pair->f4;
    zero_pair.low = 0u;
    zero_pair.high = 0u;
    block.lower_first = 0u;
    block.lower_second = 0u;
    return submit_request(game, self, first, value, &zero_pair, &block, flag);
}

} // namespace gt::game
