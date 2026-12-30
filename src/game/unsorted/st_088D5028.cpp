// Structured rewrites of functions from 088D5028 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D5028 {

using namespace gt::game::structured;

namespace {

// Copies `size` bytes from `source` to `destination`; each 0x10-byte chunk is moved as four words, unaligned.
static void copy_words_r380(Runtime &rt, u32 destination, u32 source, u32 size) {
    u32 out = destination;
    for (u32 in = source; in != source + size; in += 0x10u) {
        const u32 first = word(rt, in);
        const u32 second = word(rt, in + 4u);
        const u32 third = word(rt, in + 8u);
        const u32 fourth = word(rt, in + 0xCu);
        if (((in | out) & 3u) != 0u) {
            put_unaligned(rt, out, first);
            put_unaligned(rt, out + 4u, second);
            put_unaligned(rt, out + 8u, third);
            put_unaligned(rt, out + 0xCu, fourth);
        } else {
            put(rt, out, first);
            put(rt, out + 4u, second);
            put(rt, out + 8u, third);
            put(rt, out + 0xCu, fourth);
        }
        out += 0x10u;
    }
}

} // namespace

} // namespace st_088D5028
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088D5028;

// (self) -> float: 0 unless self->+0x14 is set and the byte at self+0x1E is non-zero; then 0x088FE518(inner), and when
// that is non-zero its result is tail-called into 0x088FB028 (otherwise 0 in f0 and v0).
GT_FUNCTION(0x088DA460u, get_course_length, Float, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088CEF14_4> inner = word(game, self + 0x14u);
    if (inner == 0u) return 0.0f;
    if (u8_at(game, self + 0x1Eu) == 0u) {
        return 0.0f;
    }
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_088FE518(game, pointer_cast<Object_088FE518>(inner));
    }
    if (object == 0u) {
        return 0.0f;
    }
    return get_first_header_float(game, object);
}

} // namespace gt::game
