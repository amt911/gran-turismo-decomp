// Functions from 08C50000 on, in address order.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x088057A0: j 0x08A4D37C; nop
// 0x0885C0D4: j 0x08864A74; lw a0, 0x4(a0)
// 0x0885F428: j 0x0885F3FC; lw a0, 0x0(a0)
// 0x08891560: j 0x088910E4; lw a0, 0x0(a0)
// 0x088A3710: j 0x088A5E5C; addiu a0, a0, 0x8
// 0x089F0AF4: j 0x08B0B8CC; addiu a0, a0, 0xC
// 0x08A8DB8C: j 0x08A8DAB4; addiu a2, zero, 0x5
// 0x08ACC0EC: j 0x08ACBC10; lw a0, 0x0(a0)
// 0x08ACC6B4: j 0x08ACC640; lw a0, 0x0(a0)
// 0x08AD096C: j 0x08B2E9F8; nop
// 0x08B19FEC: j 0x08B19FB0; lw a0, 0x0(a0)
// 0x08B2E2B8: j platform::delay_thread; nop  (platform::delay_thread is a `.sceStub.text` entry: ThreadManForUser import
// 0xCEADEB47, `sceKernelDelayThread` in `recomp/generated/generated_registry.cpp`; the tail call hands the host HLE
// implementation the caller's a0 unchanged, as the original does)
// 0x08B2EFF0: j 0x08B599E0; addiu a0, zero, 0x1
// 0x08B3027C: j 0x08B301C4; nop
// 0x08B35444: j platform::total_free_mem_size; nop  (platform::total_free_mem_size is a `.sceStub.text` entry: SysMemUserForUser import 0xF919F628;
// a0-a3 go to the host HLE implementation unchanged)
// 0x08BBFF7C: j 0x08BBFE68; addiu a0, a0, 0x98
// 0x08C501D8: j 0x08C50034; nop
GT_FUNCTION(0x08C501D8u, func_08C501D8, Void, (Game &game, u32 object, u32 count, Ptr<Object_08B1EDE8> source, u32 visitor)) {
    unshuffle_elements(game, object, count, source, visitor);
}

GT_FUNCTION(0x08C503D4u, func_08C503D4, Void, (Game &game, Ptr<u32> cursor, u32 count, Ptr<Object_08C503AC_2> third)) {
    fill_words_from_object(game, cursor, count, third);
}

// create_thread_record with other constants:
GT_FUNCTION(0x08C503DCu, create_thread_record_2, Word, (Game &game, Ptr<Object_08C503DC> info, Ptr<Object_08C503DC_1> params, u32 priority_level)) {
    GT_FRAME(0xB0u);
    const u32 priority = clamp_priority_level(game, priority_level);
    u32 stack = 5120u;
    const u32 requested = params->requested;
    if (requested != 0u) stack = ((requested + 15u) & ~15u) + 1024u;
    const u32 flags = platform::cpu_suspend_intr(game);
    const u32 counter = g_thread_record_counter + 1u;
    g_thread_record_counter = counter;
    platform::cpu_resume_intr(game, flags);
    (void)gt_libc_sprintf(game, frame.at(0u), text_08CB547C, counter);
    u32 thread;
    for (;;) {
        thread = platform::create_thread(game, frame.at(0u), 0x08B2E620u, priority, stack, 0u, 0u);
        if (thread != 0xFFFFFFFFu) break;
        (void)delay_briefly(game);
    }
    (void)gt_libc_memset(game, frame.at(32u), 0u, 108u);
    put(game, frame.at(32u), 108u);
    platform::refer_thread_status(game, thread, frame.at(32u));
    const u32 low = word(game, frame.at(80u));
    const u32 high = word(game, frame.at(84u));
    const Ptr<Object_08B1BA0C> record = static_cast<u32>(operator_new(game, 24u));
    (void)initialize_thread_record(game, record, 0u);
    record->high = high;
    record->entry_point = info->entry_point;
    record->f8 = info->f4;
    record->low = low;
    record->thread = thread;
    record->fD = 0u;
    return record;
}

GT_FUNCTION(0x08C50524u, Class_08CDA7A8_destroy, Word, (Game &game, Ptr<Object_08B32950> self)) {
    self->method_table = methods_08CDA7A8;
    return methods_08CDA7A8;
}

GT_FUNCTION(0x08C50534u, Class_08CDA7A8_destroy_and_free, Void, (Game &game, Ptr<Object_08B32950> self)) {
    self->method_table = methods_08CDA7A8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C50544u, func_08C50544, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5054Cu, func_08C5054C, Void, (Game &)) {
}

GT_FUNCTION(0x08C50554u, func_08C50554, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5055Cu, func_08C5055C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C50564u, func_08C50564, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5056Cu, func_08C5056C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C50574u, func_08C50574, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5057Cu, func_08C5057C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C50584u, func_08C50584, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5058Cu, func_08C5058C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C50594u, func_08C50594, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5059Cu, func_08C5059C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C505A4u, func_08C505A4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C505ACu, func_08C505AC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C505B4u, func_08C505B4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C505BCu, func_08C505BC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C505C4u, func_08C505C4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C505CCu, func_08C505CC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C505D4u, func_08C505D4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C505DCu, func_08C505DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C505E4u, func_08C505E4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C505ECu, func_08C505EC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C505F4u, func_08C505F4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C505FCu, func_08C505FC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C50604u, func_08C50604, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5060Cu, Class_08CDA8E8_destroy, Word, (Game &game, Ptr<Object_08C5060C> self)) {
    // Destructor of a reference-counted holder.
    const Ptr<Object_08B380C4_object> shared = self->f4;
    self->method_table = methods_08CDA8F8;
    if (shared == 0) return methods_08CDA8F8;
    const u32 references = shared->reference_count - 1;
    shared->reference_count = references;
    if (references != 0) return references;
    const Ptr<Object_08C5060C_table> table = shared->table;
    low_word_before(game, table);
    return call_address(game, table->destroy_function, {shared}).v0;
}

