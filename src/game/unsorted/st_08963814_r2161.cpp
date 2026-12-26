// Structured rewrites of functions from 08963814 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (a0 = self, a1 = stream): reads a text (string) from the stream through its virtual +8 (vtable = *stream), drops the
// temporary text, and stores at self + 0x70 the float 1.0f when the text word at frame+4 is zero, else 0.0f.
GT_FUNCTION(0x0898564Cu, func_0898564C, Word, (Game &game, u32 self, u32 stream)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(4u);
    const u32 text_object = frame.at(8u);
    const u32 data = frame.at(0xCu);
    put(game, data, 0x08D74FD0u + 0xCu);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), text);
    put(game, text_object, 0x08CCD978u);
    call_virtual(game, stream, 8u, {stream, text_object});
    const u32 payload = word(game, data);
    put(game, text_object, 0x08CCD990u);
    const u32 owner = payload - 0xCu;
    if (owner != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, payload - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, owner);
        }
    }
    const u32 flag = word(game, text);
    const float value = flag == 0u ? 1.0f : 0.0f;
    put_float(game, self + 0x70u, value);
    return flag;
}

// Sets the object (a1) up from the settings (a0), the source (a2, width/height at +0x18/+0x1C) and an extra argument (a3):
// computes the rectangle in the frame, calls the virtual +0x110, copies flags, positions and the source pointer, then
// runs 0x089A932C, 0x089A8C24 and the virtual +0x114. Returns the last callee's v0.
GT_FUNCTION(0x089E02C4u, func_089E02C4, Void, (Game &game, u32 settings, u32 object, u32 source, u32 extra)) {
    Frame frame(game, 0x50u);
    const float width = float_at(game, source + 0x18u);
    const float height = float_at(game, source + 0x1Cu);
    const float first = func_089A8B68(game, object);
    const float second = func_089A8B80(game, object);
    const float left = width * float_at(game, settings + 0x1E8u);
    const float bottom = height * float_at(game, settings + 0x1FCu);
    const float right = width * float_at(game, settings + 0x1F8u);
    const float top = height * float_at(game, settings + 0x1ECu);
    put_float(game, frame.at(0x10u), left);
    put_float(game, frame.at(0x1Cu), bottom);
    put_float(game, frame.at(0xCu), second);
    put_float(game, frame.at(8u), first);
    put_float(game, frame.at(0x14u), top);
    put_float(game, frame.at(0x18u), right);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    call_virtual(game, object, 0x110u, {object, extra});
    put8(game, object + 0x118u, 1u);
    const u32 flags = word(game, settings + 0x1B0u);
    put8(game, object + 0x150u, bit_field(flags, 7u, 1u));
    put8(game, object + 0x151u, bit_field(flags, 8u, 1u));
    put8(game, object + 0x152u, bit_field(flags, 9u, 1u));
    func_089641C4(game, object + 0x160u, settings + 0x1C0u);
    put_float(game, object + 0x170u, float_at(game, settings + 0x1E0u));
    put(game, object + 0x11Cu, source);
    put_float(game, object + 0x174u, float_at(game, settings + 0x1E4u));
    func_089A932C(game, object, frame.at(0u), frame.at(0x10u));
    func_089A8C24(game, object);
    call_virtual(game, object, 0x114u, {object});
}

} // namespace gt::game
