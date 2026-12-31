// Functions that share the helpers of this file.
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

GuestResult call_keepf(Game &game, u32 target, std::initializer_list<u32> arguments, float value) {
    const GuestResult result = call_address(game, target, arguments, {value});
    return result;
}

s32 key_compare(Game &game, u32 left, u32 right) {
    const u32 left_length = word(game, left - 0xCu);
    const u32 right_length = word(game, right - 0xCu);
    const u32 shorter = left_length < right_length ? left_length : right_length;
    const s32 compared = static_cast<s32>(gt_libc_memcmp(game, left, right, shorter));
    if (compared != 0) return compared;
    return static_cast<s32>(left_length - right_length);
}

u32 insert_with_hint(Game &game, u32 tree, u32 hint, u32 key, u32 insert_unique, u32 insert_at) {
    if (hint == tree + 4u) {
        // The hint is end(): the new key goes after the rightmost node when it is greater than that node's key.
        if (word(game, tree + 0x14u) != 0u) {
            const u32 key_data = word(game, key);
            const u32 rightmost = word(game, tree + 0x10u);
            if (key_compare(game, word(game, rightmost + 0x10u), key_data) < 0) {
                return call_address(game, insert_at, {tree, 0u, rightmost, key}).v0;
            }
        }
        return call_address(game, insert_unique, {tree, key}).v0;
    }
    const u32 key_data = word(game, key);
    if (key_compare(game, key_data, word(game, hint + 0x10u)) >= 0) {
        // key >= the hint's key: the key belongs after the hint.
        if (key_compare(game, word(game, hint + 0x10u), key_data) >= 0) {
            return hint;  // equal: the key is the hint's own
        }
        if (word(game, tree + 0x10u) == hint) {
            return call_address(game, insert_at, {tree, 0u, hint, key}).v0;
        }
        const u32 next = tree_increment(game, hint);
        if (key_compare(game, key_data, word(game, next + 0x10u)) >= 0) {
            return call_address(game, insert_unique, {tree, key}).v0;
        }
        // Between the hint and its successor: on the successor when the hint has a right child (the non-zero first
        // argument asks the callee to take the position's left slot), otherwise on the hint itself.
        if (word(game, hint + 0xCu) != 0u) {
            return call_address(game, insert_at, {tree, next, next, key}).v0;
        } else {
            return call_address(game, insert_at, {tree, 0u, hint, key}).v0;
        }
    }
    // key < the hint's key: the key belongs before the hint.
    if (hint == word(game, tree + 0xCu)) {
        return call_address(game, insert_at, {tree, hint, hint, key}).v0;
    }
    const u32 previous = get_previous_tree_node(game, hint);
    if (key_compare(game, word(game, previous + 0x10u), key_data) >= 0) {
        return call_address(game, insert_unique, {tree, key}).v0;
    }
    if (word(game, previous + 0xCu) != 0u) {
        return call_address(game, insert_at, {tree, hint, hint, key}).v0;
    } else {
        return call_address(game, insert_at, {tree, 0u, previous, key}).v0;
    }
}

