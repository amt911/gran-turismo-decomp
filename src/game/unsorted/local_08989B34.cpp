// Functions that share the helpers of this file.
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
    if (header == 0x08D74FD0u) return;
    if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, header);
}

} // namespace

// Script-binding setup of the class object `self`: names it, stores a new weak reference at +0x38, then registers its
// members (name in rodata, handler in the code).
GT_FUNCTION(0x08989B34u, func_08989B34, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B85EB8, name_slot, 4u);
    const u32 name_method = self->f0->f108;
    func_08B85EB8(game, &name_slot, 0x08CA39F0u, frame.at(1u));
    call_pointer(game, name_method, {self, address_of(name_slot)});
    release_string_059(game, address_of(name_slot), frame.at(0x0u));

    const Ptr<Object_08808D54> object = func_08965B18(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, object);

    const auto bind = [&](u32 name, u32 handler) { func_08B87108(game, self, name, handler); };
    const auto bind_pair = [&](u32 name, u32 handler) { func_08B878E8(game, self, name, handler, handler); };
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

    func_08B8850C(game, self, 0x08CF6F14u, 0x0898D52Cu);
    bind_pair(0x08CA397Cu, 0x0898AB30u);
    bind_pair(0x08CA3990u, 0x0898ACF0u);
    func_08B8D51C(game, self, 0x08CA3A6Cu, 0x0898AEA8u, 0u);
    bind_pair(0x08CA3994u, 0x0898AF30u);
    bind_values(0x08BF01E0u, 0x08CA3A74u, 0x08C8C140u, 0x20u, 0x08C8C138u, 0x18u);
    bind_values(0x08BF0064u, 0x08CA3A80u, 0x08C8C130u, 0x10u, 0x08C8C128u, 0x8u);
    bind(0x08CA3A90u, 0x0898B0E0u);
    bind(0x08CA3A9Cu, 0x08989890u);
    bind(0x08CA3AA8u, 0x0898991Cu);
    bind_pair(0x08CA39A4u, 0x0898B218u);
    bind(0x08CA3AB8u, 0x08989824u);
    bind(0x08CA3AC4u, 0x089897D0u);
    bind(0x08CA3AD4u, 0x08989764u);
    bind_pair(0x08CA3ADCu, 0x0898B318u);
    bind_pair(0x08CA3AE4u, 0x0898B42Cu);
    bind_pair(0x08CA3AECu, 0x0898B53Cu);
    bind_pair(0x08CA3AF4u, 0x0898B690u);
    bind_pair(0x08CA3B04u, 0x0898B79Cu);
    bind_pair(0x08CA3B18u, 0x0898B8A4u);
    bind_pair(0x08CA3B2Cu, 0x0898B9ACu);
    bind_pair(0x08CA3B38u, 0x0898BAB4u);
    bind_pair(0x08CA3B44u, 0x0898BBBCu);
    bind_pair(0x08CA3B50u, 0x0898BCB8u);
    bind_pair(0x08CA3B58u, 0x0898BDB4u);
    bind_pair(0x08CA3B60u, 0x0898BF40u);
    bind_pair(0x08CA3B68u, 0x0898C050u);
    bind_pair(0x08CA3B7Cu, 0x0898C154u);
    bind_pair(0x08CA3B90u, 0x0898C258u);
    bind_pair(0x08CA3BA0u, 0x0898C34Cu);
    bind_pair(0x08CA3BB0u, 0x0898C440u);
    bind_pair(0x08CA3BB8u, 0x0898C538u);
    bind_pair(0x08CA3BC0u, 0x0898C630u);
    bind_pair(0x08CA3BD0u, 0x0898C724u);
    bind_pair(0x08CA3BE0u, 0x0898C848u);
    bind_pair(0x08CA3BF0u, 0x0898C948u);
    bind_pair(0x08CA3C00u, 0x0898CA3Cu);
    bind_pair(0x08CA3C10u, 0x0898CB60u);
    bind_pair(0x08CA3C20u, 0x0898CC60u);
    bind_pair(0x08CA3C2Cu, 0x0898CD54u);
    bind_pair(0x08CA3C3Cu, 0x0898CE5Cu);
    return func_08B87108(game, self, 0x08CA3C48u, 0x0898970Cu);
}

} // namespace gt::game
