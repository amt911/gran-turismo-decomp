#include "platform/user_memory.hpp"

#include "platform/answers.hpp"
#include "platform/console.hpp"
#include "psprecomp/common.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>

namespace gt {
namespace {

using host::Piece;

constexpr s32 kNoRoom = static_cast<s32>(0x80020190u);  // PPSSPP v1.20.4, Core/HLE/ErrorCodes.h
constexpr s32 kNoBlock = static_cast<s32>(0x800200CBu);
constexpr s32 kNoPool = static_cast<s32>(0x800201A8u);
constexpr s32 kWrongPool = static_cast<s32>(0x800201B0u);
constexpr u32 kFromTheHighEnd = 1u;

host::UserMemory state;

constexpr u32 up(u32 value) { return (value + 0xFFu) & ~0xFFu; }
constexpr u32 down(u32 value) { return value & ~0xFFu; }
u32 between() { return down(state.high) > up(state.low) ? down(state.high) - up(state.low) : 0u; }

// Almost all that the game asks for comes from the high end (96 of each 100, measured in PPSSPP). The first hole where it fits, or what nobody had.
std::optional<u32> take(u32 bytes, bool from_the_high_end) {
    const auto fits = [bytes](const Piece &hole) { return hole.bytes >= bytes; };
    auto hole = state.holes.end();
    if (from_the_high_end) {
        const auto last = std::find_if(state.holes.rbegin(), state.holes.rend(), fits);
        if (last != state.holes.rend()) hole = std::prev(last.base());
    } else {
        hole = std::find_if(state.holes.begin(), state.holes.end(), fits);
    }
    if (hole == state.holes.end()) {
        if (between() < bytes) return std::nullopt;
        if (from_the_high_end) return state.high = down(state.high) - bytes;
        const u32 address = up(state.low);
        state.low = address + bytes;
        return address;
    }
    const u32 address = from_the_high_end ? hole->address + hole->bytes - bytes : hole->address;
    if (!from_the_high_end) hole->address += bytes;
    hole->bytes -= bytes;
    if (hole->bytes == 0u) state.holes.erase(hole);
    return address;
}

// Holes that touch become one, and one that touches an end goes back to it. Without this a race failed to get 6.6 MB with 10.5 MB free in 1,141 pieces.
void give_back(Piece piece) {
    auto at = state.holes.insert(std::ranges::lower_bound(state.holes, piece.address, {}, &Piece::address), piece);
    if (const auto next = std::next(at); next != state.holes.end() && at->address + at->bytes == next->address) {
        at->bytes += next->bytes;
        state.holes.erase(next);
    }
    if (at != state.holes.begin() && std::prev(at)->address + std::prev(at)->bytes == at->address) {
        std::prev(at)->bytes += at->bytes;
        at = std::prev(state.holes.erase(at));
    }
    if (at->address + at->bytes == state.low) state.low = at->address;
    else if (at->address == state.high) state.high = at->address + at->bytes;
    else return;
    state.holes.erase(at);
}

s32 no_room(u32 name, u32 type, u32 bytes) {
    u32 all = 0u, largest = 0u;
    for (const Piece &hole : state.holes) all += hole.bytes, largest = std::max(largest, hole.bytes);
    std::cerr << "[mem] no room for " << psprecomp::hex32(bytes) << " (\"" << host::memory().read_c_string(name, 32u) << "\", type " << type << "): " << between()
              << " bytes in one piece, " << state.holes.size() << " holes with " << all << ", the largest " << largest << "\n";
    return kNoRoom;
}

}  // namespace

host::UserMemory &host::user_memory() { return state; }

void host::start_user_memory(u32 low, u32 high) {
    state = UserMemory{};
    state.low = up(low);
    state.high = high;
    state.next_number = 0x100;
    state.next_pool = 0x500;
}

std::optional<u32> host::take_from_the_low_end(u32 bytes) {
    const u32 address = up(state.low), wanted = up(bytes);
    if (wanted == 0u || between() < wanted) return std::nullopt;
    memory().zero(address, wanted);
    state.low = address + wanted;
    return address;
}

u32 host::max_free_mem_size() { return between(); }

u32 host::total_free_mem_size() {
    u32 all = between();
    for (const Piece &hole : state.holes) all += hole.bytes;
    return all;
}

s32 host::alloc_memory_block(u32 name, u32 type, u32 bytes, u32) {
    const u32 wanted = up(bytes);
    const auto address = wanted != 0u ? take(wanted, type == kFromTheHighEnd) : std::nullopt;
    if (!address) return no_room(name, type, bytes);
    memory().zero(*address, wanted);
    state.blocks.emplace(state.next_number, Piece{*address, wanted});
    return state.next_number++;
}

s32 host::get_memory_block_address(u32 block, u32 address) {
    const auto found = state.blocks.find(static_cast<s32>(block));
    if (found == state.blocks.end()) return kNoBlock;
    if (address != 0u) memory().store32(address, found->second.address);
    return 0;
}

s32 host::free_memory_block(u32 block) {
    const auto found = state.blocks.find(static_cast<s32>(block));
    if (found == state.blocks.end()) return kNoBlock;
    give_back(found->second);
    state.blocks.erase(found);
    return 0;
}

s32 host::alloc_partition_memory(s32, u32, s32, u32 bytes, u32) {
    const auto address = take_from_the_low_end(bytes);
    if (!address) return kNoRoom;
    state.partitions.emplace(state.next_number, Piece{*address, up(bytes)});
    return state.next_number++;
}

u32 host::get_block_head_addr(s32 block) {
    const auto found = state.partitions.find(block);
    return found != state.partitions.end() ? found->second.address : 0u;
}

s32 host::free_partition_memory(s32 block) { return state.partitions.erase(block) == 1u ? 0 : kNoBlock; }

s32 host::create_fixed_pool(u32, s32, u32, u32 block_bytes, u32 blocks, u32) {
    if (block_bytes == 0u || blocks == 0u || block_bytes > 0xFFFFFFFFu / blocks) return kWrongPool;
    const auto address = take_from_the_low_end(block_bytes * blocks);
    if (!address) return kNoRoom;
    state.pools.emplace(state.next_pool, Pool{*address, block_bytes, std::vector<bool>(blocks)});
    return state.next_pool++;
}

s32 host::try_allocate_from_fixed_pool(s32 pool, u32 block) {
    const auto found = state.pools.find(pool);
    if (found == state.pools.end() || !memory().contains(block, 4u)) return kNoPool;
    auto &[address, block_bytes, taken] = found->second;
    const auto free = std::ranges::find(taken, false);
    if (free == taken.end()) return kNoRoom;
    *free = true;
    memory().store32(block, address + static_cast<u32>(free - taken.begin()) * block_bytes);
    return 0;
}

s32 host::delete_fixed_pool(s32 pool) {
    const auto found = state.pools.find(pool);
    if (found == state.pools.end()) return kNoPool;
    const auto &[address, block_bytes, taken] = found->second;
    if (address + up(block_bytes * static_cast<u32>(taken.size())) == state.low) state.low = address;
    state.pools.erase(found);
    return 0;
}

// The processor of the computer has no copies to put in order.
void host::dcache_writeback_all() {}
void host::dcache_writeback_invalidate_all() {}
void host::dcache_invalidate_range(u32, u32) {}
void host::dcache_writeback_range(u32, u32) {}
void host::dcache_writeback_invalidate_range(u32, u32) {}

}  // namespace gt