// --- the scene lookup 0x089BAF40 ----------------------------------------------------------
//
// a0 = the scene, a1 = a holder whose word is a counted block (its header 0xC bytes before it). With
// that header zero the scene's key holder at +0x58 is reset to an empty one (0x08A696E4 /
// 0x08A6A23C / 0x08A69D68) and the function ends. Otherwise 0x08A7BDBC(self) answers a search
// object, the key at sp+0x14 is built (0x08A5D438) and looked up with the scene's name
// (0x08A7BCC0) through 0x08A7D5FC; a miss destroys the key. The cache 0x089BA9B4(self) may be null
// (then the argument's holder is copied into the scene's +0x58 and the key destroyed). With the
// cache, a second probe at sp+0x20 over the pair at sp+0x18 / sp+0x1C decides: a hit takes the value
// holder at sp+0x24 (the object's slot 0x1C, called with sp+0x24 and sp+0xC), compares it with the
// scene, and either keeps, inserts (0x08A7DE18 / 0x08A7F5FC / 0x08A6A23C / 0x08A7E6E0 around an
// object_retain + object_release pair) or just stores the scene's +0x58 into the cache entry; a miss
// (or a null probe) resets +0x58 from the wanted holder and stores the entry with 0x08A7E6E0.
// v0 is the last call's (the key holder's destruction), never a constant.
void scene_lookup(Game &game, u32 self, u32 argument_value) {
    GT_FRAME(0x60u);
    if (word(game, word(game, argument_value) - 0xCu) == 0u) {
        GT_LOCAL(u32, temporary, 0x10u);
        get_global_reference(game, &temporary);
        assign_reference_2(game, self + 0x58u, pointer_cast<Object_08A6A23C_1>(&temporary));
        Symbol_release(game, &temporary);
        return;
    }
    const u32 search = get_live_attached_object(game, self);
    if (search == 0u) return;  // v0 = 0, as the search left it
    GT_LOCAL(Object_08A7E6E0_2, key, 0x14u);
    GT_LOCAL(u32, stored, 0x18u);
    GT_LOCAL(Object_08A69654, wanted, 0x1Cu);
    GT_LOCAL(u32, probe, 0x20u);
    func_08A5D438(game, &key.reference);
    const u32 name = func_08A7BCC0(game, self);
    find_value_through_cache(game, search, address_of(key), name);
    if (key.reference == 0u) {
        gt_core_holder_destroy(game, &key.reference);
        return;
    }
    const u32 cache = find_flagged_ancestor(game, self);
    if (cache == 0u) {
        GT_LOCAL(Object_08A6A23C_1, temporary, 0u);
        set_interned_name(game, pointer_cast<Object_08A69654>(&temporary), argument_value);
        assign_reference_2(game, self + 0x58u, &temporary);
        Symbol_release(game, pointer_cast<u32>(&temporary));
        gt_core_holder_destroy(game, &key.reference);
        return;
    }
    Symbol_copy(game, &stored, self + 0x58u);
    set_interned_name(game, &wanted, argument_value);
    func_08A5D438(game, &probe);
    find_value_through_cache(game, cache, address_of(probe), &stored);
    if (probe == 0u) {
        if (stored != wanted.name)
            assign_reference_2(game, self + 0x58u, pointer_cast<Object_08A6A23C_1>(&wanted));
        set_entry_value(game, cache, self + 0x58u, &key);
    } else {
        GT_LOCAL(u32, value, 0x24u);
        GT_LOCAL(u32, slot, 0xCu);
        Holder_make_empty(game, address_of(value));
        const u32 found = probe;
        if (found == 0u) (void)gt_core_null_object_check(game);
        const u32 method = word(game, word(game, found) + 0x1Cu);
        Holder_make_empty(game, address_of(slot));
        call_address(game, method, {found, address_of(value), address_of(slot)});  // a0 = the object, a1 / a2 the holders
        gt_core_holder_destroy(game, &slot);
        if (value != self) {
            GT_LOCAL(u32, inserted, 4u);
            make_unique_name(game, &inserted, cache, &wanted.name);
            assign_reference_2(game, self + 0x58u, pointer_cast<Object_08A6A23C_1>(&inserted));
            Symbol_release(game, &inserted);
            set_entry_value(game, cache, self + 0x58u, &key);
        } else if (stored != wanted.name) {
            GT_LOCAL(u32, inserted, 8u);
            gt_core_object_retain(game, self);
            remove_registry_entry_by_key(game, cache, address_of(stored));
            make_unique_name(game, &inserted, cache, &wanted.name);
            assign_reference_2(game, self + 0x58u, pointer_cast<Object_08A6A23C_1>(&inserted));
            Symbol_release(game, &inserted);
            set_entry_value(game, cache, self + 0x58u, &key);
            gt_core_object_release(game, self);
        }
        gt_core_holder_destroy(game, &value);
    }
    gt_core_holder_destroy(game, &probe);
    Symbol_release(game, &wanted.name);
    Symbol_release(game, &stored);
    gt_core_holder_destroy(game, &key.reference);
}

