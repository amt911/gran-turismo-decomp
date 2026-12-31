// Functions from 08A68000 on, in address order.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A68008u, func_08A68008, Word, (Game &game)) {
    return func_08A67FF8(game, &g_08CFF2B8);
}

GT_FUNCTION(0x08A68014u, func_08A68014, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// func_08A68070() -> a new 8-byte object constructed by Class_08CD30B0_construct_2.
GT_FUNCTION(0x08A68070u, func_08A68070, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 8u);
    (void)Class_08CD30B0_construct_2(game, object);
    return object;
}

GT_FUNCTION(0x08A680A4u, func_08A680A4, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A680B4u, func_08A680B4, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A680C4u, func_08A680C4, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A68120u, func_08A68120, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_08CFF238);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08CFF238)) != 0u) {
            (void)Class_08CD30D8_construct_2(game, &g_08CFF2C0);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08CFF238));
            (void)libc_atexit(game, 0x08A681ACu);
        }
    }
    return &g_08CFF2C0;
}

GT_FUNCTION(0x08A6818Cu, func_08A6818C, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A6819Cu, func_08A6819C, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A681ACu, func_08A681AC, Word, (Game &game)) {
    return func_08A6819C(game, &g_08CFF2C0);
}

GT_FUNCTION(0x08A681B8u, func_08A681B8, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A68214u, func_08A68214, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_08CFF230);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08CFF230)) != 0u) {
            (void)Class_08CD3100_construct_2(game, &g_08CFF2C8);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08CFF230));
            (void)libc_atexit(game, 0x08A682A0u);
        }
    }
    return &g_08CFF2C8;
}

GT_FUNCTION(0x08A68280u, func_08A68280, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68290u, func_08A68290, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A682A0u, func_08A682A0, Word, (Game &game)) {
    return func_08A68290(game, &g_08CFF2C8);
}

GT_FUNCTION(0x08A682ACu, func_08A682AC, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A682C0u, Class_08CD3128_construct, Word, (Game &game, Ptr<Object_08A6191C> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(55u));
    const u32 low = self->f4 & 0xFFu;
    self->kind = value;
    self->f4 = low;
    self->method_table = methods_08CD3128;
    return methods_08CD3128;
}

GT_FUNCTION(0x08A682E8u, Class_08CD3128_construct_2, Void, (Game &game, Ptr<Object_08A6191C> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(55u));
    const u32 low = self->f4 & 0xFFu;
    self->kind = value;
    self->f4 = low;
    self->method_table = methods_08CD3128;
}

GT_FUNCTION(0x08A68310u, func_08A68310, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A6191C> object = allocate_memory_16(game, 12u);
    (void)Class_08CD3128_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A68354u, func_08A68354, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68364u, func_08A68364, Word, (Game &game, Ptr<Object_08A6191C> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68374u, func_08A68374, Void, (Game &game, Ptr<Object_08A6191C> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// func_08A683D0() -> a new 8-byte object constructed by Class_08CD3260_construct_2.
GT_FUNCTION(0x08A683D0u, func_08A683D0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 8u);
    (void)Class_08CD3260_construct_2(game, object);
    return object;
}

GT_FUNCTION(0x08A68404u, func_08A68404, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68414u, func_08A68414, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68424u, func_08A68424, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// Function-local statics (guard, object, constructor, exit destructor): func_08A68480, func_08A67F7C,
// func_08A68214, func_08A688F0, get_static_light_mutex (built by LightMutex_create), func_08A68120.
GT_FUNCTION(0x08A68480u, func_08A68480, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_08CFF228);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08CFF228)) != 0u) {
            (void)Class_08CD3288_construct_2(game, &g_08CFF2D0);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08CFF228));
            (void)libc_atexit(game, 0x08A6850Cu);
        }
    }
    return &g_08CFF2D0;
}

GT_FUNCTION(0x08A684ECu, func_08A684EC, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A684FCu, func_08A684FC, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A6850Cu, func_08A6850C, Word, (Game &game)) {
    return func_08A684FC(game, &g_08CFF2D0);
}

GT_FUNCTION(0x08A68518u, func_08A68518, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A6852Cu, Class_08CD32B0_construct, Word, (Game &game, Ptr<Object_08A61958> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(58u));
    const u32 low = self->f4 & 0xFFu;
    self->unsigned_value.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD32B0;
    return methods_08CD32B0;
}

GT_FUNCTION(0x08A68554u, Class_08CD32B0_construct_2, Void, (Game &game, Ptr<Object_08A61958> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(58u));
    const u32 low = self->f4 & 0xFFu;
    self->unsigned_value.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD32B0;
}

