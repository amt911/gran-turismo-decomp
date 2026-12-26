// Functions from 08C50000 on, in address order.
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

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
// 0x08B2E2B8: j 0x08C7A988; nop  (0x08C7A988 is a `.sceStub.text` entry: ThreadManForUser import
// 0xCEADEB47, `sceKernelDelayThread` in `recomp/generated/generated_registry.cpp`; the tail call hands the host HLE
// implementation the caller's a0 unchanged, as the original does)
// 0x08B2EFF0: j 0x08B599E0; addiu a0, zero, 0x1
// 0x08B3027C: j 0x08B301C4; nop
// 0x08B35444: j 0x08C7A928; nop  (0x08C7A928 is a `.sceStub.text` entry: SysMemUserForUser import 0xF919F628;
// a0-a3 go to the host HLE implementation unchanged)
// 0x08BBFF7C: j 0x08BBFE68; addiu a0, a0, 0x98
// 0x08C501D8: j 0x08C50034; nop
GT_FUNCTION(0x08C501D8u, func_08C501D8, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08C50034(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08C503D4u, func_08C503D4, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08C503AC(game, a0, a1, a2);
}

// func_08B2E7DC with other constants:
GT_FUNCTION(0x08C503DCu, func_08C503DC, Word, (Game &game, u32 info, u32 params, u32 a2)) {
    Frame frame(game, 0xB0u);
    const u32 priority = func_08B2E2C0(game, a2);
    u32 stack = 5120u;
    const u32 requested = word(game, params + 4u);
    if (requested != 0u) stack = ((requested + 15u) & ~15u) + 1024u;
    const u32 flags = call_address(game, 0x08C7A888u, {}).v0;
    const u32 counter = word(game, 0x08D773FCu) + 1u;
    put(game, 0x08D773FCu, counter);
    (void)call_address(game, 0x08C7A8A8u, {flags});
    (void)gt_libc_sprintf(game, frame.at(0u), 0x08CB547Cu, counter);
    u32 thread;
    for (;;) {
        thread = call_address(game, 0x08C7AA18u, {frame.at(0u), 0x08B2E620u, priority, stack, 0u, 0u}).v0;
        if (thread != 0xFFFFFFFFu) break;
        (void)func_08B2E064(game);
    }
    (void)gt_libc_memset(game, frame.at(32u), 0u, 108u);
    put(game, frame.at(32u), 108u);
    (void)call_address(game, 0x08C7AA80u, {thread, frame.at(32u)});
    const u32 low = word(game, frame.at(80u)), high = word(game, frame.at(84u));
    const u32 record = static_cast<u32>(func_08B62344(game, 24u));
    (void)func_08B1BA0C(game, record, 0u);
    put(game, record + 20u, high);
    put(game, record + 4u, word(game, info));
    put(game, record + 8u, word(game, info + 4u));
    put(game, record + 16u, low);
    put(game, record, thread);
    put8(game, record + 13u, 0u);
    return record;
}

GT_FUNCTION(0x08C50524u, func_08C50524, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CDA7A8u);
    return 0x08CDA7A8u;
}

GT_FUNCTION(0x08C50534u, func_08C50534, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA7A8u);
    func_08B64654(game, self);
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

GT_FUNCTION(0x08C5060Cu, func_08C5060C, Word, (Game &game, u32 self)) {
    // Destructor of a reference-counted holder.
    const u32 shared = word(game, self + 0x4);
    put(game, self, 0x08CDA8F8u);
    if (shared == 0) return 0x08CDA8F8u;
    const u32 references = word(game, shared + 0x4) - 1;
    put(game, shared + 0x4, references);
    if (references != 0) return references;
    const u32 table = word(game, shared);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x4), {shared}).v0;
}

