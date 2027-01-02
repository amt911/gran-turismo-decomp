// Structured rewrites of functions from 08B14E34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/network.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B14E34_r2091 {

using namespace gt::game::structured;

namespace {

static void copy_words_r2091(Game &game, u32 target, u32 source, u32 count) {
    for (u32 i = 0u; i != count; ++i) put(game, target + i * 4u, word(game, source + i * 4u));
}

} // namespace

} // namespace st_08B14E34_r2091
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B14E34_r2091;

// Builds a 0x3C-byte record in the frame with 0x08B18534(name, entries, capacity, flag) (arguments 2 to 5) and copies it to target. Returns target.
GT_FUNCTION(0x08B14E34u, read_directory_record, Word, (Game &game, u32 target, u32, Ptr<u8> name, Ptr<Object_08B14E34_3> entries, u32 capacity, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B18534, local_0, 0u);
    read_directory_entries(game, &local_0, name, entries, capacity, flag);
    copy_words_r2091(game, target, address_of(local_0), 15u);
    return target;
}

// Calls virtual +0xA0 of self, passes the result to 0x08B17A98, then calls virtual +0xC0 when record+0x7C is 0xA else
// virtual +0xC4 (with that result as a1 and a2), stores its answer at record+0xA8 and tail-calls 0x08B17AA8 on the +0xA0 result.
GT_FUNCTION(0x08B16824u, update_value_by_kind_ten, Word, (Game &game, u32 self, Ptr<Object_08B16824_1> record)) {
    u32 handle;
    {
        GT_FRAME(0x10u);
        handle = call_virtual(game, self, 0xA0u, {self}).v0;
        const u32 second = func_08B17A98(game, handle);
        const u32 kind = record->kind;
        u32 answer;
        if (kind == 0xAu) {
            answer = call_virtual(game, self, 0xC0u, {self, second, second}).v0;
        } else {
            answer = call_virtual(game, self, 0xC4u, {self, second, second}).v0;
        }
        record->answer = answer;
    }
    return func_08B17AA8(game, handle);
}

// Reads the directory `name` (argument 1) into up to `capacity` (argument 3) 64-byte entries at argument 2 (null: only counts);
// argument 4 set also parses the value of each entry that is not type 3. Error at +0 and count at +0x10 of argument 0.
GT_FUNCTION(0x08B18534u, read_directory_entries, Void, (Game &game, Ptr<Object_08B18534> self, Ptr<u8> name, Ptr<Object_08B14E34_3> entries, u32 capacity, u32 flag)) {
    const u32 parse_values = flag & 0xFFu;
    GT_FRAME(0x330u);
    const u32 result = frame.at(0u);      // copy of the parse result
    const u32 builder = frame.at(0x40u);  // {buffer, capacity, length}, the 0x100-byte buffer follows
    const u32 record = frame.at(0x150u);  // type at +0, value at +8, name at +0x58
    const u32 entry_name = frame.at(0x1A8u);
    const u32 parsed = frame.at(0x2B0u);

    put(game, frame.at(0x2F0u), parse_values);
    reset_fields_and_records(game, pointer_cast<Object_08B0CE58>(self));
    const s32 handle = platform::dopen(game, name);
    if (handle < 0) {
        self->status_code = classify_status_code(game, handle);
        return;
    }
    const u32 count = entries != 0u ? capacity : 0xFFFFFFFFu;
    self->count = count;
    self->f14 = 0u;
    if (count != 0u) {
        u32 index = 0u;
        do {
            put(game, frame.at(0x2A8u), 0u);
            const s32 status = platform::dread(game, handle, record);
            if (status < 0) {
                self->status_code = classify_status_code(game, status);
                break;
            }
            if (status == 0) {
                self->count = index;
                self->f14 = 0u;
                break;
            }
            // Two names are skipped: they take no index.
            if (gt_libc_strcmp(game, entry_name, table_directory_entry_name) == 0u) {
                continue;
            }
            if (gt_libc_strcmp(game, entry_name, text_08CB4C10) == 0u) {
                continue;
            }
            if (entries != 0u) {
                const Ptr<Object_08B14E34_3> entry = entries + index * 64u;
                const u32 type = word(game, record) & 0xF000u;
                entry->f0 = 0u;
                if (type == 0x1000u) {
                    entry->f0 = 3u;
                } else if (type == 0x2000u) {
                    entry->f0 = 1u;
                }
                const u32 size = word(game, frame.at(0x158u));
                entry->f8 = size;
                entry->size = size;
                libc_strncpy(game, address_of(entry->name), entry_name, 0x33u);
                if (word(game, frame.at(0x2F0u)) != 0u && entry->f0 != 3u) {
                    put(game, builder + 4u, 0x100u);
                    put(game, builder, frame.at(0x4Cu));
                    put(game, builder + 8u, 0u);
                    put8(game, frame.at(0x4Cu), 0u);
                    assign_bounded_string_and_terminate(game, builder, name);
                    append_string_to_buffer(game, builder, table_directory_entry_text);
                    append_string_to_buffer(game, builder, address_of(entry->name));
                    read_file_info(game, parsed, word(game, builder));
                    copy_words_r2091(game, result, parsed, 15u);
                    if (word(game, result) != 0u) {
                        entry->f8 = 0u;
                        entry->f0 = 0u;
                        entry->size = 0u;
                    } else {
                        const u32 attributes = word(game, result + 8u);
                        const u32 parsed_size = word(game, result + 0x10u);
                        entry->f0 = 1u;
                        entry->f8 = parsed_size;
                        if ((attributes & 1u) != 0u) {
                            const u32 parsed_value = word(game, result + 0x18u);
                            entry->f0 = 2u;
                            entry->size = parsed_value;
                        }
                    }
                }
            }
            ++index;
        } while (index < count);
    }
    platform::dclose(game, handle);
}