GT_FUNCTION(0x08A6857Cu, func_08A6857C, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A61958> object = allocate_memory_16(game, 12u);
    (void)Class_08CD32B0_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A685C0u, func_08A685C0, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A685D0u, func_08A685D0, Word, (Game &game, Ptr<Object_08A61958> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A685E0u, func_08A685E0, Void, (Game &game, Ptr<Object_08A61958> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// func_08A6864C / func_08A67810(a, b) -> a new 16-byte object (allocate_memory_16) constructed by Class_08CD32D8_construct_2 / Class_08CD2F48_construct_2(object, _, a, b).
GT_FUNCTION(0x08A6864Cu, func_08A6864C, Word, (Game &game, u32 a, u32 b)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A61968> object = allocate_memory_16(game, 16u);
    (void)Class_08CD32D8_construct_2(game, object, 0u, a, b);
    return object;
}

GT_FUNCTION(0x08A686A0u, func_08A686A0, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A686B0u, func_08A686B0, Word, (Game &game, Ptr<Object_08A61968> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A686C0u, func_08A686C0, Void, (Game &game, Ptr<Object_08A61968> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A68780u, func_08A68780, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68790u, func_08A68790, Word, (Game &game, Ptr<Object_08A61978> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A687A0u, func_08A687A0, Void, (Game &game, Ptr<Object_08A61978> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// func_08A687FC() -> the function-local static at 0x08CFF2D8 (Class_08CD3548_construct_2 / func_08A68888).
GT_FUNCTION(0x08A687FCu, func_08A687FC, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_08CFF220);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08CFF220)) != 0u) {
            (void)Class_08CD3548_construct_2(game, &g_08CFF2D8);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08CFF220));
            (void)libc_atexit(game, 0x08A68888u);
        }
    }
    return &g_08CFF2D8;
}

GT_FUNCTION(0x08A68868u, func_08A68868, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68878u, func_08A68878, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68888u, func_08A68888, Word, (Game &game)) {
    return func_08A68878(game, &g_08CFF2D8);
}

GT_FUNCTION(0x08A68894u, func_08A68894, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A688F0u, func_08A688F0, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_08CFF218);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08CFF218)) != 0u) {
            (void)Class_08CD3570_construct_2(game, &g_08CFF2E0);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08CFF218));
            (void)libc_atexit(game, 0x08A6897Cu);
        }
    }
    return &g_08CFF2E0;
}

GT_FUNCTION(0x08A6895Cu, func_08A6895C, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A6896Cu, func_08A6896C, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A6897Cu, func_08A6897C, Word, (Game &game)) {
    return func_08A6896C(game, &g_08CFF2E0);
}

GT_FUNCTION(0x08A68988u, func_08A68988, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A6899Cu, Class_08CD3598_construct, Word, (Game &game, Ptr<Object_08A61998> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(63u));
    const u32 low = self->f4 & 0xFFu;
    self->target_index.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD3598;
    return methods_08CD3598;
}

GT_FUNCTION(0x08A689C4u, Class_08CD3598_construct_2, Void, (Game &game, Ptr<Object_08A61998> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(63u));
    const u32 low = self->f4 & 0xFFu;
    self->target_index.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD3598;
}