// --- the image-shape floats 0x089DC808 ----------------------------------------------------
//
// a0 = the output holder, a2 = the mode, a3 = a word whose first word is the holder object. The shape
// at sp+0x14 comes from 0x089DB3B4. Mode 0: a 4-element vector at sp+0x20 (0x08A98C1C) is filled with
// the four floats of the block 0x089DA904(shape) — each element replaced through a temporary holder
// at sp+0x10 / sp+0xC / sp+8 / sp+4 that 0x08A87EEC($f12) builds — and the vector replaces *out.
// Mode 1: the object's slot 0x7C gives a count, up to four floats are read from the sub-objects the
// object's slot 0x84 (a0 = sp, source = object, a2 = index) answers, each through that object's slot
// 0x54, into sp+0x20..sp+0x2C (all 1.0 first, sp+0x30 = -1); the shape is then updated through
// 0x089DA90C(shape, sp+0x20). Any other mode does nothing but the shape's destruction. v0 is the
// last call's (the shape holder's destruction at sp+0x14), not a constant.
u32 image_shape_floats(Game &game, u32 out, u32 source, u32 mode, u32 holder_pointer) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, shape_slot, 0x14u);
    mImageShape_holder_from(game, address_of(shape_slot), source);  // source is the caller's, never set here
      // the asm's v0 = 1 before the mode test
    if (mode == 0u) {
        ArrayObject_make(game, frame.at(0x20u), 4u);
        u32 shape = shape_slot;
        if (shape == 0u) (void)gt_core_null_object_check(game);
        const u32 floats = func_089DA904(game, shape);
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 element = word(game, word(game, frame.at(0x20u)) + 0x14u) + 4u * index;
            const u32 temporary = frame.at(0x10u - 4u * index);
            adhoc_new_float_object(game, temporary, float_at(game, floats + 4u * index));
            if (element != temporary) (void)gt_core_holder_reset(game, element, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        if (out != frame.at(0x20u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0x20u)));
        gt_core_holder_destroy(game, frame.at(0x20u));
    } else if (mode == 1u) {
        u32 holder = word(game, holder_pointer);
        if (holder == 0u) (void)gt_core_null_object_check(game);
        const u32 count = call_pointer(game, word(game, word(game, holder) + 0x7Cu), {holder}).v0;
        put_float(game, frame.at(0x20u), 1.0f);
        put(game, frame.at(0x30u), 0xFFFFFFFFu);
        put_float(game, frame.at(0x2Cu), 1.0f);
        put_float(game, frame.at(0x28u), 1.0f);
        put_float(game, frame.at(0x24u), 1.0f);
        if (count != 0u) {
            for (u32 index = 0u; index != 4u && index != count; ++index) {
                holder = word(game, holder_pointer);
                if (holder == 0u) (void)gt_core_null_object_check(game);
                const u32 target = frame.at(0u);
                const u32 vtable = word(game, holder);  // the asm's v0 at the jalr (the slot goes in v1)
                low_word_before(game, vtable); call_address(game, word(game, vtable + 0x84u), {target, holder, index});
                u32 value = word(game, target);
                if (value == 0u) (void)gt_core_null_object_check(game);
                const float read = call_pointer(game, word(game, word(game, value) + 0x54u), {value}).f0;
                put_float(game, frame.at(0x20u) + 4u * index, read);
                gt_core_holder_destroy(game, target);
            }
        }
        holder = shape_slot;
        if (holder == 0u) (void)gt_core_null_object_check(game);
        assign_holder_member_from_source(game, holder, frame.at(0x20u));
    }
    return gt_core_holder_destroy(game, &shape_slot);
}