// --- 0x08C50F00 (86 insns): walks the tree at *a0 / +8 by the key record at a1 (+0 a marker byte, +4 the byte pointer,
// +8 its signed length). Per node: the flag byte at +0x10 decides against the marker, then the signed length at +0x18
// against the key's; only equal lengths compare bytes (node +0x14 vs the key's pointer) and a shorter node key goes right.
// Returns the node (or a0+4 when the walk goes right off the tree / the tree is empty).
GT_FUNCTION(0x08C50F00u, find_lower_bound_node_3, Word, (Game &game, Ptr<Object_08C50F00> base, Ptr<Object_08C50F00_1> argument_value)) {
    const Ptr<Object_08B5F174> root = pointer_cast<Object_08B5F174>(base->f4.parent.root);
    const Ptr<Object_08B5F174> head = address_of(base->f4);
    if (root == 0u) {
        return head;
    }
    const u32 marker = argument_value->marker;
    const Ptr<Object_08C50F00_key> key = address_of(argument_value->f4);
    Ptr<Object_08B5F174> node = root;
    Ptr<Object_08B5F174> result = head;
    for (;;) {
        const u32 flag = u8_at(game, node + 0x10u);
        u32 child;
        bool right = false;
        bool left = false;
        if (flag == 0u) {
            if (marker != 0u) right = true;
        } else if (marker == 0u) {
            left = true;
        }
        if (right) {
            child = node->rightmost.f0;
        } else if (left) {
            child = node->leftmost.leftmost;
            result = node;
        } else {
            // t1 = node + 0x10 + 4 (`addiu v1,a2,0x10` then `addiu t1,v1,4`); the length is t1+4.
            const s32 node_length = static_cast<s32>(node->entry.f8);
            const s32 key_length = static_cast<s32>(key->key_length);
            if (node_length < key_length) {
                child = node->rightmost.f0;
            } else if (key_length < node_length) {
                child = node->leftmost.leftmost;
                result = node;
            } else {
                bool node_less = false;
                if (node_length > 0) {
                    const Ptr<Object_08A5D460> node_bytes = node->entry.key;
                    const Ptr<u8> key_bytes = key->key_bytes;
                    for (s32 i = 0; i < node_length; ++i) {
                        const u32 node_byte = u8_at(game, node_bytes + static_cast<u32>(i));
                        const u32 key_byte = key_bytes[i];
                        if (node_byte < key_byte) {
                            node_less = true;
                            break;
                        }
                        if (key_byte < node_byte) break;
                    }
                }
                if (node_less) {
                    child = node->rightmost.f0;
                } else {
                    child = node->leftmost.leftmost;
                    result = node;
                }
            }
        }
        if (child == 0u) {
            return result;
        }
        node = child;
    }
}

// Find in an ordered tree keyed by (flag byte, string {data, length}); tree has header at +4 and root at +8, key has flag at +0 and string at +4.
// Returns the node found, or the tree's header when there is no match.
GT_FUNCTION(0x08C51058u, find_flagged_string_node, Word, (Game &game, Ptr<Object_08C51058> tree, Ptr<Object_08C51058_1> key)) {
    const Ptr<Object_08C51058_result> header = address_of(tree->header);
    Ptr<Object_08C51058_result> node = tree->header.f4;
    Ptr<Object_08C51058_result> candidate = header;

    while (node != 0u) {
        const u32 key_flag = key->key_flag;
        const u32 node_flag = node->node_meta.f0;
        const Ptr<Object_08C51058_node_meta> node_meta = address_of(node->node_meta);
        bool go_right = false;
        if (node_flag == 0u && key_flag != 0u) {
            go_right = true;
        } else if (node_flag != 0u && key_flag == 0u) {
            go_right = false;
        } else {
            const Ptr<Object_08C51058_node_string> node_string = address_of(node_meta->f4);
            const Ptr<Object_08C51058_key_string> key_string = address_of(key->key_string);
            const u32 node_length = node_string->node_length;
            const u32 key_length = key_string->key_length;
            if (signed_of(node_length) < signed_of(key_length)) {
                go_right = true;
            } else if (!(signed_of(key_length) < signed_of(node_length))) {
                // Same length: is the node's text below the key's?
                if (signed_of(0u) < signed_of(node_length)) {
                    const u32 node_text = node_string->f0;
                    const u32 key_text = key_string->key_text;
                    for (u32 index = 0u;;) {
                        const u32 node_char = u8_at(game, node_text + index);
                        const u32 key_char = u8_at(game, key_text + index);
                        if (node_char < key_char) {
                            go_right = true;
                            break;
                        }
                        if (key_char < node_char) break;
                        if (++index == node_length) break;
                    }
                }
                // The reverse comparison: every way out of it goes left.
                if (!go_right && signed_of(0u) < signed_of(key_length)) {
                    const u32 key_text = key_string->key_text;
                    const u32 node_text = node_string->f0;
                    for (u32 index = 0u;;) {
                        const u32 key_char = u8_at(game, key_text + index);
                        const u32 node_char = u8_at(game, node_text + index);
                        if (key_char < node_char || node_char < key_char) break;
                        if (++index == key_length) break;
                    }
                }
            }
        }
        if (go_right) {
            node = node->fC;
        } else {
            candidate = node;
            node = node->f8;
        }
    }

    Ptr<Object_08C51058_result> found = header;
    if (candidate != header) {
        const u32 key_flag = key->key_flag;
        const Ptr<Object_08C51058_node_meta> node_meta = address_of(candidate->node_meta);
        const u32 node_flag = candidate->node_meta.f0;
        if (key_flag == 0u && node_flag != 0u) {
            found = header;
        } else if (key_flag != 0u && node_flag == 0u) {
            found = candidate;
        } else {
            const Ptr<Object_08C51058_key_string> key_string = address_of(key->key_string);
            const Ptr<Object_08C51058_node_string> node_string = address_of(node_meta->f4);
            const u32 key_length = key_string->key_length;
            const u32 node_length = node_string->node_length;
            if (signed_of(key_length) < signed_of(node_length)) {
                found = header;
            } else if (signed_of(node_length) < signed_of(key_length)) {
                found = candidate;
            } else {
                bool below = false;  // key < node
                if (signed_of(0u) < signed_of(key_length)) {
                    const u32 key_text = key_string->key_text;
                    const u32 node_text = node_string->f0;
                    for (u32 index = 0u;;) {
                        const u32 key_char = u8_at(game, key_text + index);
                        const u32 node_char = u8_at(game, node_text + index);
                        if (key_char < node_char) {
                            below = true;
                            break;
                        }
                        if (node_char < key_char) {
                            break;
                        }
                        if (++index == key_length) break;
                    }
                }
                found = candidate;
                if (below) {
                    found = header;
                } else if (signed_of(0u) < signed_of(node_length)) {
                    const u32 node_text = node_string->f0;
                    const u32 key_text = key_string->key_text;
                    for (u32 index = 0u;;) {
                        const u32 node_char = u8_at(game, node_text + index);
                        const u32 key_char = u8_at(game, key_text + index);
                        if (node_char < key_char || key_char < node_char) break;
                        if (++index == node_length) break;
                    }
                }
            }
        }
    }
    return found;
}

