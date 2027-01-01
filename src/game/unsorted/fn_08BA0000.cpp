// Functions from 08BA0000 on, in address order.
#include "gt/globals/08CC0.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BA0014u, func_08BA0014, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA0024u, func_08BA0024, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA0078u, func_08BA0078, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA0088u, func_08BA0088, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA00DCu, func_08BA00DC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA00ECu, func_08BA00EC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA0374u, func_08BA0374, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA0384u, func_08BA0384, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA0494u, Class_08CC0E88_construct_if_type_matches, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BA0394(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) construct_current_thread_handle(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BA05F4u, Class_08CC0DC8_construct_if_type_matches, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BA04F4(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08B9D15C(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BA0754u, Class_08CC0D08_construct_if_type_matches, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BA0654(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08B9D388(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BA08B4u, Class_08CC0BF8_construct_if_type_matches, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BA07B4(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08B9D5B4(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BA0A14u, Class_08CC07C8_construct_if_type_matches, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BA0914(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) construct_indexed_record_handle(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BA0B74u, Class_08CC05C8_construct_if_type_matches, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BA0A74(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08B9DA24(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BA0CD4u, Class_08CC02D8_construct_if_type_matches, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BA0BD4(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08B9DC50(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BA0F34u, Class_08CC01D0_make_handle_if_type_matches, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BA0E34(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) construct_default_settings_handle(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BA1094u, Class_08CC0110_make_handle_if_type_matches, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BA0F94(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08B9E548(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BA11F4u, Class_08CC0028_make_handle_if_type_matches, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BA10F4(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08B9E774(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BA1354u, Class_08CBFFE0_make_handle_if_type_matches, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BA1254(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08B9E984(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BA13B4u, func_08BA13B4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA13C4u, func_08BA13C4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA13D4u, func_08BA13D4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA13E4u, func_08BA13E4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA13F4u, func_08BA13F4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1404u, func_08BA1404, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1414u, func_08BA1414, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1424u, func_08BA1424, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1434u, func_08BA1434, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1444u, func_08BA1444, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1524u, func_08BA1524, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1534u, func_08BA1534, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1614u, func_08BA1614, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1624u, func_08BA1624, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

// The same for a 0x20-byte node: 100.0 at +0x10, 1000.0 at +0x14, zero at +0x18 and +0x1C after their sub-constructors.
GT_FUNCTION(0x08BA17A4u, Class_08CC05C8_create_default_node_handle, Word, (Game &game, Ptr<Object_08B9BD70> handle)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BA17A4_node> node = static_cast<u32>(operator_new(game, 0x20u));
    func_08BA1704(game);
    func_08BA1678(game);
    node->f10 = 100.0f;
    func_08BA1588(game);
    node->f14 = 1000.0f;
    func_08BA1498(game);
    node->f18 = 0u;
    node->f1C = 0u;
    handle->f0 = 0u;
    handle->f4 = 0u;
    handle->f8 = 0u;
    func_08B9DA24(game, handle, node, 0u);
    handle->f8 = 1u;
    return handle;
}

GT_FUNCTION(0x08BA1840u, func_08BA1840, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1850u, func_08BA1850, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1860u, func_08BA1860, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1870u, func_08BA1870, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1880u, func_08BA1880, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1890u, func_08BA1890, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA18A0u, func_08BA18A0, Void, (Game &game, Ptr<Object_08B9B1D4> self)) {
    self->method_table = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA18B0u, func_08BA18B0, Word, (Game &game, Ptr<Object_08B9B1D4> self)) {
    self->method_table = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA18C0u, func_08BA18C0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA18D0u, func_08BA18D0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA18E0u, func_08BA18E0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA18F0u, func_08BA18F0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1900u, func_08BA1900, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1910u, func_08BA1910, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA19F0u, func_08BA19F0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1A00u, func_08BA1A00, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1A54u, func_08BA1A54, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1A64u, func_08BA1A64, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1B44u, func_08BA1B44, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1B54u, func_08BA1B54, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1CC0u, func_08BA1CC0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1CD0u, func_08BA1CD0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1CE0u, func_08BA1CE0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1CF0u, func_08BA1CF0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1D00u, func_08BA1D00, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1D10u, func_08BA1D10, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1D20u, func_08BA1D20, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1D30u, func_08BA1D30, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1D40u, func_08BA1D40, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1D50u, func_08BA1D50, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1D60u, func_08BA1D60, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1D70u, func_08BA1D70, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1D80u, func_08BA1D80, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1D90u, func_08BA1D90, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1DA0u, func_08BA1DA0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1DB0u, func_08BA1DB0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1DC0u, func_08BA1DC0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1DD0u, func_08BA1DD0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1EB0u, func_08BA1EB0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1EC0u, func_08BA1EC0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA1FA0u, func_08BA1FA0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA1FB0u, func_08BA1FB0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2090u, func_08BA2090, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA20A0u, func_08BA20A0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2180u, func_08BA2180, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2190u, func_08BA2190, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2270u, func_08BA2270, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2280u, func_08BA2280, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA24CCu, func_08BA24CC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA24DCu, func_08BA24DC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

// the same as Class_08CC0BD0_construct_indexed_element_handle
GT_FUNCTION(0x08BA24ECu, Class_08CC0CE0_construct_indexed_element_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA24EC_1> source, u32 offset, u32 index, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 index_bytes = index << 2;
    const u32 base = source->fC;
    self->f0 = 0u;
    const u32 start = offset + base + index_bytes;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, start, 0u, index_bytes);
    return self;
}