u32 reply_exchange(Game &game, u32 self, u32 first, u32 second, u32 third, u32 peer, u32 mode_word) {
    GT_FRAME(0x5A0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08B3F7CC, local_8, 8u);
    const u32 mode = mode_word & 0xFFu;
    if (u8_at(game, self + 0x8Cu) == 0u) return 0u;   // 0x08B47A7C: no message yet, nothing to destroy
    if (signed_of(peer) < 0) return 0u;
    u32 result;
    const u32 message = frame.at(0x48u);
    func_08B47AB8(game, message);
    const GuestResult status = call_pointer(game, word(game, word(game, self) + 0x3Cu), {self});
    put(game, frame.at(0x50u), status.v0);
    put(game, frame.at(0x54u), status.v1);
    put(game, frame.at(0x5Cu), first);
    set_payload(game, message, second, third);
    local_0 = 0u;
    if (get_item_byte_by_key(game, self, peer) != 0u) {
        reset_record_2(game, frame.at(4u));
        if (find_entry_and_copy_contexts(game, self, peer, 0u, frame.at(4u)) == 0u) {
            result = 0u;
        } else {
            const u32 object = func_08B3F8A0(game, frame.at(4u));
            const u32 short_value = func_08B3FA54(game, frame.at(4u));
            const u32 fourth = get_data_with_optional_size(game, message, 0u);
            const u32 fifth = func_08B47BB4(game, message);
            const u32 waited =
                platform::net_adhoc_pdp_send(game, peer, object, short_value & 0xFFFFu, fourth, fifth, 0xF4240, mode);
            if (signed_of(waited) < 0) {
                result = 0u;
            } else {
                local_0 = func_08B47BB4(game, message);
                result = 1u;
            }
        }
    } else {
        local_0 = func_08B47BB4(game, message);
        const u32 sent = get_data_with_optional_size(game, message, 0u);
        const s32 outcome = platform::net_adhoc_ptp_send(game, peer, sent, address_of(local_0), 0xF4240, mode);
        if (outcome == 0x80410001u) {
            result = 0u;
        } else if (outcome >= 0) {
            result = 1u;
        } else if (outcome != 0x8041070Cu) {
            result = 0u;
        } else {
            // 0x8041070C: the timeout path, the peer's 0x44-byte block copied back at sp+4
            call_pointer(game, word(game, word(game, self) + 0x14u), {self});
            const u32 block = call_pointer(game, word(game, word(game, self) + 0x80u), {self, peer}).v0;
            if (block == 0u) {
                call_pointer(game, word(game, word(game, self) + 0xA4u), {self, peer});
            } else {
                // two empty holder objects at sp+8 and sp+0x1E, then the zeros at sp+0x34..sp+0x47
                // (overwritten by the copy) and the 0x11 words of the peer's block at sp+4
                put(game, frame.at(4u), 0u);
                reset_record_2(game, &local_8);
                reset_record_2(game, frame.at(0x1Eu));
                clear_record_words_and_bytes(game, pointer_cast<u8>(&local_8));
                clear_record_words_and_bytes(game, frame.at(0x1Eu));
                put8(game, frame.at(0x34u), 0u);
                put8(game, frame.at(0x35u), 0u);
                put8(game, frame.at(0x36u), 0u);
                put(game, frame.at(0x38u), 0u);
                put(game, frame.at(0x3Cu), 0u);
                put(game, frame.at(0x40u), 0u);
                put(game, frame.at(0x44u), 0u);
                for (u32 index = 0u; index < 0x11u; ++index)
                    put(game, frame.at(4u) + 4u * index, word(game, block + 4u * index));
                call_pointer(game, word(game, word(game, self) + 0xA4u), {self, peer});
                call_pointer(game, word(game, word(game, self) + 0x94u), {self, frame.at(4u)});
            }
            call_pointer(game, word(game, word(game, self) + 0x18u), {self});
            result = 0u;
        }
    }
    func_08B47ACC(game);
    return result;
}

u32 allocate_node(Game &game, u32 size) {
    return static_cast<u32>(operator_new(game, size));
}

