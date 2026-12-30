// Functions that share the helpers of this file.
#include "gt/globals/08D72.hpp"
#include "gt/types/08B7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Sets the s-registers a path leaves behind when it runs on into the next function without restoring them.
void expose_registers(Game &game, std::initializer_list<std::pair<unsigned, u32>> values) {
    VisibleRegisters *kept = nullptr;
    {
        VisibleRegisters visible(game);
        for (const auto &[number, value] : values) visible.set(number, value);
        kept = new VisibleRegisters(game);
    }
    delete kept;
}

} // namespace

// Looks `key` up in the object's table of ranges, (re)building the table first when the packed header word at +0x10 says it
// is stale. obj+0x10: bit 0 = built, bit 1 = list-of-lists, bit 2 = packed ranges, bits 3-10 = the packed kind, bits 11.. =
// the entry count; obj+0xC = the table (+0 next, +4 count, +8.. entry pointers), obj+0 = the lowest key. The rebuild merges
// two freshly allocated tables (0x08B35DA0) with the comparator chosen from the flags (0x08B773C0 / 0x08B760A8 /
// 0x08B76080), then the search is a binary search over the entries (start at +8, size at +0xC). Returns the entry found, or 0.
GT_FUNCTION(0x08B76AC0u, find_frame_record_in_object, Word, (Game &game, Ptr<Object_08B76150> object, u32 key)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<u32> sentinel = table_frame_record_sentinel;
    const auto lookup = [&](u32 flags) -> u32 {
        Ptr<Object_08B7634C_1> found = 0u;
        if (flags & 1u) {
            if (flags & 4u) {
                const Ptr<Object_08B7634C_1> table = object->table;
                const u32 high_start = table->offsets[1u];
                if (high_start != 0u) {
                    u32 low = 0u;
                    u32 high = high_start;
                    do {
                        const u32 mid = (low + high) >> 1;
                        const Ptr<Object_08B7634C_1> entry = table->entries[mid];
                        const u32 packed = get_augmentation_encoding(game, entry + 4u - entry->offsets[1u]);
                        const u32 kind = packed & 0xFFu;
                        const u32 info = func_08B75EDC(game, kind, object);
                        const Ptr<u8> start_at = read_encoded_value_3(game, kind, info, entry + 8u, address_of(local_4));
                        read_encoded_value_3(game, kind & 0xFu, 0u, start_at, address_of(local_0));
                        const u32 start = local_4;
                        const u32 key_now = word(game, frame.at(0x30u));
                        if (key_now < start) {
                            high = mid;
                        } else {
                            if (key_now < start + local_0) { found = entry; break; }
                            low = mid + 1u;
                        }
                    } while (low < high);
                }
            } else if ((flags & 0x7F8u) != 0u) {
                const Ptr<Object_08B7634C_1> table = object->table;
                const u32 kind = (flags >> 3u) & 0xFFu;
                const u32 info = func_08B75EDC(game, kind, object);
                const u32 total = table->offsets[1u];
                if (total != 0u) {
                    u32 low = 0u;
                    u32 high = total;
                    do {
                        const u32 mid = (low + high) >> 1;
                        const Ptr<Object_08B7634C_1> entry = table->entries[mid];
                        const Ptr<u8> start_at = read_encoded_value_3(game, kind, info, entry + 8u, address_of(local_0));
                        read_encoded_value_3(game, kind & 0xFu, 0u, start_at, address_of(local_4));
                        const u32 start = local_0;
                        const u32 key_now = word(game, frame.at(0x30u));
                        if (key_now < start) {
                            high = mid;
                        } else {
                            if (key_now < start + local_4) { found = entry; break; }
                            low = mid + 1u;
                        }
                    } while (low < high);
                }
            } else {
                const Ptr<Object_08B7634C_1> table = object->table;
                u32 high = table->offsets[1u];
                if (high != 0u) {
                    u32 low = 0u;
                    do {
                        const u32 mid = (low + high) >> 1;
                        const Ptr<Object_08B7634C_1> entry = table->entries[mid];
                        const u32 start = entry->entries[0u];
                        const u32 key_now = word(game, frame.at(0x30u));
                        if (key_now < start) {
                            high = mid;
                        } else {
                            if (key_now < start + entry->entries[1u]) { found = entry; break; }
                            low = mid + 1u;
                        }
                    } while (low < high);
                }
            }
        } else if (flags & 2u) {
            for (u32 list = object->table; word(game, list) != 0u; list += 4u) {
                found = find_covering_node(game, object, word(game, list), word(game, frame.at(0x30u)));
                if (found != 0u) break;
            }
        } else {
            found = find_covering_node(game, object, object->table, word(game, frame.at(0x30u)));
        }
        return found;
    };
    const auto final_lookup = [&]() -> u32 {
        if (word(game, frame.at(0x30u)) < object->key) return 0u;
        return lookup(object->flags);
    };
    const u32 entry_flags = object->flags;
    put(game, frame.at(0x30u), key);
    if (entry_flags & 1u) return lookup(entry_flags);
    const u32 initial_count = entry_flags >> 11;
    put(game, frame.at(0x2Cu), initial_count);
    if (initial_count == 0u) {
        if (entry_flags & 2u) {
            u32 list = object->table;
            if (word(game, list) != 0u) {
                for (;;) {
                    const u32 counted = count_values_in_nodes_2(game, object, word(game, list));
                    list += 4u;
                    const u32 sum = word(game, frame.at(0x2Cu)) + counted;
                    const u32 next_word = word(game, list);
                    put(game, frame.at(0x2Cu), sum);
                    if (next_word == 0u) break;
                }
            }
            const u32 total = word(game, frame.at(0x2Cu));
            object->flags = (object->flags & 0x7FFu) | (total << 11);
            const u32 stored = object->flags;
            if (total != (stored >> 11)) object->flags = stored & 0x7FFu;
            if (total == 0u) return final_lookup();
        } else {
            const u32 total = count_values_in_nodes_2(game, object, object->table);
            put(game, frame.at(0x2Cu), total);
            object->flags = (object->flags & 0x7FFu) | (total << 11);
            const u32 stored = object->flags;
            if (total != (stored >> 11)) object->flags = stored & 0x7FFu;
            if (total == 0u) return final_lookup();
        }
    }
    const u32 build_count = word(game, frame.at(0x2Cu));
    const u32 bytes = (build_count << 2) + 8u;
    const Ptr<Object_08B76AC0_first> first = gt_libc_malloc(game, bytes);
    put(game, frame.at(8u), first);
    if (first != 0u) {
        first->f4 = 0u;
        const Ptr<Object_08B76AC0_second> second = gt_libc_malloc(game, bytes);
        put(game, frame.at(0xCu), second);
        if (second != 0u) second->f4 = 0u;
        const u32 list_flags = object->flags;
        const bool list_mode = (list_flags & 2u) != 0u;
        u32 list_end = 0u;
        Ptr<Object_08B7634C_1> list_start = 0u;
        if (list_mode) {
            list_start = object->table;
            u32 list = list_start;
            while (word(game, list) != 0u) {
                collect_frame_records(game, object, frame.at(8u), word(game, list));
                list += 4u;
            }
            list_end = list;
        } else {
            collect_frame_records(game, object, frame.at(8u), object->table);
        }
        const Ptr<Object_08B76AC0_chain> chain = word(game, frame.at(8u));
        put(game, frame.at(0x28u), chain);
        if (chain != 0u && chain->f4 != word(game, frame.at(0x2Cu))) {
            if (list_mode) {
                if (list_end != list_start) {
                    expose_registers(game, {{0u, list_end}, {1u, frame.at(8u)}, {7u, object}, {8u, chain}});
                } else {
                    expose_registers(game, {{0u, list_end}, {7u, object}, {8u, chain}});
                }
            } else {
                expose_registers(game, {{0u, bytes}, {7u, object}, {8u, chain}});
            }
            call_address(game, 0x08B77B04u, {word(game, frame.at(0x2Cu)), 0u, 0u});
            return call_address(game, 0x08B7721Cu, {}).v0;
        }
        const u32 flags = object->flags;
        const u32 comparator = (flags & 4u) ? 0x08B773C0u : ((flags & 0x7F8u) != 0u ? 0x08B760A8u : 0x08B76080u);
        put(game, frame.at(0x1Cu), comparator);
        const Ptr<Object_08B76AC0_merged_initial> merged_initial = word(game, frame.at(0xCu));
        put(game, frame.at(0x24u), merged_initial);
        if (merged_initial == 0u) {
            heap_sort_entries(game, object, word(game, frame.at(0x1Cu)), pointer_cast<Object_08B76274_2>(chain));
        } else {
            u32 kept = 0u;
            u32 moved = 0u;
            const u32 entries = chain->f4;
            put(game, frame.at(0x20u), entries);
            if (entries != 0u) {
                Ptr<u32> link = sentinel;
                u32 placed = 0u;
                const Ptr<u32> chain_plus_eight = address_of(chain->f8[0u]);
                u32 chain_slot = chain;
                u32 merged_slot = merged_initial;
                for (;;) {
                    const u32 limit = word(game, frame.at(0x20u));
                    const u32 old_placed = placed;
                    ++placed;
                    put(game, merged_slot + 8u, link);
                    chain_slot += 4u;
                    link = address_of(chain_plus_eight[old_placed]);
                    merged_slot += 4u;
                    if (placed == limit) break;
                    for (;;) {
                        if (link == sentinel) break;
                        const s32 order = static_cast<s32>(call_pointer(game, word(game, frame.at(0x1Cu)), {object, word(game, chain_slot + 8u), *link}).v0);
                        if (order >= 0) break;
                        const u32 slot = merged_initial + (((link - chain_plus_eight) >> 2) << 2);
                        link = word(game, slot + 8u);
                        put(game, slot + 8u, 0u);
                        if (link == sentinel) break;
                    }
                }
                u32 scan_b = merged_initial;
                u32 scan_a = chain;
                Ptr<u32> write_a = address_of(chain->f8[0u]);
                Ptr<u32> write_b = address_of(merged_initial->f8[0u]);
                u32 index = 0u;
                do {
                    const u32 slot = word(game, scan_b + 8u);
                    const u32 value = word(game, scan_a + 8u);
                    ++index;
                    if (slot != 0u) {
                        ++kept;
                        *write_a = value;
                        ++write_a;
                    } else {
                        ++moved;
                        *write_b = value;
                        ++write_b;
                    }
                    scan_b += 4u;
                    scan_a += 4u;
                } while (word(game, frame.at(0x20u)) != index);
                const Ptr<Object_08B76AC0_chain_new> chain_new = word(game, frame.at(8u));
                const Ptr<Object_08B76AC0_merged_new> merged_new = word(game, frame.at(0xCu));
                put(game, word(game, frame.at(0x28u)) + 4u, kept);
                put(game, word(game, frame.at(0x24u)) + 4u, moved);
                if (chain_new->f4 + merged_new->f4 != word(game, frame.at(0x2Cu))) {
                    expose_registers(game, {
                        {0u, link},
                        {1u, chain_slot},
                        {2u, chain_plus_eight},
                        {3u, merged_slot},
                        {4u, 0x08D70000u},
                        {5u, placed},
                        {6u, merged_new},
                        {7u, object},
                        {8u, chain_new}});
                    call_address(game, 0x08B77B04u, {word(game, frame.at(0x24u)), word(game, frame.at(0x2Cu)), 0u, 0u, kept, moved});
                    return call_address(game, 0x08B7721Cu, {}).v0;
                }
                heap_sort_entries(game, object, word(game, frame.at(0x1Cu)), pointer_cast<Object_08B76274_2>(merged_new));
                const Ptr<Object_08B76AC0_merged_second> merged_second = word(game, frame.at(0xCu));
                const u32 merged_count = merged_second->f4;
                if (merged_count != 0u) {
                    Ptr<Object_08B76AC0_target> target = word(game, frame.at(8u));
                    u32 sorted = target->f4[0u];
                    put(game, frame.at(0x10u), merged_second + (merged_count << 2) + 4u);
                    u32 down = merged_count;
                    put(game, frame.at(0x14u), 0u);
                    u32 count_limit = merged_count;
                    do {
                        down -= 1u;
                        const Ptr<Object_08B76AC0_position> position = word(game, frame.at(0x10u));
                        const u32 item = position->f0;
                        put(game, frame.at(0x18u), item);
                        if (sorted != 0u) {
                            u32 source = target + (sorted << 2) + 4u;
                            u32 sink = target + ((sorted + down) << 2) + 8u;
                            u32 walk = sorted;
                            u32 shifted = 0u;
                            for (;;) {
                                const u32 next = walk - 1u;
                                const u32 compare = word(game, frame.at(0x1Cu));
                                put(game, frame.at(0x40u), target);
                                put(game, frame.at(0x44u), count_limit);
                                const s32 order = static_cast<s32>(call_pointer(game, compare, {object, *Ptr<u32>{source}, word(game, frame.at(0x18u))}).v0);
                                target = word(game, frame.at(0x40u));
                                count_limit = word(game, frame.at(0x44u));
                                if (order <= 0) { sorted = walk; break; }
                                const u32 value = *Ptr<u32>{source};
                                ++shifted;
                                source -= 4u;
                                *Ptr<u32>{sink} = value;
                                sink -= 4u;
                                if (sorted == shifted) { sorted = next; break; }
                                walk = next;
                            }
                        }
                        put(game, target + ((sorted + down) << 2) + 8u, word(game, frame.at(0x18u)));
                        const u32 done = word(game, frame.at(0x14u)) + 1u;
                        put(game, frame.at(0x14u), done);
                        const u32 next_position = word(game, frame.at(0x10u)) - 4u;
                        put(game, frame.at(0x10u), next_position);
                        if (count_limit == done) break;
                    } while (true);
                    const u32 merged_count_now = merged_second->f4;
                    const u32 target_count = target->f4[0u];
                    const u32 free_arg = word(game, frame.at(0xCu));
                    target->f4[0u] = target_count + merged_count_now;
                    gt_libc_free(game, free_arg);
                } else {
                    gt_libc_free(game, merged_second);
                }
            } else {
                put(game, word(game, frame.at(0x28u)) + 4u, kept);
                put(game, word(game, frame.at(0x24u)) + 4u, moved);
                if (chain->f4 + merged_initial->f4 != word(game, frame.at(0x2Cu))) {
                    expose_registers(game, {
                        {0u, chain + 8u + 4u * (entries - 1u)},
                        {1u, chain + 4u * entries},
                        {2u, chain + 8u},
                        {3u, merged_initial + 4u * entries},
                        {4u, 0x08D70000u},
                        {5u, entries},
                        {6u, merged_initial},
                        {7u, object},
                        {8u, chain}});
                    call_address(game, 0x08B77B04u, {word(game, frame.at(0x24u)), word(game, frame.at(0x2Cu)), 0u, 0u, kept, moved});
                    return call_address(game, 0x08B7721Cu, {}).v0;
                }
                heap_sort_entries(game, object, word(game, frame.at(0x1Cu)), pointer_cast<Object_08B76274_2>(merged_initial));
                const Ptr<Object_08B76AC0_merged_second_v2> merged_second = word(game, frame.at(0xCu));
                const u32 merged_count = merged_second->f4;
                if (merged_count != 0u) {
                    Ptr<Object_08B76AC0_target_v2> target = word(game, frame.at(8u));
                    u32 sorted = target->f4[0u];
                    put(game, frame.at(0x10u), merged_second + (merged_count << 2) + 4u);
                    u32 down = merged_count;
                    put(game, frame.at(0x14u), 0u);
                    u32 count_limit = merged_count;
                    do {
                        down -= 1u;
                        const Ptr<Object_08B76AC0_position_v2> position = word(game, frame.at(0x10u));
                        const u32 item = position->f0;
                        put(game, frame.at(0x18u), item);
                        if (sorted != 0u) {
                            u32 source = target + (sorted << 2) + 4u;
                            u32 sink = target + ((sorted + down) << 2) + 8u;
                            u32 walk = sorted;
                            u32 shifted = 0u;
                            for (;;) {
                                const u32 next = walk - 1u;
                                const u32 compare = word(game, frame.at(0x1Cu));
                                put(game, frame.at(0x40u), target);
                                put(game, frame.at(0x44u), count_limit);
                                const s32 order = static_cast<s32>(call_pointer(game, compare, {object, *Ptr<u32>{source}, word(game, frame.at(0x18u))}).v0);
                                target = word(game, frame.at(0x40u));
                                count_limit = word(game, frame.at(0x44u));
                                if (order <= 0) { sorted = walk; break; }
                                const u32 value = *Ptr<u32>{source};
                                ++shifted;
                                source -= 4u;
                                *Ptr<u32>{sink} = value;
                                sink -= 4u;
                                if (sorted == shifted) { sorted = next; break; }
                                walk = next;
                            }
                        }
                        put(game, target + ((sorted + down) << 2) + 8u, word(game, frame.at(0x18u)));
                        const u32 done = word(game, frame.at(0x14u)) + 1u;
                        put(game, frame.at(0x14u), done);
                        const u32 next_position = word(game, frame.at(0x10u)) - 4u;
                        put(game, frame.at(0x10u), next_position);
                        if (count_limit == done) break;
                    } while (true);
                    const u32 merged_count_now = merged_second->f4;
                    const u32 target_count = target->f4[0u];
                    const u32 free_arg = word(game, frame.at(0xCu));
                    target->f4[0u] = target_count + merged_count_now;
                    gt_libc_free(game, free_arg);
                } else {
                    gt_libc_free(game, merged_second);
                }
            }
        }
        const Ptr<Object_08B7634C_1> table = word(game, frame.at(8u));
        table->offsets[0u] = object->table;
        object->table = table;
        object->flags |= 1u;
    }
    return final_lookup();
}

} // namespace gt::game
