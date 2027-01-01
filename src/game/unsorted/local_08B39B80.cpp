// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/types/08B3.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call_virtual(Game &game, u32 object, u32 offset, std::initializer_list<u32> rest = {}) {
    const u32 target = word(game, word(game, object) + offset);
    if (rest.size() == 0u) return call_pointer(game, target, {object}).v0;
    if (rest.size() == 1u) return call_pointer(game, target, {object, *rest.begin()}).v0;
    return call_pointer(game, target, {object, *rest.begin(), *(rest.begin() + 1)}).v0;
}

void own_release_block(Game &game, u32 block) {
    if (block == 0u) return;
    const u32 count = word(game, block + 4u) - 1u;
    put(game, block + 4u, count);
    if (count == 0u) own_call_virtual(game, block, 4u);
}

void own_retain_block(Game &game, u32 block) {
    if (block != 0u) put(game, block + 4u, word(game, block + 4u) + 1u);
}

void assign_handle(Game &game, u32 destination, u32 source) {
    if (destination == source) return;
    own_release_block(game, word(game, destination + 4u));
    const u32 block = word(game, source + 4u);
    put(game, destination + 4u, block);
    own_retain_block(game, block);
}

void empty_handle(Game &game, u32 object) {
    constexpr u32 kEmptyHandle = methods_08CDA908;
    put(game, object, kEmptyHandle);
    put(game, object + 4u, 0u);
}

} // namespace