u32 make_word_leaf(Game &game, u32 vtable, u32 value) {
    const u32 node = allocate_node(game, 0xCu);
    put(game, node, vtable);
    put(game, node + 8u, value);
    put(game, node + 4u, 0u);
    return node;
}

u32 make_half_leaf(Game &game, u32 vtable, u32 value) {
    const u32 node = allocate_node(game, 0xCu);
    put(game, node, vtable);
    put16(game, node + 8u, static_cast<u16>(value));
    put(game, node + 4u, 0u);
    put16(game, node + 0xAu, 0u);
    return node;
}

u32 push_range_node(Game &game, const Frame &frame, u32 self) {
    u32 result = 0u;
    const u32 node = allocate_node(game, 0x18u); result = node;
    put(game, node + 4u, 0u);
    put(game, node + 0xCu, 0u);
    put(game, node + 0x10u, 0u);
    put(game, node + 8u, 0u);
    put(game, node, methods_08CDA938);
    put8(game, node + 0x14u, 0u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    const u32 begin = word(game, node + 0xCu);
    if (begin == word(game, node + 0x10u)) {
        result = insert_into_vector(game, node + 8u, begin, frame.at(0u));
    } else {
        if (begin != 0u) {
            put(game, begin + 4u, 0u);
            put(game, begin, 0u);
        }
        put(game, node + 0xCu, begin + 8u);
    }
    {
        u32 slot = self + 0x10u;
        const u32 old = word(game, slot);
        if (old != 0u) {
            const u32 count = word(game, old + 4u) - 1u;
            put(game, old + 4u, count);
            if (count == 0u) (void)(result = call_address(game, word(game, word(game, old) + 4u), {old}).v0);
        }
        put(game, slot, node);
        put(game, node + 4u, word(game, node + 4u) + 1u);
    }
    return result;
}

u32 token_dispatch(Game &game, u32 self) {
    Frame frame(game, 0x20u);
    s32 token = static_cast<s32>(get_next_escaped_char(game, self));
    u32 result = 0u;  // what v1 becomes on every path (v0 = v1 at the epilogue)
    switch (token) {
    case 0x24:  // '$': the token stream is at its end, else a value reference
        if (u8_at(game, word(game, self + 8u)) == 0u)
            {
                u32 slot = self + 0x10u;
                u32 node = make_half_leaf(game, methods_08CD93B0, 0xBu);
                const u32 old = word(game, slot);
                if (old != 0u) {
                    const u32 count = word(game, old + 4u) - 1u;
                    put(game, old + 4u, count);
                    if (count == 0u) (void)call_address(game, word(game, word(game, old) + 4u), {old});
                }
                put(game, slot, node);
                put(game, node + 4u, word(game, node + 4u) + 1u);
            }
        else
            {
                u32 slot = self + 0x10u;
                u32 node = make_word_leaf(game, methods_08CD9388, 0x24u);
                const u32 old = word(game, slot);
                if (old != 0u) {
                    const u32 count = word(game, old + 4u) - 1u;
                    put(game, old + 4u, count);
                    if (count == 0u) (void)call_address(game, word(game, word(game, old) + 4u), {old});
                }
                put(game, slot, node);
                put(game, node + 4u, word(game, node + 4u) + 1u);
            }
        break;
    case 0x28: result = 2u; break;   // '('
    case 0x29: result = 3u; break;   // ')'
    case 0x2A: result = 6u; break;   // '*'
    case 0x2B: result = 7u; break;   // '+'
    case 0x2E:                       // '.': a range node
        push_range_node(game, frame, self);
        break;
    case 0x3F: result = 8u; break;   // '?'
    case 0x5B:                       // '[': the sub-parser
        result = parse_character_class(game, self);
        break;
    case 0x5C:                       // '\': the next token is taken and becomes the leaf's value
        token = static_cast<s32>(get_next_escaped_char(game, self));
        if (token == -1) {
            result = 0xDu;
            break;
        }
        {
            u32 slot = self + 0x10u;
            u32 node = make_word_leaf(game, methods_08CD9388, static_cast<u32>(token));
            const u32 old = word(game, slot);
            if (old != 0u) {
                const u32 count = word(game, old + 4u) - 1u;
                put(game, old + 4u, count);
                if (count == 0u) (void)call_address(game, word(game, word(game, old) + 4u), {old});
            }
            put(game, slot, node);
            put(game, node + 4u, word(game, node + 4u) + 1u);
        }
        break;
    case 0x5E:  // '^': at the end of the stream a 0x0A leaf, else a value reference
        if (word(game, self + 8u) - 1u == word(game, self + 4u))
            {
                u32 slot = self + 0x10u;
                u32 node = make_half_leaf(game, methods_08CD93B0, 0xAu);
                const u32 old = word(game, slot);
                if (old != 0u) {
                    const u32 count = word(game, old + 4u) - 1u;
                    put(game, old + 4u, count);
                    if (count == 0u) (void)call_address(game, word(game, word(game, old) + 4u), {old});
                }
                put(game, slot, node);
                put(game, node + 4u, word(game, node + 4u) + 1u);
            }
        else
            {
                u32 slot = self + 0x10u;
                u32 node = make_word_leaf(game, methods_08CD9388, 0x5Eu);
                const u32 old = word(game, slot);
                if (old != 0u) {
                    const u32 count = word(game, old + 4u) - 1u;
                    put(game, old + 4u, count);
                    if (count == 0u) (void)call_address(game, word(game, word(game, old) + 4u), {old});
                }
                put(game, slot, node);
                put(game, node + 4u, word(game, node + 4u) + 1u);
            }
        break;
    case 0x7B: result = 4u; break;   // '{'
    case 0x7C: result = 1u; break;   // '|'
    case 0x7D: result = 5u; break;   // '}'
    case -1:
        result = 0xDu;
        break;
    default:  // any other token: a value reference carrying the token
        {
            u32 slot = self + 0x10u;
            u32 node = make_word_leaf(game, methods_08CD9388, static_cast<u32>(token));
            const u32 old = word(game, slot);
            if (old != 0u) {
                const u32 count = word(game, old + 4u) - 1u;
                put(game, old + 4u, count);
                if (count == 0u) (void)call_address(game, word(game, word(game, old) + 4u), {old});
            }
            put(game, slot, node);
            put(game, node + 4u, word(game, node + 4u) + 1u);
        }
        break;
    }
    return result;
}

u32 buffered_read(Game &game, u32 self, u32 destination, u32 size) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_0, 0u);
    u32 total = 0u;
    if (size == 0u) return 0u;
    for (;;) {
        u32 wrapped = 0u;
        u32 count = 0u;
        for (;;) {
            const u32 position_lo = word(game, self + 0x120u);
            const u32 position_hi = word(game, self + 0x124u);
            const u32 available = word(game, self + 0x130u);
            const u32 base_lo = word(game, self + 0x128u);
            const u32 base_hi = word(game, self + 0x12Cu);
            const u32 end_lo = base_lo + available;
            const u32 end_hi = base_hi + (end_lo < base_lo ? 1u : 0u) + static_cast<u32>(static_cast<s32>(available) >> 31);
            const u32 want_lo = position_lo + size;
            const u32 want_hi = position_hi + (want_lo < position_lo ? 1u : 0u);
            // inside the window: position >= start (the start's word pair <= the position's) and
            // position < end; the high words compare signed, the low ones unsigned.
            const bool after_start = signed_of(position_hi) > signed_of(base_hi) ||
                                     (position_hi == base_hi && position_lo >= base_lo);
            const bool before_end = signed_of(position_hi) < signed_of(end_hi) ||
                                    (position_hi == end_hi && position_lo < end_lo);
            if (after_start && before_end) {
                const bool window_ends_first = signed_of(end_hi) < signed_of(want_hi) ||
                                               (end_hi == want_hi && end_lo < want_lo);
                count = (window_ends_first ? end_lo : want_lo) - position_lo;
                break;
            }
            // not in the window: seek, then read a chunk into it. The position is rounded down to a
            // 64-byte boundary.
            const u32 position = position_lo & ~63u;
            const u64 sought = seek_file(game, self + 8u, 0u, position, 0u);
            if (static_cast<u32>(sought) != position) return 0xFFFFFFFFu;
            if (static_cast<u32>(sought >> 32) != 0u) return 0xFFFFFFFFu;
            const u32 request = (size + 0x3FFu) & ~0x3FFu;
            put(game, frame.at(8u), request);
            put(game, frame.at(4u), 0x2000u);
            local_0 = 0x400u;
            const u32 chosen = request < 0x2001u ? frame.at(8u) : frame.at(4u);
            u32 limit = word(game, chosen);
            if (limit < 0x400u) limit = 0x400u;
            put(game, frame.at(0xCu), self + 0x134u);
            put(game, frame.at(0x10u), limit);
            const s32 got = signed_of(forward_value_with_flag(game, self + 8u, frame.at(0xCu)));
            if (got < 0) return static_cast<u32>(got);
            const u32 read = static_cast<u32>(got);
            const u32 read_hi = (position + read < position ? 1u : 0u) + static_cast<u32>(static_cast<s32>(read) >> 31);
            if (signed_of(read) < signed_of(limit)) wrapped = 1u;
            put(game, self + 0x128u, position);
            put(game, self + 0x12Cu, 0u);
            put(game, self + 0x130u, read);
            const u32 now_hi = word(game, self + 0x124u);
            if (signed_of(now_hi) < signed_of(read_hi)) continue;
            if (now_hi != read_hi) return total;
            if (word(game, self + 0x120u) < position + read) continue;
            return total;
        }
        // the window covers [position, position + count): copy from the window's byte area
        gt_libc_memcpy(game, destination, self + 0x134u + (word(game, self + 0x120u) - word(game, self + 0x128u)), count);
        const u32 before_lo = word(game, self + 0x120u);
        const u32 before_hi = word(game, self + 0x124u);
        const u32 after_lo = before_lo + count;
        const u32 after_hi = before_hi + (after_lo < before_lo ? 1u : 0u) + static_cast<u32>(static_cast<s32>(count) >> 31);
        total += count;
        destination += count;
        put(game, self + 0x120u, after_lo);
        put(game, self + 0x124u, after_hi);
        size -= count;
        if (wrapped != 0u) return total;
        if (size == 0u) return total;
    }
}

} // namespace

