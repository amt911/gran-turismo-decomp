// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0898.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static void release_string_059(Game &game, u32 slot, u32 scratch) {
    const u32 text = word(game, slot);
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
}

} // namespace

// Script-binding setup of the class object `self`: names it, stores a new weak reference at +0x38, then registers its
// members (name in rodata, handler in the code).
GT_FUNCTION(0x08989B34u, mTextFace_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B85EB8, name_slot, 4u);
    const u32 name_method = self->method_table->registration_method;
    String_from_text(game, &name_slot, text_08CA39F0, frame.at(1u));
    call_pointer(game, name_method, {self, address_of(name_slot)});
    release_string_059(game, address_of(name_slot), frame.at(0x0u));

    const Ptr<Object_08808D54> object = mWidget_the_class(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, object);

    const auto bind = [&](u32 name, u32 handler) { register_native_method(game, self, name, handler); };
    const auto bind_pair = [&](u32 name, u32 handler) { register_attribute(game, self, name, handler, handler); };
    // Two 8-byte constants are copied to the frame and registered by address.
    const auto bind_values = [&](u32 function, u32 name, Ptr<Object_08989B34_first_source_bind_values> first_source, u32 first_offset, Ptr<Object_08989B34_second_source_bind_values> second_source,
                                 u32 second_offset) {
        const u32 first_high = first_source->f4;
        const u32 second_high = second_source->f4;
        const u32 first_low = first_source->f0;
        const u32 second_low = second_source->f0;
        const u32 first = frame.at(first_offset);
        const u32 second = frame.at(second_offset);
        put(game, first, first_low);
        put(game, first + 4u, first_high);
        put(game, second, second_low);
        put(game, second + 4u, second_high);
        call_address(game, function, {self, name, first, second});
    };

    register_method_by_symbol(game, self, &g_method_symbol, 0x0898D52Cu);
    bind_pair(text_08CA397C, 0x0898AB30u);
    bind_pair(text_08CA3990, 0x0898ACF0u);
    register_attribute_with_one_handler(game, self, text_08CA3A6C, 0x0898AEA8u, 0u);
    bind_pair(text_08CA3994, 0x0898AF30u);
    bind_values(0x08BF01E0u, text_08CA3A74, pointer_cast<Object_08989B34_first_source_bind_values>(method_08C8C140), 0x20u, pointer_cast<Object_08989B34_second_source_bind_values>(method_08C8C138), 0x18u);
    bind_values(0x08BF0064u, text_08CA3A80, pointer_cast<Object_08989B34_first_source_bind_values>(method_08C8C130), 0x10u, pointer_cast<Object_08989B34_second_source_bind_values>(method_08C8C128), 0x8u);
    bind(text_08CA3A90, 0x0898B0E0u);
    bind(text_08CA3A9C, 0x08989890u);
    bind(text_08CA3AA8, 0x0898991Cu);
    bind_pair(text_08CA39A4, 0x0898B218u);
    bind(text_08CA3AB8, 0x08989824u);
    bind(text_08CA3AC4, 0x089897D0u);
    bind(text_08CA3AD4, 0x08989764u);
    bind_pair(text_08CA3ADC, 0x0898B318u);
    bind_pair(text_08CA3AE4, 0x0898B42Cu);
    bind_pair(text_08CA3AEC, 0x0898B53Cu);
    bind_pair(text_08CA3AF4, 0x0898B690u);
    bind_pair(text_08CA3B04, 0x0898B79Cu);
    bind_pair(text_08CA3B18, 0x0898B8A4u);
    bind_pair(text_08CA3B2C, 0x0898B9ACu);
    bind_pair(text_08CA3B38, 0x0898BAB4u);
    bind_pair(text_08CA3B44, 0x0898BBBCu);
    bind_pair(text_08CA3B50, 0x0898BCB8u);
    bind_pair(text_08CA3B58, 0x0898BDB4u);
    bind_pair(text_08CA3B60, 0x0898BF40u);
    bind_pair(text_08CA3B68, 0x0898C050u);
    bind_pair(text_08CA3B7C, 0x0898C154u);
    bind_pair(text_08CA3B90, 0x0898C258u);
    bind_pair(text_08CA3BA0, 0x0898C34Cu);
    bind_pair(text_08CA3BB0, 0x0898C440u);
    bind_pair(text_08CA3BB8, 0x0898C538u);
    bind_pair(text_08CA3BC0, 0x0898C630u);
    bind_pair(text_08CA3BD0, 0x0898C724u);
    bind_pair(text_08CA3BE0, 0x0898C848u);
    bind_pair(text_08CA3BF0, 0x0898C948u);
    bind_pair(text_08CA3C00, 0x0898CA3Cu);
    bind_pair(text_08CA3C10, 0x0898CB60u);
    bind_pair(text_08CA3C20, 0x0898CC60u);
    bind_pair(text_08CA3C2C, 0x0898CD54u);
    bind_pair(text_08CA3C3C, 0x0898CE5Cu);
    return register_native_method(game, self, text_08CA3C48, 0x0898970Cu);
}

} // namespace gt::game