// Inserts or finds the string `key` in the ordered tree rooted at `tree`; returns the node in v0 and a byte flag in v1.
GT_FUNCTION(0x08C515B4u, find_or_insert_string_key_2, DoubleWord, (Game &game, Ptr<Object_08C51360> tree, Ptr<Object_08C51360_3> key)) {
    GT_FRAME(0x30u);
    Ptr<Object_08B5F174> parent = address_of(tree->tree_header);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(tree->tree_header.parent.root);

    const auto finish = [&](Ptr<Object_08B5F174> result, u32 inserted) -> u64 {
        put8(game, frame.at(4u), inserted);
        return pair(result, word(game, frame.at(4u)));
    };
    const auto insert = [&]() -> u64 {
        const Ptr<Object_08B5F174> added = insert_node_at_2(game, tree, 0u, parent, key);
        return finish(added, 1u);
    };

    bool went_left = true;
    if (node != 0u) {
        const u32 key_first = key->f0;
        u32 next;
        do {
            const Ptr<Object_08C515B4_value> value = node + 0x10u;
            bool decided = false;
            went_left = false;
            if (key_first != 0u) {
                if (u8_at(game, node + 0x10u) == 0u) decided = true;
            } else if (u8_at(game, node + 0x10u) != 0u) {
                decided = true;
                went_left = true;
            }
            if (!decided) {
                const Ptr<Object_08C515B4_mine> mine = address_of(value->mine);
                const Ptr<Object_08C515B4_theirs> theirs = address_of(key->string_data);
                const s32 key_length = static_cast<s32>(theirs->key_length);
                const s32 node_length = static_cast<s32>(mine->f4);
                if (key_length < node_length) {
                    went_left = true;
                } else if (!(node_length < key_length)) {
                    if (key_length > 0) {
                        const Ptr<u8> key_data = theirs->key_data;
                        const Ptr<u8> node_data = mine->node_data;
                        s32 index = 0;
                        do {
                            const u32 a = key_data[index];
                            const u32 b = node_data[index];
                            if (a < b) {
                                went_left = true;
                                break;
                            }
                            if (b < a) break;
                            ++index;
                        } while (key_length != index);
                    }
                }
            }
            next = word(game, node + (went_left ? 8u : 0xCu));
            if (next != 0u) node = next;
        } while (next != 0u);
        parent = node;
    }

    if (went_left) {
        if (parent == tree->tree_header.leftmost.leftmost) return insert();
        node = get_previous_tree_node(game, parent);
    }

    const Ptr<Object_08C515B4_value> value = node + 0x10u;
    if (u8_at(game, node + 0x10u) != 0u) {
        if (key->f0 == 0u) return finish(node, 0u);
    } else if (key->f0 != 0u) {
        return insert();
    }
    const Ptr<Object_08C515B4_mine> mine = address_of(value->mine);
    const Ptr<Object_08C515B4_theirs> theirs = address_of(key->string_data);
    const s32 node_length = static_cast<s32>(mine->f4);
    const s32 key_length = static_cast<s32>(theirs->key_length);
    if (node_length < key_length) return insert();
    if (!(key_length < node_length) && node_length > 0) {
        const Ptr<u8> node_data = mine->node_data;
        const Ptr<u8> key_data = theirs->key_data;
        s32 index = 0;
        do {
            const u32 a = node_data[index];
            const u32 b = key_data[index];
            if (a < b) return insert();
            if (b < a) break;
            ++index;
        } while (node_length != index);
    }
    return finish(node, 0u);
}

