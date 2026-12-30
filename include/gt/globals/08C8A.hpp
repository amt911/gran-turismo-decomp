// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08AF.hpp"

namespace gt::game {

GT_TABLE(u32, methods_08C8A120, 0x08C8A120u);
GT_TABLE(u8, data_08C8A21C, 0x08C8A21Cu);
GT_TABLE(u8, data_08C8A220, 0x08C8A220u);
GT_TABLE(u8, data_particle_corner_frames, 0x08C8A2A0u);
GT_TABLE(u8, data_08C8A320, 0x08C8A320u);
GT_TABLE(float, table_08C8A364, 0x08C8A364u);
GT_TABLE(u8, data_08C8A384, 0x08C8A384u);
GT_TABLE(float, table_08C8A388, 0x08C8A388u);
GT_TABLE(u32, table_08C8A3A8, 0x08C8A3A8u);
GT_TABLE(u32, table_08C8A408, 0x08C8A408u);
GT_GLOBAL(Object_088F6FC8_origin, g_08C8A420, 0x08C8A420u);
GT_TABLE(u8, data_08C8A444, 0x08C8A444u);
GT_TABLE(u8, data_08C8A45C, 0x08C8A45Cu);
GT_TABLE(u8, data_08C8A46C, 0x08C8A46Cu);
GT_TABLE(u8, data_static_type_descriptor, 0x08C8A47Cu);
GT_TABLE(u32, method_08C8A4D8, 0x08C8A4D8u);
GT_GLOBAL(u32, g_08C8A4DC, 0x08C8A4DCu);
GT_TABLE(u32, method_08C8A4E0, 0x08C8A4E0u);
GT_GLOBAL(u32, g_08C8A4E4, 0x08C8A4E4u);
GT_TABLE(u32, method_08C8A4E8, 0x08C8A4E8u);
GT_GLOBAL(u32, g_08C8A4EC, 0x08C8A4ECu);
GT_GLOBAL(Object_08AF92E8_2, g_08C8A554, 0x08C8A554u);
GT_TABLE(u8, data_08C8A5E4, 0x08C8A5E4u);
GT_TABLE(u8, data_08C8A5F4, 0x08C8A5F4u);
GT_TABLE(u8, data_08C8A5F8, 0x08C8A5F8u);
GT_TABLE(u32, table_08C8A620, 0x08C8A620u);
GT_GLOBAL(float, g_08C8A638, 0x08C8A638u);
GT_TABLE(u32, methods_08C8A648, 0x08C8A648u);
GT_GLOBAL(u32, g_default_flags, 0x08C8A87Cu);
GT_GLOBAL(float, g_08C8A880, 0x08C8A880u);
GT_GLOBAL(float, g_global_scale, 0x08C8A884u);
GT_GLOBAL(float, g_08C8A888, 0x08C8A888u);
GT_GLOBAL(float, g_08C8A88C, 0x08C8A88Cu);
GT_TABLE(u8, data_08C8A8A8, 0x08C8A8A8u);
GT_TABLE(u8, data_08C8AAA4, 0x08C8AAA4u);
GT_TABLE(u8, data_tuner_size, 0x08C8AB0Cu);
GT_GLOBAL(Object_0892C8DC_entry, g_08C8AB10, 0x08C8AB10u);
GT_TABLE(u8, data_maker_size, 0x08C8AE9Cu);

}  // namespace gt::game