GT_FUNCTION(0x089BAF40u, mNode_set_alias_name, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u32> argument_value)) {
    scene_lookup(game, self, argument_value);
}

GT_FUNCTION(0x089DC808u, mImageShape_shadow_color, Word, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_089DC808_3> holder_pointer)) {
    return image_shape_floats(game, out, source, mode, holder_pointer);
}

// reads `size` bytes into `destination` through the window that `self` keeps
GT_FUNCTION(0x08AC48D0u, Class_08CD6690_read_buffered, Word, (Game &game, Ptr<Object_08AC43FC> self, u32 destination, u32 size)) {
    return buffered_read(game, self, destination, size);
}

GT_FUNCTION(0x08B39148u, dispatch_token, Word, (Game &game, Ptr<Object_08B388FC> self)) {
    return token_dispatch(game, self);
}

GT_FUNCTION(0x08B477D4u, Class_08CDAAB8_reply_exchange, Word, (Game &game, Ptr<Object_08B46270> self, u32 first, Ptr<u8> second, u32 third, u32 peer, u32 mode)) {
    return reply_exchange(game, self, first, second, third, peer, mode);
}

// inserts `key` into `tree`, trying the place at `hint` first
GT_FUNCTION(0x08BAFA9Cu, insert_key_with_hint, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<Object_08B5F174> hint, u32 key)) {
    GT_FRAME(0x60u);
    return insert_with_hint(game, tree, hint, key, 0x08BAF940u, 0x08BAF828u);
}