GT_FUNCTION(0x08A689ECu, func_08A689EC, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A61998> object = allocate_memory_16(game, 12u);
    (void)Class_08CD3598_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A68A30u, func_08A68A30, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68A40u, func_08A68A40, Word, (Game &game, Ptr<Object_08A61998> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68A50u, func_08A68A50, Void, (Game &game, Ptr<Object_08A61998> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A68A64u, Class_08CD35C0_construct, Word, (Game &game, Ptr<Object_08A619A8> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(64u));
    const u32 low = self->f4 & 0xFFu;
    self->target_index.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD35C0;
    return methods_08CD35C0;
}

GT_FUNCTION(0x08A68A8Cu, Class_08CD35C0_construct_2, Void, (Game &game, Ptr<Object_08A619A8> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(64u));
    const u32 low = self->f4 & 0xFFu;
    self->target_index.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD35C0;
}

// `new` script values: func_08A68AB4 (Class_08CD35C0_construct_2), func_08A67480 (Class_08CD2ED0_construct_2).
GT_FUNCTION(0x08A68AB4u, func_08A68AB4, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A619A8> object = allocate_memory_16(game, 12u);
    (void)Class_08CD35C0_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A68AF8u, func_08A68AF8, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68B08u, func_08A68B08, Word, (Game &game, Ptr<Object_08A619A8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68B18u, func_08A68B18, Void, (Game &game, Ptr<Object_08A619A8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A68B7Cu, func_08A68B7C, Word, (Game &game, u32 x_word)) {
    const u32 x = x_word & 0xFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 12u);
    (void)Class_08CD35E8_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A68BC0u, func_08A68BC0, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68BD0u, func_08A68BD0, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68BE0u, func_08A68BE0, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// Byte +4 = 0x42 (the rest of that word is cleared), vtable word at +0.
GT_FUNCTION(0x08A68C18u, Class_08CD3610_construct_2, Void, (Game &game, Ptr<Object_08A63714> self)) {
    put8(game, self + 4u, 0x42u);
    const Ptr<Object_08A68C18_vtable> vtable = pointer_cast<Object_08A68C18_vtable>(methods_08CD3610);
    const u32 tag = self->tag & 255u; // ins v1, zero, 8, 24 keeps the low byte
    self->method_table = vtable;
    self->tag = tag;
}

GT_FUNCTION(0x08A68CA8u, func_08A68CA8, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68CB8u, func_08A68CB8, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A68CC8u, func_08A68CC8, Word, (Game &game)) {
    return func_08A68CB8(game, &g_08CFF2E8);
}

GT_FUNCTION(0x08A68CD4u, hTextWriter_the_class, Word, (Game &game)) {
    return g_htextwriter_class;
}

GT_FUNCTION(0x08A68CE0u, hTextWriter_holder_class, Word, (Game &game)) {
    return hTextWriter_the_class(game);
}

GT_FUNCTION(0x08A68CE8u, hTextWriter_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_htextwriter_class = result;
    return result;
}

GT_FUNCTION(0x08A68D0Cu, hTextWriter_forget_class, Word, (Game &game)) {
    g_htextwriter_class = 0u;
    return ((data_text_writer_class_id) & 0xFFFF0000u);
}

// 0x08A68D18: base ctor(this), *this = vtable 0x08CCDEE0, v0 = vtable.
GT_FUNCTION(0x08A68D18u, hTextWriter_construct_2, Word, (Game &game, Ptr<hTextWriter> self, u32 source)) {
    GT_FRAME(0x10u);
    hStreamWriter_construct_2(game, pointer_cast<hStreamWriter>(self), source);
    self->method_table = methods_of_hTextWriter;
    return methods_of_hTextWriter;
}

GT_FUNCTION(0x08A68D48u, hTextWriter_construct, Void, (Game &game, Ptr<hTextWriter> self, u32 source)) {
    GT_FRAME(0x10u);
    hStreamWriter_construct_2(game, pointer_cast<hStreamWriter>(self), source);
    self->method_table = methods_of_hTextWriter;
}

GT_FUNCTION(0x08A68D78u, func_08A68D78, Void, (Game &game, Ptr<Object_08A68D78> self, u32 byte_value)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        const Ptr<Object_08A68D78_vtable> vtable = self->f0;
        put8(game, slot, byte_value);
        call_pointer(game, vtable->method, {self, slot, 1u});
    }
}

GT_FUNCTION(0x08A68DA4u, hTextWriter_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_text_writer_class_record, text_08CB03C0, 0x1Cu, 0x08A68CE8u, 0x08A69330u, 0x08A68D0Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A68E3Cu, hTextWriter_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A68E3C_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = hTextWriter_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A68EA8u, hTextWriter_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A68EA8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = hTextWriter_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A68F94u, hTextWriter_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A7026C(game, self, &g_empty_holder);
    }
    return hTextWriter_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A68FD4u, func_08A68FD4, Word, (Game &game, u32 next_a0, u32 source)) {
    return func_08A7027C(game, next_a0, source);
}

GT_FUNCTION(0x08A68FDCu, func_08A68FDC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7027C(game, target, source);
}

GT_FUNCTION(0x08A68FE4u, func_08A68FE4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7026C(game, target, source);
}

GT_FUNCTION(0x08A68FECu, func_08A68FEC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7026C(game, target, source);
}

// 0x08A69084: the same shape with a 0x1C block, construct 0x08A68D48 and init 0x08A7026C.
GT_FUNCTION(0x08A69084u, hTextWriter_new_object_for, Word, (Game &game, u32 out, u32 holder)) {
    GT_FRAME(0x20u);
    const Ptr<hTextWriter> object = allocate_memory(game, 0x1Cu, 4u);
    hTextWriter_construct(game, object, holder);
    put(game, frame.at(0u), object);
    return func_08A7026C(game, out, frame.at(0u));
}

// 0x08A690E4: allocates a 0x1C-byte object filled with 4 (0x08A5BC20), builds it with 0x08A68D48(allocated, second), then hands it to
// 0x08A7026C(self, &allocated).
GT_FUNCTION(0x08A690E4u, hTextWriter_new_object_for_2, Void, (Game &game, u32 self, u32 second)) {
    GT_FRAME(0x20u);
    const Ptr<hTextWriter> allocated = allocate_memory(game, 0x1Cu, 4u);
    hTextWriter_construct(game, allocated, second);
    put(game, frame.at(0u), allocated);
    func_08A7026C(game, self, frame.at(0u));
}

// 0x08A69144 (a0 = the object): builds a pair of temporaries at sp (sp+4 the second), runs the body over them, drops the
// object into the first one only when they differ, then releases both.
GT_FUNCTION(0x08A69144u, func_08A69144, Word, (Game &game, u32 object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, second, 4u);
    func_08A71E18(game, &local_0, &g_empty_holder);
    hTextWriter_new_object_for_2(game, address_of(second), address_of(local_0));
    if (object != address_of(second)) gt_core_holder_reset(game, object, second);
    gt_core_holder_destroy(game, &second);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A691ACu, func_08A691AC, Word, (Game &game, Ptr<hTextWriter> self)) {
    self->method_table = methods_of_hTextWriter;
    return hStreamWriter_destroy_2(game, pointer_cast<hStreamWriter>(self));
}

GT_FUNCTION(0x08A691BCu, hTextWriter_destroy, Word, (Game &game, Ptr<hTextWriter> self)) {
    self->method_table = methods_of_hTextWriter;
    return hStreamWriter_destroy_2(game, pointer_cast<hStreamWriter>(self));
}

GT_FUNCTION(0x08A691CCu, hTextWriter_destroy_and_free, Void, (Game &game, Ptr<hTextWriter> self)) {
    self->method_table = methods_of_hTextWriter;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A70A48u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A69514u, hSymbol_the_class, Word, (Game &game)) {
    return g_hsymbol_class;
}

// func_08A69520(size) -> allocate_memory(size, 4).
GT_FUNCTION(0x08A69520u, func_08A69520, Word, (Game &game, u32 size)) {
    return allocate_memory(game, size, 4u);
}

GT_FUNCTION(0x08A69528u, func_08A69528, Void, (Game &game, Ptr<Object_08A69528> ptr)) {
    free_memory(game, ptr);
}

// forward_to_global_object(x) -> compare_named_string_table_row(0x08CFF060, x).
GT_FUNCTION(0x08A69530u, forward_to_global_object, Word, (Game &game, Ptr<u32> holder)) {
    GT_FRAME(0x10u);
    return compare_named_string_table_row(game, pointer_cast<Object_08AAC96C>(&g_name_registry), holder);
}

GT_FUNCTION(0x08A69554u, func_08A69554, Void, (Game &game)) {
    func_08AAC930(game);
}

GT_FUNCTION(0x08A69560u, hSymbol_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hsymbol_class = result;
    return result;
}

GT_FUNCTION(0x08A69584u, hSymbol_forget_class, Word, (Game &game)) {
    g_hsymbol_class = 0u;
    return ((data_h_symbol_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A69590u, hSymbol_holder_class, Word, (Game &game)) {
    return hSymbol_the_class(game);
}

GT_FUNCTION(0x08A69598u, hSymbol_value, Void, (Game &)) {
}

GT_FUNCTION(0x08A695A0u, hSymbol_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_symbol_class_record, text_08CB0454, 0x18u, 0x08A69560u, 0x08A6AB5Cu, 0x08A69584u);
    }
    return 0xFFFFu;
}

// get_second_string with other constants:
GT_FUNCTION(0x08A69608u, hSymbol_to_string, Word, (Game &game, Ptr<hSymbol> value, Ptr<Object_08A69608_1> object)) {
    GT_FRAME(0x10u);
    {
        const Ptr<hSymbol> self = value;
        String_copy(game, pointer_cast<Object_08B88F44>(self), address_of(object->string_object->f4));
        return self;
    }
}

// increment_reference_count(count *) -> 1 (a reference count incremented atomically).
GT_FUNCTION(0x08A69638u, increment_reference_count, Word, (Game &game, Ptr<Object_08A69638> self)) {
    self->reference_count += 1u;
    return 1u;
}

// ---- 0x08A6969C: obj = 0x08AACAF8(0x08CFF060); this->+0 = obj; when obj, tail 0x08A69638(obj); v0 = obj. ----
GT_FUNCTION(0x08A6969Cu, acquire_name_entry, Word, (Game &game, Ptr<Object_08A6969C> self, u32 key)) {
    GT_FRAME(0x10u);
    const u32 object = find_or_create_name_entry(game, &g_name_registry, key);
    self->f0 = object;
    if (object != 0u) { frame.close(); return increment_reference_count(game, object); }
    return object;
}

// get_global_reference(holder *out): *out = the global at 0x08CFF0E0, retained when not null.
GT_FUNCTION(0x08A696E4u, get_global_reference, Void, (Game &game, Ptr<u32> destination)) {
    constexpr u32 kSharedRoot = &g_shared_symbol_root;
    const Ptr<Object_0881B068> root = word(game, kSharedRoot);
    *destination = root;
    if (root != 0u) increment_reference_count(game, pointer_cast<Object_08A69638>(root));
}

// get_global_reference with other constants:
GT_FUNCTION(0x08A69708u, construct_from_global_reference, Void, (Game &game, Ptr<Object_08A69708> self)) {
    constexpr u32 kSharedRoot = &g_shared_symbol_root;
    const u32 root = word(game, kSharedRoot);
    self->root = root;
    if (root != 0u) increment_reference_count(game, root);
}

// Symbol_copy(node **to, node *const *from): copies the pointer and takes a reference to it.
GT_FUNCTION(0x08A6972Cu, Symbol_copy, Word, (Game &game, Ptr<u32> destination, Ptr<u32> source)) {
    const Ptr<Object_0881B068> node = *source;
    *destination = node;
    if (node != 0u) return increment_reference_count(game, pointer_cast<Object_08A69638>(node));
    return node;
}

// hSymbol_to_symbol(this, other) -> this, after copying other's counted pointer at +0x14 (Symbol_copy).
GT_FUNCTION(0x08A6974Cu, hSymbol_to_symbol, Word, (Game &game, Ptr<hSymbol> self, Ptr<Object_08A6974C_1> object)) {
    {
        GT_FRAME(0x10u);
        (void)Symbol_copy(game, pointer_cast<u32>(self), address_of(object->f14));
    }
    return self;
}

// Symbol_copy with other constants:
GT_FUNCTION(0x08A69778u, copy_reference, Word, (Game &game, Ptr<Object_08A69778> self, Ptr<Object_08A69778_1> object)) {
    const u32 node = object->node;
    self->node = node;
    if (node != 0u) return increment_reference_count(game, node);
    return node;
}

GT_FUNCTION(0x08A697D0u, func_08A697D0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A697D8u, func_08A697D8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A697E0u, func_08A697E0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A697E8u, func_08A697E8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A6981Cu, hSymbol_to_uint64, Word, (Game &game, Ptr<hSymbol> self)) {
    const Ptr<Object_08A695FC_field> inner = self->symbol_value;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = 0u;
    return static_cast<u32>(parse_prefixed_uint64(game, inner->string, &local_0));
}

GT_FUNCTION(0x08A69844u, hSymbol_to_uint32, Word, (Game &game, Ptr<hSymbol> self)) {
    const Ptr<Object_08A695FC_field> inner = self->symbol_value;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = 0u;
    return parse_unsigned_with_radix(game, inner->string, &local_0);
}

GT_FUNCTION(0x08A698C4u, hSymbol_to_int64, Word, (Game &game, Ptr<hSymbol> self)) {
    const Ptr<Object_08A695FC_field> inner = self->symbol_value;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = 0u;
    return static_cast<u32>(parse_prefixed_uint64(game, inner->string, &local_0));
}

GT_FUNCTION(0x08A698ECu, hSymbol_to_int32, Word, (Game &game, Ptr<hSymbol> self)) {
    const Ptr<Object_08A695FC_field> inner = self->symbol_value;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = 0u;
    return parse_unsigned_with_radix(game, inner->string, &local_0);
}

GT_FUNCTION(0x08A6996Cu, hSymbol_to_bool, Word, (Game &game, Ptr<hSymbol> self)) {
    const Ptr<Object_08A695FC_field> inner = self->symbol_value;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = 0u;
    return parse_prefixed_number(game, inner->string, &local_0);
}

// Field 0x4u of the object at +0x14.
GT_FUNCTION(0x08A69994u, func_08A69994, Word, (Game &game, Ptr<Object_08A69994> self)) {
    const Ptr<Object_08A69994_object> object = self->f14;
    return object->f4;
}

GT_FUNCTION(0x08A69A0Cu, convert_to_symbol_holder, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A69A0C_1> source)) {
    const u32 object = source->symbol;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hSymbol_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->symbol);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    assign_symbol_from_holder(game, address_of(made), source);
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A69ABCu, convert_value_to_symbol, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    convert_to_symbol_holder(game, out, source);
}

