// Functions that share the helpers of this file.
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one use of the reference-counted string whose text pointer is at `holder`; the shared empty string is left alone.
void release_string(Game &game, u32 holder) {
    const u32 text = word(game, holder);
    const u32 block = text - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, block);
}

} // namespace

// Writes to `out` the colour name: looks up the holder for `source`, converts its object to text and assigns that to `out`.
GT_FUNCTION(0x08855B74u, MCarParameter_getColorName, Void, (Game &game, u32 out, Ptr<Object_0881BF5C_2> source)) {
    Frame frame(game, 0x30u);
    const u32 local = frame.at(0xCu);
    const u32 record = frame.at(4u);
    const u32 text_local = frame.at(8u);
    func_088547C4(game, local, source);
    const Ptr<Object_0881B068> holder = word(game, local);
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08854678(game, holder);
    gt_core_holder_destroy(game, local);
    const Ptr<u8> value = func_088A6184(game, converted);
    func_08B85EB8(game, record, value, frame.at(1u));
    func_08A6D2D4(game, text_local, record);
    if (out != text_local) gt_core_holder_reset(game, out, word(game, text_local));
    gt_core_holder_destroy(game, text_local);
    release_string(game, record);
}

// Builds temporary holders and strings on the stack, formats a message with the current entry's name and number and the
// string at `source`, hands it to the entry, and passes the result to 0x08B88F44(object, ...).
GT_FUNCTION(0x08A5CD48u, func_08A5CD48, Void, (Game &game, u32 object, u32, u32, u32, u32, Ptr<u32> source)) {
    Frame frame(game, 0xC0u);
    func_08B85EB8(game, frame.at(0x4u), 0x08C8EA6Cu, frame.at(0x1u));
    func_08A6B5E0(game, frame.at(0x8u), frame.at(0x4u));
    release_string(game, frame.at(0x4u));
    func_08A690E4(game, frame.at(0xCu), frame.at(0x8u));
    func_08A76764(game, frame.at(0x10u), frame.at(0xCu));
    const Ptr<Object_08A62908> entry = Ptr<Object_08A5CD48_given>(func_08A5CB28(game))->f0;
    u32 number = 0u;
    if (entry != 0u) {
        const u32 label = entry->f14;
        func_08B7C830(game, frame.at(0x1Cu), label != 0u ? label : 0x08CAFFC4u, 0x80u);
        put8(game, frame.at(0x9Bu), 0u);
        number = entry->f18;
    }
    func_08A767EC(game, frame.at(0x10u), 0x08CAFFD0u, u32(*source), frame.at(0x1Cu), number, source);
    if (entry != 0u) func_08A62908(game, entry, frame.at(0x10u));
    func_08B88F44(game, object, word(game, frame.at(0x8u)) + 0x1Cu);
    gt_core_holder_destroy(game, frame.at(0x18u));
    gt_core_holder_destroy(game, frame.at(0xCu));
    gt_core_holder_destroy(game, frame.at(0x8u));
}

} // namespace gt::game
