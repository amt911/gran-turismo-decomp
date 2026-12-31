// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_GLOBAL(Object_08B1A8E4, g_pushed_node, 0x08D62B2Cu);
GT_GLOBAL(u32, g_empty_thread_record, 0x08D62B3Cu);
GT_GLOBAL(u32, g_tagged_thread_record, 0x08D62B40u);
GT_GLOBAL(Object_08B2B918, g_block_pool, 0x08D62B80u);
GT_GLOBAL(u32, g_global_list_head_node, 0x08D62BD0u);
GT_GLOBAL(u32, g_static_object_address, 0x08D62BD4u);
GT_GLOBAL(Object_08B179F0, g_08D62BD8, 0x08D62BD8u);
GT_GLOBAL(Object_08ACD404_1, g_request_pool_lock, 0x08D62BECu);
GT_GLOBAL(Object_08B1F928, g_request_free_list, 0x08D62C78u);
GT_GLOBAL(u32, g_request_node_head, 0x08D62C7Cu);
GT_TABLE(u8, data_08D62C88, 0x08D62C88u);

}  // namespace gt::game
