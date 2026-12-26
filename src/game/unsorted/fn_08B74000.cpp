// Functions from 08B74000 on, in address order.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Fills the 0x133 output words of the 0x4E8-byte `object` from `table`, an array of (operand, tag) pairs.
// Tags: 1 adds the operand to the built value, 2 copies a word of the object's old contents, 3 decodes the operand's string.
GT_FUNCTION(0x08B7450Cu, func_08B7450C, Void, (Game &game, u32 object, u32 table)) {
    Frame frame(game, 0x520u);
    const u32 length_out = frame.at(4u);
    const u32 copy = frame.at(8u);
    for (u32 offset = 0u; offset < 0x4E8u; offset += 4u) put(game, copy + offset, word(game, object + offset));

    u32 source = word(game, object + 0x4D8u);
    bool use_table = true;
    if (word(game, copy + 0x74u) == 0u) {
        source = word(game, object + 0x4CCu);
        if (u8_at(game, 0x08D72BD1u) == 4u) {
            put(game, frame.at(0u), source);
            put(game, copy + 0x74u, frame.at(0u));
        } else {
            use_table = false;
        }
    }

    u32 built = 0u;
    bool have_value = false;
    bool announce = true;
    if (use_table) {
        const u32 kind = word(game, table + 0x9A8u);
        put(game, object + 0x74u, 0u);
        if (kind == 1u) {
            const u32 index = word(game, table + 0x9A0u);
            if (signed_of(index) < 0x133) {
                source = u8_at(game, 0x08D72BB4u + index);
                if (source == 4u) {
                    built = word(game, word(game, copy + index * 4u)) + word(game, table + 0x99Cu);
                    have_value = true;
                }
            }
        } else if (kind == 2u) {
            source = word(game, table + 0x9A4u);
            announce = false;
        }
    }
    if (!have_value) {
        // 0x08B77B04 does not return.
        if (announce) func_08B77B04(game);
        const u32 start = func_08B727A4(game, source, length_out);
        built = func_08B73ED0(game, start, start + word(game, length_out), copy, 0u);
    }
    put(game, object + 0x4CCu, built);

    for (u32 index = 0u; index < 0x133u; ++index) {
        const u32 entry = table + index * 8u;
        const u32 output = object + index * 4u;
        const u32 tag = word(game, entry + 4u);
        if (tag == 2u) {
            const u32 slot = word(game, entry);
            put(game, output, word(game, copy + slot * 4u));
        } else if (tag == 3u) {
            const u32 start = func_08B727A4(game, word(game, entry), length_out);
            put(game, output, func_08B73ED0(game, start, start + word(game, length_out), copy, built));
        } else if (tag == 1u) {
            put(game, output, built + word(game, entry));
        }
    }
}

GT_FUNCTION(0x08B75204u, func_08B75204, Void, (Game &game, u32 table, u32 state)) {
    constexpr u32 kKindTable = 0x08D72BB4u;
    Frame frame(game, 0x10u);
    func_08B7450C(game, table, state);
    const s32 index = static_cast<s32>(word(game, state + 0x9BCu));
    if (index < 0x133) {
        const u32 kind = u8_at(game, kKindTable + static_cast<u32>(index));
        const u32 record = word(game, table + (static_cast<u32>(index) << 2));
        if (kind == 4u) {
            const u32 value = word(game, record) & ~1u;
            put(game, table + 0x4D0u, value);
            put(game, record, value);
            return;
        }
    }
    func_08B77B04(game);
}

// 0x08B75C8C (a0 = a type code): the size of a stored value for the low three bits of the code (0 and 3: 4, 2: 2, 4: 8) and 0 for
// the code 0xFF; any other code goes to 0x08B77B04 (the fatal path).
GT_FUNCTION(0x08B75C8Cu, func_08B75C8C, Word, (Game &game, u32 a0)) {
    const u32 code = a0 & 0xFFu;
    if (code == 0xFFu) {
        return 0u;
    }
    switch (code & 7u) {
    case 0u:
    case 3u:
        return 4u;
    case 2u:
        return 2u;
    case 4u:
        return 8u;
    default:
        break;
    }
    Frame frame(game, 0x10u);
    return static_cast<u32>(func_08B77B04(game));
}