GT_FUNCTION(0x08A69AFCu, convert_value_to_symbol_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return convert_to_symbol_holder(game, self, argument_value);
}

// 0x08A69BFC: a0 = object word, a1 = a name string. A non-empty name is looked up through 0x08AACAF8 (the word at a0 is the
// answer); the header word of the temporary decides the release of its block; then the object is handed to 0x08A69638.
GT_FUNCTION(0x08A69BFCu, intern_name_from_text, Word, (Game &game, Ptr<Object_08A69BFC> self, Ptr<u8> text)) {
    GT_FRAME(0x20u);
    self->f0 = 0u;
    if (text != 0u && *text != 0u) {
        GT_LOCAL(u32, slot, 4u);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&slot), text, frame.at(1u));
        self->f0 = find_or_create_name_entry(game, &g_name_registry, &slot);
        const u32 header = slot;
        const u32 block = header - 0xCu;
        if (block != &g_empty_string_sentinel) {
            const s32 r = static_cast<s32>(exchange_and_add(game, header - 4u, 0xFFFFFFFFu));
            if (r <= 0) (void)String_free_block(game, block);
        }
    } else {
        self->f0 = g_shared_symbol_root;
    }
    const u32 obj = self->f0;
    u32 result = obj;
    if (obj != 0u) (void)(result = increment_reference_count(game, obj));
    return result;
}

