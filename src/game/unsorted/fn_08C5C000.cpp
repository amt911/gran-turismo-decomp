// Functions from 08C5C000 on, in address order.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C5D020u, func_08C5D020, Void, (Game &game, Ptr<Object_08B60EDC> self, Ptr<u8> name, u32 flag)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    self->f4 = flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB798;
    self->f8 = 0u;
    initialize_number_punctuation(game, pointer_cast<Object_08B60DB8>(self));
    self->method_table = methods_08CDB930;
    if (gt_libc_strcmp(game, name, table_byname_text) == 0u) return;
    if (gt_libc_strcmp(game, name, text_08CB57E8) == 0u) return;
    func_08B61B90(game, address_of(local_0), name);
    initialize_number_punctuation(game, pointer_cast<Object_08B60DB8>(self));
    func_08B61BC8(game, &local_0);
}

GT_FUNCTION(0x08C5D104u, func_08C5D104, Void, (Game &game, Ptr<Object_08B60EDC> self, Ptr<u8> name, u32 flag)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    self->f4 = flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB798;
    self->f8 = 0u;
    initialize_number_punctuation(game, pointer_cast<Object_08B60DB8>(self));
    self->method_table = methods_08CDB930;
    if (gt_libc_strcmp(game, name, table_byname_text) == 0u) return;
    if (gt_libc_strcmp(game, name, text_08CB57E8) == 0u) return;
    func_08B61B90(game, address_of(local_0), name);
    initialize_number_punctuation(game, pointer_cast<Object_08B60DB8>(self));
    func_08B61BC8(game, &local_0);
}

// Sets the vtable at +0 to 0x08CDB9E0 and the word at +4 to (a1 != 0); returns nothing.
GT_FUNCTION(0x08C5D1E8u, func_08C5D1E8, Void, (Game &game, Ptr<Object_08C5BCD4> self, u32, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB9E0;
    self->f4 = flag;
}

// Constructs a boolean value object.
GT_FUNCTION(0x08C5D200u, func_08C5D200, Word, (Game &game, Ptr<Object_08C5BCD4> self, u32, u32 flag)) {
    const u32 value = flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB9E0;
    self->f4 = value;
    return methods_08CDB9E0;
}

// Sets the vtable pointer to 0x08CDBA20 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5D218u, func_08C5D218, Word, (Game &game, Ptr<Object_08C5BD28> self, u32, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDBA20;
    self->f4 = flag;
    return methods_08CDBA20;
}

// Sets the vtable pointer to 0x08CDBA20 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5D230u, func_08C5D230, Word, (Game &game, Ptr<Object_08C5BD28> self, u32, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDBA20;
    self->f4 = flag;
    return methods_08CDBA20;
}

GT_FUNCTION(0x08C5D248u, Moneypunct_construct, Word, (Game &game, Ptr<Object_08B60910> value, u32 flag)) {
    GT_FRAME(0x10u);
    {
        u32 value_at_4 = flag != 0u ? 1u : 0u;
        const Ptr<Object_08B60910> self = value;
        self->f4 = value_at_4;
        self->method_table = methods_08CDB838;
        self->money_punctuation = 0u;
        return initialize_money_punctuation(game, self);
    }
}

GT_FUNCTION(0x08C5D2A8u, Moneypunct_construct_2, Word, (Game &game, Ptr<Object_08B60910> value, u32 flag)) {
    GT_FRAME(0x10u);
    {
        u32 value_at_4 = flag != 0u ? 1u : 0u;
        const Ptr<Object_08B60910> self = value;
        self->f4 = value_at_4;
        self->method_table = methods_08CDB838;
        self->money_punctuation = 0u;
        return initialize_money_punctuation(game, self);
    }
}