// func_XXXXXXXX (init handle with an index): see init_handle_indexed (initialiser).
GT_FUNCTION(0x08BA2534u, Class_08CC0BD0_construct_indexed_element_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA2534_1> source, u32 offset, u32 index, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 index_bytes = index << 2;
    const u32 base = source->fC;
    self->f0 = 0u;
    const u32 start = offset + base + index_bytes;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, start, 0u, index_bytes);
    return self;
}

GT_FUNCTION(0x08BA257Cu, Class_08CC0B30_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA257C_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BA25BCu, Class_08CC0AE0_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA25BC_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BA25FCu, Class_08CC0A90_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA25FC_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BA263Cu, Class_08CC0A40_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA263C_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BA267Cu, Class_08CC09F0_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA267C_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

// empties `self`, then hands it the place `offset` bytes and `index` words past the source's fC
GT_FUNCTION(0x08BA26BCu, Class_08CC09A0_construct_indexed_element_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA26BC_1> source, u32 offset, u32 index, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 index_bytes = index << 2;
    const u32 base = source->fC;
    self->f0 = 0u;
    const u32 start = offset + base + index_bytes;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, start, 0u, index_bytes);
    return self;
}

// empties `self`, then hands it the place `offset` bytes and `index` words past the source's fC
GT_FUNCTION(0x08BA2704u, Class_08CC0950_construct_indexed_element_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA2704_1> source, u32 offset, u32 index, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 index_bytes = index << 2;
    const u32 base = source->fC;
    self->f0 = 0u;
    const u32 start = offset + base + index_bytes;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, start, 0u, index_bytes);
    return self;
}

// empties `self`, then hands it the place `offset` bytes and `index` words past the source's fC
GT_FUNCTION(0x08BA274Cu, Class_08CC0900_construct_indexed_element_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA274C_1> source, u32 offset, u32 index, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 index_bytes = index << 2;
    const u32 base = source->fC;
    self->f0 = 0u;
    const u32 start = offset + base + index_bytes;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, start, 0u, index_bytes);
    return self;
}

// empties `self`, then hands it the place `offset` bytes and `index` words past the source's fC
GT_FUNCTION(0x08BA2794u, Class_08CC08B0_construct_indexed_element_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA2794_1> source, u32 offset, u32 index, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 index_bytes = index << 2;
    const u32 base = source->fC;
    self->f0 = 0u;
    const u32 start = offset + base + index_bytes;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, start, 0u, index_bytes);
    return self;
}

// empties `self`, then hands it the place `offset` bytes and `index` words past the source's fC
GT_FUNCTION(0x08BA27DCu, Class_08CC0860_construct_indexed_element_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA27DC_1> source, u32 offset, u32 index, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 index_bytes = index << 2;
    const u32 base = source->fC;
    self->f0 = 0u;
    const u32 start = offset + base + index_bytes;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, start, 0u, index_bytes);
    return self;
}

// empties `self`, then hands it the place `offset` bytes and `index` words past the source's fC
GT_FUNCTION(0x08BA2824u, Class_08CC07A0_construct_indexed_element_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA2824_1> source, u32 offset, u32 index, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 index_bytes = index << 2;
    const u32 base = source->fC;
    self->f0 = 0u;
    const u32 start = offset + base + index_bytes;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, start, 0u, index_bytes);
    return self;
}

