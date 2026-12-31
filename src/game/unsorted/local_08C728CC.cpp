// Functions that share the helpers of this file.
#include "gt/types/08B6.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

namespace {

namespace {

u32 ios_of(Game &game, u32 stream) { return stream + word(game, word(game, stream) - 0xCu); }

void set_bad(Game &game, u32 stream) {
    const u32 ios = ios_of(game, stream);
    (void)Ios_clear(game, ios, word(game, ios + 0x14u) | 1u);
}

// A frame of a size known only at run time, kept until the end of the body.
struct PaddingFrame {
    alignas(Frame) unsigned char storage[sizeof(Frame)];
    bool live = false;
    ~PaddingFrame() {
        if (live) reinterpret_cast<Frame *>(storage)->~Frame();
    }
    void emplace(Game &game, u32 bytes) {
        new (storage) Frame(game, bytes);
        live = true;
    }
    u32 at(u32 offset) const { return reinterpret_cast<const Frame *>(storage)->at(offset); }
};

} // namespace

} // namespace

// Formats and writes text to a stream, padding it to the stream's width, then flushes unit-buffered output on exit.
// Takes the stream and the optional text; returns the stream.
GT_FUNCTION(0x08C728CCu, insert_c_string, Word, (Game &game, Ptr<u32> stream, Ptr<u8> text)) {
    GT_FRAME(0x50u);
    const u32 sentry = frame.at(0u);
    PaddingFrame padding;

    (void)construct_stream_sentry(game, sentry, stream);
    catching(game, [&] {
        bool wrote = false;
        if (u8_at(game, sentry) != 0u && text != 0u) {
            const Ptr<Object_08B659B4> ios = ios_of(game, stream);
            const u32 width = ios->width;
            u32 count = gt_libc_strlen(game, text);
            if (static_cast<s32>(count) < static_cast<s32>(width)) {
                // A narrower text is padded to the width in a frame buffer.
                padding.emplace(game, (width + 0x1Eu) & ~0xFu);
                const u32 buffer = padding.at(0u);
                if (ios->has_fill == 0u) {
                    const u32 fill = func_08C5477C(game, ios, 0x20u);
                    ios->fill_char = fill;
                    ios->has_fill = 1u;
                }
                const u32 fill_byte = static_cast<u32>(ios->fill_char);
                (void)write_padded_number(game, ios, fill_byte, buffer, text, width, count, 0u);
                text = buffer;
                count = width;
            }
            const u32 buf = Ptr<Object_08C728CC_given>(ios_of(game, stream))->f78;
            const u32 written = call_virtual(game, buf, 0x30u, {buf, text, count}).v0;
            if (written != count) set_bad(game, stream);
            Ptr<Object_08C728CC_given_v2>(ios_of(game, stream))->f8 = 0u;
            wrote = true;
        }
        if (!wrote && text == 0u) set_bad(game, stream);
    }, [&](u32 exception) { mark_stream(game, stream, exception); });
    // The sentry's destructor: unit-buffered streams flush unless an exception is in flight.
    const Ptr<u32> owner = word(game, sentry + 4u);
    if ((Ptr<Object_08C728CC_given_v3>(ios_of(game, owner))->fC & 0x2000u) != 0u && has_uncaught_exception(game) == 0u) {
        const Ptr<Object_08C728CC_ios> ios = ios_of(game, word(game, sentry + 4u));
        const u32 buf = ios->f78;
        if (buf != 0u) {
            const u32 result = call_virtual(game, buf, 0x18u, {buf}).v0;
            if (result == 0xFFFFFFFFu) set_bad(game, word(game, sentry + 4u));
        }
    }
    return stream;
}

} // namespace gt::game
