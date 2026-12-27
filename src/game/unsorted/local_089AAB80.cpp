// Functions that share the helpers of this file.
#include "gt/types/089A.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x089AAB80u, func_089AAB80, Void, (Game &game, Ptr<Object_089AA48C> object, Ptr<Object_08968668> aux)) {
    Frame frame(game, 0x30u);
    u32 result = func_089AA48C(game, object);
    if (aux != 0u) result = func_089A3130(game, aux);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    const Ptr<Vector4> record = address_of(object->fA0);
    if (result != 0u) {
        func_08969B98(game, result, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu));
    } else if (frame.at(0x10u) != record) {
        put_float(game, frame.at(0x1Cu), record->w);
        put_float(game, frame.at(0x10u), record->x);
        put_float(game, frame.at(0x14u), record->y);
        put_float(game, frame.at(0x18u), record->z);
    }
    const float half = float_of(0x3F000000u);
    const float y_new = add_r2064(float_at(game, frame.at(0x14u)), mul_r2064(float_at(game, frame.at(0x1Cu)), half));
    const float x_new = add_r2064(float_at(game, frame.at(0x10u)), mul_r2064(float_at(game, frame.at(0x18u)), half));
    put_float(game, frame.at(4u), y_new);
    put_float(game, frame.at(0u), x_new);
    func_089A8A78(game, pointer_cast<Object_08809BB0_1>(object), frame.at(0u), frame.at(4u));
    gt_libc_page_heap_heap_lock(game, 0x08CF4A2Cu);
    const float fy = float_at(game, frame.at(4u));
    const float fx = float_at(game, frame.at(0u));
    object->fE8 = fy;
    object->fE4 = fx;
    gt_libc_page_heap_heap_unlock(game, 0x08CF4A2Cu);
}

// Moves the 0x20-byte elements from source up to self+4 down to destination (copying each with func_089641C4 and its +0x10 word),
// tells func_08B892A0 the final cursor and the old end, then shrinks the count at self+4 by the moved distance rounded down to 0x20.
GT_FUNCTION(0x08B895E0u, func_08B895E0, Void, (Game &game, Ptr<Object_08B893E8> self, Ptr<Object_08B892A0> destination, Ptr<Object_08B892A0_1> source)) {
    Frame frame(game, 0x40u);
    const s32 count = static_cast<s32>(self->f4 - source) >> 5;
    Ptr<Object_08B892A0> out = destination;
    if (count > 0) {
        Ptr<Object_08B892A0_1> from = source;
        for (s32 i = 0; i < count; ++i) {
            if (from != out) {
                func_089641C4(game, out, from);
                out->f10 = from->f10;
            }
            ++from;
            ++out;
        }
    }
    func_08B892A0(game, out, self->f4);
    const Ptr<Object_08B892A0_1> size = self->f4;
    self->f4 = size - ((source - destination) & ~31u);
}

} // namespace gt::game