GT_FUNCTION(0x08BA286Cu, Class_08CC0700_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA286C_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BA28ACu, Class_08CC06B0_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA28AC_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BA28ECu, Class_08CC0660_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA28EC_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

// empties `self`, then hands it the place `offset` bytes and `index` words past the source's fC
GT_FUNCTION(0x08BA292Cu, Class_08CC05A0_construct_indexed_element_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA292C_1> source, u32 offset, u32 index, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 index_bytes = index << 2;
    const u32 base = source->fC;
    self->f0 = 0u;
    const u32 start = offset + base + index_bytes;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, start, 0u, index_bytes);
    return self;
}

GT_FUNCTION(0x08BA2974u, Class_08CC0500_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA2974_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

// func_XXXXXXXX (init handle: clears the first nine bytes of a0 and calls the initialiser CALLEE.)
GT_FUNCTION(0x08BA29B4u, Class_08CC04B0_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA29B4_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BA29F4u, Class_08CC0460_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA29F4_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BA2A34u, Class_08CC0410_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA2A34_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

// func_XXXXXXXX (init handle: clears the first nine bytes of a0 and calls the initialiser CALLEE.)
GT_FUNCTION(0x08BA2A74u, Class_08CC03C0_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA2A74_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BA2AB4u, Class_08CC0370_construct_offset_handle, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BA2AB4_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BA2AF4u, Class_08CC0290_make_handle_if_type_matches, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, Ptr<Object_08BA0D34> holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BA0D34(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) construct_holding_thread_handle(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BA2B54u, func_08BA2B54, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2B64u, func_08BA2B64, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2B74u, func_08BA2B74, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2B84u, func_08BA2B84, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2B94u, func_08BA2B94, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2BA4u, func_08BA2BA4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2BB4u, func_08BA2BB4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2BC4u, func_08BA2BC4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2BD4u, func_08BA2BD4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2BE4u, func_08BA2BE4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2BF4u, func_08BA2BF4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2C04u, func_08BA2C04, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2C14u, func_08BA2C14, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2C24u, func_08BA2C24, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2C34u, func_08BA2C34, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2C44u, func_08BA2C44, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2C54u, func_08BA2C54, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2C64u, func_08BA2C64, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2C74u, func_08BA2C74, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2C84u, func_08BA2C84, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2C94u, func_08BA2C94, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2CA4u, func_08BA2CA4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2CB4u, func_08BA2CB4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2CC4u, func_08BA2CC4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2DA4u, func_08BA2DA4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2DB4u, func_08BA2DB4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2E94u, func_08BA2E94, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2EA4u, func_08BA2EA4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA2F84u, func_08BA2F84, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA2F94u, func_08BA2F94, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA3074u, func_08BA3074, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA3084u, func_08BA3084, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA3164u, func_08BA3164, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA3174u, func_08BA3174, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA3268u, func_08BA3268, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA3278u, func_08BA3278, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA336Cu, func_08BA336C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA337Cu, func_08BA337C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA3470u, func_08BA3470, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA3480u, func_08BA3480, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA3574u, func_08BA3574, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA3584u, func_08BA3584, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

// Allocates a 0x78-byte record (0x08B62344) and initialises it: 0x08BA3678 on the record, then eleven sub-initialisers
// (0x08BA35D8 ... 0x08BA2D18) on its blocks at +0x10, +0x20 ... +0x70 (+0x64, +0x68, +0x6C among them), and clears +0x74.
// The caller's block a0 then gets zero at +0 and +4 and +8, 0x08B9D7E0 is called with (a0, record, 0), and its flag byte
// at +8 becomes 1. Returns a0.
GT_FUNCTION(0x08BA39FCu, Class_08CC07C8_create_default_record_handle, Word, (Game &game, Ptr<Object_08B9BD70> block)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BA39FC_record> record = static_cast<u32>(operator_new(game, 0x78u));
    func_08BA3678(game);
    func_08BA35D8(game);
    func_08BA34D4(game);
    func_08BA33D0(game);
    func_08BA32CC(game);
    func_08BA31C8(game);
    func_08BA30D8(game);
    func_08BA2FE8(game);
    func_08BA2EF8(game);
    func_08BA2E08(game);
    func_08BA2D18(game);
    record->f74 = 0u;
    block->f0 = 0u;
    block->f4 = 0u;
    block->f8 = 0u;
    construct_indexed_record_handle(game, block, record, 0u);
    block->f8 = 1u;
    return block;
}

GT_FUNCTION(0x08BA3AB4u, func_08BA3AB4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BA3AC4u, func_08BA3AC4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA3B84u, func_08BA3B84, Word, (Game &game, Ptr<Object_08BA3B84> self)) {
    return self->f8;
}

GT_FUNCTION(0x08BA3B8Cu, func_08BA3B8C, Word, (Game &game, Ptr<Object_08BA3B84> self)) {
    return u8_at(game, self + 36u);
}

GT_FUNCTION(0x08BA3B94u, func_08BA3B94, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA3B9Cu, func_08BA3B9C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA3BA4u, func_08BA3BA4, Word, (Game &game, Ptr<Object_08BA3B84> self)) {
    const Ptr<Object_08BA3BA4_vtable> vtable = self->method_table;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08BA3BB8u, func_08BA3BB8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BA3BC0u, func_08BA3BC0, Word, (Game &game, Ptr<Object_08BA3B84> self)) {
    return self->f4;
}

GT_FUNCTION(0x08BA3BC8u, func_08BA3BC8, Word, (Game &game, Ptr<Object_08BA3B84> self, u32 index)) {
    return self->table_entries[index];
}

GT_FUNCTION(0x08BA3BD8u, Class_08CC0F88_set_inactive_slot_value, Word, (Game &game, Ptr<Object_08BA3B84> self, u32 value)) {
    const u32 current = u8_at(game, self + 0x25u);
    const Ptr<Object_08BA3BD8_result> object = self->slots[1u - current].f0;
    if (object != 0u) object->f4 = value;
    return object;
}

GT_FUNCTION(0x08BA3C00u, Class_08CC0F88_get_inactive_slot_value, Word, (Game &game, Ptr<Object_08BA3B84> self)) {
    const u32 current = u8_at(game, self + 0x25u);
    const Ptr<Object_08BA3C00_buffer> buffer = self->slots[1u - current].f0;
    u32 value = 0u;
    if (buffer != 0u) value = buffer->f4;
    return value;
}

GT_FUNCTION(0x08BA3C2Cu, Class_08CC0FC8_call_child_virtual_method, Word, (Game &game, Ptr<Object_08BA3C2C> self)) {
    const Ptr<Object_08BA3B84> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BA3BA4_vtable> table = child->method_table;
        const u32 method = table->child_method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BA3C50u, Class_08CC0F70_call_child_virtual_method, Word, (Game &game, Ptr<Object_08BA3C50> self)) {
    const Ptr<Object_088AFB34> object = self->child;
    if (object == 0u) return object;
    low_word_before(game, object->method_table);
    const Ptr<Object_08BA3C50_answer> answer = object->method_table;
    const u32 method_address = answer->f4;
    low_word_before(game, answer);
    return call_address(game, method_address, {object}).v0;
}

// Slot update: the slot of the object at +0x25's opposite selection takes the {value, block} pair at `source`; the previous
// block loses a use, and then the use held by the given pair is dropped, with a tail call when it was the last.
GT_FUNCTION(0x08BA3EECu, Class_08CC0F88_set_inactive_slot, Word, (Game &game, Ptr<Object_08BA3B84> object, Ptr<Object_08BA3EEC_1> source)) {
    GT_FRAME(0x10u);
    const u32 pick = u8_at(game, object + 0x25u);
    const Ptr<Object_08BA3EEC_result> block = source->block;
    const u32 value = source->f0;
    u32 second = value;
    const Ptr<Object_08BA3EEC_slot> slot = address_of(object->slots[1u - pick]);
    retain_block(game, block);
    const Ptr<Object_08BA3EEC_result> previous = slot->previous;
    slot->f0 = value;
    Ptr<Object_08BA3EEC_result> result = previous;
    if (block != previous) {
        retain_block(game, block);
        if (block != 0u) result = 1u;
        const Ptr<Object_08BA3EEC_result> old = slot->previous;
        if (old != 0u) {
            if (count_down(game, old + 4u)) {
                const GuestResult disposed = call_virtual(game, old, 8u, {old, second});
                second = disposed.a1;
                result = disposed.v0;
                if (count_down(game, old + 8u)) {
                    const GuestResult destroyed = call_virtual(game, old, 0xCu, {old, second});
                    second = destroyed.a1;
                    result = destroyed.v0;
                } else {
                    result = 1u;
                }
            } else {
                result = 1u;
            }
        }
        slot->previous = block;
    }
    if (block == 0u) return result;
    if (!count_down(game, block + 4u)) return 1u;
    const GuestResult disposed = call_virtual(game, block, 8u, {block, second});
    second = disposed.a1;
    if (!count_down(game, block + 8u)) return 1u;
    const Ptr<Object_08BA3EEC_table> table = block->f0;
    frame.close();
    low_word_before(game, table);
    return call_address(game, table->method_address, {block, second}).v0;
}

} // namespace gt::game
