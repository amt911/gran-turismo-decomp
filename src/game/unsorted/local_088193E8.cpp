// Functions that share the helpers of this file.
#include "gt/types/0881.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 record_checked(Game &game, u32 sp) {
    const u32 record = word(game, sp + 0x94u);
    if (record == 0u) gt_core_null_object_check(game);
    return record;
}

void own_release_block(Game &game, u32 address, u32 allocator) {
    constexpr u32 kEmptyBlock = 0x08D74FD0u;
    const u32 data = word(game, address);
    const u32 block = data - 0xCu;
    if (block == kEmptyBlock) return;
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, block);
}

} // namespace

GT_FUNCTION(0x088193E8u, MCalendar_getEvent, Void, (Game &game, u32 out, u32 a1_given, s32 count, Ptr<Object_088193E8_3> source)) {
    if (count <= 0) return;
    Frame frame(game, 0x1D0u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08808608> record_slot = sp + 0x94u;

    func_08817FCC(game, sp + 0x90u, a1_given);
    u32 object = word(game, sp + 0x90u);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08817DD0> owner = func_08817A54(game, object);
    gt_core_holder_destroy(game, sp + 0x90u);

    object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088193E8_vtable> vtable = Ptr<Object_088193E8_object_v2>(object)->f0;
    const u32 key = call_pointer(game, vtable->f3C, {object}).v0;
    const Ptr<Object_08817934> entry = func_08817DD0(game, owner, key);
    bool found = entry != 0u;
    if (found) found = func_08817934(game, entry) != 0u;
    if (!found) {
        const Ptr<Object_08808608> text = sp + 0x14u;
        func_08A76AAC(game, text, 0x08CF6ED8u);
        if (out != text) gt_core_holder_reset(game, out, text->f0[0u]);
        gt_core_holder_destroy(game, text);
        return;
    }

    func_08A98A70(game, record_slot);
    Ptr<Object_0881B068> record = record_checked(game, sp);
    const Ptr<u8> name = func_08817934(game, entry);
    {
        u32 temp = sp + 0x88u;
        Ptr<Object_08808608> slot = sp + 0x8Cu;
        func_08B85EB8(game, temp, name, sp + 0x10u);
        func_08A6D2D4(game, slot, temp);
        {
            const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
            Ptr<Object_08B859C4_1> finish = vec->f4;
            if (finish == vec->f8) {
                func_08B8A03C(game, vec, record->f0[1u].f4, slot);
            } else {
                if (finish != 0u) {
                    func_08A76ABC(game, finish, slot);
                    finish = vec->f4;
                }
                vec->f4 = finish + 4u;
            }
            gt_core_holder_destroy(game, slot);
        }
        own_release_block(game, temp, sp + 0x8u);
    }

    const u32 kind = entry->f4;
    if (kind == 1u) {
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x84u;
            u32 value = entry->f0;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        const Ptr<u8> label = func_08B20968(game, 0x08CE2AA4u, entry->f5);
        {
            u32 temp = sp + 0x7Cu;
            Ptr<Object_08808608> slot = sp + 0x80u;
            func_08B85EB8(game, temp, label, sp + 0xFu);
            func_08A6D2D4(game, slot, temp);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
            own_release_block(game, temp, sp + 0x7u);
        }
        GuestResult pair = call_address(game, 0x089300C0u, {entry->f8});
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x78u;
            adhoc_new_long_object(game, slot, pair.a1, pair.v0, pair.v1);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x74u;
            u32 value = entry->fC;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x70u;
            u32 value = entry->f10;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<u8> text = address_of(entry->f14);
            u32 temp = sp + 0x68u;
            Ptr<Object_08808608> slot = sp + 0x6Cu;
            func_08B85EB8(game, temp, text, sp + 0xEu);
            func_08A6D2D4(game, slot, temp);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
            own_release_block(game, temp, sp + 0x6u);
        }
    } else if (kind == 2u) {
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x64u;
            u32 value = entry->f0;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x60u;
            u32 value = entry->f5;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x5Cu;
            u32 value = entry->f6;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x58u;
            u32 value = entry->f7;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        const u32 value = entry->f8;
        if (value == 0x481907FFu) {
            record = record_checked(game, sp);
            {
                u32 temp = sp + 0x50u;
                Ptr<Object_08808608> slot = sp + 0x54u;
                func_08B85EB8(game, temp, 0x08C87DF8u, sp + 0xDu);
                func_08A6D2D4(game, slot, temp);
                {
                    const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                    Ptr<Object_08B859C4_1> finish = vec->f4;
                    if (finish == vec->f8) {
                        func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                    } else {
                        if (finish != 0u) {
                            func_08A76ABC(game, finish, slot);
                            finish = vec->f4;
                        }
                        vec->f4 = finish + 4u;
                    }
                    gt_core_holder_destroy(game, slot);
                }
                own_release_block(game, temp, sp + 0x5u);
            }
        } else {
            func_08ABE090(game, value, sp + 0x9Cu, 0x80u);
            record = record_checked(game, sp);
            {
                Ptr<u8> text = sp + 0x9Cu;
                u32 temp = sp + 0x48u;
                Ptr<Object_08808608> slot = sp + 0x4Cu;
                func_08B85EB8(game, temp, text, sp + 0xCu);
                func_08A6D2D4(game, slot, temp);
                {
                    const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                    Ptr<Object_08B859C4_1> finish = vec->f4;
                    if (finish == vec->f8) {
                        func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                    } else {
                        if (finish != 0u) {
                            func_08A76ABC(game, finish, slot);
                            finish = vec->f4;
                        }
                        vec->f4 = finish + 4u;
                    }
                    gt_core_holder_destroy(game, slot);
                }
                own_release_block(game, temp, sp + 0x4u);
            }
        }
    } else if (kind == 3u) {
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x44u;
            u32 value = entry->f0;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        GuestResult pair = call_address(game, 0x089300C0u, {entry->f10});
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x40u;
            adhoc_new_long_object(game, slot, pair.a1, pair.v0, pair.v1);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x3Cu;
            u32 value = entry->f14;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        pair = call_address(game, 0x089300B0u, {entry->f18});
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x38u;
            adhoc_new_long_object(game, slot, pair.a1, pair.v0, pair.v1);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_slot->f0[0u];
        const u32 subtype = entry->f5;
        if (record == 0u) gt_core_null_object_check(game);
        const Ptr<u8> label = func_08B20968(game, 0x08CE2A9Cu, subtype);
        {
            u32 temp = sp + 0x30u;
            Ptr<Object_08808608> slot = sp + 0x34u;
            func_08B85EB8(game, temp, label, sp + 0xBu);
            func_08A6D2D4(game, slot, temp);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
            own_release_block(game, temp, sp + 0x3u);
        }
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x2Cu;
            u32 value = entry->f8;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<Object_08808608> slot = sp + 0x28u;
            u32 value = entry->fC;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                Ptr<Object_08B859C4_1> finish = vec->f4;
                if (finish == vec->f8) {
                    func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                } else {
                    if (finish != 0u) {
                        func_08A76ABC(game, finish, slot);
                        finish = vec->f4;
                    }
                    vec->f4 = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        if (subtype == 3u) {
            const Ptr<Object_08808608> temp = sp + 0x98u;
            adhoc_new_integer_object(game, temp, entry->f1C);
            Ptr<Object_0881B068> item = temp->f0[0u];
            if (item == 0u) gt_core_null_object_check(game);
            call_pointer(game, word(game, item->f0[0u].f0 + 0xCu), {sp + 0x9Cu, item});
            record = record_slot->f0[0u];
            if (record == 0u) gt_core_null_object_check(game);
            {
                Ptr<u8> text = word(game, sp + 0x9Cu);
                u32 temp = sp + 0x20u;
                Ptr<Object_08808608> slot = sp + 0x24u;
                func_08B85EB8(game, temp, text, sp + 0xAu);
                func_08A6D2D4(game, slot, temp);
                {
                    const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                    Ptr<Object_08B859C4_1> finish = vec->f4;
                    if (finish == vec->f8) {
                        func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                    } else {
                        if (finish != 0u) {
                            func_08A76ABC(game, finish, slot);
                            finish = vec->f4;
                        }
                        vec->f4 = finish + 4u;
                    }
                    gt_core_holder_destroy(game, slot);
                }
                own_release_block(game, temp, sp + 0x2u);
            }
            own_release_block(game, sp + 0x9Cu, sp + 0x1u);
            gt_core_holder_destroy(game, temp);
            // falls to the common tail below
        } else {
            func_08ABE090(game, entry->f1C, sp + 0x11Cu, 0x80u);
            record = record_checked(game, sp);
            {
                Ptr<u8> text = sp + 0x11Cu;
                u32 temp = sp + 0x18u;
                Ptr<Object_08808608> slot = sp + 0x1Cu;
                func_08B85EB8(game, temp, text, sp + 0x9u);
                func_08A6D2D4(game, slot, temp);
                {
                    const Ptr<Object_08B8A03C> vec = address_of(record->f0[1u]);
                    Ptr<Object_08B859C4_1> finish = vec->f4;
                    if (finish == vec->f8) {
                        func_08B8A03C(game, vec, record->f0[1u].f4, slot);
                    } else {
                        if (finish != 0u) {
                            func_08A76ABC(game, finish, slot);
                            finish = vec->f4;
                        }
                        vec->f4 = finish + 4u;
                    }
                    gt_core_holder_destroy(game, slot);
                }
                own_release_block(game, temp, sp + 0x0u);
            }
        }
    }
    if (out != record_slot) gt_core_holder_reset(game, out, record_slot->f0[0u]);
    gt_core_holder_destroy(game, record_slot);
}

} // namespace gt::game
