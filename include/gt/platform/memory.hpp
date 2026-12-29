// Blocks of the console's memory, and the processor's cache. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"
#include "platform/answers.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 total_free_mem_size = 0x08C7A928u;
inline constexpr u32 alloc_memory_block = 0x08C7A930u;
inline constexpr u32 free_memory_block = 0x08C7A938u;
inline constexpr u32 max_free_mem_size = 0x08C7A948u;
inline constexpr u32 get_memory_block_address = 0x08C7A950u;
inline constexpr u32 alloc_partition_memory = 0x08C7A968u;
inline constexpr u32 get_block_head_addr = 0x08C7A970u;
inline constexpr u32 free_partition_memory = 0x08C7A978u;
inline constexpr u32 dcache_writeback_all = 0x08C7AAD8u;
inline constexpr u32 dcache_writeback_invalidate_all = 0x08C7AAE0u;
inline constexpr u32 dcache_invalidate_range = 0x08C7AAE8u;
inline constexpr u32 dcache_writeback_invalidate_range = 0x08C7AAF0u;
inline constexpr u32 dcache_writeback_range = 0x08C7AAF8u;
}  // namespace stub

// sceKernelTotalFreeMemSize
inline u32 total_free_mem_size(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::total_free_mem_size, &host::total_free_mem_size);
    return call_address(game, stub::total_free_mem_size, {}).v0;
}

// SysMemUserForUser_FE707FDF (the table of PPSSPP v1.19.3)
inline s32 alloc_memory_block(Game &game, u32 name, u32 type, u32 bytes, u32 options) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::alloc_memory_block, &host::alloc_memory_block, name, type, bytes, options);
    return signed_of(call_address(game, stub::alloc_memory_block, {name, type, bytes, options}).v0);
}

// SysMemUserForUser_50F61D8A (the table of PPSSPP v1.19.3)
inline s32 free_memory_block(Game &game, u32 block) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::free_memory_block, &host::free_memory_block, block);
    return signed_of(call_address(game, stub::free_memory_block, {block}).v0);
}

// sceKernelMaxFreeMemSize
inline u32 max_free_mem_size(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::max_free_mem_size, &host::max_free_mem_size);
    return call_address(game, stub::max_free_mem_size, {}).v0;
}

// SysMemUserForUser_DB83A952 (the table of PPSSPP v1.19.3)
inline s32 get_memory_block_address(Game &game, u32 block, u32 address) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::get_memory_block_address, &host::get_memory_block_address, block, address);
    return signed_of(call_address(game, stub::get_memory_block_address, {block, address}).v0);
}

// sceKernelAllocPartitionMemory
inline s32 alloc_partition_memory(Game &game, s32 partition, u32 name, s32 type, u32 bytes, u32 address) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::alloc_partition_memory, &host::alloc_partition_memory, partition, name, type, bytes,
        address);
    return signed_of(call_address(game, stub::alloc_partition_memory, {static_cast<u32>(partition), name, static_cast<u32>(type), bytes, address}).v0);
}

// sceKernelGetBlockHeadAddr
inline u32 get_block_head_addr(Game &game, s32 block) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::get_block_head_addr, &host::get_block_head_addr, block);
    return call_address(game, stub::get_block_head_addr, {static_cast<u32>(block)}).v0;
}

// sceKernelFreePartitionMemory
inline s32 free_partition_memory(Game &game, s32 block) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::free_partition_memory, &host::free_partition_memory, block);
    return signed_of(call_address(game, stub::free_partition_memory, {static_cast<u32>(block)}).v0);
}

// sceKernelDcacheWritebackAll
inline void dcache_writeback_all(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::dcache_writeback_all, &host::dcache_writeback_all);
    call_address(game, stub::dcache_writeback_all, {});
}

// sceKernelDcacheWritebackInvalidateAll
inline void dcache_writeback_invalidate_all(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::dcache_writeback_invalidate_all, &host::dcache_writeback_invalidate_all);
    call_address(game, stub::dcache_writeback_invalidate_all, {});
}

// sceKernelDcacheInvalidateRange
inline void dcache_invalidate_range(Game &game, u32 address, u32 bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::dcache_invalidate_range, &host::dcache_invalidate_range, address, bytes);
    call_address(game, stub::dcache_invalidate_range, {address, bytes});
}

// sceKernelDcacheWritebackInvalidateRange
inline void dcache_writeback_invalidate_range(Game &game, u32 address, u32 bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::dcache_writeback_invalidate_range, &host::dcache_writeback_invalidate_range, address,
        bytes);
    call_address(game, stub::dcache_writeback_invalidate_range, {address, bytes});
}

// sceKernelDcacheWritebackRange
inline void dcache_writeback_range(Game &game, u32 address, u32 bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::dcache_writeback_range, &host::dcache_writeback_range, address, bytes);
    call_address(game, stub::dcache_writeback_range, {address, bytes});
}

}  // namespace gt::platform