GT_FUNCTION(0x08A69D3Cu, release_name_reference, Void, (Game &game, Ptr<Object_08A69528> object)) {
    const u32 value = object->reference_count;
    const u32 answer = value - 1u;
    object->reference_count = answer;
    if (value != 1u) return;
    remove_and_free_name_entry(game, object);
}

// Symbol_release(holder): release_name_reference(*holder) when the holder isn't empty.
GT_FUNCTION(0x08A69D68u, Symbol_release, Void, (Game &game, Ptr<u32> holder)) {
    const Ptr<Object_0881B068> node = *holder;
    if (node != 0u) release_name_reference(game, pointer_cast<Object_08A69528>(node));
}

// 0x08A69E50: sltu (answer < bound) then xori 1 -> the answer is at least the bound.
GT_FUNCTION(0x08A69E50u, is_bound_at_most_virtual_key, Void, (Game &game, Ptr<Object_08A69E50> self, u32 destination, u32, Ptr<Object_08A69E50_3> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, answer_block, 0u);
    GT_LOCAL(u32, temporary, 4u);
    const Ptr<Object_08A69E50_callable> callable = object->callable;
    if (callable == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A69E50_vtable> vtable = callable->f0;
    const u32 slot = vtable->method;
    call_pointer(game, slot, {address_of(answer_block), callable});
    // After the jalr the asm reads the answer from the block (`lw $v0, 0($sp)`), not from the virtual call's v0.
    const u32 answer = answer_block;
    const u32 bound = self->bound;
    adhoc_new_bool_object(game, address_of(temporary), static_cast<u32>(answer >= bound));
    if (destination != address_of(temporary)) gt_core_holder_reset(game, destination, temporary);
    gt_core_holder_destroy(game, &temporary);
    Symbol_release(game, &answer_block);
}

// is_bound_below_virtual_key(this, out, _, holder): out = a bool value of whether this +0x14 is (unsigned) below the
// key the held object's virtual +0x5C builds.
GT_FUNCTION(0x08A69EF4u, is_bound_below_virtual_key, Void, (Game &game, Ptr<Object_08A69EF4> self, u32 out, u32, Ptr<Object_08A69EF4_3> key_holder)) {
    const Ptr<Object_08A69EF4_object> object = key_holder->f0;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, object->f0->f5C, {address_of(local_0), object});
    const u32 less = self->f14 < local_0 ? 1u : 0u;
    (void)adhoc_new_bool_object(game, address_of(local_4), less);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    Symbol_release(game, &local_0);
}

