// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

static float quiet_r2064(float value) { return float_of(bits_of(value) | 0x00400000u); }
static float add_r2064(float a, float b) { return std::isnan(a) ? quiet_r2064(a) : std::isnan(b) ? quiet_r2064(b) : a + b; }
static float mul_r2064(float a, float b) { return std::isnan(a) ? quiet_r2064(a) : std::isnan(b) ? quiet_r2064(b) : psp_mul(a, b); }

} // namespace

// Updates the two floats of `object` (a0) at +0xE4 / +0xE8 from a 4-float record at +0xA0 (the record 0x089AA48C or 0x089A3130(a1) returns,
// filled by 0x08969B98 when that is non-zero), moved halfway to the previous record; passes the new pair through 0x089A8A78 under
// the lock at 0x08CF4A2C.
GT_FUNCTION(0x089AAB80u, func_089AAB80, Void, (Game &game, u32 object, u32 aux)) {
    Frame frame(game, 0x30u);
    u32 result = func_089AA48C(game, object);
    if (aux != 0u) result = func_089A3130(game, aux);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    const u32 record = object + 0xA0u;
    if (result != 0u) {
        func_08969B98(game, result, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu));
    } else if (frame.at(0x10u) != record) {
        put_float(game, frame.at(0x1Cu), float_at(game, record + 0xCu));
        put_float(game, frame.at(0x10u), float_at(game, record));
        put_float(game, frame.at(0x14u), float_at(game, record + 4u));
        put_float(game, frame.at(0x18u), float_at(game, record + 8u));
    }
    const float half = float_of(0x3F000000u);
    const float y_new = add_r2064(float_at(game, frame.at(0x14u)), mul_r2064(float_at(game, frame.at(0x1Cu)), half));
    const float x_new = add_r2064(float_at(game, frame.at(0x10u)), mul_r2064(float_at(game, frame.at(0x18u)), half));
    put_float(game, frame.at(4u), y_new);
    put_float(game, frame.at(0u), x_new);
    func_089A8A78(game, object, frame.at(0u), frame.at(4u));
    gt_libc_page_heap_heap_lock(game, 0x08CF4A2Cu);
    const float fy = float_at(game, frame.at(4u));
    const float fx = float_at(game, frame.at(0u));
    put_float(game, object + 0xE8u, fy);
    put_float(game, object + 0xE4u, fx);
    gt_libc_page_heap_heap_unlock(game, 0x08CF4A2Cu);
}

// Moves the 0x20-byte elements from source up to self+4 down to destination (copying each with func_089641C4 and its +0x10 word),
// tells func_08B892A0 the final cursor and the old end, then shrinks the count at self+4 by the moved distance rounded down to 0x20.
GT_FUNCTION(0x08B895E0u, func_08B895E0, Void, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x40u);
    const s32 count = static_cast<s32>(word(game, self + 4u) - source) >> 5;
    u32 out = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i < count; ++i) {
            if (from != out) {
                func_089641C4(game, out, from);
                put(game, out + 0x10u, word(game, from + 0x10u));
            }
            from += 0x20u;
            out += 0x20u;
        }
    }
    func_08B892A0(game, out, word(game, self + 4u));
    const u32 size = word(game, self + 4u);
    put(game, self + 4u, size - ((source - destination) & ~31u));
}

} // namespace gt::game