GT_FUNCTION(0x08C5D308u, Moneypunct_construct_3, Word, (Game &game, Ptr<Object_08B60910> self, Ptr<Object_08C58EBC> member, u32 flag)) {
    GT_FRAME(0x10u);
    {
        self->f4 = flag != 0u ? 1u : 0u;
        self->method_table = methods_08CDB838;
        self->money_punctuation = member;
        return initialize_money_punctuation(game, self);
    }
}

GT_FUNCTION(0x08C5D368u, Moneypunct_construct_4, Word, (Game &game, Ptr<Object_08B60910> self, Ptr<Object_08C58EBC> member, u32 flag)) {
    GT_FRAME(0x10u);
    {
        self->f4 = flag != 0u ? 1u : 0u;
        self->method_table = methods_08CDB838;
        self->money_punctuation = member;
        return initialize_money_punctuation(game, self);
    }
}

GT_FUNCTION(0x08C5D478u, MoneypunctInternational_construct, Word, (Game &game, Ptr<Object_08B60A94> value, u32 flag)) {
    GT_FRAME(0x10u);
    {
        u32 value_at_4 = flag != 0u ? 1u : 0u;
        const Ptr<Object_08B60A94> self = value;
        self->f4 = value_at_4;
        self->method_table = methods_08CDB800;
        self->inner = 0u;
        return initialize_international_money_punctuation(game, pointer_cast<Object_08B60C98>(self));
    }
}

GT_FUNCTION(0x08C5D4D8u, MoneypunctInternational_construct_2, Word, (Game &game, Ptr<Object_08B60A94> value, u32 flag)) {
    GT_FRAME(0x10u);
    {
        u32 value_at_4 = flag != 0u ? 1u : 0u;
        const Ptr<Object_08B60A94> self = value;
        self->f4 = value_at_4;
        self->method_table = methods_08CDB800;
        self->inner = 0u;
        return initialize_international_money_punctuation(game, pointer_cast<Object_08B60C98>(self));
    }
}

// Sets the vtable at +0 to 0x08CDBAB8, the word at +4 to (requested_flag != 0), and zeroes the rest of the object.
GT_FUNCTION(0x08C5D6A8u, MoneypunctCache_construct, Void, (Game &game, Ptr<Object_08C58EBC> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->f4 = flag;
    self->method_table = methods_08CDBAB8;
    self->f43 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f11 = 0u;
    self->f12 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    self->f20 = 0u;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
    self->f30 = 0u;
    self->f34 = 0u;
}

// Constructor: vtable, the flag flag != 0, everything else zero.
GT_FUNCTION(0x08C5D6FCu, MoneypunctCache_construct_2, Void, (Game &game, Ptr<Object_08C58EBC> self, u32 flag)) {
    self->f4 = flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDBAB8;
    self->f43 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f11 = 0u;
    self->f12 = 0u;
    for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(game, self + offset, 0u);
}

// MoneypunctCache_construct_2 with other constants:
GT_FUNCTION(0x08C5D750u, MoneypunctInternationalCache_construct, Void, (Game &game, Ptr<Object_08C5905C> self, u32 flag)) {
    self->f4 = flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDBAC8;
    self->f43 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f11 = 0u;
    self->f12 = 0u;
    for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08C5D7A4u, MoneypunctInternationalCache_construct_2, Void, (Game &game, Ptr<Object_08C5905C> self, u32 flag)) {
    self->f4 = flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDBAC8;
    self->f43 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f11 = 0u;
    self->f12 = 0u;
    for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(game, self + offset, 0u);
}

// Constructs a boolean value object.
GT_FUNCTION(0x08C5D7F8u, func_08C5D7F8, Word, (Game &game, Ptr<Object_08C592D4> self, u32 flag)) {
    const u32 value = flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB900;
    self->f4 = value;
    return methods_08CDB900;
}

// Sets the vtable pointer to 0x08CDB900 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5D810u, func_08C5D810, Word, (Game &game, Ptr<Object_08C592D4> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB900;
    self->f4 = flag;
    return methods_08CDB900;
}

