// Functions that share the helpers of this file.
#include "gt/globals/08CD6.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 decrement(Game &game, u32 address) {
    const u32 before = word(game, address);
    put(game, address, before - 1u);
    return before;
}

void release_record(Game &game, u32 record) {
    const u32 end_mark = word(game, record - 4u);
    if (word(game, record + 4u) != end_mark) {
        do {
            const u32 position = word(game, record + 4u);
            if (position != word(game, record)) {
                put(game, record + 4u, position - 8u);
            } else {
                const u32 next = word(game, position + 0x80u);
                put(game, record + 4u, next + 0x78u);
                put(game, record, next);
            }
            const u32 counted = word(game, word(game, record + 4u) + 4u);
            if (counted != 0u && decrement(game, counted + 4u) == 1u) {
                call_pointer(game, word(game, word(game, counted) + 8u), {counted});
                if (decrement(game, counted + 8u) == 1u)
                    call_pointer(game, word(game, word(game, counted) + 0xCu), {counted});
            }
        } while (word(game, record + 4u) != end_mark);
    }
    u32 head = word(game, record - 8u);
    put(game, record + 8u, 0u);
    if (head == 0u) return;
    u32 chained = word(game, head + 0x80u);
    while (chained != 0u) {
        const u32 next = word(game, chained + 0x80u);
        gt_libc_free(game, chained);
        chained = next;
    }
    head = word(game, record - 8u);
    while (head != 0u) {
        const u32 next = word(game, head + 0x84u);
        gt_libc_free(game, head);
        head = next;
    }
}

} // namespace

GT_FUNCTION(0x08ACF5DCu, Class_08CD6B38_destroy_and_free, Void, (Game &game, Ptr<Object_08ACEFD4> self)) {
    constexpr u32 kVtable = methods_08CD6B38;
    constexpr u32 kElementSize = 0xD4u;
    constexpr u32 kRecordSize = 0x18u;
    GT_FRAME(0x20u);

    self->method_table = kVtable;
    delete_both_mutexes_2(game, self + 0x5F8u);
    delete_both_mutexes_2(game, self + 0x528u);
    Class_08CD77F0_destroy(game, self + 0x44Cu);

    const Ptr<Object_08AFA5C0> first_array = self + 0x2A4u;
    const Ptr<Object_08AFA5C0> first_end = self + 0x44Cu;
    if (first_array != 0u && first_array != first_end) {
        u32 element = first_end;
        do {
            element -= kElementSize;
            call_pointer(game, word(game, word(game, element)), {element});
        } while (element != first_array);
    }
    const Ptr<Object_08AF4E9C> second_array = self + 0xFCu;
    const Ptr<Object_08AFA5C0> second_end = address_of(second_array->pictures[2u]);
    if (second_array != 0u && second_end != second_array) {
        u32 element = second_end;
        do {
            element -= kElementSize;
            call_pointer(game, word(game, word(game, element)), {element});
        } while (element != second_array);
    }

    const Ptr<Object_08ACD7F4_1> lock = address_of(self->lock);
    const u32 records_end = self + 0x88u;
    LightMutex_delete_mutex(game, lock);
    if (records_end != 0u && records_end != lock) {
        u32 cursor = lock;
        u32 record = self + 0xC4u - kRecordSize;
        do {
            cursor -= kRecordSize;
            release_record(game, record);
            record -= kRecordSize;
        } while (cursor != records_end);
    }
    func_08ABCF2C(game, pointer_cast<Object_08ABCEB4>(self));
    operator_delete(game, self);
}

} // namespace gt::game
