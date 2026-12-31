// Functions that share the helpers of this file.
#include "gt/types/08C7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The ios part of a stream: the offset to the virtual base is in the table, at -0xC.
static u32 ios_of_r3095(Game &game, u32 stream) { return stream + word(game, word(game, stream) - 0xCu); }

} // namespace

// Stream insertion of a number: stream, value (low, high words) formatted by the num_put facet at ios+0x80 (virtual +0x14, or +0x18
// for oct and hex). A guard object at sp+0x20 brackets the output, and unit-buffered streams are synced afterwards. Returns the stream.
GT_FUNCTION(0x08C7125Cu, write_int64_to_stream, Word, (Game &game, Ptr<u32> stream, u32, u32 value_low, u32 value_high)) {
    VisibleRegisters visible(game);
    Frame frame(game, 0x60u);
    const Saved saved(game, frame, {{17u, 0x44u}, {19u, 0x4Cu}, {18u, 0x48u}, {31u, 0x50u}, {16u, 0x40u}});
    visible.set(1u, stream);
    visible.set(3u, value_high);
    visible.set(2u, value_low);
    construct_stream_sentry(game, frame.at(0x20u), stream);
    const bool entered = u8_at(game, frame.at(0x20u)) != 0u;
    Ptr<u32> guarded = word(game, frame.at(0x24u));

    if (entered) {
        catching(game, [&]() {
            const Ptr<Object_08C7125C_fill_ios> fill_ios = ios_of_r3095(game, stream);
            visible.set(0u, fill_ios);
            if (fill_ios->f75 == 0u) {
                const u32 widened = func_08C5477C(game, fill_ios, 0x20u);
                fill_ios->f74 = widened;
                fill_ios->f75 = 1u;
            }
            const Ptr<Object_08C7125C_ios> ios = ios_of_r3095(game, stream);
            const u32 fill = static_cast<u32>(fill_ios->f74);
            const u32 base = ios->fC & 0x4Au;
            const Ptr<Object_08C7125C_facet> facet = ios->f80;
            if (facet == 0u) {
                func_08B5A9FC(game);
                begin_catch(game, later_argument(game, 0u));  // a0 as func_08B5A9FC leaves it
                const Ptr<Object_08C7125C_state_ios> state_ios = ios_of_r3095(game, stream);
                const u32 state = state_ios->f14 | 1u;
                const u32 pending = state_ios->f10 & 1u;
                state_ios->f14 = state;
                if (pending == 0u) {
                    end_catch(game);
                    guarded = word(game, frame.at(0x24u));
                } else {
                    throw_again(game);
                    for (;;) {
                        if (has_uncaught_exception(game) == 0u) {
                            const Ptr<u32> again = word(game, frame.at(0x24u));
                            const u32 buffer = Ptr<Object_08C7125C_given>(ios_of_r3095(game, again))->f78;
                            if (buffer != 0u && call_virtual(game, buffer, 0x18u, {buffer}).v0 == 0xFFFFFFFFu) {
                                const Ptr<Object_08C7125C_last> last = ios_of_r3095(game, word(game, frame.at(0x24u)));
                                Ios_clear(game, pointer_cast<Object_08C54CFC>(last), last->f14 | 1u);
                            }
                        }
                        func_08B75710(game, fill_ios);
                        throw_again(game);
                    }
                }
            } else {
                const bool unsigned_form = base == 0x40u || base == 8u;
                const u32 request = frame.at(unsigned_form ? 0x18u : 0x08u);
                const u32 buffer = ios->f78;
                const u32 table = facet->f0;
                put8(game, request + 4u, buffer == 0u ? 1u : 0u);
                put(game, request, buffer);
                const u32 method = word(game, table + (unsigned_form ? 0x18u : 0x14u));
                high_word_before(game, buffer);
                const GuestResult written = call_pointer(game, method, {facet, request, ios, fill, value_low, value_high});
                put(game, frame.at(0x34u), written.v1);
                const u32 failed = u8_at(game, frame.at(0x34u));
                put(game, frame.at(unsigned_form ? 0x10u : 0x00u), written.v0);
                put(game, frame.at(0x30u), written.v0);
                put8(game, frame.at(unsigned_form ? 0x14u : 0x04u), failed);
                if (failed != 0u) {
                    const Ptr<Object_08C7125C_state_ios_v2> state_ios = ios_of_r3095(game, stream);
                    Ios_clear(game, pointer_cast<Object_08C54CFC>(state_ios), state_ios->f14 | 1u);
                }
                guarded = word(game, frame.at(0x24u));
            }
        }, [&](u32 exception) {
            mark_stream(game, stream, exception);
            guarded = word(game, frame.at(0x24u));
        });
    }

    if ((Ptr<Object_08C7125C_given_v2>(ios_of_r3095(game, guarded))->fC & 0x2000u) != 0u && has_uncaught_exception(game) == 0u) {
        const Ptr<u32> flushed = word(game, frame.at(0x24u));
        const u32 buffer = Ptr<Object_08C7125C_given_v3>(ios_of_r3095(game, flushed))->f78;
        if (buffer != 0u && call_virtual(game, buffer, 0x18u, {buffer}).v0 == 0xFFFFFFFFu) {
            const Ptr<Object_08C7125C_state_ios_v3> state_ios = ios_of_r3095(game, word(game, frame.at(0x24u)));
            Ios_clear(game, pointer_cast<Object_08C54CFC>(state_ios), state_ios->f14 | 1u);
        }
    }
    return stream;
}

} // namespace gt::game
