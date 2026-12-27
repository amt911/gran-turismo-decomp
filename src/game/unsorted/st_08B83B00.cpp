// Structured rewrites of functions from 08B83B00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fills `count` bytes at `destination` with the byte `value` (nothing when count is 0); v0 is not touched.
GT_FUNCTION(0x08B83B00u, func_08B83B00, Void, (Game &game, Ptr<u8> destination, u32 value, u32 count)) {
    u32 done = 0u;
    if (count != 0u) {
        do {
            ++done;
            *destination = value;
            ++destination;
        } while (done < count);
    }
}

// Copies count (a1) 8-byte pairs from source (a2), always the same one, to destination (a0) onwards; a null destination
// slot is skipped. v0/v1 are left with the last pair copied, untouched when none was.
GT_FUNCTION(0x08B92B90u, func_08B92B90, Void, (Game &game, Ptr<Object_08B92B90> destination, u32 count, Ptr<Object_08B92B90_2> source)) {
    u32 copied = 0u;
    if (count != 0u) {
        do {
            ++copied;
            if (destination != 0u) {
                const u32 low = source->f0;
                const u32 high = source->f4;
                destination->f0 = low;
                destination->f4 = high;
            }
            ++destination;
        } while (count != copied);
    }
}

// Copies count (a1) 8-byte pairs from source (a2), always the same one, to destination (a0) onwards; a null destination
// slot is skipped. v0/v1 are left with the last pair copied, untouched when none was.
GT_FUNCTION(0x08B92BF8u, func_08B92BF8, Void, (Game &game, Ptr<Object_08B92BF8> destination, u32 count, Ptr<Object_08B92BF8_2> source)) {
    u32 copied = 0u;
    if (count != 0u) {
        do {
            ++copied;
            if (destination != 0u) {
                const u32 low = source->f0;
                const u32 high = source->f4;
                destination->f0 = low;
                destination->f4 = high;
            }
            ++destination;
        } while (count != copied);
    }
}

} // namespace gt::game