// Sets the vtable pointer to 0x08CDB918 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5D828u, func_08C5D828, Word, (Game &game, Ptr<Object_08C593D8> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB918;
    self->f4 = flag;
    return methods_08CDB918;
}

// Sets the vtable pointer to 0x08CDB918 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5D840u, func_08C5D840, Word, (Game &game, Ptr<Object_08C593D8> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB918;
    self->f4 = flag;
    return methods_08CDB918;
}

GT_FUNCTION(0x08C5D858u, Numpunct_construct, Word, (Game &game, Ptr<Object_08B60F40> value, u32 flag)) {
    GT_FRAME(0x10u);
    {
        u32 value_at_4 = flag != 0u ? 1u : 0u;
        const Ptr<Object_08B60F40> self = value;
        self->f4 = value_at_4;
        self->method_table = methods_08CDB798;
        self->inner = 0u;
        return initialize_number_punctuation(game, pointer_cast<Object_08B60DB8>(self));
    }
}

GT_FUNCTION(0x08C5D8B4u, Numpunct_construct_2, Word, (Game &game, Ptr<Object_08B60F40> value, u32 flag)) {
    GT_FRAME(0x10u);
    {
        u32 value_at_4 = flag != 0u ? 1u : 0u;
        const Ptr<Object_08B60F40> self = value;
        self->f4 = value_at_4;
        self->method_table = methods_08CDB798;
        self->inner = 0u;
        return initialize_number_punctuation(game, pointer_cast<Object_08B60DB8>(self));
    }
}

GT_FUNCTION(0x08C5D910u, Numpunct_construct_3, Word, (Game &game, Ptr<Object_08B60F40> self, Ptr<Object_08C595BC> member, u32 flag)) {
    GT_FRAME(0x10u);
    {
        self->f4 = flag != 0u ? 1u : 0u;
        self->method_table = methods_08CDB798;
        self->inner = member;
        return initialize_number_punctuation(game, pointer_cast<Object_08B60DB8>(self));
    }
}

GT_FUNCTION(0x08C5D96Cu, Numpunct_construct_4, Word, (Game &game, Ptr<Object_08B60F40> self, Ptr<Object_08C595BC> member, u32 flag)) {
    GT_FRAME(0x10u);
    {
        self->f4 = flag != 0u ? 1u : 0u;
        self->method_table = methods_08CDB798;
        self->inner = member;
        return initialize_number_punctuation(game, pointer_cast<Object_08B60DB8>(self));
    }
}

// Sets the vtable at +0 to 0x08CDBAD8, the word at +4 to (requested_flag != 0), and zeroes a series of fields.
GT_FUNCTION(0x08C5DA78u, NumpunctCache_construct, Void, (Game &game, Ptr<Object_08C595BC> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->f4 = flag;
    self->method_table = methods_08CDBAD8;
    self->owns_buffers = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    self->f20 = 0u;
    self->f24 = 0u;
    self->f25 = 0u;
}

// Constructor: vtable, a flag and cleared fields.
GT_FUNCTION(0x08C5DAB8u, NumpunctCache_construct_2, Void, (Game &game, Ptr<Object_08C595BC> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->f4 = flag;
    self->method_table = methods_08CDBAD8;
    self->owns_buffers = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    self->f20 = 0u;
    self->f24 = 0u;
    self->f25 = 0u;
}

// Sets the vtable pointer to 0x08CDB958 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5DAF8u, func_08C5DAF8, Word, (Game &game, Ptr<Object_08C59B3C> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB958;
    self->f4 = flag;
    return methods_08CDB958;
}

// Sets the vtable pointer to 0x08CDB958 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5DB10u, func_08C5DB10, Word, (Game &game, Ptr<Object_08C59B3C> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB958;
    self->f4 = flag;
    return methods_08CDB958;
}

