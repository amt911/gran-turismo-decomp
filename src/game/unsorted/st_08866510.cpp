// Structured rewrites of functions from 08866510 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08866510 {

using namespace gt::game::structured;

namespace {

// The register $s0 itself: a function that keeps a value there across its calls passes on whatever a callee leaves in it.
static u32 &kept_register_r2141(AllegrexContext &ctx) { return ctx.gpr[16]; }

} // namespace

} // namespace st_08866510
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08866510;

// (a, -, record, source, outputs): under the lock 0x08CE2DCC resolves `a` in `record`; with the flag +8 the source's value is
// refined into both outputs (48 bytes apart) when +9 is set; with only +9 a fresh local resolves it, and each output takes the chained result.
GT_FUNCTION(0x08866510u, load_parameters_from_record_2, Void, (Game &game, Ptr<Object_08866510> a, u32, Ptr<Object_08866510_2> record, Ptr<Object_08866510_3> source, Ptr<Object_08866510_4> outputs)) {
    constexpr u32 kLock = &g_car_parameter_record_mutex;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0881AFA0_1, local_0, 0u);
    gt_libc_page_heap_heap_lock(game, kLock);
    func_088666E8(game);
    const u32 resolved = deserialize_record(game, record, a);
    if (s8(record->f8[0u]) != 0) {
        Ptr<Object_08897F60_1> value = func_088A7308(game, source, resolved);
        if (record->f9 != 0) {
            CarParameter_car_code(game, source);
            for (u32 i = 0u; i < 2u; ++i) {
                value = assign_record(game, outputs + i * 0x30u, value);
            }
        }
    } else if (record->f9 != 0) {
        create_car_parameter(game, &local_0, 0u);
        u32 value = func_088A7308(game, pointer_cast<Object_08866510_3>(&local_0), resolved);
        for (u32 i = 0u; i < 2u; ++i) {
            value = load_from_buffer(game, outputs + i * 0x30u, value);
        }
        release_info_and_object(game, &local_0);
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
}

// Builds a temporary text, converts it to a float and a string, and when the frame count at +0xC is positive looks up an
// entry (0x088756F0 with 0x08CA0088), takes its part 2 and calls 0x08881A5C with the float; then releases the text.
GT_FUNCTION(0x0887871Cu, set_named_item_parameter_command, Void, (Game &game, Ptr<Object_088756F0> self, u32 source)) {
    GT_FRAME(0x40u);
    const u32 text = frame.at(4u);
    Tokenizer_start(game, text, source);
    const Ptr<u8> value = Tokenizer_next_word(game, text);
    const u64 both = func_08B77BF4(game, value);
    const u32 low = static_cast<u32>(both);
    const float number = double_to_float(game, low, static_cast<u32>(both >> 32));
    const Ptr<u8> string = Tokenizer_next_word(game, text);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 entry = find_by_name_and_qualifier(game, self, text_08CA0088, string);
        if (entry != 0u) {
            const Ptr<Object_0887E1B0> part = get_child(game, entry, 2u);
            if (part != 0u) func_08881A5C(game, part, number);
        }
    }
    const u32 data = word(game, frame.at(4u));
    const u32 block = data - 0xCu;
    const u32 sentinel = data_shared_empty_cell;
    if (block != sentinel) {
        if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
            free_memory_3(game, block);
        }
    }
}

// Sets the (handle, value) pair at +0xC / +0x10 of the record at +0x4C0 of the object self points to (value in a2), releasing the
// previous handle through 08B35254 and acquiring the new one through 08B2B5E0.
GT_FUNCTION(0x088E5C1Cu, resize_record_buffer, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32, u32 value)) {
    const Ptr<Object_088ED494> record = address_of(self->f0->lock_state);
    GT_FRAME(0x10u);
    const u32 current = record->count;
    if (current == value) return;
    const Ptr<Object_08861538_2> old = record->record_buffer;
    if (old != 0u) {
        gt_libc_free(game, old);
        record->record_buffer = 0u;
        record->count = 0u;
    }
    if (value == 0u) return;
    const Ptr<Object_08861538_2> handle = allocate_with_retry(game, value);
    record->record_buffer = handle;
    record->count = value;
}

} // namespace gt::game