// --- 0x08C50F00 (86 insns): walks the tree at *a0 / +8 by the key record at a1 (+0 a marker byte, +4 the byte pointer,
// +8 its signed length). Per node: the flag byte at +0x10 decides against the marker, then the signed length at +0x18
// against the key's; only equal lengths compare bytes (node +0x14 vs the key's pointer) and a shorter node key goes right.
// Returns the node (or a0+4 when the walk goes right off the tree / the tree is empty).
GT_FUNCTION(0x08C50F00u, func_08C50F00, Word, (Game &game, u32 base, u32 argument_value)) {
    const u32 root = word(game, base + 8u);
    const u32 head = base + 4u;
    if (root == 0u) {
        return head;
    }
    const u32 marker = u8_at(game, argument_value);
    const u32 key = argument_value + 4u;
    u32 node = root;
    u32 result = head;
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
            child = word(game, node + 0xCu);
        } else if (left) {
            child = word(game, node + 8u);
            result = node;
        } else {
            // t1 = node + 0x10 + 4 (`addiu v1,a2,0x10` then `addiu t1,v1,4`); the length is t1+4.
            const s32 node_length = static_cast<s32>(word(game, node + 0x10u + 4u + 4u));
            const s32 key_length = static_cast<s32>(word(game, key + 4u));
            if (node_length < key_length) {
                child = word(game, node + 0xCu);
            } else if (key_length < node_length) {
                child = word(game, node + 8u);
                result = node;
            } else {
                bool node_less = false;
                if (node_length > 0) {
                    const u32 node_bytes = word(game, node + 0x10u + 4u);
                    const u32 key_bytes = word(game, key);
                    for (s32 i = 0; i < node_length; ++i) {
                        const u32 node_byte = u8_at(game, node_bytes + static_cast<u32>(i));
                        const u32 key_byte = u8_at(game, key_bytes + static_cast<u32>(i));
                        if (node_byte < key_byte) {
                            node_less = true;
                            break;
                        }
                        if (key_byte < node_byte) break;
                    }
                }
                if (node_less) {
                    child = word(game, node + 0xCu);
                } else {
                    child = word(game, node + 8u);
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
GT_FUNCTION(0x08C51058u, func_08C51058, Word, (Game &game, u32 tree, u32 key)) {
    const u32 header = tree + 4u;
    u32 node = word(game, tree + 8u);
    u32 candidate = header;

    while (node != 0u) {
        const u32 key_flag = u8_at(game, key);
        const u32 node_flag = u8_at(game, node + 0x10u);
        const u32 node_meta = node + 0x10u;
        bool go_right = false;
        if (node_flag == 0u && key_flag != 0u) {
            go_right = true;
        } else if (node_flag != 0u && key_flag == 0u) {
            go_right = false;
        } else {
            const u32 node_string = node_meta + 4u;
            const u32 key_string = key + 4u;
            const u32 node_length = word(game, node_string + 4u);
            const u32 key_length = word(game, key_string + 4u);
            if (signed_of(node_length) < signed_of(key_length)) {
                go_right = true;
            } else if (!(signed_of(key_length) < signed_of(node_length))) {
                // Same length: is the node's text below the key's?
                if (signed_of(0u) < signed_of(node_length)) {
                    const u32 node_text = word(game, node_string);
                    const u32 key_text = word(game, key_string);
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
                    const u32 key_text = word(game, key_string);
                    const u32 node_text = word(game, node_string);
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
            node = word(game, node + 0x0Cu);
        } else {
            candidate = node;
            node = word(game, node + 8u);
        }
    }

    u32 found = header;
    if (candidate != header) {
        const u32 key_flag = u8_at(game, key);
        const u32 node_meta = candidate + 0x10u;
        const u32 node_flag = u8_at(game, candidate + 0x10u);
        if (key_flag == 0u && node_flag != 0u) {
            found = header;
        } else if (key_flag != 0u && node_flag == 0u) {
            found = candidate;
        } else {
            const u32 key_string = key + 4u;
            const u32 node_string = node_meta + 4u;
            const u32 key_length = word(game, key_string + 4u);
            const u32 node_length = word(game, node_string + 4u);
            if (signed_of(key_length) < signed_of(node_length)) {
                found = header;
            } else if (signed_of(node_length) < signed_of(key_length)) {
                found = candidate;
            } else {
                bool below = false;  // key < node
                if (signed_of(0u) < signed_of(key_length)) {
                    const u32 key_text = word(game, key_string);
                    const u32 node_text = word(game, node_string);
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
                    const u32 node_text = word(game, node_string);
                    const u32 key_text = word(game, key_string);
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
GT_FUNCTION(0x08C515B4u, func_08C515B4, DoubleWord, (Game &game, u32 tree, u32 key)) {
    Frame frame(game, 0x30u);
    u32 parent = tree + 4u;
    u32 node = word(game, tree + 8u);

    const auto finish = [&](u32 result, u32 inserted) -> u64 {
        put8(game, frame.at(4u), inserted);
        return pair(result, word(game, frame.at(4u)));
    };
    const auto insert = [&]() -> u64 {
        const u32 added = func_08C51360(game, tree, 0u, parent, key);
        return finish(added, 1u);
    };

    bool went_left = true;
    if (node != 0u) {
        const u32 key_first = u8_at(game, key);
        u32 next;
        do {
            const u32 value = node + 0x10u;
            bool decided = false;
            went_left = false;
            if (key_first != 0u) {
                if (u8_at(game, node + 0x10u) == 0u) decided = true;
            } else if (u8_at(game, node + 0x10u) != 0u) {
                decided = true;
                went_left = true;
            }
            if (!decided) {
                const u32 mine = value + 4u;
                const u32 theirs = key + 4u;
                const s32 key_length = static_cast<s32>(word(game, theirs + 4u));
                const s32 node_length = static_cast<s32>(word(game, mine + 4u));
                if (key_length < node_length) {
                    went_left = true;
                } else if (!(node_length < key_length)) {
                    if (key_length > 0) {
                        const u32 key_data = word(game, theirs);
                        const u32 node_data = word(game, mine);
                        s32 index = 0;
                        do {
                            const u32 a = u8_at(game, key_data + static_cast<u32>(index));
                            const u32 b = u8_at(game, node_data + static_cast<u32>(index));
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
        if (parent == word(game, tree + 0xCu)) return insert();
        node = func_08B5F174(game, parent);
    }

    const u32 value = node + 0x10u;
    if (u8_at(game, node + 0x10u) != 0u) {
        if (u8_at(game, key) == 0u) return finish(node, 0u);
    } else if (u8_at(game, key) != 0u) {
        return insert();
    }
    const u32 mine = value + 4u;
    const u32 theirs = key + 4u;
    const s32 node_length = static_cast<s32>(word(game, mine + 4u));
    const s32 key_length = static_cast<s32>(word(game, theirs + 4u));
    if (node_length < key_length) return insert();
    if (!(key_length < node_length) && node_length > 0) {
        const u32 node_data = word(game, mine);
        const u32 key_data = word(game, theirs);
        s32 index = 0;
        do {
            const u32 a = u8_at(game, node_data + static_cast<u32>(index));
            const u32 b = u8_at(game, key_data + static_cast<u32>(index));
            if (a < b) return insert();
            if (b < a) break;
            ++index;
        } while (node_length != index);
    }
    return finish(node, 0u);
}

GT_FUNCTION(0x08C5201Cu, func_08C5201C, Word, (Game &game, u32, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 first = word(game, object);
    func_08B5C094(game, object);
    const u32 member = word(game, object + 0x14u);
    if (member != 0u) func_08B61FC0(game, member);
    gt_libc_free(game, object);
    return first;
}

GT_FUNCTION(0x08C522ECu, func_08C522EC, Word, (Game &)) {
    return 5u;
}

GT_FUNCTION(0x08C522F4u, func_08C522F4, Word, (Game &game, u32 self)) {
    return word(game, self + 2364u);
}

GT_FUNCTION(0x08C522FCu, func_08C522FC, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 173u);
}

GT_FUNCTION(0x08C52304u, func_08C52304, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 183u);
}

GT_FUNCTION(0x08C5230Cu, func_08C5230C, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 184u);
}

GT_FUNCTION(0x08C52314u, func_08C52314, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 185u);
}

GT_FUNCTION(0x08C5231Cu, func_08C5231C, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 60u, value);
}

GT_FUNCTION(0x08C52324u, func_08C52324, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 60u);
}

GT_FUNCTION(0x08C5232Cu, func_08C5232C, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 61u, value);
}

GT_FUNCTION(0x08C52334u, func_08C52334, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 61u);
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

GT_FUNCTION(0x08C52354u, func_08C52354, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B1FD24(game, a0, a1);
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

GT_FUNCTION(0x08C523DCu, func_08C523DC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDAC48u);
    return func_08B1FD74(game, self);
}

GT_FUNCTION(0x08C523ECu, func_08C523EC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDAC48u);
    {
        Frame frame(game, 0x10u);
        func_08B1FD74(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C52420u, func_08C52420, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDAC38u);
    return func_08B1FD74(game, self);
}

GT_FUNCTION(0x08C52430u, func_08C52430, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDAC38u);
    {
        Frame frame(game, 0x10u);
        func_08B1FD74(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C52464u, func_08C52464, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B1FD44(game, self);
    put(game, self, 0x08CDAC48u);
}

GT_FUNCTION(0x08C52494u, func_08C52494, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B1FD44(game, self);
    put(game, self, 0x08CDAC38u);
}

GT_FUNCTION(0x08C524C4u, func_08C524C4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B1FD24(game, a0, a1);
}

GT_FUNCTION(0x08C524CCu, func_08C524CC, Float, (Game &game, u32 a0)) {
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0 + 8u);
    if (kept_f1 <= (0.0f)) kept_f1 = std::bit_cast<float>(bits_of(kept_f1) ^ 0x80000000u);
    return kept_f1;
}

// func_08C524EC(object) -> the float at +0x8, negated when it is <= 0.
GT_FUNCTION(0x08C524ECu, func_08C524EC, Float, (Game &game, u32 a0)) {
    float value = float_at(game, a0 + 8u);
    if (value <= 0.0f) value = -value;
    return value;
}

// a3 = 08C5250C(f[+4]), then 08B499B8 on it. A zero result sets a1 = 0 and a2 = 08B4A430(f[+0x18], f[+0x20]); otherwise
// a1 = 08B4A430(-f[+0x1C], f[+0x10]) and a2 = 08B4A430(-f[+8], f[+0]). The record is at a0.
GT_FUNCTION(0x08C52670u, func_08C52670, Void, (Game &game, u32 record, u32 first_out, u32 second_out, u32 magnitude_out)) {
    float answer_5 = 0.0f;
    float answer_4 = 0.0f;
    float answer_3 = 0.0f;
    float answer_2 = 0.0f;
    float answer = 0.0f;
    float kept_f1 = 0.0f;
    Frame frame(game, 0x20u);
    const float next_f0 = float_at(game, record + 4u);
    {
        const float result = func_08C5250C(game, next_f0);
        answer = result;
    }
    const float next_f0_2 = answer;
    put_float(game, magnitude_out, answer);
    {
        const float result = func_08B499B8(game, next_f0_2);
        answer_2 = result;
    }
    kept_f1 = 0.0f;
    if (answer_2 == kept_f1) {
        put_float(game, first_out, kept_f1);
        const float next_f1 = float_at(game, record + 0x20u);
        const float next_f0_3 = float_at(game, record + 0x18u);
        {
            const float result = func_08B4A430(game, next_f0_3, next_f1);
            answer_3 = result;
        }
        put_float(game, second_out, answer_3);
    } else {
        const float next_f0_4 = float_at(game, record + 0x1Cu);
        const float next_f1_2 = float_at(game, record + 0x10u);
        const float next_f0_5 = -next_f0_4;
        {
            const float result = func_08B4A430(game, next_f0_5, next_f1_2);
            answer_4 = result;
        }
        put_float(game, first_out, answer_4);
        const float next_f0_6 = float_at(game, record + 8u);
        const float next_f1_3 = float_at(game, record);
        const float next_f0_7 = -next_f0_6;
        {
            const float result = func_08B4A430(game, next_f0_7, next_f1_3);
            answer_5 = result;
        }
        put_float(game, second_out, answer_5);
    }
}

// a2 = 08C5250C(-f[+8]), then 08B499B8 on it. A zero result sets a1 = 0 and a3 = 08B4A430(-f[+0xC], f[+0x10]); otherwise
// a1 = 08B4A430(f[+0x14], f[+0x20]) and a3 = 08B4A430(f[+0], f[+4]). The record is at a0.
GT_FUNCTION(0x08C52718u, func_08C52718, Void, (Game &game, u32 record, u32 zero_out, u32 angle_out, u32 other_out)) {
    float answer_5 = 0.0f;
    float answer_4 = 0.0f;
    float answer_3 = 0.0f;
    float answer_2 = 0.0f;
    float answer = 0.0f;
    float kept_f1 = 0.0f;
    Frame frame(game, 0x20u);
    const float next_f0 = float_at(game, record + 8u);
    const float next_f0_2 = -next_f0;
    {
        const float result = func_08C5250C(game, next_f0_2);
        answer = result;
    }
    const float next_f0_3 = answer;
    put_float(game, angle_out, answer);
    {
        const float result = func_08B499B8(game, next_f0_3);
        answer_2 = result;
    }
    kept_f1 = 0.0f;
    if (answer_2 == kept_f1) {
        put_float(game, zero_out, kept_f1);
        const float next_f0_4 = float_at(game, record + 0xCu);
        const float next_f1 = float_at(game, record + 0x10u);
        const float next_f0_5 = -next_f0_4;
        {
            const float result = func_08B4A430(game, next_f0_5, next_f1);
            answer_3 = result;
        }
        put_float(game, other_out, answer_3);
    } else {
        const float next_f0_6 = float_at(game, record + 0x14u);
        const float next_f1_2 = float_at(game, record + 0x20u);
        {
            const float result = func_08B4A430(game, next_f0_6, next_f1_2);
            answer_4 = result;
        }
        put_float(game, zero_out, answer_4);
        const float next_f1_3 = float_at(game, record);
        const float next_f0_7 = float_at(game, record + 4u);
        {
            const float result = func_08B4A430(game, next_f0_7, next_f1_3);
            answer_5 = result;
        }
        put_float(game, other_out, answer_5);
    }
}

// func_08C527C0(m, out_b, out_c, out_a): like func_08C52868 with the angle taken from m[1]: *out_a = a = func_08C5250C(m[1]) (the fourth argument); s = sin(a) (func_08B499B8);
// with s == 0 the second argument gets 0 and *out_c = atan2(m[8], m[10]) (func_08B4A430); otherwise *out_b = atan2(-m[9], m[5]) and *out_c = atan2(-m[2], m[0]). v0 = the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the sine being 0 (the `bc1tl` takes its delay-slot store of 0.0 and jumps to the single atan2 of the +0x20 / +0x28 pair).
GT_FUNCTION(0x08C527C0u, func_08C527C0, Void, (Game &game, u32 matrix, u32 out_b, u32 out_c, u32 out_a)) {
    Frame frame(game, 0x20u);
    const float a = func_08C5250C(game, float_at(game, matrix + 4u));
    put_float(game, out_a, a);
    const float s = func_08B499B8(game, a);
    if (s == 0.0f) {
        put_float(game, out_b, 0.0f);
        const float c = func_08B4A430(game, float_at(game, matrix + 0x20u), float_at(game, matrix + 0x28u));
        put_float(game, out_c, c);
    } else {
        const float b = func_08B4A430(game, -float_at(game, matrix + 0x24u), float_at(game, matrix + 0x14u));
        put_float(game, out_b, b);
        const float c = func_08B4A430(game, -float_at(game, matrix + 8u), float_at(game, matrix));
        put_float(game, out_c, c);
    }
}

// func_08C52868(m, out_a, out_b, out_c): the Euler angles of the matrix m: *out_a = a = func_08C5250C(-m[2]) (a float) and s = sin(a) (func_08B499B8); when s is 0 *out_b = 0 and *out_c =
// atan2(-m[4], m[5]) (func_08B4A430); otherwise *out_b = atan2(m[6], m[10]) and *out_c = atan2(m[1], m[0]). v0 = the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the sine being 0 (the `bc1tl` takes its delay-slot store of 0.0 and jumps to the single atan2 of the +0x10 / +0x14 pair).
GT_FUNCTION(0x08C52868u, func_08C52868, Void, (Game &game, u32 matrix, u32 out_b, u32 out_a, u32 out_c)) {
    Frame frame(game, 0x20u);
    const float a = func_08C5250C(game, -float_at(game, matrix + 8u));
    put_float(game, out_a, a);
    const float s = func_08B499B8(game, a);
    if (s == 0.0f) {
        put_float(game, out_b, 0.0f);
        const float c = func_08B4A430(game, -float_at(game, matrix + 0x10u), float_at(game, matrix + 0x14u));
        put_float(game, out_c, c);
    } else {
        const float b = func_08B4A430(game, float_at(game, matrix + 0x18u), float_at(game, matrix + 0x28u));
        put_float(game, out_b, b);
        const float c = func_08B4A430(game, float_at(game, matrix + 4u), float_at(game, matrix));
        put_float(game, out_c, c);
    }
}

// 0x08C52910 (a0 = quaternion x, y, z, w; a1, a2, a3 = outputs): *a2 = 0x08C5250C(-2 (xz - yw)); when 0x08B499B8(*a2) is zero *a1 = 0 and
// *a3 = 0x08B4A430(-(xy - zw), 0.5 - z^2 - x^2); else *a1 = 0x08B4A430(xw + yz, 0.5 - x^2 - y^2) and *a3 = 0x08B4A430(xy + zw, 0.5 - y^2 - z^2).
GT_FUNCTION(0x08C52910u, func_08C52910, Void, (Game &game, u32 source, u32 out3, u32 out1, u32 out2)) {
    Frame frame(game, 0x30u);
    const float x = float_at(game, source);
    const float y = float_at(game, source + 4u);
    const float z = float_at(game, source + 8u);
    const float w = float_at(game, source + 0xCu);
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
    const float first = func_08C5250C(game, scaled);
    put_float(game, out1, first);
    const float probe = func_08B499B8(game, first);
    if (probe == 0.0f) {
        put_float(game, out3, 0.0f);
        const float a = half - zz;
        const float b = xy - zw;
        const float c = a - xx;
        const float result = func_08B4A430(game, -b, c);
        put_float(game, out2, result);
    } else {
        const float sum = xw + yz;
        float c = half - xx;
        c = c - yy;
        const float middle = func_08B4A430(game, sum, c);
        put_float(game, out3, middle);
        float d = half - yy;
        const float sum2 = xy + zw;
        d = d - zz;
        const float last = func_08B4A430(game, sum2, d);
        put_float(game, out2, last);
    }
}

// 0x08C52EE4 (a0 = vector floats, a1 = out3, a2 = out1, a3 = out2): angles from a direction: out1 = 0x08C5250C(f[+0x20]); with
// 0x08B499B8(out1) zero, out2 = 0 and out3 = 0x08B4A430(f[+0x18], f[+0x14]); else out2 = 0x08B4A430(-f[+0x10], f[+0]) and
// out3 = 0x08B4A430(-f[+0x24], f[+0x28]).
GT_FUNCTION(0x08C52EE4u, func_08C52EE4, Void, (Game &game, u32 source, u32 out3, u32 out1, u32 out2)) {
    Frame frame(game, 0x20u);
    const float angle = func_08C5250C(game, float_at(game, source + 0x20u));
    put_float(game, out1, angle);
    const float probe = func_08B499B8(game, angle);
    if (probe == 0.0f) {
        put_float(game, out2, 0.0f);
        const float last = func_08B4A430(game, float_at(game, source + 0x18u), float_at(game, source + 0x14u));
        put_float(game, out3, last);
    } else {
        const float middle = func_08B4A430(game, -float_at(game, source + 0x10u), float_at(game, source + 0u));
        put_float(game, out2, middle);
        const float last = func_08B4A430(game, -float_at(game, source + 0x24u), float_at(game, source + 0x28u));
        put_float(game, out3, last);
    }
}

// ---- 0x08C5355C: solve the 2x2 system (4 floats at a0, row-major) against the 2 floats at a2, writing the answer to
// the 2 words at a1. Partial pivoting: the larger |column entry| is swapped into place (the matrix, the pair on the stack
// and the right-hand side move together); a zero pivot gives v0 = 0, a solved system v0 = 1. ----
GT_FUNCTION(0x08C5355Cu, func_08C5355C, Word, (Game &game, u32 matrix, u32 answer, u32 rhs)) {
    /* The body below keeps the asm's s0-s7 names for its locals, so the register guards get their own names. */
    Frame frame(game, 0x70u);
    const u32 m = frame.at(8u);   // the four matrix floats (s4 never moves off this)
    const u32 v = frame.at(0u);   // the two right-hand-side floats
    put(game, frame.at(0x24u), answer);
    put_float(game, m + 0x0u, float_at(game, matrix + 0x0u));
    put_float(game, m + 0x4u, float_at(game, matrix + 0x4u));
    put_float(game, m + 0x8u, float_at(game, matrix + 0x8u));
    put_float(game, m + 0xCu, float_at(game, matrix + 0xCu));
    put_float(game, v + 0x0u, float_at(game, rhs + 0x0u));
    put_float(game, v + 0x4u, float_at(game, rhs + 0x4u));
    u32 s2 = 0u;
    float pivot_abs = 0.0f;
    for (;;) {
        const u32 s3 = s2 + 1u;
        const u32 s5 = m + 12u * s2;
        const u32 s6 = v + 4u * s2;
        const u32 fpv = 4u + 4u * s2;
        put(game, frame.at(0x20u), s2 << 3);
        const bool single = s3 < 2u;
        pivot_abs = std::fabs(float_at(game, s5));
        if (single) {
            u32 a0 = m + (s3 << 2) + 8u;
            u32 a1 = frame.at(0u) + (s3 << 2);
            u32 a2 = fpv;
            const u32 t3 = m + (s3 << 2) + 4u;
            const u32 t1 = m + (s2 << 3);
            const u32 t0 = s2 << 2;
            u32 count = s3;
            do {
                const float candidate = std::fabs(float_at(game, t1 + a2));
                const u32 a3 = m + t0;
                count += 1u;
                a2 += 4u;
                if (pivot_abs < candidate) {
                    const float old_pair = float_at(game, a3);
                    const float new_pair = float_at(game, a0 - 8u);
                    pivot_abs = candidate;
                    put_float(game, a3, new_pair);
                    put_float(game, a0 - 8u, old_pair);
                    const float old_high = float_at(game, a0);
                    const float new_high = float_at(game, t3);
                    put_float(game, t3, old_high);
                    put_float(game, a0, new_high);
                    const float old_rhs = float_at(game, a1);
                    const float new_rhs = float_at(game, s6);
                    put_float(game, s6, old_rhs);
                    put_float(game, a1, new_rhs);
                }
                a0 += 4u;
                a1 += 4u;
            } while (count != 2u);
        }
        if (pivot_abs == 0.0f) {
            return 0u;
        }
        if (single) {
            const float pivot = float_at(game, s5);
            const u32 row = s2 << 3;
            const u32 column = s2 << 2;
            u32 distance = fpv;
            for (u32 index = s3; index != 2u; ++index, distance += 4u) {
                const float factor = -float_at(game, m + row + distance) / pivot;
                func_08B4D1BC(game, m, index, s2, factor);
                const float scale = float_at(game, v + column);
                const u32 slot = v + (index << 2);
                put_float(game, slot, float_at(game, slot) + hot::psp_mul(factor, scale));
            }
        }
        s2 = s3;
        if (s3 != 2u) continue;
        break;
    }
    {
        const u32 out = word(game, frame.at(0x24u));
        u32 t1 = frame.at(0xCu);
        u32 t2 = frame.at(0x1Cu);
        for (u32 row = 1u, column = 2u;;) {
            const u32 offset = row << 2;
            float sum = float_at(game, v + offset);
            const u32 slot = out + offset;
            put_float(game, slot, sum);
            if (column < 2u) {
                u32 index = column;
                u32 source = (column << 2) + out;
                u32 factors = t2;
                do {
                    sum -= hot::psp_mul(float_at(game, source), float_at(game, factors));
                    index += 1u;
                    source += 4u;
                    factors += 8u;
                    put_float(game, slot, sum);
                } while (index != 2u);
            }
            const float solved = sum / float_at(game, t1 + (row << 3));
            row -= 1u;
            column -= 1u;
            t1 -= 4u;
            t2 -= 0xCu;
            put_float(game, slot, solved);
            if (row == 0xFFFFFFFFu) break;
        }
    }
    return 1u;
}

// 0x08C5380C (a0 = the object, a1 / a2 / a3 = three float outputs): input at +0x14; at a non-zero angle the outputs
// are 0x08B4A430(-+0x08, +0x20) and 0x08B4A430(-+0x0C, +0x10); at zero, 0x08B4A430(+0x04, +0x00). Nothing writes v0.
GT_FUNCTION(0x08C5380Cu, func_08C5380C, Void, (Game &game, u32 self, u32 first_out, u32 second_out, u32 third_out)) {
    Frame frame(game, 0x20u);
    const float clamped = func_08C5250C(game, float_at(game, self + 0x14u));
    put_float(game, first_out, clamped);
    const float angle = func_08B499B8(game, clamped);
    if (angle == 0.0f) {
        put_float(game, second_out, 0.0f);
        const float product = func_08B4A430(game, float_at(game, self + 0x04u), float_at(game, self + 0x00u));
        put_float(game, third_out, product);
        return;
    }
    const float a = func_08B4A430(game, -float_at(game, self + 0x08u), float_at(game, self + 0x20u));
    put_float(game, second_out, a);
    const float b = func_08B4A430(game, -float_at(game, self + 0x0Cu), float_at(game, self + 0x10u));
    put_float(game, third_out, b);
}

// 0x08C538B4 (a0 = the object, a1 = the object again as the third output, a2 = the second output, a3 = the first):
// input at -+0x0C; at a non-zero angle the outputs are 0x08B4A430(+0x18, +0x00) and 0x08B4A430(+0x14, +0x10); at
// zero, 0x08B4A430(-+0x1C, +0x20). Nothing writes v0.
GT_FUNCTION(0x08C538B4u, func_08C538B4, Void, (Game &game, u32 self, u32 third_out, u32 second_out, u32 first_out)) {
    Frame frame(game, 0x20u);
    const float clamped = func_08C5250C(game, -float_at(game, self + 0x0Cu));
    put_float(game, first_out, clamped);
    const float angle = func_08B499B8(game, clamped);
    if (angle == 0.0f) {
        put_float(game, second_out, 0.0f);
        const float product = func_08B4A430(game, -float_at(game, self + 0x1Cu), float_at(game, self + 0x20u));
        put_float(game, third_out, product);
        return;
    }
    const float a = func_08B4A430(game, float_at(game, self + 0x18u), float_at(game, self + 0x00u));
    put_float(game, second_out, a);
    const float b = func_08B4A430(game, float_at(game, self + 0x14u), float_at(game, self + 0x10u));
    put_float(game, third_out, b);
}

// 0x08C5395C (a0 = the object, a1 = the first output, a2 = the third output, a3 = the second output): input at
// -+0x1C; at a non-zero angle the outputs are 0x08B4A430(+0x04, +0x10) and 0x08B4A430(+0x18, +0x20); at zero,
// 0x08B4A430(-+0x08, +0x00). Nothing writes v0.
GT_FUNCTION(0x08C5395Cu, func_08C5395C, Void, (Game &game, u32 self, u32 first_out, u32 third_out, u32 second_out)) {
    Frame frame(game, 0x20u);
    const float clamped = func_08C5250C(game, -float_at(game, self + 0x1Cu));
    put_float(game, first_out, clamped);
    const float angle = func_08B499B8(game, clamped);
    if (angle == 0.0f) {
        put_float(game, second_out, 0.0f);
        const float product = func_08B4A430(game, -float_at(game, self + 0x08u), float_at(game, self + 0x00u));
        put_float(game, third_out, product);
        return;
    }
    const float a = func_08B4A430(game, float_at(game, self + 0x04u), float_at(game, self + 0x10u));
    put_float(game, second_out, a);
    const float b = func_08B4A430(game, float_at(game, self + 0x18u), float_at(game, self + 0x20u));
    put_float(game, third_out, b);
}

// 0x08C53A04 (a0 = the parameter block, a1/a2/a3 = float outputs): a2 takes the clamped value, a3 the second angle
// on the non-zero path, and a1 the final angle on both paths. f0 = the last 0x08B4A430 result.
GT_FUNCTION(0x08C53A04u, func_08C53A04, Void, (Game &game, u32 params, u32 out_final, u32 out_first, u32 out_zeroed)) {
    Frame frame(game, 0x20u);
    const float clamped = func_08C5250C(game, float_at(game, params + 0x18u));
    put_float(game, out_first, clamped);  // stored in the second call's delay slot, i.e. before it runs
    const float completed = func_08B499B8(game, clamped);
    if (completed == 0.0f) {
        put_float(game, out_zeroed, 0.0f);  // the likely branch's delay slot
        const float answer = func_08B4A430(game, float_at(game, params + 0x14u), float_at(game, params + 0x10u));
        put_float(game, out_final, answer);
        return;
    }
    const float answer_2 = func_08B4A430(game, -float_at(game, params + 0x0Cu), float_at(game, params + 0x00u));
    put_float(game, out_zeroed, answer_2);
    const float answer_3 = func_08B4A430(game, -float_at(game, params + 0x1Cu), float_at(game, params + 0x20u));
    put_float(game, out_final, answer_3);  // the `j` to the epilogue's delay slot
}

// 0x08C53AAC (a0 = the parameter block, a1/a2/a3 = float outputs): a1 takes the clamped value, a2 the second angle on
// the non-zero path, and a3 the final angle on both paths.
GT_FUNCTION(0x08C53AACu, func_08C53AAC, Void, (Game &game, u32 params, u32 out_first, u32 out_second, u32 out_final)) {
    Frame frame(game, 0x20u);
    const float clamped = func_08C5250C(game, float_at(game, params + 0x18u));
    put_float(game, out_first, clamped);
    const float completed = func_08B499B8(game, clamped);
    if (completed == 0.0f) {
        put_float(game, out_second, 0.0f);
        const float answer = func_08B4A430(game, float_at(game, params + 0x04u), float_at(game, params + 0x00u));
        put_float(game, out_final, answer);
        return;
    }
    const float answer_2 = func_08B4A430(game, -float_at(game, params + 0x08u), float_at(game, params + 0x28u));
    put_float(game, out_second, answer_2);
    const float answer_3 = func_08B4A430(game, -float_at(game, params + 0x10u), float_at(game, params + 0x14u));
    put_float(game, out_final, answer_3);
}

// 0x08C53B54 (a0 = the parameter block, a1/a2/a3 = float outputs): a3 takes the clamped value (negated before the
// first call), a2 the second angle on the non-zero path, and a1 the final angle on both paths.
GT_FUNCTION(0x08C53B54u, func_08C53B54, Void, (Game &game, u32 params, u32 out_final, u32 out_second, u32 out_first)) {
    Frame frame(game, 0x20u);
    const float clamped = func_08C5250C(game, -float_at(game, params + 0x10u));
    put_float(game, out_first, clamped);
    const float completed = func_08B499B8(game, clamped);
    if (completed == 0.0f) {
        put_float(game, out_second, 0.0f);
        const float answer = func_08B4A430(game, -float_at(game, params + 0x24u), float_at(game, params + 0x28u));
        put_float(game, out_final, answer);
        return;
    }
    const float answer_2 = func_08B4A430(game, float_at(game, params + 0x20u), float_at(game, params + 0x00u));
    put_float(game, out_second, answer_2);
    const float answer_3 = func_08B4A430(game, float_at(game, params + 0x18u), float_at(game, params + 0x14u));
    put_float(game, out_final, answer_3);
}

// 0x08C53BFC (a0 = the parameter block, a1/a2/a3 = float outputs): a1 takes the clamped value (negated before the
// first call), a3 the second angle on the non-zero path, and a2 the final angle on both paths.
GT_FUNCTION(0x08C53BFCu, func_08C53BFC, Void, (Game &game, u32 params, u32 out_first, u32 out_final, u32 out_second)) {
    Frame frame(game, 0x20u);
    const float clamped = func_08C5250C(game, -float_at(game, params + 0x24u));
    put_float(game, out_first, clamped);
    const float completed = func_08B499B8(game, clamped);
    if (completed == 0.0f) {
        put_float(game, out_second, 0.0f);
        const float answer = func_08B4A430(game, -float_at(game, params + 0x08u), float_at(game, params + 0x00u));
        put_float(game, out_final, answer);
        return;
    }
    const float answer_2 = func_08B4A430(game, float_at(game, params + 0x04u), float_at(game, params + 0x14u));
    put_float(game, out_second, answer_2);
    const float answer_3 = func_08B4A430(game, float_at(game, params + 0x20u), float_at(game, params + 0x28u));
    put_float(game, out_final, answer_3);
}

GT_FUNCTION(0x08C53CA4u, func_08C53CA4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CDAC78u);
    return 0x08CDAC78u;
}

GT_FUNCTION(0x08C53CB4u, func_08C53CB4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDAC78u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C53CC4u, func_08C53CC4, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 old = word(game, a1);
    if (old != 0u) put(game, a1, old + a0);
}

GT_FUNCTION(0x08C53CDCu, func_08C53CDC, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 old = word(game, a1);
    if (old != 0u) put(game, a1, old + a0);
}

GT_FUNCTION(0x08C53CF4u, func_08C53CF4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDAE00u);
    return func_08B5EA98(game, self);
}

GT_FUNCTION(0x08C53D04u, func_08C53D04, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDAE00u);
    {
        Frame frame(game, 0x10u);
        func_08B5EA98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C53D38u, func_08C53D38, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDADC8u);
    return func_08B5EA98(game, self);
}

GT_FUNCTION(0x08C53D48u, func_08C53D48, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDADC8u);
    {
        Frame frame(game, 0x10u);
        func_08B5EA98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C53D7Cu, func_08C53D7C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDAD88u);
    return func_08B5EA98(game, self);
}

GT_FUNCTION(0x08C53D8Cu, func_08C53D8C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDAD88u);
    {
        Frame frame(game, 0x10u);
        func_08B5EA98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C53DC0u, func_08C53DC0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDAD50u);
    return func_08B5EA98(game, self);
}

GT_FUNCTION(0x08C53DD0u, func_08C53DD0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDAD50u);
    {
        Frame frame(game, 0x10u);
        func_08B5EA98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C53E04u, func_08C53E04, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDAD18u);
    return func_08B5EEA0(game, self);
}

GT_FUNCTION(0x08C53E14u, func_08C53E14, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDAD18u);
    {
        Frame frame(game, 0x10u);
        func_08B5EEA0(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C53E48u, func_08C53E48, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDACE0u);
    return func_08B5EEA0(game, self);
}

GT_FUNCTION(0x08C53E58u, func_08C53E58, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDACE0u);
    {
        Frame frame(game, 0x10u);
        func_08B5EEA0(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C53E8Cu, func_08C53E8C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDACA8u);
    return func_08B5EEA0(game, self);
}

GT_FUNCTION(0x08C53E9Cu, func_08C53E9C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDACA8u);
    {
        Frame frame(game, 0x10u);
        func_08B5EEA0(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C53F84u, func_08C53F84, Word, (Game &game, u32 a0)) {
    return func_08B61664(game, a0 + 36u);
}

// Initialises the object at a0: vtable 0x08CDC298 at +0, a member at +0x24 (0x08B61708), vtable 0x08CDBDF0 at +0x1C
// with a call on it (0x08B5D34C); then tail-calls 0x08B64654 with a0 = the object.
GT_FUNCTION(0x08C53F94u, func_08C53F94, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDC298u);
        {
            func_08C78130(game, self);
        }
        func_08B61708(game, self + 0x24u);
        put(game, self, 0x08CDBDF0u);
        func_08B5D34C(game, self + 0x1Cu);
    }
    func_08B64654(game, self);
}

} // namespace gt::game