// 0x08A69F94: sltu (bound < answer) then xori 1 -> the bound is at least the answer (so the answer is at most it).
// Its own body (not callable_vs_member): the answer is the word the callee wrote into the answer block (asm: `lw v0,
// 0($sp)` after the jalr), not the callee's v0.
GT_FUNCTION(0x08A69F94u, is_bound_at_least_virtual_key, Void, (Game &game, Ptr<Object_08A69F94> self, u32 destination, u32, Ptr<Object_08A69F94_3> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, answer_block, 0u);
    GT_LOCAL(u32, temporary, 4u);
    const Ptr<Object_08A69F94_callable> callable = object->f0;
    if (callable == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A69F94_vtable> vtable = callable->f0;
    const u32 slot = vtable->method;
    call_pointer(game, slot, {address_of(answer_block), callable});
    const u32 answer = answer_block;
    const u32 bound = self->bound;
    adhoc_new_bool_object(game, address_of(temporary), static_cast<u32>(bound >= answer));
    if (destination != address_of(temporary)) gt_core_holder_reset(game, destination, temporary);
    gt_core_holder_destroy(game, &temporary);
    Symbol_release(game, &answer_block);
}

// 0x08A6A038: the +0x5C accessor compared with a0+0x14 (value < limit).
GT_FUNCTION(0x08A6A038u, is_bound_above_virtual_key, Void, (Game &game, Ptr<Object_08A6A038> self, u32 destination, u32, Ptr<Object_08A6A038_3> key_holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08A6A038_object> object = key_holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->f0->f5C;
    call_pointer(game, method, {address_of(local_0), object});
    const u32 limit = self->limit;
    const u32 value = local_0;
    adhoc_new_bool_object(game, address_of(local_4), value < limit ? 1u : 0u);
    if (destination != address_of(local_4)) gt_core_holder_reset(game, destination, local_4);
    gt_core_holder_destroy(game, &local_4);
    Symbol_release(game, &local_0);
}

// 0x08A6A0D8: xor of the two words, then sltu zero -> the answer differs from the bound.
GT_FUNCTION(0x08A6A0D8u, is_bound_not_equal_virtual_key, Void, (Game &game, Ptr<Object_08A6A0D8> self, u32 destination, u32, Ptr<Object_08A6A0D8_3> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, answer_block, 0u);
    GT_LOCAL(u32, temporary, 4u);
    const Ptr<Object_08A6A0D8_callable> callable = object->callable;
    if (callable == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A6A0D8_vtable> vtable = callable->f0;
    const u32 slot = vtable->f5C;
    call_pointer(game, slot, {address_of(answer_block), callable});
    // The asm reloads the answer from sp+0 after the jalr (`lw $v0, 0($sp)`); the callee's v0 is overwritten.
    const u32 answer = answer_block;
    const u32 differ = answer ^ self->f14;
    adhoc_new_bool_object(game, address_of(temporary), static_cast<u32>(differ != 0u));
    if (destination != address_of(temporary)) gt_core_holder_reset(game, destination, temporary);
    gt_core_holder_destroy(game, &temporary);
    Symbol_release(game, &answer_block);
}

// is_bound_equal_virtual_key(this, out, _, holder): out = a bool value of whether this +0x14 equals the key the held
// object's virtual +0x5C builds.
GT_FUNCTION(0x08A6A17Cu, is_bound_equal_virtual_key, Void, (Game &game, Ptr<Object_08A6A17C> self, u32 out, u32, Ptr<Object_08A6A17C_3> key_holder)) {
    const Ptr<Object_08A6A17C_object> object = key_holder->f0;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, object->f0->f5C, {address_of(local_0), object});
    (void)adhoc_new_bool_object(game, address_of(local_4), self->f14 == local_0 ? 1u : 0u);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    Symbol_release(game, &local_0);
}

// assign_reference_2(node **to, node *const *from) -> to: assignment of a counted pointer (retain the new
// node, release the old one, store) unless to == from.
GT_FUNCTION(0x08A6A23Cu, assign_reference_2, Word, (Game &game, Ptr<u32> to, Ptr<Object_08A6A23C_1> from)) {
    if (to != from) {
        GT_FRAME(0x10u);
        if (const Ptr<Object_0881B068> incoming = from->reference; incoming != 0u) (void)increment_reference_count(game, pointer_cast<Object_08A69638>(incoming));
        if (const Ptr<Object_0881B068> outgoing = *to; outgoing != 0u) (void)release_name_reference(game, pointer_cast<Object_08A69528>(outgoing));
        *to = from->reference;
    }
    return to;
}

// hSymbol_assign_value(this, holder): the key +0x14 = the key the held object's virtual +0x5C builds.
GT_FUNCTION(0x08A6A2A0u, hSymbol_assign_value, Void, (Game &game, Ptr<hSymbol> self, Ptr<Object_08A6A2A0_1> key_holder)) {
    const Ptr<Object_08A6A2A0_object> object = key_holder->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A6A23C_1, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, object->method_table->f5C, {address_of(local_0), object});
    (void)assign_reference_2(game, address_of(self->symbol_value), &local_0);
    Symbol_release(game, pointer_cast<u32>(&local_0));
}

// Registers a script handler on the object at a0: builds its text, swaps the handle at +0x38,
// registers two callbacks and six word-pair tables, then registers a final callback.
GT_FUNCTION(0x08A6A94Cu, hSymbol_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08C2441C_2, local_8, 8u);
    GT_LOCAL(Object_08C2441C_2, local_10, 0x10u);
    GT_LOCAL(Object_08C2441C_2, local_18, 0x18u);
    GT_LOCAL(Object_08C2441C_2, local_20, 0x20u);
    GT_LOCAL(Object_08C2441C_2, local_28, 0x28u);
    GT_LOCAL(Object_08C2441C_2, local_30, 0x30u);
    const u32 slot = frame.at(4u);
    const Ptr<Object_0880FA20_table> vtable = self->method_table;
    const u32 method = vtable->registration_method;
    String_from_text(game, slot, text_08CB04F4, frame.at(1u));
    call_pointer(game, method, {self, slot});
    const u32 data = word(game, slot);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A6AB68u);
    register_value_member_with_pair(game, self, table_member_registrations, 0x08A6A308u);
    local_30.low = method_08C8EDBC[0u];
    local_30.high = g_08C8EDC0;
    register_member_object(game, self, table_08CF6FC0, &local_30);
    local_28.low = method_08C8EDB4[0u];
    local_28.high = g_08C8EDB8;
    register_member_object(game, self, table_08CF6F9C, &local_28);
    local_20.low = method_08C8EDAC[0u];
    local_20.high = g_08C8EDB0;
    register_member_object(game, self, table_08CF6FB8, &local_20);
    local_18.low = method_08C8EDA4[0u];
    local_18.high = g_08C8EDA8;
    register_member_object(game, self, table_08CF6FBC, &local_18);
    local_10.low = method_08C8ED9C[0u];
    local_10.high = g_08C8EDA0;
    register_member_object(game, self, table_08CF6FA8, &local_10);
    local_8.low = method_08C8ED94[0u];
    local_8.high = g_08C8ED98;
    register_member_object(game, self, table_08CF6FB0, &local_8);
    return register_attribute(game, self, text_08CB04FC, 0x08A69598u, 0x08A69598u);
}