GT_FUNCTION(0x08B75D48u, func_08B75D48, Word, (Game &game, u32 source, u32 a1)) {
    u32 result = 0u;
    u32 value = 0u;
    u32 shift = 0u;
    u32 byte;
    do {
        byte = u8_at(game, source);
        ++source;
        value |= (byte & 0x7Fu) << (shift & 31u);
        shift += 7u;
    } while (static_cast<s32>(static_cast<s8>(byte)) < 0);
    if (shift < 0x20u && (byte & 0x40u) != 0u) value |= 0xFFFFFFFFu << (shift & 31u);
    result = source;
    put(game, a1, value);
    return result;
}

// Unsigned three-way comparison of the keys at +8.
GT_FUNCTION(0x08B76080u, func_08B76080, Word, (Game &game, u32, u32 a1, u32 a2)) {
    const u32 left = word(game, a1 + 0x8u);
    const u32 right = word(game, a2 + 0x8u);
    u32 result = 0u;
    if (right < left) {
        result = 1u;
    } else if (left < right) {
        result = 0xFFFFFFFFu;
    }
    return result;
}

// Walks a chain of records and appends the ones that qualify to the list at *a1.
GT_FUNCTION(0x08B76638u, func_08B76638, Void, (Game &game, u32 self, u32 list_slot, u32 record)) {
    Frame frame(game, 0x40u);
    u32 encoding = (word(game, self + 0x10u) >> 3) & 0xFFu;
    u32 base = func_08B75EDC(game, encoding, self);
    if (word(game, record) == 0u) {
        return;
    }
    u32 previous_owner = 0u;
    for (;;) {
        const u32 offset = word(game, record + 4u);
        if (offset != 0u) {
            if ((word(game, self + 0x10u) & 4u) != 0u) {
                const u32 owner = record + 4u - offset;
                if (previous_owner != owner) {
                    encoding = func_08B75F68(game, owner);
                    base = func_08B75EDC(game, encoding & 0xFFu, self);
                    previous_owner = owner;
                }
            }
            bool take;
            if (encoding == 0u) {
                take = word(game, record + 8u) != 0u;
            } else {
                const u32 kind = encoding & 0xFFu;
                const u32 decoded = frame.at(0x00u);
                func_08B75DA0(game, kind, base, record + 8u, decoded);
                const u32 size = func_08B75C8C(game, kind);
                const u32 mask = size < 4u ? (1u << ((size << 3) & 31u)) - 1u : 0xFFFFFFFFu;
                take = (word(game, decoded) & mask) != 0u;
            }
            if (take) {
                const u32 list = word(game, list_slot);
                if (list != 0u) {
                    const u32 count = word(game, list + 4u);
                    const u32 at = (count << 2) + list;
                    put(game, list + 4u, count + 1u);
                    put(game, at + 8u, record);
                }
            }
        }
        const u32 next = word(game, record) + record;
        const u32 more = word(game, next + 4u);
        record = next + 4u;
        if (more == 0u) {
            return;
        }
    }
}

// 0x08B76858 (a0 = an object; v0 =): with a nonzero word at +0 it allocates 0x18 bytes through 0x08B35DA0 and tail-calls
// 0x08B7684C(object, block); with 0 there it returns 0.
GT_FUNCTION(0x08B76858u, func_08B76858, Void, (Game &game, u32 self)) {
    u32 block = 0u;
    {
        Frame frame(game, 0x10u);
        if (word(game, self) == 0u) {
            return;
        }
        block = static_cast<u32>(gt_libc_malloc(game, 0x18u));
    }
    func_08B7684C(game, self, block);
}

GT_FUNCTION(0x08B76904u, func_08B76904, Void, (Game &game, u32 first, u32 second)) {
    (void)first;
    (void)second;
    func_08B768A4(game, first, second, 0u, 0u);
}

GT_FUNCTION(0x08B76A84u, func_08B76A84, Word, (Game &game, u32 a0)) {
    return func_08B76940(game, a0);
}

// 0x08B2ECAC (a0, a1, a2): the three arguments go to sp+4..+0xC, func_08B2EBE4(0x08B2E930, &sp) runs and fills sp+0, which is
// the return value.
// 0x08B48BFC (a0 = holder): v0 = one of three words next to 0x08CB5660 by the holder's first word: 1 -> 0x08CB5660,
// 0 -> 0x08CB5668, anything else -> 0x08CB5664.
// 0x08B76A8C (a0 = holder): with the holder's word zero v0 = 0 and the function returns; otherwise func_08B76A84() runs and
// func_08B35254(its result) is a tail call.
GT_FUNCTION(0x08B76A8Cu, func_08B76A8C, Void, (Game &game, u32 self)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        value = word(game, self);
        if (value == 0u) return;
        value = func_08B76A84(game, self);
    }
    gt_libc_free(game, value);
}