GT_FUNCTION(0x08C5201Cu, destroy_node_and_get_next, Word, (Game &game, Ptr<Object_089613A8>, Ptr<Object_08C5201C_1> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C5201C_1> first = object->next;
    func_08B5C094(game, pointer_cast<Object_08B5C094>(object));
    const u32 member = object->buffer;
    if (member != 0u) operator_delete_array(game, member);
    gt_libc_free(game, object);
    return first;
}

GT_FUNCTION(0x08C522ECu, func_08C522EC, Word, (Game &)) {
    return 5u;
}

GT_FUNCTION(0x08C522F4u, func_08C522F4, Word, (Game &game, Ptr<Object_08B08450> self)) {
    return self->record_id;
}

GT_FUNCTION(0x08C522FCu, func_08C522FC, Word, (Game &game, Ptr<Object_08B08450> self)) {
    return self->busy_flag;
}

GT_FUNCTION(0x08C52304u, func_08C52304, Word, (Game &game, Ptr<Object_08B08450> self)) {
    return self->flags[1u];
}

GT_FUNCTION(0x08C5230Cu, func_08C5230C, Word, (Game &game, Ptr<Object_08B08450> self)) {
    return self->flags[2u];
}

GT_FUNCTION(0x08C52314u, func_08C52314, Word, (Game &game, Ptr<Object_08B08450> self)) {
    return self->flags[3u];
}

GT_FUNCTION(0x08C5231Cu, func_08C5231C, Void, (Game &game, Ptr<Object_08C5231C> self, u32 value)) {
    self->f3C = value;
}

GT_FUNCTION(0x08C52324u, func_08C52324, Word, (Game &game, Ptr<Object_08C52324> self)) {
    return self->f3C;
}

GT_FUNCTION(0x08C5232Cu, func_08C5232C, Void, (Game &game, Ptr<Object_08C5232C> self, u32 value)) {
    self->f3D = value;
}

GT_FUNCTION(0x08C52334u, func_08C52334, Word, (Game &game, Ptr<Object_08C52334> self)) {
    return self->f3D;
}

GT_FUNCTION(0x08C5233Cu, func_08C5233C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C52344u, func_08C52344, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5234Cu, func_08C5234C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C52354u, func_08C52354, Void, (Game &game, Ptr<Object_0886B5A4> self, u32 value)) {
    func_08B1FD24(game, self, value);
}

GT_FUNCTION(0x08C5235Cu, func_08C5235C, Void, (Game &)) {
}

GT_FUNCTION(0x08C52364u, func_08C52364, Void, (Game &)) {
}

GT_FUNCTION(0x08C5236Cu, func_08C5236C, Void, (Game &)) {
}

GT_FUNCTION(0x08C52374u, func_08C52374, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08C52380u, func_08C52380, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08C5238Cu, func_08C5238C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C52394u, func_08C52394, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5239Cu, func_08C5239C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C523A4u, func_08C523A4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C523ACu, func_08C523AC, Void, (Game &)) {
}

GT_FUNCTION(0x08C523B4u, func_08C523B4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C523BCu, func_08C523BC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C523C4u, func_08C523C4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C523CCu, func_08C523CC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C523D4u, func_08C523D4, Void, (Game &)) {
}

GT_FUNCTION(0x08C523DCu, Class_08CDAC48_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAC48;
    return func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
}

GT_FUNCTION(0x08C523ECu, Class_08CDAC48_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAC48;
    {
        GT_FRAME(0x10u);
        func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C52420u, Class_08CDAC38_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAC38;
    return func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
}

GT_FUNCTION(0x08C52430u, Class_08CDAC38_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAC38;
    {
        GT_FRAME(0x10u);
        func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C52464u, Class_08CDAC48_construct, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    func_08B1FD44(game, pointer_cast<Object_08B1FD44>(self));
    *self = methods_08CDAC48;
}

GT_FUNCTION(0x08C52494u, Class_08CDAC38_construct, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    func_08B1FD44(game, pointer_cast<Object_08B1FD44>(self));
    *self = methods_08CDAC38;
}

GT_FUNCTION(0x08C524C4u, func_08C524C4, Void, (Game &game, Ptr<Object_0886B5A4> self, Ptr<Object_08C524C4_1> value)) {
    func_08B1FD24(game, self, pointer_cast<Object_08B1FD24_1>(value));
}

GT_FUNCTION(0x08C524CCu, get_absolute_value, Float, (Game &game, Ptr<Object_08B4F548_1> self)) {
    float magnitude = self->m02;
    if (magnitude <= (0.0f)) magnitude = std::bit_cast<float>(bits_of(magnitude) ^ 0x80000000u);
    return magnitude;
}

// get_absolute_value_2(object) -> the float at +0x8, negated when it is <= 0.
GT_FUNCTION(0x08C524ECu, get_absolute_value_2, Float, (Game &game, Ptr<Object_08C524EC> self)) {
    float value = self->f8;
    if (value <= 0.0f) value = -value;
    return value;
}

// a3 = 08C5250C(f[+4]), then 08B499B8 on it. A zero result sets a1 = 0 and a2 = 08B4A430(f[+0x18], f[+0x20]); otherwise
// a1 = 08B4A430(-f[+0x1C], f[+0x10]) and a2 = 08B4A430(-f[+8], f[+0]). The record is at a0.
GT_FUNCTION(0x08C52670u, get_euler_yzx_from_mat3, Void, (Game &game, Ptr<Object_08B4F548_1> record, Ptr<float> first_out, Ptr<float> second_out, Ptr<float> magnitude_out)) {
    GT_FRAME(0x20u);
    const float next_f0 = record->m01;
    const float magnitude = compute_clamped_arcsine(game, next_f0);
    *magnitude_out = magnitude;
    const float answer_2 = compute_sine(game, magnitude);
    const float zero = 0.0f;
    if (answer_2 == zero) {
        *first_out = zero;
        const float fallback_x = record->m22;
        const float fallback_y = record->m20;
        const float answer_3 = compute_arctangent2(game, fallback_y, fallback_x);
        *second_out = answer_3;
    } else {
        const float element_at_1c = record->m21;
        const float first_x = record->m11;
        const float first_y = -element_at_1c;
        const float answer_4 = compute_arctangent2(game, first_y, first_x);
        *first_out = answer_4;
        const float next_f0_6 = record->m02;
        const float second_x = record->m00;
        const float second_y = -next_f0_6;
        const float answer_5 = compute_arctangent2(game, second_y, second_x);
        *second_out = answer_5;
    }
}

// a2 = 08C5250C(-f[+8]), then 08B499B8 on it. A zero result sets a1 = 0 and a3 = 08B4A430(-f[+0xC], f[+0x10]); otherwise
// a1 = 08B4A430(f[+0x14], f[+0x20]) and a3 = 08B4A430(f[+0], f[+4]). The record is at a0.
GT_FUNCTION(0x08C52718u, get_euler_zyx_from_mat3, Void, (Game &game, Ptr<Object_08B4F548_1> record, Ptr<float> zero_out, Ptr<float> angle_out, Ptr<float> other_out)) {
    GT_FRAME(0x20u);
    const float next_f0 = record->m02;
    const float negated_element = -next_f0;
    const float angle = compute_clamped_arcsine(game, negated_element);
    *angle_out = angle;
    const float answer_2 = compute_sine(game, angle);
    const float zero = 0.0f;
    if (answer_2 == zero) {
        *zero_out = zero;
        const float element_at_c = record->m10;
        const float fallback_x = record->m11;
        const float fallback_y = -element_at_c;
        const float answer_3 = compute_arctangent2(game, fallback_y, fallback_x);
        *other_out = answer_3;
    } else {
        const float zero_out_y = record->m12;
        const float zero_out_x = record->m22;
        const float answer_4 = compute_arctangent2(game, zero_out_y, zero_out_x);
        *zero_out = answer_4;
        const float other_x = record->m00;
        const float other_y = record->m01;
        const float answer_5 = compute_arctangent2(game, other_y, other_x);
        *other_out = answer_5;
    }
}

// get_euler_yzx_from_mat4(m, out_b, out_c, out_a): like get_euler_zyx_from_mat4 with the angle taken from m[1]: *out_a = a = compute_clamped_arcsine(m[1]) (the fourth argument); s = sin(a) (compute_sine);
// with s == 0 the second argument gets 0 and *out_c = atan2(m[8], m[10]) (compute_arctangent2); otherwise *out_b = atan2(-m[9], m[5]) and *out_c = atan2(-m[2], m[0]). v0 = the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the sine being 0 (the `bc1tl` takes its delay-slot store of 0.0 and jumps to the single atan2 of the +0x20 / +0x28 pair).
GT_FUNCTION(0x08C527C0u, get_euler_yzx_from_mat4, Void, (Game &game, Ptr<Object_08B4F8C4_1> matrix, Ptr<float> out_b, Ptr<float> out_c, Ptr<float> out_a)) {
    GT_FRAME(0x20u);
    const float a = compute_clamped_arcsine(game, matrix->m01);
    *out_a = a;
    const float s = compute_sine(game, a);
    if (s == 0.0f) {
        *out_b = 0.0f;
        const float c = compute_arctangent2(game, matrix->f20, matrix->f28);
        *out_c = c;
    } else {
        const float b = compute_arctangent2(game, -matrix->m21, matrix->f14);
        *out_b = b;
        const float c = compute_arctangent2(game, -matrix->m02, matrix->m00);
        *out_c = c;
    }
}

// get_euler_zyx_from_mat4(m, out_a, out_b, out_c): the Euler angles of the matrix m: *out_a = a = compute_clamped_arcsine(-m[2]) (a float) and s = sin(a) (compute_sine); when s is 0 *out_b = 0 and *out_c =
// atan2(-m[4], m[5]) (compute_arctangent2); otherwise *out_b = atan2(m[6], m[10]) and *out_c = atan2(m[1], m[0]). v0 = the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the sine being 0 (the `bc1tl` takes its delay-slot store of 0.0 and jumps to the single atan2 of the +0x10 / +0x14 pair).
GT_FUNCTION(0x08C52868u, get_euler_zyx_from_mat4, Void, (Game &game, Ptr<Object_08B4F8C4_1> matrix, Ptr<float> out_b, Ptr<float> out_a, Ptr<float> out_c)) {
    GT_FRAME(0x20u);
    const float a = compute_clamped_arcsine(game, -matrix->m02);
    *out_a = a;
    const float s = compute_sine(game, a);
    if (s == 0.0f) {
        *out_b = 0.0f;
        const float c = compute_arctangent2(game, -matrix->f10, matrix->f14);
        *out_c = c;
    } else {
        const float b = compute_arctangent2(game, matrix->m20, matrix->f28);
        *out_b = b;
        const float c = compute_arctangent2(game, matrix->m01, matrix->m00);
        *out_c = c;
    }
}

// 0x08C52910 (a0 = quaternion x, y, z, w; a1, a2, a3 = outputs): *a2 = 0x08C5250C(-2 (xz - yw)); when 0x08B499B8(*a2) is zero *a1 = 0 and
// *a3 = 0x08B4A430(-(xy - zw), 0.5 - z^2 - x^2); else *a1 = 0x08B4A430(xw + yz, 0.5 - x^2 - y^2) and *a3 = 0x08B4A430(xy + zw, 0.5 - y^2 - z^2).
GT_FUNCTION(0x08C52910u, get_euler_zyx_from_quaternion, Void, (Game &game, Ptr<Vector4> source, Ptr<float> out3, Ptr<float> out1, Ptr<float> out2)) {
    GT_FRAME(0x30u);
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    const float w = source->w;
    const float xz = hot::psp_mul(x, z);
    const float yw = hot::psp_mul(y, w);
    const float difference = xz - yw;
    const float scaled = hot::psp_mul(difference, -2.0f);
    const float xy = hot::psp_mul(x, y);
    const float xx = hot::psp_mul(x, x);
    const float xw = hot::psp_mul(x, w);
    const float zz = hot::psp_mul(z, z);
    const float yy = hot::psp_mul(y, y);
    const float yz = hot::psp_mul(y, z);
    const float zw = hot::psp_mul(z, w);
    const float half = 0.5f;
    const float first = compute_clamped_arcsine(game, scaled);
    *out1 = first;
    const float probe = compute_sine(game, first);
    if (probe == 0.0f) {
        *out3 = 0.0f;
        const float a = half - zz;
        const float b = xy - zw;
        const float c = a - xx;
        const float result = compute_arctangent2(game, -b, c);
        *out2 = result;
    } else {
        const float sum = xw + yz;
        float c = half - xx;
        c = c - yy;
        const float middle = compute_arctangent2(game, sum, c);
        *out3 = middle;
        float d = half - yy;
        const float sum2 = xy + zw;
        d = d - zz;
        const float last = compute_arctangent2(game, sum2, d);
        *out2 = last;
    }
}

// 0x08C52EE4 (a0 = vector floats, a1 = out3, a2 = out1, a3 = out2): angles from a direction: out1 = 0x08C5250C(f[+0x20]); with
// 0x08B499B8(out1) zero, out2 = 0 and out3 = 0x08B4A430(f[+0x18], f[+0x14]); else out2 = 0x08B4A430(-f[+0x10], f[+0]) and
// out3 = 0x08B4A430(-f[+0x24], f[+0x28]).
GT_FUNCTION(0x08C52EE4u, get_euler_xyz_from_mat4, Void, (Game &game, Ptr<Object_08B50938> source, Ptr<float> out3, Ptr<float> out1, Ptr<float> out2)) {
    GT_FRAME(0x20u);
    const float angle = compute_clamped_arcsine(game, source->row2_col0);
    *out1 = angle;
    const float probe = compute_sine(game, angle);
    if (probe == 0.0f) {
        *out2 = 0.0f;
        const float last = compute_arctangent2(game, source->row1_col2, source->row1_col1);
        *out3 = last;
    } else {
        const float middle = compute_arctangent2(game, -source->row1_col0, source->row0_col0);
        *out2 = middle;
        const float last = compute_arctangent2(game, -source->row2_col1, source->f28);
        *out3 = last;
    }
}

// ---- 0x08C5355C: solve the 2x2 system `matrix` (4 floats, row-major) against the 2 floats of `rhs`, writing the answer to the 2 words
// at `answer`. Partial pivoting: the larger |column entry| is swapped into place (the matrix, the pair on the stack and the
// right-hand side move together); a zero pivot returns 0, a solved system 1. ----
GT_FUNCTION(0x08C5355Cu, solve_linear_system_2x2, Word, (Game &game, Ptr<Vector4> matrix, u32 answer, Ptr<Object_08B50978_2> rhs)) {
    GT_FRAME(0x70u);
    const u32 m = frame.at(8u);   // the four matrix floats
    const u32 v = frame.at(0u);   // the two right-hand-side floats
    put(game, frame.at(0x24u), answer);
    put_float(game, m + 0x0u, matrix->x);
    put_float(game, m + 0x4u, matrix->y);
    put_float(game, m + 0x8u, matrix->z);
    put_float(game, m + 0xCu, matrix->w);
    put_float(game, v + 0x0u, rhs->f0);
    put_float(game, v + 0x4u, rhs->second_rhs);
    u32 step = 0u;
    for (;;) {
        const u32 next = step + 1u;
        const Ptr<float> diagonal_slot = m + 12u * step;
        const Ptr<float> pivot_rhs_slot = v + 4u * step;
        const u32 first_below = 4u + 4u * step;
        put(game, frame.at(0x20u), step << 3);
        const bool has_below = next < 2u;
        float pivot_abs = std::fabs(float(*diagonal_slot));
        if (has_below) {
            Ptr<float> other_second = m + (next << 2) + 8u;
            u32 other_rhs = frame.at(0u) + (next << 2);
            u32 below = first_below;
            const Ptr<float> second = m + (next << 2) + 4u;
            const u32 column_base = m + (step << 3);
            const u32 first_offset = step << 2;
            u32 candidate_row = next;
            do {
                const float candidate = std::fabs(float_at(game, column_base + below));
                const Ptr<float> first = m + first_offset;
                candidate_row += 1u;
                below += 4u;
                if (pivot_abs < candidate) {
                    const float old_first = *first;
                    const float new_first = float_at(game, other_second - 8u);
                    pivot_abs = candidate;
                    *first = new_first;
                    put_float(game, other_second - 8u, old_first);
                    const float old_other_second = *other_second;
                    const float old_second = *second;
                    *second = old_other_second;
                    *other_second = old_second;
                    const float old_other_rhs = float_at(game, other_rhs);
                    const float old_pivot_rhs = *pivot_rhs_slot;
                    *pivot_rhs_slot = old_other_rhs;
                    put_float(game, other_rhs, old_pivot_rhs);
                }
                ++other_second;
                other_rhs += 4u;
            } while (candidate_row != 2u);
        }
        if (pivot_abs == 0.0f) {
            return 0u;
        }
        if (has_below) {
            const float pivot = *diagonal_slot;
            const u32 row_offset = step << 3;
            const u32 rhs_offset = step << 2;
            u32 distance = first_below;
            for (u32 index = next; index != 2u; ++index, distance += 4u) {
                const float factor = -float_at(game, m + row_offset + distance) / pivot;
                add_scaled_matrix2_column(game, m, index, step, factor);
                const float pivot_rhs = float_at(game, v + rhs_offset);
                const Ptr<float> slot = v + (index << 2);
                *slot += hot::psp_mul(factor, pivot_rhs);
            }
        }
        step = next;
        if (next != 2u) continue;
        break;
    }
    {
        const Ptr<float> out = word(game, frame.at(0x24u));
        u32 diagonals = frame.at(0xCu);
        u32 coefficients = frame.at(0x1Cu);
        for (u32 row = 1u, column = 2u;;) {
            const u32 offset = row << 2;
            float sum = float_at(game, v + offset);
            const Ptr<float> slot = out + offset;
            *slot = sum;
            if (column < 2u) {
                u32 index = column;
                Ptr<float> source = address_of(out[column]);
                Ptr<Object_08C5355C_factors> factors = coefficients;
                do {
                    sum -= hot::psp_mul(*source, factors->f0);
                    index += 1u;
                    ++source;
                    ++factors;
                    *slot = sum;
                } while (index != 2u);
            }
            const float solved = sum / float_at(game, diagonals + (row << 3));
            row -= 1u;
            column -= 1u;
            diagonals -= 4u;
            coefficients -= 0xCu;
            *slot = solved;
            if (row == 0xFFFFFFFFu) break;
        }
    }
    return 1u;
}

// 0x08C5380C (a0 = the object, a1 / a2 / a3 = three float outputs): input at +0x14; at a non-zero angle the outputs
// are 0x08B4A430(-+0x08, +0x20) and 0x08B4A430(-+0x0C, +0x10); at zero, 0x08B4A430(+0x04, +0x00). Nothing writes v0.
GT_FUNCTION(0x08C5380Cu, get_euler_zxy_from_mat3, Void, (Game &game, Ptr<Object_08B509A4> self, Ptr<float> first_out, Ptr<float> second_out, Ptr<float> third_out)) {
    GT_FRAME(0x20u);
    const float clamped = compute_clamped_arcsine(game, self->row1_col2);
    *first_out = clamped;
    const float angle = compute_sine(game, clamped);
    if (angle == 0.0f) {
        *second_out = 0.0f;
        const float product = compute_arctangent2(game, self->f4, self->row0_col0);
        *third_out = product;
        return;
    }
    const float a = compute_arctangent2(game, -self->row0_col2, self->row2_col2);
    *second_out = a;
    const float b = compute_arctangent2(game, -self->row1_col0, self->row1_col1);
    *third_out = b;
}

// 0x08C538B4 (a0 = the object, a1 = the object again as the third output, a2 = the second output, a3 = the first):
// input at -+0x0C; at a non-zero angle the outputs are 0x08B4A430(+0x18, +0x00) and 0x08B4A430(+0x14, +0x10); at
// zero, 0x08B4A430(-+0x1C, +0x20). Nothing writes v0.
GT_FUNCTION(0x08C538B4u, get_euler_xzy_from_mat3, Void, (Game &game, Ptr<Object_08B509AC> self, Ptr<float> third_out, Ptr<float> second_out, Ptr<float> first_out)) {
    GT_FRAME(0x20u);
    const float clamped = compute_clamped_arcsine(game, -self->row1_col0);
    *first_out = clamped;
    const float angle = compute_sine(game, clamped);
    if (angle == 0.0f) {
        *second_out = 0.0f;
        const float product = compute_arctangent2(game, -self->row2_col1, self->f20);
        *third_out = product;
        return;
    }
    const float a = compute_arctangent2(game, self->row2_col0, self->f0);
    *second_out = a;
    const float b = compute_arctangent2(game, self->row1_col2, self->row1_col1);
    *third_out = b;
}

// 0x08C5395C (a0 = the object, a1 = the first output, a2 = the third output, a3 = the second output): input at
// -+0x1C; at a non-zero angle the outputs are 0x08B4A430(+0x04, +0x10) and 0x08B4A430(+0x18, +0x20); at zero,
// 0x08B4A430(-+0x08, +0x00). Nothing writes v0.
GT_FUNCTION(0x08C5395Cu, get_euler_yxz_from_mat3, Void, (Game &game, Ptr<Object_08B509B4> self, Ptr<float> first_out, Ptr<float> third_out, Ptr<float> second_out)) {
    GT_FRAME(0x20u);
    const float clamped = compute_clamped_arcsine(game, -self->row2_col1);
    *first_out = clamped;
    const float angle = compute_sine(game, clamped);
    if (angle == 0.0f) {
        *second_out = 0.0f;
        const float product = compute_arctangent2(game, -self->row0_col2, self->row0_col0);
        *third_out = product;
        return;
    }
    const float a = compute_arctangent2(game, self->row0_col1, self->row1_col1);
    *second_out = a;
    const float b = compute_arctangent2(game, self->row2_col0, self->row2_col2);
    *third_out = b;
}

// 0x08C53A04 (a0 = the parameter block, a1/a2/a3 = float outputs): a2 takes the clamped value, a3 the second angle
// on the non-zero path, and a1 the final angle on both paths. f0 = the last 0x08B4A430 result.
GT_FUNCTION(0x08C53A04u, get_euler_xyz_from_mat3, Void, (Game &game, Ptr<Object_08B509BC> params, Ptr<float> out_final, Ptr<float> out_first, Ptr<float> out_zeroed)) {
    GT_FRAME(0x20u);
    const float clamped = compute_clamped_arcsine(game, params->row2_col0);
    *out_first = clamped;  // stored in the second call's delay slot, i.e. before it runs
    const float completed = compute_sine(game, clamped);
    if (completed == 0.0f) {
        *out_zeroed = 0.0f;  // the likely branch's delay slot
        const float answer = compute_arctangent2(game, params->row1_col2, params->row1_col1);
        *out_final = answer;
        return;
    }
    const float answer_2 = compute_arctangent2(game, -params->row1_col0, params->row0_col0);
    *out_zeroed = answer_2;
    const float answer_3 = compute_arctangent2(game, -params->row2_col1, params->f20);
    *out_final = answer_3;  // the `j` to the epilogue's delay slot
}

// 0x08C53AAC (a0 = the parameter block, a1/a2/a3 = float outputs): a1 takes the clamped value, a2 the second angle on
// the non-zero path, and a3 the final angle on both paths.
GT_FUNCTION(0x08C53AACu, get_euler_zxy_from_mat4, Void, (Game &game, Ptr<Object_08B509D4> params, Ptr<float> out_first, Ptr<float> out_second, Ptr<float> out_final)) {
    GT_FRAME(0x20u);
    const float clamped = compute_clamped_arcsine(game, params->f18);
    *out_first = clamped;
    const float completed = compute_sine(game, clamped);
    if (completed == 0.0f) {
        *out_second = 0.0f;
        const float answer = compute_arctangent2(game, params->row0_col1, params->row0_col0);
        *out_final = answer;
        return;
    }
    const float answer_2 = compute_arctangent2(game, -params->row0_col2, params->row2_col2);
    *out_second = answer_2;
    const float answer_3 = compute_arctangent2(game, -params->row1_col0, params->row1_col1);
    *out_final = answer_3;
}

// 0x08C53B54 (a0 = the parameter block, a1/a2/a3 = float outputs): a3 takes the clamped value (negated before the
// first call), a2 the second angle on the non-zero path, and a1 the final angle on both paths.
GT_FUNCTION(0x08C53B54u, get_euler_xzy_from_mat4, Void, (Game &game, Ptr<Object_08B509DC> params, Ptr<float> out_final, Ptr<float> out_second, Ptr<float> out_first)) {
    GT_FRAME(0x20u);
    const float clamped = compute_clamped_arcsine(game, -params->row1_col0);
    *out_first = clamped;
    const float completed = compute_sine(game, clamped);
    if (completed == 0.0f) {
        *out_second = 0.0f;
        const float answer = compute_arctangent2(game, -params->row2_col1, params->row2_col2);
        *out_final = answer;
        return;
    }
    const float answer_2 = compute_arctangent2(game, params->f20, params->row0_col0);
    *out_second = answer_2;
    const float answer_3 = compute_arctangent2(game, params->row1_col2, params->row1_col1);
    *out_final = answer_3;
}

// 0x08C53BFC (a0 = the parameter block, a1/a2/a3 = float outputs): a1 takes the clamped value (negated before the
// first call), a3 the second angle on the non-zero path, and a2 the final angle on both paths.
GT_FUNCTION(0x08C53BFCu, get_euler_yxz_from_mat4, Void, (Game &game, Ptr<Object_08B509E4> params, Ptr<float> out_first, Ptr<float> out_final, Ptr<float> out_second)) {
    GT_FRAME(0x20u);
    const float clamped = compute_clamped_arcsine(game, -params->f24);
    *out_first = clamped;
    const float completed = compute_sine(game, clamped);
    if (completed == 0.0f) {
        *out_second = 0.0f;
        const float answer = compute_arctangent2(game, -params->row0_col2, params->row0_col0);
        *out_final = answer;
        return;
    }
    const float answer_2 = compute_arctangent2(game, params->row0_col1, params->row1_col1);
    *out_second = answer_2;
    const float answer_3 = compute_arctangent2(game, params->f20, params->row2_col2);
    *out_final = answer_3;
}

GT_FUNCTION(0x08C53CA4u, Class_08CDAC78_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAC78;
    return methods_08CDAC78;
}

GT_FUNCTION(0x08C53CB4u, Class_08CDAC78_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAC78;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C53CC4u, func_08C53CC4, Void, (Game &game, u32 distance, Ptr<Object_08B531B4> object)) {
    const Ptr<Object_08B5314C> old = object->head;
    if (old != 0u) object->head = old + distance;
}

GT_FUNCTION(0x08C53CDCu, func_08C53CDC, Void, (Game &game, u32 delta, Ptr<Object_08C53CDC_1> object)) {
    const u32 old = object->f0;
    if (old != 0u) object->f0 = old + delta;
}

GT_FUNCTION(0x08C53CF4u, DomainError_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAE00;
    return destroy_out_of_range_domain_base(game, pointer_cast<Object_08B5E9F8>(self));
}

GT_FUNCTION(0x08C53D04u, DomainError_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAE00;
    {
        GT_FRAME(0x10u);
        destroy_out_of_range_domain_base(game, pointer_cast<Object_08B5E9F8>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C53D38u, InvalidArgument_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDADC8;
    return destroy_out_of_range_domain_base(game, pointer_cast<Object_08B5E9F8>(self));
}

GT_FUNCTION(0x08C53D48u, InvalidArgument_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDADC8;
    {
        GT_FRAME(0x10u);
        destroy_out_of_range_domain_base(game, pointer_cast<Object_08B5E9F8>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C53D7Cu, LengthError_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAD88;
    return destroy_out_of_range_domain_base(game, pointer_cast<Object_08B5E9F8>(self));
}

GT_FUNCTION(0x08C53D8Cu, LengthError_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAD88;
    {
        GT_FRAME(0x10u);
        destroy_out_of_range_domain_base(game, pointer_cast<Object_08B5E9F8>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C53DC0u, OutOfRange_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAD50;
    return destroy_out_of_range_domain_base(game, pointer_cast<Object_08B5E9F8>(self));
}

GT_FUNCTION(0x08C53DD0u, OutOfRange_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAD50;
    {
        GT_FRAME(0x10u);
        destroy_out_of_range_domain_base(game, pointer_cast<Object_08B5E9F8>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C53E04u, RangeError_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAD18;
    return destroy_range_overflow_error_base(game, pointer_cast<Object_08B5E950>(self));
}

GT_FUNCTION(0x08C53E14u, RangeError_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAD18;
    {
        GT_FRAME(0x10u);
        destroy_range_overflow_error_base(game, pointer_cast<Object_08B5E950>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C53E48u, OverflowError_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDACE0;
    return destroy_range_overflow_error_base(game, pointer_cast<Object_08B5E950>(self));
}

GT_FUNCTION(0x08C53E58u, OverflowError_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDACE0;
    {
        GT_FRAME(0x10u);
        destroy_range_overflow_error_base(game, pointer_cast<Object_08B5E950>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C53E8Cu, UnderflowError_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDACA8;
    return destroy_range_overflow_error_base(game, pointer_cast<Object_08B5E950>(self));
}

GT_FUNCTION(0x08C53E9Cu, UnderflowError_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDACA8;
    {
        GT_FRAME(0x10u);
        destroy_range_overflow_error_base(game, pointer_cast<Object_08B5E950>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C53F84u, func_08C53F84, Word, (Game &game, Ptr<Object_08C53F84> self)) {
    return func_08B61664(game, address_of(self->f24));
}

// Initialises the object at a0: vtable 0x08CDC298 at +0, a member at +0x24 (0x08B61708), vtable 0x08CDBDF0 at +0x1C
// with a call on it (0x08B5D34C); then tail-calls 0x08B64654 with a0 = the object.
GT_FUNCTION(0x08C53F94u, StdioFilebuf_destroy_and_free, Void, (Game &game, Ptr<Object_08C53F94> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDC298;
        {
            close_file_stream(game, pointer_cast<Object_08C76AFC>(self));
        }
        func_08B61708(game, address_of(self->file));
        self->method_table = methods_08CDBDF0;
        release_reference_3(game, address_of(self->reference));
    }
    operator_delete(game, self);
}

} // namespace gt::game
