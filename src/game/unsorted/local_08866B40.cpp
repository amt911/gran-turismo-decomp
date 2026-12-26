// Functions that share the helpers of this file.
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Sets up the screen of `self` from the two words at `words`: restarts the object at self+0x98, builds a record on the
// stack for 0x0888A0F4 (and 0x08917060), then tells the listener at self+0x94 through its virtuals +0x30 and +0x14.
GT_FUNCTION(0x08866B40u, func_08866B40, Void, (Game &game, u32 self, u32 words)) {
    Frame frame(game, 0x70u);
    const u32 name = self + 0x4524u;
    const u32 slot = self + 0x45D4u;
    const u32 record = frame.at(0x14u);
    const u32 first = word(game, words);
    const u32 second = word(game, words + 4u);
    func_0890B3D8(game, word(game, self + 0x98u));
    func_0890B56C(game, word(game, self + 0x98u));
    func_0890B3E0(game, word(game, self + 0x98u), second, 0u, 1.0f);
    func_08AF2640(game, name);
    const u32 answer = func_08916C58(game, self + 0x45DCu, first);
    const u32 count = answer == 0u ? 0u : answer + 4u;
    put(game, word(game, self + 0x98u) + 0x30u, count);
    const u32 object = word(game, self + 0x98u);
    const u32 field_28 = word(game, object + 0x28u);
    const u32 field_e0 = word(game, object + 0xE0u);
    const u32 field_20 = word(game, object + 0x20u);
    const u32 field_8 = word(game, object + 8u);
    const u32 field_10 = word(game, object + 0x10u);
    const u32 field_18 = word(game, object + 0x18u);
    put(game, frame.at(0x18u), field_20);
    put(game, frame.at(0x1Cu), field_8);
    put(game, frame.at(0x20u), field_10);
    put(game, frame.at(0x24u), field_18);
    put(game, frame.at(0x28u), field_28);
    put(game, frame.at(0x2Cu), count);
    put(game, frame.at(0x38u), field_e0);
    put(game, frame.at(0x14u), name);
    put(game, frame.at(0x30u), 0u);
    put(game, frame.at(0x34u), 0u);
    put8(game, frame.at(0x3Cu), 0u);
    put(game, frame.at(0x40u), 0u);
    func_0888A0F4(game, self + 0x4584u, record, slot, first);
    if (answer != 0u) func_08917060(game, answer, record, slot, first);
    put(game, word(game, self + 0x98u) + 0x34u, name);
    const u32 head = word(game, self + 0x3F98u);
    const u32 current = word(game, self + 0x98u);
    const u32 listener = word(game, self + 0x94u);
    put(game, frame.at(0u), head);
    put(game, frame.at(8u), current);
    put(game, frame.at(4u), 0u);
    const u32 notify = word(game, word(game, listener) + 0x30u);
    // The fourth argument register still reaches the first virtual: `first`, or what 0x08917060 left there.
    const GuestResult notified = answer == 0u ? call_pointer(game, notify, {listener, frame.at(0u), listener, first})
                                              : call_pointer(game, notify, {listener, frame.at(0u), listener});
    const u32 other = word(game, self + 0x94u);
    call_virtual(game, other, 0x14u, {other, notified.a1});
}

// (object, key): when the key's tag is 0x52455346 and 0x08B7B8C4 gives zero for its cell, copies the record named by the
// key and passes it to 0x0886DF08 with `object`, then frees it if its header is not 0x08D75298 and its count went to zero.
GT_FUNCTION(0x0886E4D8u, func_0886E4D8, Void, (Game &game, u32 object, u32 key)) {
    Frame frame(game, 0x40u);
    func_08AC26D4(game, frame.at(0x10u), 0u);
    const u32 tag = func_08AC2690(game, key);
    if (tag == 0x52455346u) {
        func_08AC2730(game, frame.at(0xCu), key, 0u);
        const u32 cell = func_08AC2900(game, frame.at(0xCu));
        func_08AC26DC(game);
        if (static_cast<u32>(func_08B7B8C4(game, cell, 0x08C9F788u)) == 0u) {
            func_08AC2730(game, frame.at(8u), key, 2u);
            func_08AC2A8C(game, frame.at(8u), frame.at(0x14u), 0u);
            func_08AC26DC(game);
            const u32 length = word(game, frame.at(0x14u));
            if (length != 0u) {
                func_0886C798(game, frame.at(0x18u), word(game, object + 0x1Cu), length);
                const u32 record = word(game, frame.at(0x18u));
                func_08AC2730(game, frame.at(4u), key, 1u);
                const u32 value = func_08AC28B8(game, frame.at(4u));
                func_0886DF08(game, object, record, value);
                func_08AC26DC(game);
                const u32 held = word(game, frame.at(0x18u));
                const u32 header = held - 0xCu;
                if (header != 0x08D75298u) {
                    const u32 count = func_08B60804(game, held - 4u, 0xFFFFFFFFu);
                    if (signed_of(count) <= 0) func_08B93554(game, header);
                }
            }
        }
    }
    func_08AC26DC(game);
}

} // namespace gt::game