// --- 0x08B7721C: find or take a node for a key in a keyed table (a0 key, a1 output block) -------------------------------
// 0x08C7A888(key, output) locks and its answer is kept at 0x08D72CEC; 0x08C7A8A8 unlocks with it. The tree at
// 0x08D72CF4 is walked while the key is below a node's word +0 and 0x08B76AC0(node, key) answers the node's entry. A
// missing entry pops 0x08D72CF8 and re-asks, linking the popped node into the tree (its +0x14 holds the subtree whose keys
// are not below it) before it retries or finishes. The output block gets word(node+4), word(node+8) and, through
// 0x08B75DA0, word(node+0x10) bits 3..10 and the entry at +8. v0 = the entry, 0 when nothing was found.
GT_FUNCTION(0x08B7721Cu, func_08B7721C, Word, (Game &game, u32 key, u32 output)) {
    const u32 lock = call_address(game, 0x08C7A888u, {key, output}).v0;
    put(game, 0x08D72CECu, lock);
    u32 node = word(game, 0x08D72CF4u);
    u32 entry = 0u;
    if (node != 0u) {
        while (key < word(game, node)) {
            node = word(game, node + 0x14u);
            if (node == 0u) break;
        }
        if (node != 0u) entry = func_08B76AC0(game, node, key);
    }
    while (entry == 0u) {
        const u32 candidate = word(game, 0x08D72CF8u);
        if (candidate == 0u) break;
        const u32 next = word(game, candidate + 0x14u);
        entry = func_08B76AC0(game, candidate, key);
        put(game, 0x08D72CF8u, next);
        node = candidate;
        const u32 node_key = word(game, candidate);
        u32 root = word(game, 0x08D72CF4u);
        u32 link = 0x08D72CF4u;
        if (root == 0u) {
            put(game, candidate + 0x14u, 0u);
        } else if (word(game, root) < node_key) {
            put(game, candidate + 0x14u, root);
            link = 0x08D72CF4u;
        } else {
            link = root + 0x14u;
            for (;;) {
                const u32 child = word(game, root + 0x14u);
                if (child == 0u) {
                    put(game, candidate + 0x14u, 0u);
                    break;
                }
                if (word(game, child) < node_key) {
                    put(game, candidate + 0x14u, child);
                    break;
                }
                root = child;
                link = child + 0x14u;
            }
        }
        put(game, link, candidate);
        if (entry != 0u) break;
    }
    call_address(game, 0x08C7A8A8u, {word(game, 0x08D72CECu)});
    if (entry == 0u) {
        return 0u;
    }
    put(game, output, word(game, node + 4u));
    put(game, output + 4u, word(game, node + 8u));
    const u32 flags = word(game, node + 0x10u);
    u32 index = (flags >> 3) & 0xFFu;
    if ((flags & 4u) != 0u) {
        index = func_08B75F68(game, (entry + 4u) - word(game, entry + 4u)) & 0xFFu;
    }
    const u32 value = func_08B75EDC(game, index, node);
    func_08B75DA0(game, index, value, entry + 8u, output + 8u);
    return entry;
}

// 0x08B77654 (a0 = an object): the weak-symbol guard (0x08B79E68 is always present) then 0x08B79E68 / 0x08B796C4; when they
// differ, 0x08C7A960(0x08C96B9C, 0x08C96B94) and 0x08C7AAA8(a0) run; 0x08B7AE14 / 0x08B7A0A8 on the first result, and when
// 0x08C7A8E0() answers something else than that, 0x08C7A8D0 (with a frame word), 0x08C7A8C8 and 0x08C7AAA8(a0); ends
// with 0x08C7A908(1, 0, 0, 0, 0).
GT_FUNCTION(0x08B77654u, func_08B77654, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    // The guard's operands stay live at the call: a0 = %hi of the symbol, v1 = the symbol.
    const u32 first = func_08B79E68(game);
    const u32 second = func_08B796C4(game);
    if (first != second) {
        call_address(game, 0x08C7A960u, {0x08C96B9Cu, 0x08C96B94u, 0x08C90000u});
        call_address(game, 0x08C7AAA8u, {self});
    }
    func_08B7AE14(game, first);
    const u32 handle = func_08B7A0A8(game, first);
    const u32 current = call_address(game, 0x08C7A8E0u, {}).v0;
    if (current != handle) {
        call_address(game, 0x08C7A8D0u, {handle, 0u, 0u, frame.at(0), 0u});
        call_address(game, 0x08C7A8C8u, {handle});
        call_address(game, 0x08C7AAA8u, {self});
    }
    call_address(game, 0x08C7A908u, {1u, 0u, 0u, 0u, 0u});
}