// inserts `key` into `tree`, trying the place at `hint` first
GT_FUNCTION(0x08C335FCu, write_name_index_hinted_insert, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<Object_08B5F174> hint, u32 key)) {
    GT_FRAME(0x60u);
    return insert_with_hint(game, tree, hint, key, 0x08C334A0u, 0x08C333A0u);
}

// inserts `key` into `tree`, trying the place at `hint` first
GT_FUNCTION(0x08C4ECB0u, insert_string_key_with_hint_2, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<Object_08B5F174> hint, u32 key)) {
    GT_FRAME(0x60u);
    return insert_with_hint(game, tree, hint, key, 0x08C4EB54u, 0x08C4EA54u);
}

// --- a 4x4 linear solve with partial pivoting ---
//
// a0 = the matrix (its 4x4 floats copied into the frame), a1 = the four floats the solution is written to, a2 =
// the four right-hand values. The frame holds four columns of four floats 0x10 bytes apart (column c, row r at
// 0x10 + 0x10c + 4r) and the right-hand side at sp; the pivot search swaps rows in every column, the elimination
// factors the rows below the pivot, and the back substitution divides by the diagonal. v0 = 1 when it solved, 0 at
// a zero pivot.
GT_FUNCTION(0x08C52F8Cu, solve_linear_system_4x4, Word, (Game &game, u32 matrix, Ptr<float> out, Ptr<float> rhs)) {
    GT_FRAME(0xB0u);
    const u32 columns = frame.at(0x10u);
    const u32 solution = frame.at(0u);
    put(game, frame.at(0x50u), out);
    copy_matrix4_vfpu(game, columns, matrix);
    for (u32 row = 0u; row < 4u; ++row) put_float(game, solution + 4u * row, rhs[row]);
    for (u32 column = 0u; column < 4u; ++column) {
        const bool rows_below = column + 1u < 4u;
        float pivot = std::fabs(float_at(game, columns + 0x14u * column));
        if (rows_below) {
            for (u32 row = column + 1u; row < 4u; ++row) {
                const float candidate = std::fabs(float_at(game, columns + 0x10u * column + 4u * row));
                if (pivot < candidate) {
                    for (u32 each = 0u; each < 4u; ++each) {
                        const Ptr<float> lane = columns + 0x10u * each;
                        const float below = lane[column];
                        const float above = lane[row];
                        lane[column] = above;
                        lane[row] = below;
                    }
                    const float lower = float_at(game, solution + 4u * column);
                    const float upper = float_at(game, solution + 4u * row);
                    put_float(game, solution + 4u * column, upper);
                    put_float(game, solution + 4u * row, lower);
                    pivot = candidate;
                }
            }
        }
        if (pivot == 0.0f) {  // a singular matrix (a NaN pivot continues, as the equality does)
            return 0u;
        }
        if (!rows_below) continue;
        for (u32 row = column + 1u; row < 4u; ++row) {
            const float factor =
                -float_at(game, columns + 0x10u * column + 4u * row) / float_at(game, columns + 0x14u * column);
            call_keepf(game, 0x08B4E24Cu, {columns, row, column}, factor);
            put_float(game, solution + 4u * row, float_at(game, solution + 4u * row) + hot::psp_mul(factor, float_at(game, solution + 4u * column)));
        }
    }
    for (s32 index = 3; index >= 0; --index) {
        const u32 row = static_cast<u32>(index);
        float total = float_at(game, solution + 4u * row);
        out[row] = total;
        for (u32 later = row + 1u; later < 4u; ++later)
            total -= hot::psp_mul(out[later], float_at(game, columns + 0x10u * later + 4u * row));
        if (row + 1u < 4u) out[row] = total;
        out[row] = total / float_at(game, columns + 0x14u * row);
    }
    return 1u;
}

} // namespace gt::game