// 0x08B39B80 (a0 = result object, a1 = parser state, a2 = pointer to a status word): builds a handle for the status in *a2 (6, 7, 8 or 4 choose how),
// updates *a2 and returns the result object holding the handle. v0 = a0.
GT_FUNCTION(0x08B39B80u, parse_repetition_operator, Void, (Game &game, Ptr<Object_08B395AC_2> result, Ptr<Object_08B388FC> state, Ptr<Object_08B396D4_2> status)) {
    constexpr u32 kEmptyHandle = methods_08CDA908;
    constexpr u32 kHandleOwner = methods_08CDA8F8;
    GT_FRAME(0xF0u);
    const u32 current = frame.at(0xA8u);  // the handle being built
    parse_pattern_atom(game, current, state, status);
    if (word(game, current + 4u) != 0u) {
        const u32 code = status->code;
        if (code == 6u) {
            GT_LOCAL(Object_08B39804, piece, 0xA0u);
            GT_LOCAL(Object_08B39804, empty, 0x98u);
            empty_handle(game, address_of(empty));
            construct_repetition_handle_shared_ptr(game, &piece, 3u, current, address_of(empty));
            assign_handle(game, current, address_of(piece));
            Class_08CDA908_destroy(game, &piece);
            Class_08CDA908_destroy(game, &empty);
            status->code = dispatch_token(game, state);
        } else if (code == 7u) {
            GT_LOCAL(Object_08B39804, empty, 0x80u);
            GT_LOCAL(Object_08B39804, outer, 0x88u);
            GT_LOCAL(Object_08B395AC, piece, 0x90u);
            empty_handle(game, address_of(empty));
            construct_repetition_handle_shared_ptr(game, &outer, 3u, current, address_of(empty));
            concatenate_terms(game, &piece, state, current, pointer_cast<Object_08B395AC_3>(&outer));
            assign_handle(game, current, address_of(piece));
            Class_08CDA908_destroy(game, pointer_cast<Object_08B39804>(&piece));
            Class_08CDA908_destroy(game, &outer);
            Class_08CDA908_destroy(game, &empty);
            status->code = dispatch_token(game, state);
        } else if (code == 8u) {
            GT_LOCAL(Object_08B39804, first, 0x60u);
            GT_LOCAL(Object_08B39804, second, 0x68u);
            GT_LOCAL(Object_08B39804, outer, 0x70u);
            GT_LOCAL(Object_08B39804, piece, 0x78u);
            empty_handle(game, address_of(first));
            empty_handle(game, address_of(second));
            construct_repetition_handle_shared_ptr(game, &outer, 5u, address_of(second), address_of(first));
            construct_repetition_handle_shared_ptr(game, &piece, 2u, address_of(outer), current);
            assign_handle(game, current, address_of(piece));
            Class_08CDA908_destroy(game, &piece);
            Class_08CDA908_destroy(game, &outer);
            Class_08CDA908_destroy(game, &first);
            Class_08CDA908_destroy(game, &second);
            status->code = dispatch_token(game, state);
        } else if (code == 4u) {
            GT_LOCAL(Object_08B38B40_1, first, 0u);
            GT_LOCAL(Object_08B38B40_2, count, 4u);
            const u32 held = frame.at(0xB0u);
            const u32 found = parse_repeat_bounds(game, state, &first, &count);
            status->code = found;
            if (found != 5u) {
                status->code = report_pattern_error(game, text_08CB5620);
                result->handle = kEmptyHandle;
                result->held = 0u;
                Class_08CDA908_destroy(game, current);
                return;
            }
            if (count.count == 0u) {
                GT_LOCAL(Object_08B39804, empty, 0x58u);
                empty_handle(game, address_of(empty));
                construct_repetition_handle_shared_ptr(game, held, 3u, current, address_of(empty));
                Class_08CDA908_destroy(game, &empty);
            } else {
                empty_handle(game, held);
            }
            // The first loop: from *first up to *count, each step folds the element into `held`.
            s32 index = static_cast<s32>(first.f0);
            if (index < static_cast<s32>(count.count)) {
                do {
                    if (word(game, held + 4u) == 0u) {
                        const u32 empty_a = frame.at(0x38u);
                        const u32 empty_b = frame.at(0x40u);
                        GT_LOCAL(Object_08B39804, five, 0x48u);
                        GT_LOCAL(Object_08B39804, two, 0x50u);
                        put(game, frame.at(0x44u), 0u);
                        put(game, empty_b, kEmptyHandle);
                        put(game, frame.at(0x3Cu), 0u);
                        put(game, empty_a, kEmptyHandle);
                        construct_repetition_handle_shared_ptr(game, &five, 5u, empty_b, empty_a);
                        construct_repetition_handle_shared_ptr(game, &two, 2u, address_of(five), current);
                        assign_handle(game, held, address_of(two));
                        Class_08CDA908_destroy(game, &two);
                        Class_08CDA908_destroy(game, &five);
                        Class_08CDA908_destroy(game, empty_a);
                        Class_08CDA908_destroy(game, empty_b);
                    } else {
                        const u32 empty_a = frame.at(0x10u);
                        const u32 empty_b = frame.at(0x18u);
                        GT_LOCAL(Object_08B39804, five, 0x20u);
                        GT_LOCAL(Object_08B39804, two, 0x28u);
                        GT_LOCAL(Object_08B39804, one, 0x30u);
                        put(game, frame.at(0x1Cu), 0u);
                        put(game, empty_b, kEmptyHandle);
                        put(game, frame.at(0x14u), 0u);
                        put(game, empty_a, kEmptyHandle);
                        construct_repetition_handle_shared_ptr(game, &five, 5u, empty_b, empty_a);
                        construct_repetition_handle_shared_ptr(game, &two, 2u, address_of(five), current);
                        construct_repetition_handle_shared_ptr(game, &one, 1u, address_of(two), held);
                        assign_handle(game, held, address_of(one));
                        Class_08CDA908_destroy(game, &one);
                        Class_08CDA908_destroy(game, &two);
                        Class_08CDA908_destroy(game, &five);
                        Class_08CDA908_destroy(game, empty_a);
                        Class_08CDA908_destroy(game, empty_b);
                    }
                    ++index;
                } while (index < static_cast<s32>(count.count));
            }
            // The second loop: *first more steps, each appends `current` to `held` (or starts it from `current`).
            if (static_cast<s32>(first.f0) > 0) {
                GT_LOCAL(Object_08B39804, one, 8u);
                s32 step = 0;
                do {
                    if (word(game, held + 4u) != 0u) {
                        construct_repetition_handle_shared_ptr(game, &one, 1u, current, held);
                        assign_handle(game, held, address_of(one));
                        Class_08CDA908_destroy(game, &one);
                    } else if (held != current) {
                        const Ptr<Object_08B39B80_block> block = word(game, current + 4u);
                        if (block != 0u) {
                            put(game, held + 4u, block);
                            block->f4 += 1u;
                        } else {
                            put(game, held + 4u, block);
                        }
                    }
                    ++step;
                } while (step < static_cast<s32>(first.f0));
            }
            assign_handle(game, current, held);
            status->code = dispatch_token(game, state);
            Class_08CDA908_destroy(game, held);
        }
    }
    // The common ending: the result object takes the block of `current`.
    {
        const Ptr<Object_08B395AC_held> block = word(game, current + 4u);
        result->handle = kHandleOwner;
        result->held = block;
        own_retain_block(game, block);
        result->handle = kEmptyHandle;
    }
    Class_08CDA908_destroy(game, current);
}

} // namespace gt::game