// func_08B7771C(size = a0): a bump allocator over a block the first call obtains (the words 0x08D72D00 base, 0x08D72CFC cursor, 0x08D72D04 end, 0x08D72D08 the block id). With no base yet: the id comes from the import func_08C7A968(2, 0x08C96BCC, 3, 0x10000, 0x1000), is stored, and when positive func_08C7A970(id) gives the start, so base = cursor = start and end = start + 0x10000 (the other arm of the original's first test is a null weak symbol and never taken). Then v0 = the old cursor and cursor += size, or -1 when there is no base, the new cursor falls below the base or goes past the end.
GT_FUNCTION(0x08B7771Cu, func_08B7771C, Void, (Game &game, u32 size)) {
    const Frame original_frame(game, 0x10u);
    if (word(game, 0x08D72D00u) == 0u) {
        constexpr u32 kBytes = 0x10000u;
        const u32 id = call_address(game, 0x08C7A968u, {2u, 0x08C96BCCu, 3u, kBytes, 0x1000u}).v0;
        put(game, 0x08D72D08u, id);
        if (signed_of(id) > 0) {
            const u32 start = call_address(game, 0x08C7A970u, {id}).v0;
            put(game, 0x08D72D04u, start + kBytes);
            put(game, 0x08D72CFCu, start);
            put(game, 0x08D72D00u, start);
        }
    }
    const u32 base = word(game, 0x08D72D00u);
    if (base == 0u) return;
    const u32 cursor = word(game, 0x08D72CFCu);
    const u32 next = cursor + size;
    if (next < base) return;
    if (word(game, 0x08D72D04u) < next) return;
    put(game, 0x08D72CFCu, next);
}

GT_FUNCTION(0x08B779D8u, func_08B779D8, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 4u, 0x2000u);
    return 0u;
}

GT_FUNCTION(0x08B779E8u, func_08B779E8, Word, (Game &)) {
    return 1u;
}

// 0x08B779F0: calls 0x08C7A838 with the arguments unchanged; returns its v0.
GT_FUNCTION(0x08B779F0u, func_08B779F0, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return call_address(game, 0x08C7A838u, {a0, a1}).v0;
}

GT_FUNCTION(0x08B77A0Cu, func_08B77A0C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A14u, func_08B77A14, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A1Cu, func_08B77A1C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A24u, func_08B77A24, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A2Cu, func_08B77A2C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A34u, func_08B77A34, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A3Cu, func_08B77A3C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A44u, func_08B77A44, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A4Cu, func_08B77A4C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// 0x08B77AAC: calls 0x08C7AB10 with the arguments unchanged; returns its v0.
GT_FUNCTION(0x08B77AACu, func_08B77AAC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return call_address(game, 0x08C7AB10u, {a0}).v0;
}

// 0x08B77AC8: calls 0x08C7AB00 with the arguments unchanged; returns its v0.
GT_FUNCTION(0x08B77AC8u, func_08B77AC8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return call_address(game, 0x08C7AB00u, {a0, a1}).v0;
}

GT_FUNCTION(0x08B77AE4u, func_08B77AE4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// Sets the word to -1 and returns 0.
GT_FUNCTION(0x08B77AECu, func_08B77AEC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0xFFFFFFFFu);
    return 0u;
}

GT_FUNCTION(0x08B77AFCu, func_08B77AFC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// func_08B77BFC(a): func_08B7DF7C(a, 0, 10).
GT_FUNCTION(0x08B77BFCu, func_08B77BFC, Word, (Game &game, u32 a0)) {
    return func_08B7DF7C(game, a0, 0u, 10u);
}

GT_FUNCTION(0x08B77D40u, func_08B77D40, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B796C4(game);
}

} // namespace gt::game