// Sets the vtable pointer to 0x08CDB998 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5DB28u, func_08C5DB28, Word, (Game &game, Ptr<Object_08C59E90> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB998;
    self->f4 = flag;
    return methods_08CDB998;
}

// Sets the vtable pointer to 0x08CDB998 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5DB40u, func_08C5DB40, Word, (Game &game, Ptr<Object_08C59E90> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB998;
    self->f4 = flag;
    return methods_08CDB998;
}

// 0x08C5DB58: makes a0 a 0x08CDB7F0 object with the flag (requested_flag != 0) at +4 and 0 at +8; 0x08B5C274(a0, flag) sets +0x10 and
// 0x08B610C0(a0, 0) is the result (v0 and v1 from that call).
GT_FUNCTION(0x08C5DB58u, Timepunct_construct, Word, (Game &game, Ptr<Object_08B610C0> self, u32 requested_flag)) {
    GT_FRAME(0x10u);
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->f4 = flag;
    self->method_table = methods_08CDB7F0;
    self->string_table = 0u;
    const Ptr<Object_0880D054_2> answer = func_08B5C274(game);
    self->f10 = answer;
    return initialize_string_table(game, self);
}

// 0x08C5DBC0: the same as 0x08C5DB58.
GT_FUNCTION(0x08C5DBC0u, Timepunct_construct_2, Word, (Game &game, Ptr<Object_08B610C0> self, u32 requested_flag)) {
    GT_FRAME(0x10u);
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->f4 = flag;
    self->method_table = methods_08CDB7F0;
    self->string_table = 0u;
    const Ptr<Object_0880D054_2> answer = func_08B5C274(game);
    self->f10 = answer;
    return initialize_string_table(game, self);
}

// 0x08C5DC28: makes a0 a 0x08CDB7F0 object with the flag (requested_flag != 0) at +4 and a1 at +8; 0x08B5C274(a0, a1, flag) sets +0x10 and
// 0x08B610C0(a0, 0) is the result (v0 and v1 from that call).
GT_FUNCTION(0x08C5DC28u, Timepunct_construct_3, Word, (Game &game, Ptr<Object_08B610C0> self, Ptr<Object_08C5A260> value, u32 requested_flag)) {
    GT_FRAME(0x10u);
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->f4 = flag;
    self->method_table = methods_08CDB7F0;
    self->string_table = value;
    const Ptr<Object_0880D054_2> answer = func_08B5C274(game);
    self->f10 = answer;
    return initialize_string_table(game, self);
}

// Constructor: vtable, one flag and everything else zero.
GT_FUNCTION(0x08C5DEB8u, TimepunctCache_construct, Void, (Game &game, Ptr<Object_08C5A260> self, u32 flag)) {
    self->f4 = flag != 0 ? 1u : 0u;
    self->method_table = pointer_cast<Object_08C5A260_0>(methods_08CDB7E0);
    for (u32 offset = 0x8u; offset <= 0x84u; offset += 4u) put(game, self + offset, 0u);
    self->fC4 = 0u;
    for (u32 offset = 0x88u; offset <= 0xC0u; offset += 4u) put(game, self + offset, 0u);
}

// TimepunctCache_construct with other constants:
GT_FUNCTION(0x08C5DF90u, TimepunctCache_construct_2, Void, (Game &game, Ptr<Object_08C5A260> self, u32 flag)) {
    self->f4 = flag != 0 ? 1u : 0u;
    self->method_table = pointer_cast<Object_08C5A260_0>(methods_08CDB7E0);
    for (u32 offset = 0x8u; offset <= 0x84u; offset += 4u) put(game, self + offset, 0u);
    self->fC4 = 0u;
    for (u32 offset = 0x88u; offset <= 0xC0u; offset += 4u) put(game, self + offset, 0u);
}

// Sets the vtable pointer to 0x08CDB9C8 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5E068u, func_08C5E068, Word, (Game &game, Ptr<Object_08C5A310> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB9C8;
    self->f4 = flag;
    return methods_08CDB9C8;
}