GT_FUNCTION(0x08A6AB68u, create_object_from_global_text, Void, (Game &game, u32 result)) {
    // Creates a 0x18-byte object holding a temporary string and assigns it to the pointer in a0.
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, temporary, 8u);
    get_global_reference(game, &text);
    const Ptr<hSymbol> object = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = pointer_cast<u8>(methods_of_hSymbol);
    Symbol_copy(game, address_of(object->symbol_value), &text);
    local_0 = object;
    Holder_copy(game, &temporary, address_of(local_0));
    if (result != address_of(temporary)) gt_core_holder_reset(game, result, temporary);
    gt_core_holder_destroy(game, &temporary);
    Symbol_release(game, &text);
}

GT_FUNCTION(0x08A6ACA8u, hStringStream_the_class, Word, (Game &game)) {
    return g_hstringstream_class;
}

GT_FUNCTION(0x08A6ACB4u, hStringStream_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hstringstream_class = result;
    return result;
}

GT_FUNCTION(0x08A6ACD8u, hStringStream_forget_class, Word, (Game &game)) {
    g_hstringstream_class = 0u;
    return ((data_string_stream_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A6ACE4u, hStringStream_holder_class, Word, (Game &game)) {
    return hStringStream_the_class(game);
}

GT_FUNCTION(0x08A6ACECu, func_08A6ACEC, Void, (Game &game, Ptr<hStringStream> self, u32 value)) {
    self->position = value;
}

GT_FUNCTION(0x08A6ACF4u, func_08A6ACF4, Word, (Game &game, Ptr<hStringStream> self)) {
    return self->position;
}

GT_FUNCTION(0x08A6ACFCu, hStringStream_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_string_stream_class_record, text_08CB050C, 0x24u, 0x08A6ACB4u, 0x08A6B154u, 0x08A6ACD8u);
    }
    return 0xFFFFu;
}

// Field -0xCu of the object at +0x1C.
GT_FUNCTION(0x08A6AD58u, hStringStream_byte_count, Word, (Game &game, Ptr<hStringStream> self)) {
    const u32 object = self->buffer;
    return word(game, object + -0xCu);
}

// Address of an element of a counted array, or null when out of range.
GT_FUNCTION(0x08A6AD64u, hStringStream_byte_address, Word, (Game &game, Ptr<hStringStream> self, u32 index)) {
    const u32 data = self->buffer;
    const bool inside = index < word(game, data - 0xCu);
    return inside ? data + index : 0u;
}

// 0x08A6AD7C (a0 = object, a1 = an argument): the virtual at +0x11C of *a0 (a0 = the object) first, then
// 0x08B855E0(this + 0x1C, a1) and the two words +0x18 = 1 and +0x14 = 0. v0 = v1 = 1.
GT_FUNCTION(0x08A6AD7Cu, assign_string_and_set_flags, Void, (Game &game, Ptr<Object_08A6AD7C> self, Ptr<u32> argument_value)) {
    GT_FRAME(0x10u);
    call_pointer(game, self->method_table->f11C, {self});
    String_assign(game, address_of(self->string), argument_value);
    self->f18 = 1u;
    self->f14 = 0u;
}

GT_FUNCTION(0x08A6ADD0u, hStringStream_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A6ADD0_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = hStringStream_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A6AE3Cu, hStringStream_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_08A6AE3C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = hStringStream_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A6AEE8u, func_08A6AEE8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A71E10(game, target, source);
}

GT_FUNCTION(0x08A6AEF0u, func_08A6AEF0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A71E10(game, target, source);
}

GT_FUNCTION(0x08A6AEF8u, func_08A6AEF8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A71E20(game, target, source);
}

GT_FUNCTION(0x08A6AF00u, func_08A6AF00, Word, (Game &game, u32 target, u32 source)) {
    return func_08A71E20(game, target, source);
}

GT_FUNCTION(0x08A6AF08u, hStringStream_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A71E10(game, out, &g_empty_holder);  // a holder that holds nothing
    hStringStream_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A6AF48u, hStringStream_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_08A71E10(game, out, &g_empty_holder);  // a holder that holds nothing
    hStringStream_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A6AF88u, hStringStream_initialize_string_stream_from_text, Word, (Game &game, Ptr<hStringStream> value)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        const Ptr<hStringStream> self = value;
        String_from_text(game, pointer_cast<Object_08B85EB8>(self), table_constant_string_default_text, slot);
        return self;
    }
}

GT_FUNCTION(0x08A6B03Cu, func_08A6B03C, Void, (Game &game, Ptr<hStringStream> self)) {
    clear_buffer(game, self);
}

// 0x08A6B5E0: allocates a 0x24-byte object filled with 4 (0x08A5BC20), builds it with 0x08A6B590(allocated, second), then hands it to
// 0x08A71E10(self, &allocated).
GT_FUNCTION(0x08A6B5E0u, hStringStream_new_object_for, Void, (Game &game, u32 self, u32 second)) {
    GT_FRAME(0x20u);
    const Ptr<hStringStream> allocated = allocate_memory(game, 0x24u, 4u);
    hStringStream_construct(game, allocated, second);
    put(game, frame.at(0u), allocated);
    func_08A71E10(game, self, frame.at(0u));
}

// 0x08A6B6E8: the same shape with a 0x24 block, construct 0x08A6B590 and init 0x08A71E10.
GT_FUNCTION(0x08A6B6E8u, hStringStream_new_object_for_2, Word, (Game &game, u32 out, u32 holder)) {
    GT_FRAME(0x20u);
    const Ptr<hStringStream> object = allocate_memory(game, 0x24u, 4u);
    hStringStream_construct(game, object, holder);
    put(game, frame.at(0u), object);
    return func_08A71E10(game, out, frame.at(0u));
}

