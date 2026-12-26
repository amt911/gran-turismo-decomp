// Functions that share the helpers of this file.
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Clears four 0x28-byte name records at 0x08CDD6E4, then initialises four 0x84-byte records at 0x08CE9C88: each is zeroed, bytes of
// the table at 0x08CDD700 become scaled floats, and the name is attached.
GT_FUNCTION(0x088F574Cu, func_088F574C, Word, (Game &game)) {
    Frame frame(game, 0x30u);
    const float scale = float_of(0x451F6000u);
    for (u32 index = 0u; index != 4u; ++index) func_0893A814(game, 0x08CDD6E4u + index * 0x28u, 0u);
    u32 name = 0x08CDD6E4u;
    u32 record = 0x08CE9C88u;
    u32 table = 0x08CDD700u;
    u32 attached = 0u;
    for (u32 step = 0u; step != 4u; ++step) {
        gt_libc_memset(game, record, 0u, 0x84u);
        const float first = static_cast<float>(u8_at(game, table)) / scale;
        func_0893A854(game, record, name, 0u, float_of(0x3CC6F2D5u), first);
        const float second = static_cast<float>(u8_at(game, table + 1u)) / scale;
        const float third = static_cast<float>(u8_at(game, table + 2u)) / scale;
        func_0893A8D8(game, record, name, 0u, float_of(0x3C5BE3F9u), second, third);
        attached = func_0893A9CC(game, record, name);
        record += 0x84u;
        name += 0x28u;
        table += 0x28u;
    }
    return attached;
}

// Opens the file named from self+0xC plus a suffix and, for the record picked in self+0x1F4, reads it into a new buffer and stores the
// record's +8 word in *slot. `mode`, `second` and `third` are passed through. Gives the buffer, or 0.
GT_FUNCTION(0x08937918u, func_08937918, Word, (Game &game, u32 self, u32 mode, u32 second, u32 third, u32 slot)) {
    Frame frame(game, 0x240u);
    const u32 records = self + 0x1F4u;
    // Called by address: the a1 it leaves behind is the next call's second argument.
    const GuestResult busy = call_address(game, 0x0893656Cu, {self, mode, second, third});
    const u32 prepared = func_08936578(game, self, busy.a1, second, third);
    if (busy.v0 != 0u) return 0u;
    const u32 choice = func_08939920(game, records, prepared);
    if (choice == 0xFFFFFFFFu) return 0u;
    const u32 record = func_08938EF0(game, records, choice);
    const u32 file = frame.at(0x108u);
    const u32 path = frame.at(8u);
    func_08B0CC04(game, file);
    func_08B7BB6C(game, path, self + 0xCu);
    func_08B7B9AC(game, path, 0x08CA2220u);
    u32 buffer = 0u;
    if (signed_of(func_08B0C99C(game, file, path, 0u, 0u)) >= 0) {
        func_08B0C5C0(game, file, 0u, word(game, record + 4u), 0u);
        buffer = func_08937AF4(game, word(game, record + 8u));
        const u32 request = frame.at(0u);  // {buffer, size}
        put(game, request + 4u, word(game, record + 8u));
        put(game, request, buffer);
        func_08B0C650(game, file, request);
        func_08B0C778(game, file);
        put(game, slot, word(game, record + 8u));
    }
    func_08B0C808(game, file);
    return buffer;
}

// Destroys a panel object without freeing it: resets its two tables of functions, destroys the member at +0x10C and the elements of
// the three vectors at +0x100, +0xF4 and +0xE8, frees their storage and ends with the base destructor. `self` is the panel.
GT_FUNCTION(0x08A08B2Cu, func_08A08B2C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBC288u);
    put(game, self + 56u, 0x08CBC4C0u);
    Frame frame(game, 0x20u);
    func_089F9B74(game, self + 268u);
    func_08C12060(game, word(game, self + 256u), word(game, self + 260u));
    if (const u32 data = word(game, self + 256u); data != 0u) gt_libc_free(game, data);
    for (const u32 vector : {244u, 232u}) {
        func_08BEEA84(game, word(game, self + vector), word(game, self + vector + 4u));
        if (const u32 data = word(game, self + vector); data != 0u) func_08A5BC54(game, data);
    }
    return func_0896BC0C(game, self);
}

} // namespace gt::game