// Sets the vtable pointer to 0x08CDB9C8 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5E080u, func_08C5E080, Word, (Game &game, Ptr<Object_08C5A310> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB9C8;
    self->f4 = flag;
    return methods_08CDB9C8;
}

// Sets the vtable pointer to 0x08CDB9F8 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5E098u, func_08C5E098, Word, (Game &game, Ptr<Object_08C5A530> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB9F8;
    self->f4 = flag;
    return methods_08CDB9F8;
}

// Sets the vtable pointer to 0x08CDB9F8 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5E0B0u, func_08C5E0B0, Word, (Game &game, Ptr<Object_08C5A530> self, u32 requested_flag)) {
    const u32 flag = requested_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDB9F8;
    self->f4 = flag;
    return methods_08CDB9F8;
}

GT_FUNCTION(0x08C5E120u, MessagesByname_construct, Word, (Game &game, Ptr<Object_08C5A708> self, Ptr<u8> flag, u32 name)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    Messages_construct(game, pointer_cast<Object_08C5A5F4>(self), name);
    self->method_table = methods_08CDBA48;
    if ((result = gt_libc_strcmp(game, flag, table_byname_text)) != 0u) {
        if ((result = gt_libc_strcmp(game, flag, text_08CB57E8)) != 0u) {
            func_08B61BC8(game, address_of(self->f8));
            return func_08B61B90(game, self + 8u, flag);
        }
    }
    return result;
}

GT_FUNCTION(0x08C5E1DCu, MessagesByname_construct_2, Word, (Game &game, Ptr<Object_08C5A708> self, Ptr<u8> flag, u32 name)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    Messages_construct(game, pointer_cast<Object_08C5A5F4>(self), name);
    self->method_table = methods_08CDBA48;
    if ((result = gt_libc_strcmp(game, flag, table_byname_text)) != 0u) {
        if ((result = gt_libc_strcmp(game, flag, text_08CB57E8)) != 0u) {
            func_08B61BC8(game, address_of(self->f8));
            return func_08B61B90(game, self + 8u, flag);
        }
    }
    return result;
}

GT_FUNCTION(0x08C5E298u, Messages_construct_2, Word, (Game &game, Ptr<Object_08C5A5F4> self, u32 flagged)) {
    const u32 flag = flagged != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    self->f4 = flag;
    self->method_table = methods_08CDB870;
    const u32 result = get_or_init_global_word(game);
    self->member = result;
    return result;
}

GT_FUNCTION(0x08C5E450u, Collate_construct_2, Word, (Game &game, Ptr<Object_08C5A97C> self, u32 value, u32 flag)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    {
        u32 value_slot = frame.at(0x0u);
        self->f4 = flag != 0u ? 1u : 0u;
        self->method_table = methods_08CDB7C0;
        put(game, value_slot, value);
        self->f8 = (result = func_08B61BD0(game));
    }
    return result;
}

GT_FUNCTION(0x08C5FAA8u, func_08C5FAA8, Word, (Game &game, Ptr<Object_08C5A97C> self)) {
    self->method_table = methods_08CDB7C0;
    {
        GT_FRAME(0x10u);
        func_08B61BC8(game, address_of(self->f8));
    }
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5FAFCu, CollateByname_destroy, Word, (Game &game, Ptr<Object_08C5F8A8> self)) {
    self->method_table = methods_08CDB7C0;
    {
        GT_FRAME(0x10u);
        func_08B61BC8(game, address_of(self->f8));
    }
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5FB50u, CollateByname_destroy_and_free, Void, (Game &game, Ptr<Object_08C5F8A8> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_08CDB7C0;
            func_08B61BC8(game, address_of(self->f8));
            func_08B5C280(game, address_of(self->method_table));
        }
    }
    operator_delete(game, self);
}

} // namespace gt::game