// 0x08A6B748: base constructor, vtable at +0, the member at +0x1C built from a1, then +0x14/+0x20 cleared; v0 is that
// member's result.
GT_FUNCTION(0x08A6B748u, hStringStream_construct_2, Word, (Game &game, Ptr<hStringStream> self, Ptr<u32> source)) {
    GT_FRAME(0x10u);
    hStream_construct(game, pointer_cast<Object_08A719F0>(self));
    self->method_table = methods_of_hStringStream;
    const u32 result = String_copy(game, self + 0x1Cu, source);
    self->is_reading = 0u;
    self->position = 0u;
    return result;
}

// ---- 0x08A6B9EC: obj = this->+0 (0x08A5BB7C(0x08CB05D8) when null); tail 0x08A81C60(obj, a1). ----
GT_FUNCTION(0x08A6B9ECu, insert_entries_from_collection_2, Word, (Game &game, Ptr<Object_08A6B9EC> self, u32 arg)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A80F84> object = self->f0;
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    return insert_entries_from_collection(game, object, arg);
}

GT_FUNCTION(0x08A6BA34u, func_08A6BA34, Void, (Game &game, u32 out, u32 source)) {
    hMap_holder_from(game, out, source);
}

GT_FUNCTION(0x08A6BA3Cu, func_08A6BA3C, Word, (Game &game, u32 out)) {
    return hMap_new_object(game, out);
}

GT_FUNCTION(0x08A6BA44u, func_08A6BA44, Void, (Game &game, Ptr<u32> out)) {
    hMap_new_object(game, out);
}

GT_FUNCTION(0x08A6BA4Cu, func_08A6BA4C, Word, (Game &game, u32 out, u32 source)) {
    return hMap_holder_from(game, out, source);
}

// Calls 08A8207C with the object in *a1 and a temporary string made from a2; returns a0.
GT_FUNCTION(0x08A6BA54u, find_entry_by_text, Word, (Game &game, Ptr<u32> self, Ptr<Object_08A6BA54_1> holder, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08A80F84> object = holder->f0;
    if (object == 0) gt_core_null_object_check(game);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), source, frame.at(1u));
    StringObject_make(game, &local_8, &local_4);
    find_entry_as_pair(game, self, object, address_of(local_8));
    gt_core_holder_destroy(game, &local_8);
    const u32 text = local_4;
    const u32 representation = text - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const u32 references = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, representation);
    }
    return self;
}

// Makes a string from `text`, converts it, hands the result to the held object, then releases both temporaries. The string's
// shared block is freed when its count runs out, unless it is the empty one.
GT_FUNCTION(0x08A6BB28u, erase_entry_by_text, Void, (Game &game, Ptr<Object_08A6BB28> holder, u32 text)) {
    GT_FRAME(0x30u);
    const u32 locals = frame.at(0u);
    const Ptr<Object_08A80F84> target = holder->f0;
    if (target == 0u) gt_core_null_object_check(game);
    String_from_text(game, locals + 4u, text, locals + 1u);
    StringObject_make(game, locals + 8u, locals + 4u);
    erase_entry_by_key(game, target, locals + 8u);
    gt_core_holder_destroy(game, locals + 8u);
    const u32 characters = word(game, locals + 4u);
    const u32 block = characters - 0xCu;
    if (block == &g_empty_string_sentinel) {
    } else {
        const u32 count = exchange_and_add(game, characters - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, block);
    }
}

GT_FUNCTION(0x08A6BF34u, hString_the_class, Word, (Game &game)) {
    return g_hstring_class;
}

GT_FUNCTION(0x08A6BF40u, hString_holder_class, Word, (Game &game)) {
    return hString_the_class(game);
}

GT_FUNCTION(0x08A6BF48u, hString_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hstring_class = result;
    return result;
}

GT_FUNCTION(0x08A6BF6Cu, hString_forget_class, Word, (Game &game)) {
    g_hstring_class = 0u;
    return ((data_h_string_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A6BF78u, hString_value, Void, (Game &)) {
}

GT_FUNCTION(0x08A6BF80u, func_08A6BF80, Word, (Game &, u32 self)) {
    return self + 20u;
}

// hString_to_symbol(this, other) -> this, after set_interned_name(this, other + 0x14);
// copy_string_2(this, -, x) -> this, after String_copy(this, x).
GT_FUNCTION(0x08A6BF88u, hString_to_symbol, Word, (Game &game, Ptr<hString> self, u32 other)) {
    {
        GT_FRAME(0x10u);
        (void)set_interned_name(game, pointer_cast<Object_08A69654>(self), other + 0x14u);
    }
    return self;
}

GT_FUNCTION(0x08A6BFB4u, func_08A6BFB4, Word, (Game &game, Ptr<Object_08A6BFB4> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A6BFBCu, func_08A6BFBC, DoubleWord, (Game &game, Ptr<Object_08A6BFBC> self, u32 base)) {
    return parse_uint64(game, self->text, 0u, base);
}

GT_FUNCTION(0x08A6BFCCu, func_08A6BFCC, Word, (Game &game, Ptr<Object_08A6BFCC> handle)) {
    const u32 value = handle->f14;
    return word(game, value + -12u);
}

// Field -0xCu of the object at +0x14.
GT_FUNCTION(0x08A6BFD8u, hString_byte_count, Word, (Game &game, Ptr<hString> self)) {
    const Ptr<Object_08838DA8_1> object = self->string_data;
    return word(game, object + -0xCu);
}

// hStringStream_byte_address with other constants:
GT_FUNCTION(0x08A6BFE4u, hString_byte_address, Word, (Game &game, Ptr<hString> self, u32 index)) {
    const Ptr<Object_08838DA8_1> data = self->string_data;
    const bool inside = index < word(game, data - 0xCu);
    return inside ? data + index : 0u;
}

GT_FUNCTION(0x08A6BFFCu, func_08A6BFFC, Word, (Game &game, Ptr<Object_08A6BFFC> self)) {
    return self->f14;
}

} // namespace gt::game