// Finds the object's entry in the list at 0x08D688FC (next at +4, text at +8): the result of 0x08B18FA8(self) when it is not
// zero, otherwise the entry whose text matches self (equal, or a prefix followed by ':') by 0x08B35F60 / 0x08B35FD8, or 0.
GT_FUNCTION(0x08B19030u, find_entry_by_name_suffix, Word, (Game &game, Ptr<u8> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B18FA8_result> found = find_node_by_name(game, self);
    if (found != 0u) {
        return found;
    }
    Ptr<Object_08B19030_node> node = g_table_b_list->f0;
    const u32 key = gt_libc_strlen(game, self);
    if (node == 0u) {
        return 0u;
    }
    for (;;) {
        const Ptr<u8> text = node->name;
        const u32 length = gt_libc_strlen(game, text);
        if (length >= key) {
            if (length == key) {
                if (gt_libc_strcmp(game, text, self) == 0u) break;
            } else if (s8_at(game, text + (length - key) - 1u) == 0x3A) {
                if (gt_libc_strcmp(game, text + (length - key), self) == 0u) break;
            }
        }
        node = node->next;
        if (node == 0u) {
            return 0u;
        }
    }
    return node;
}

// Dispatches on selector (a1) for the object self (a0) with first (a2), second (a3), third (t0): 2 checks the step
// (byte +6 clear requires second == 8 and third == *(self+0x10000+0x9638..0x963C) with the high word non-negative,
// else tail-calls 0x08B2FBEC; byte +7 set runs 0x08B2FE44 and returns if it is still set,
// otherwise tail-calls 0x08B30A6C);
// 3, 8, 10 run 0x08B2F5D0 and 0x08B31150 then tail-call 0x08B3120C;
// 7 runs 0x08B2FA04, 0x08B3120C, 0x08B31328 then tail-calls 0x08B30A6C; 9 tail-calls 0x08B2F70C(self, 8); the rest
// tail-call 0x08B30A6C.
GT_FUNCTION(0x08B3141Cu, handle_matching_event, Word, (Game &game, Ptr<Object_08B2F44C> self, u32 selector, Ptr<Object_08B2F5D0_1> first, u32 second, Ptr<Object_08B30A6C_4> third)) {
    GT_FRAME(0x20u);
    if (selector >= 0xBu) {
        frame.close();
        return handle_matching_message(game, self, selector, first, second, third);
    }
      // the jump table entry
    switch (selector) {
    case 2u: {
        if (self->f6 == 0u) {
            const Ptr<Object_08B2F44C_base> base = address_of(self->f10000);
            const u32 high = base->high;
            const u32 low = base->low;
            // v0 is the last value the checks loaded.
            Ptr<Object_08B2F44C_base> checked = base;
            bool matches = false;
            if (signed_of(high) >= 0) {
                checked = 8u;
                if (second == 8u) {
                    checked = third->f0;
                    if (checked == low) {
                        checked = third->f4;
                        matches = checked == high;
                    }
                }
            }
            if (!matches) {
                frame.close();
                return cancel_matching_target(game, self, first, 0u, 0u);
            }
        }
        if (self->f7 != 0u) {
            select_matching_target(game, self, first, 0u, 0u);
            const u32 flag = self->f7;
            if (flag != 0u) {
                return flag;
            }
        }
        frame.close();
        return handle_matching_message(game, self, selector, first, second, third);
    }
    case 3u:
    case 8u:
    case 10u:
        remove_member_by_address(game, self, first);
        clear_shared_objects_by_key(game, self, first);
        frame.close();
        return send_entry_list(game, self);
    case 7u:
        add_member(game, self, first);
        send_entry_list(game, self);
        send_shared_objects_to_address(game, self, address_of(first->f0));
        frame.close();
        return handle_matching_message(game, self, selector, first, second, third);
    case 9u:
        frame.close();
        return notify_event(game, self, 8u);
    default:
        frame.close();
        return handle_matching_message(game, self, selector, first, second, third);
    }
}

// Walks the list that platform::net_adhocctl_get_scan_info returns for the record at a0 (whose word +4 must be 2) and copies up to a2 entries of
// 0x14 bytes into the output at a1: word +4 to +0, words +8..+0xF to +4, and the six bytes at +0x10 to +0xC. Returns
// -1 when the record is not of type 2, 0 for an empty or failed list, else the number of entries copied.
GT_FUNCTION(0x08B31FACu, get_adhoc_scan_results, Word, (Game &game, Ptr<Object_08B31FAC> record, Ptr<Object_08B31FAC_1> out, u32 count)) {
    GT_FRAME(0x1F0u);
    GT_LOCAL(u32, local_0, 0u);
    u32 written = 0xFFFFFFFFu;
    if (record->f4 == 2u) {
        local_0 = 0u;
        const s32 status = platform::net_adhocctl_get_scan_info(game, address_of(local_0), 0u);
        if (status >= 0) {
            if (local_0 == 0u) {
                written = 0u;
            } else {
                const s32 second_status = platform::net_adhocctl_get_scan_info(game, address_of(local_0), frame.at(4u));
                if (second_status >= 0 && local_0 != 0u) {
                    u32 node = frame.at(4u);  // the first entry is in the buffer itself
                    Ptr<Object_08B31FAC_1> dest = out;
                    u32 copied = 0u;
                    for (;;) {
                        dest->f0 = word(game, node + 4u);
                        libc_strncpy(game, address_of(dest->f4), node + 8u, 8u);
                        put_unaligned(game, dest + 0xCu, unaligned_word(game, node + 0x10u));
                        dest->f10 = u8_at(game, node + 0x14u);
                        dest->f11 = u8_at(game, node + 0x15u);
                        ++copied;
                        ++dest;
                        if (copied == count) break;
                        node = word(game, node);
                        if (node == 0u) break;
                    }
                    written = copied;
                } else if (second_status >= 0) {
                    written = 0u;
                }
            }
        }
    }
    return written;
}

} // namespace gt::game
