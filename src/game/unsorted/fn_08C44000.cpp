// Functions from 08C44000 on, in address order.
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C44538u, func_08C44538, Word, (Game &, Ptr<u32> first)) {
    return first;
}

GT_FUNCTION(0x08C44540u, func_08C44540, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C44548u, func_08C44548, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C44550u, func_08C44550, Word, (Game &, u32 first)) {
    return first;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08C44558u, func_08C44558, Word, (Game &game, u32 self)) {
    return func_08C44560(game, self - 0x28u);
}

// Returns `this` adjusted by -0x28 (the jump target is the next two instructions).
GT_FUNCTION(0x08C44560u, func_08C44560, Word, (Game &game, Ptr<Object_08AFA3F0> object)) {
    static_cast<void>(game.rt);
    return object;
}

GT_FUNCTION(0x08C44568u, func_08C44568, Word, (Game &, Ptr<Object_08AFB068> first)) {
    return first;
}

// Forwards to virtual slot +0x48 with zeros as fourth and fifth arguments.
GT_FUNCTION(0x08C44570u, func_08C44570, Word, (Game &game, Ptr<Object_08C44570> object, u32 first, u32 second)) {
    const Ptr<Object_08C44570_vtable> vtable = object->method_table;
    const u32 method = vtable->f48;
    low_word_before(game, method);
    return call_pointer(game, method, {object, first, second, 0u, 0u}).v0;
}

GT_FUNCTION(0x08C44588u, func_08C44588, Word, (Game &, Ptr<Object_08AFA5C0> first)) {
    return first;
}

GT_FUNCTION(0x08C44590u, func_08C44590, Word, (Game &, Ptr<Object_08AFA7E8> first)) {
    return first;
}

GT_FUNCTION(0x08C44598u, func_08C44598, Word, (Game &, Ptr<Object_08AFA874> first)) {
    return first;
}

// Adjusts this by -0xD4 and jumps to 08C445A8.
GT_FUNCTION(0x08C445A0u, func_08C445A0, Word, (Game &game, u32 self)) {
    return func_08C445A8(game, self - 0xD4u);
}

// Returns its object.
GT_FUNCTION(0x08C445A8u, func_08C445A8, Word, (Game &, Ptr<Object_08AFA88C> object)) {
    return object;
}

GT_FUNCTION(0x08C445B0u, func_08C445B0, Void, (Game &game, u32 self, Ptr<Object_08AFA974_1> record)) {
    Class_08CD78F8_describe_textured_picture(game, self + 0xFFFFFF2Cu, record);
}

// Function-local static: built on first use.
GT_FUNCTION(0x08C445B8u, func_08C445B8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_guard_11_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_11_is_ready))) != 0u) {
        g_08D77294 = data_08CD7988;
        g_08D77290 = data_08D77298;
        g_shared_result_object->f0 = 0u;
        cxa_guard_release(game, &g_guard_11_is_ready);
    }
    return &g_shared_result_object;
}

GT_FUNCTION(0x08C4462Cu, func_08C4462C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    {
        if (g_linked_type_info_is_ready_c->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_c))) != 0u) {
            g_08D772A4 = data_08CD7988;
            g_08D772A0 = data_08D772A8;
            g_linked_type_info_leaf = 0u;
            cxa_guard_release(game, &g_linked_type_info_is_ready_c);
        }
        return &g_linked_type_info_leaf;
    }
}

GT_FUNCTION(0x08C446A0u, func_08C446A0, Word, (Game &game, u32 self, Ptr<Object_08AFABF4_1> out)) {
    return Class_08CD7738_describe_picture(game, self + 0xFFFFFFD8u, out);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08C446A8u, Class_08CD78F8_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CD78F8_destroy_and_free(game, self - 0xD4u);
}

// Thunk from the second base: resets both vtables, runs the base clean-up and frees the object.
GT_FUNCTION(0x08C446B0u, Class_08CD78F8_destroy_and_free, Void, (Game &game, Ptr<Object_08AFA88C> self)) {
    {
        GT_FRAME(0x10u);
        self->f0 = methods_08CD78F8;
        self->fD4 = methods_08CBF428;
        func_08AFB12C(game, pointer_cast<Object_08AFA5C0>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C446F0u, func_08C446F0, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x08C44700u, func_08C44700, Void, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    operator_delete(game, self);
}

// func_08C4462C with other constants:
GT_FUNCTION(0x08C44710u, func_08C44710, Word, (Game &game)) {
    GT_FRAME(0x10u);
    {
        if (g_linked_type_info_is_ready_c->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_c))) != 0u) {
            g_08D772A4 = data_08CD7988;
            g_08D772A0 = data_08D772A8;
            g_linked_type_info_leaf = 0u;
            cxa_guard_release(game, &g_linked_type_info_is_ready_c);
        }
        return &g_linked_type_info_leaf;
    }
}

GT_FUNCTION(0x08C44784u, func_08C44784, Word, (Game &game)) {
    return func_08C44710(game);
}

// Builds two type-information style static objects once, the first one's base before it.
GT_FUNCTION(0x08C4478Cu, get_linked_type_info, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_linked_type_info_is_ready_b->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_b))) != 0u) {
        if (g_linked_type_info_is_ready_c->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_c))) != 0u) {
            g_08D772A4 = data_08CD7988;
            g_08D772A0 = data_08D772A8;
            g_linked_type_info_leaf = 0u;
            cxa_guard_release(game, &g_linked_type_info_is_ready_c);
        }
        g_linked_type_info_node = &g_linked_type_info_leaf;
        cxa_guard_release(game, &g_linked_type_info_is_ready_b);
    }
    if (g_linked_type_info_is_ready_a->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_a))) != 0u) {
        g_08D772B4 = data_08CD7988;
        g_linked_type_info_head = &g_linked_type_info_node;
        g_08D772AC = 0u;
        cxa_guard_release(game, &g_linked_type_info_is_ready_a);
    }
    return &g_08D772AC;
}

GT_FUNCTION(0x08C448F8u, func_08C448F8, Word, (Game &game)) {
    return func_08C44884(game);
}

// func_08C45B60 with other constants:
GT_FUNCTION(0x08C44900u, func_08C44900, Word, (Game &game)) {
    GT_FRAME(0x20u);
    if (g_guard_10_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_10_is_ready))) != 0u) {
        if (g_linked_type_info_is_ready_c->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_c))) != 0u) {
            g_08D772A4 = data_08CD7988;
            g_08D772A0 = data_08D772A8;
            g_linked_type_info_leaf = 0u;
            cxa_guard_release(game, &g_linked_type_info_is_ready_c);
        }
        const u32 second = g_guard_11_is_ready->is_initialized;
        g_linked_type_info_node_2 = &g_linked_type_info_leaf;
        if (second == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_11_is_ready))) != 0u) {
            g_08D77294 = data_08CD7988;
            g_08D77290 = data_08D77298;
            g_shared_result_object->f0 = 0u;
            cxa_guard_release(game, &g_guard_11_is_ready);
        }
        g_result_object_ref = &g_shared_result_object;
        cxa_guard_release(game, &g_guard_10_is_ready);
    }
    if (g_guard_9_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_9_is_ready))) != 0u) {
        g_08D772C8 = data_08CD798C;
        g_08D772C4 = &g_linked_type_info_node_2;
        g_08D772C0 = 0u;
        cxa_guard_release(game, &g_guard_9_is_ready);
    }
    return &g_08D772C0;
}

GT_FUNCTION(0x08C44B50u, func_08C44B50, Word, (Game &game)) {
    return get_linked_type_info_2(game);
}

GT_FUNCTION(0x08C44E58u, func_08C44E58, Word, (Game &game)) {
    return func_08C44CD8(game);
}

// One-time construction of a tree of guarded static objects and their links.
GT_FUNCTION(0x08C44E60u, func_08C44E60, Word, (Game &game)) {
    GT_FRAME(0x20u);
    if (g_guard_6_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_6_is_ready))) != 0u) {
        if (g_guard_8_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_8_is_ready))) != 0u) {
            if (g_linked_type_info_is_ready_b->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_b))) != 0u) {
                if (g_linked_type_info_is_ready_c->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_c))) != 0u) {
                    g_08D772A4 = data_08CD7988;
                    g_08D772A0 = data_08D772A8;
                    g_linked_type_info_leaf = 0u;
                    cxa_guard_release(game, &g_linked_type_info_is_ready_c);
                }
                g_linked_type_info_node = &g_linked_type_info_leaf;
                cxa_guard_release(game, &g_linked_type_info_is_ready_b);
            }
            if (g_linked_type_info_is_ready_a->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_a))) != 0u) {
                g_08D772B4 = data_08CD7988;
                g_linked_type_info_head = &g_linked_type_info_node;
                g_08D772AC = 0u;
                cxa_guard_release(game, &g_linked_type_info_is_ready_a);
            }
            g_linked_type_info_node_3 = &g_08D772AC;
            cxa_guard_release(game, &g_guard_8_is_ready);
        }
        if (g_guard_7_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_7_is_ready))) != 0u) {
            g_08D772E0 = data_08CD7994;
            g_08D772DC = &g_linked_type_info_node_3;
            g_linked_type_info_leaf_3 = 0u;
            cxa_guard_release(game, &g_guard_7_is_ready);
        }
        g_linked_type_info_node_4 = &g_linked_type_info_leaf_3;
        cxa_guard_release(game, &g_guard_6_is_ready);
    }
    if (g_guard_5_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_5_is_ready))) != 0u) {
        g_08D772F4 = data_08CD7998;
        g_linked_type_info_head_4 = &g_linked_type_info_node_4;
        g_08D772EC = 0u;
        cxa_guard_release(game, &g_guard_5_is_ready);
    }
    return &g_08D772EC;
}

// func_08C45068(): the one-time registration guards of the six typeinfo blocks D_08D74F78, D_08D74F98, D_08D74FA8,
// D_08D74FC8 (inside D_08D74FA8's), D_08D74FA0, D_08D74F90 and D_08D74F70: each byte guard, then cxa_guard_acquire and
// cxa_guard_release, and the block at D_08D7729C / D_08D772AC / D_08D772D8 / D_08D77300 gets its vtable word (+8), its
// next word (+4) and a zero. v0 = D_08D77300 on the way out.
GT_FUNCTION(0x08C45068u, func_08C45068, Word, (Game &game)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(static_cast<s8>(g_guard_4_is_ready->is_initialized)) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_4_is_ready))) != 0u) {
        if (static_cast<s32>(static_cast<s8>(g_guard_8_is_ready->is_initialized)) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_8_is_ready))) != 0u) {
            if (static_cast<s32>(static_cast<s8>(g_linked_type_info_is_ready_b->is_initialized)) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_b))) != 0u) {
                if (static_cast<s32>(static_cast<s8>(g_linked_type_info_is_ready_c->is_initialized)) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_c))) != 0u) {
                    g_linked_type_info_leaf = 0u;
                    g_08D772A4 = data_08CD7988;
                    g_08D772A0 = data_08D772A8;
                    cxa_guard_release(game, &g_linked_type_info_is_ready_c);
                }
                g_linked_type_info_node = &g_linked_type_info_leaf;
                cxa_guard_release(game, &g_linked_type_info_is_ready_b);
            }
            if (static_cast<s32>(static_cast<s8>(g_linked_type_info_is_ready_a->is_initialized)) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_a))) != 0u) {
                g_08D772AC = 0u;
                g_08D772B4 = data_08CD7988;
                g_linked_type_info_head = &g_linked_type_info_node;
                cxa_guard_release(game, &g_linked_type_info_is_ready_a);
            }
            g_linked_type_info_node_3 = &g_08D772AC;
            cxa_guard_release(game, &g_guard_8_is_ready);
        }
        if (static_cast<s32>(static_cast<s8>(g_guard_7_is_ready->is_initialized)) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_7_is_ready))) != 0u) {
            g_linked_type_info_leaf_3 = 0u;
            g_08D772E0 = data_08CD7994;
            g_08D772DC = &g_linked_type_info_node_3;
            cxa_guard_release(game, &g_guard_7_is_ready);
        }
        g_linked_type_info_node_5 = &g_linked_type_info_leaf_3;
        cxa_guard_release(game, &g_guard_4_is_ready);
    }
    if (static_cast<s32>(static_cast<s8>(g_guard_3_is_ready->is_initialized)) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_3_is_ready))) != 0u) {
        g_08D77300 = 0u;
        g_08D77308 = data_08CD799C;
        g_linked_type_info_head_5 = &g_linked_type_info_node_5;
        cxa_guard_release(game, &g_guard_3_is_ready);
    }
    return &g_08D77300;
}

// 0x08C45270: the static-initialiser chain — five guarded one-time registrations (0x08B6441C asks, 0x08B64494 registers)
// fill the .data records at 0x08D7728C..0x08D77324 with their vtable, back pointer and zero, in the original's nesting.
// Every path returns 0x08D77314.
GT_FUNCTION(0x08C45270u, func_08C45270, Word, (Game &game)) {
    GT_FRAME(0x20u);
    if (g_guard_2_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_guard_2_is_ready)) != 0u) {
        if (s8_at(game, &g_guard_8_is_ready) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_8_is_ready))) != 0u) {
            if (s8_at(game, &g_linked_type_info_is_ready_b) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_b))) != 0u) {
                if (s8_at(game, &g_linked_type_info_is_ready_c) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_c))) != 0u) {
                    g_08D772A4 = data_08CD7988;
                    g_08D772A0 = data_08D772A8;
                    g_linked_type_info_leaf = 0u;
                    cxa_guard_release(game, &g_linked_type_info_is_ready_c);
                }
                g_linked_type_info_node = &g_linked_type_info_leaf;
                cxa_guard_release(game, &g_linked_type_info_is_ready_b);
            }
            if (s8_at(game, &g_linked_type_info_is_ready_a) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_a))) != 0u) {
                g_08D772B4 = data_08CD7988;
                g_linked_type_info_head = &g_linked_type_info_node;
                g_08D772AC = 0u;
                cxa_guard_release(game, &g_linked_type_info_is_ready_a);
            }
            g_linked_type_info_node_3 = &g_08D772AC;
            cxa_guard_release(game, &g_guard_8_is_ready);
        }
        if (s8_at(game, &g_guard_7_is_ready) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_7_is_ready))) != 0u) {
            g_08D772E0 = data_08CD7994;
            g_08D772DC = &g_linked_type_info_node_3;
            g_linked_type_info_leaf_3 = 0u;
            cxa_guard_release(game, &g_guard_7_is_ready);
        }
        g_linked_type_info_node_6 = &g_linked_type_info_leaf_3;
        if (s8_at(game, &g_guard_11_is_ready) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_11_is_ready))) != 0u) {
            g_08D77294 = data_08CD7988;
            g_08D77290 = data_08D77298;
            g_shared_result_object->f0 = 0u;
            cxa_guard_release(game, &g_guard_11_is_ready);
        }
        g_result_object_ref_2 = &g_shared_result_object;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_guard_2_is_ready));
    }
    if (g_guard_1_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_guard_1_is_ready)) != 0u) {
        g_08D7731C = data_08CD79A0;
        g_linked_type_info_head_6 = &g_linked_type_info_node_6;
        g_08D77314 = 0u;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_guard_1_is_ready));
    }
    return &g_08D77314;
}

GT_FUNCTION(0x08C454D0u, func_08C454D0, Word, (Game &game)) {
    GT_FRAME(0x20u);
    if (g_guard_4_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_4_is_ready))) != 0u) {
        if (g_guard_8_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_8_is_ready))) != 0u) {
            if (g_linked_type_info_is_ready_b->is_initialized == 0u) {
                if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_b))) != 0u) {
                    if (g_linked_type_info_is_ready_c->is_initialized == 0u &&
                        static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_c))) != 0u) {
                        g_08D772A4 = data_08CD7988;
                        g_08D772A0 = data_08D772A8;
                        g_linked_type_info_leaf = 0u;
                        cxa_guard_release(game, &g_linked_type_info_is_ready_c);
                    }
                    g_linked_type_info_node = &g_linked_type_info_leaf;
                    cxa_guard_release(game, &g_linked_type_info_is_ready_b);
                    {
                        if (g_linked_type_info_is_ready_a->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_a))) != 0u) {
                            g_08D772B4 = data_08CD7988;
                            g_linked_type_info_head = &g_linked_type_info_node;
                            g_08D772AC = 0u;
                            cxa_guard_release(game, &g_linked_type_info_is_ready_a);
                        }
                        g_linked_type_info_node_3 = &g_08D772AC;
                        cxa_guard_release(game, &g_guard_8_is_ready);
                    }
                } else {
                    {
                        if (g_linked_type_info_is_ready_a->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_a))) != 0u) {
                            g_08D772B4 = data_08CD7988;
                            g_linked_type_info_head = &g_linked_type_info_node;
                            g_08D772AC = 0u;
                            cxa_guard_release(game, &g_linked_type_info_is_ready_a);
                        }
                        g_linked_type_info_node_3 = &g_08D772AC;
                        cxa_guard_release(game, &g_guard_8_is_ready);
                    }
                }
            } else {
                {
                    if (g_linked_type_info_is_ready_a->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_a))) != 0u) {
                        g_08D772B4 = data_08CD7988;
                        g_linked_type_info_head = &g_linked_type_info_node;
                        g_08D772AC = 0u;
                        cxa_guard_release(game, &g_linked_type_info_is_ready_a);
                    }
                    g_linked_type_info_node_3 = &g_08D772AC;
                    cxa_guard_release(game, &g_guard_8_is_ready);
                }
            }
            if (g_guard_7_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_7_is_ready))) != 0u) {
        g_08D772E0 = data_08CD7994;
        g_08D772DC = &g_linked_type_info_node_3;
        g_linked_type_info_leaf_3 = 0u;
        cxa_guard_release(game, &g_guard_7_is_ready);
    }
        } else {
            {
                if (g_guard_7_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_7_is_ready))) != 0u) {
                    g_08D772E0 = data_08CD7994;
                    g_08D772DC = &g_linked_type_info_node_3;
                    g_linked_type_info_leaf_3 = 0u;
                    cxa_guard_release(game, &g_guard_7_is_ready);
                }
            }
        }
        g_linked_type_info_node_5 = &g_linked_type_info_leaf_3;
        cxa_guard_release(game, &g_guard_4_is_ready);
        {
            if (g_guard_3_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_3_is_ready))) != 0u) {
                g_08D77308 = data_08CD799C;
                g_linked_type_info_head_5 = &g_linked_type_info_node_5;
                g_08D77300 = 0u;
                cxa_guard_release(game, &g_guard_3_is_ready);
            }
            return &g_08D77300;
        }
    }
    // The guard was already set (or refused): straight to the last object.
    {
        if (g_guard_3_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_3_is_ready))) != 0u) {
            g_08D77308 = data_08CD799C;
            g_linked_type_info_head_5 = &g_linked_type_info_node_5;
            g_08D77300 = 0u;
            cxa_guard_release(game, &g_guard_3_is_ready);
        }
        return &g_08D77300;
    }
}

GT_FUNCTION(0x08C456D8u, func_08C456D8, Word, (Game &game)) {
    return func_08C454D0(game);
}

// One-time construction of a tree of guarded static objects and their links.
GT_FUNCTION(0x08C456E0u, func_08C456E0, Word, (Game &game)) {
    GT_FRAME(0x20u);
    if (g_guard_6_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_6_is_ready))) != 0u) {
        if (g_guard_8_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_8_is_ready))) != 0u) {
            if (g_linked_type_info_is_ready_b->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_b))) != 0u) {
                if (g_linked_type_info_is_ready_c->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_c))) != 0u) {
                    g_08D772A4 = data_08CD7988;
                    g_08D772A0 = data_08D772A8;
                    g_linked_type_info_leaf = 0u;
                    cxa_guard_release(game, &g_linked_type_info_is_ready_c);
                }
                g_linked_type_info_node = &g_linked_type_info_leaf;
                cxa_guard_release(game, &g_linked_type_info_is_ready_b);
            }
            if (g_linked_type_info_is_ready_a->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_a))) != 0u) {
                g_08D772B4 = data_08CD7988;
                g_linked_type_info_head = &g_linked_type_info_node;
                g_08D772AC = 0u;
                cxa_guard_release(game, &g_linked_type_info_is_ready_a);
            }
            g_linked_type_info_node_3 = &g_08D772AC;
            cxa_guard_release(game, &g_guard_8_is_ready);
        }
        if (g_guard_7_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_7_is_ready))) != 0u) {
            g_08D772E0 = data_08CD7994;
            g_08D772DC = &g_linked_type_info_node_3;
            g_linked_type_info_leaf_3 = 0u;
            cxa_guard_release(game, &g_guard_7_is_ready);
        }
        g_linked_type_info_node_4 = &g_linked_type_info_leaf_3;
        cxa_guard_release(game, &g_guard_6_is_ready);
    }
    if (g_guard_5_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_5_is_ready))) != 0u) {
        g_08D772F4 = data_08CD7998;
        g_linked_type_info_head_4 = &g_linked_type_info_node_4;
        g_08D772EC = 0u;
        cxa_guard_release(game, &g_guard_5_is_ready);
    }
    return &g_08D772EC;
}

GT_FUNCTION(0x08C458E8u, func_08C458E8, Word, (Game &game)) {
    return func_08C456E0(game);
}

// func_08C45270 with other constants:
GT_FUNCTION(0x08C458F0u, func_08C458F0, Word, (Game &game)) {
    GT_FRAME(0x20u);
    if (g_guard_2_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_guard_2_is_ready)) != 0u) {
        if (s8_at(game, &g_guard_8_is_ready) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_8_is_ready))) != 0u) {
            if (s8_at(game, &g_linked_type_info_is_ready_b) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_b))) != 0u) {
                if (s8_at(game, &g_linked_type_info_is_ready_c) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_c))) != 0u) {
                    g_08D772A4 = data_08CD7988;
                    g_08D772A0 = data_08D772A8;
                    g_linked_type_info_leaf = 0u;
                    cxa_guard_release(game, &g_linked_type_info_is_ready_c);
                }
                g_linked_type_info_node = &g_linked_type_info_leaf;
                cxa_guard_release(game, &g_linked_type_info_is_ready_b);
            }
            if (s8_at(game, &g_linked_type_info_is_ready_a) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_a))) != 0u) {
                g_08D772B4 = data_08CD7988;
                g_linked_type_info_head = &g_linked_type_info_node;
                g_08D772AC = 0u;
                cxa_guard_release(game, &g_linked_type_info_is_ready_a);
            }
            g_linked_type_info_node_3 = &g_08D772AC;
            cxa_guard_release(game, &g_guard_8_is_ready);
        }
        if (s8_at(game, &g_guard_7_is_ready) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_7_is_ready))) != 0u) {
            g_08D772E0 = data_08CD7994;
            g_08D772DC = &g_linked_type_info_node_3;
            g_linked_type_info_leaf_3 = 0u;
            cxa_guard_release(game, &g_guard_7_is_ready);
        }
        g_linked_type_info_node_6 = &g_linked_type_info_leaf_3;
        if (s8_at(game, &g_guard_11_is_ready) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_11_is_ready))) != 0u) {
            g_08D77294 = data_08CD7988;
            g_08D77290 = data_08D77298;
            g_shared_result_object->f0 = 0u;
            cxa_guard_release(game, &g_guard_11_is_ready);
        }
        g_result_object_ref_2 = &g_shared_result_object;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_guard_2_is_ready));
    }
    if (g_guard_1_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_guard_1_is_ready)) != 0u) {
        g_08D7731C = data_08CD79A0;
        g_linked_type_info_head_6 = &g_linked_type_info_node_6;
        g_08D77314 = 0u;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_guard_1_is_ready));
    }
    return &g_08D77314;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08C45B50u, func_08C45B50, Word, (Game &game, u32)) {
    static_cast<void>(game.rt);
    return func_08C45B58(game);
}

// The same as 08C458F0.
GT_FUNCTION(0x08C45B58u, func_08C45B58, Word, (Game &game)) {
    return func_08C458F0(game);
}

// One-time initialisation of the guarded static objects.
GT_FUNCTION(0x08C45B60u, func_08C45B60, Word, (Game &game)) {
    GT_FRAME(0x20u);
    if (g_guard_10_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_10_is_ready))) != 0u) {
        if (g_linked_type_info_is_ready_c->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_c))) != 0u) {
            g_08D772A4 = data_08CD7988;
            g_08D772A0 = data_08D772A8;
            g_linked_type_info_leaf = 0u;
            cxa_guard_release(game, &g_linked_type_info_is_ready_c);
        }
        const u32 second = g_guard_11_is_ready->is_initialized;
        g_linked_type_info_node_2 = &g_linked_type_info_leaf;
        if (second == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_11_is_ready))) != 0u) {
            g_08D77294 = data_08CD7988;
            g_08D77290 = data_08D77298;
            g_shared_result_object->f0 = 0u;
            cxa_guard_release(game, &g_guard_11_is_ready);
        }
        g_result_object_ref = &g_shared_result_object;
        cxa_guard_release(game, &g_guard_10_is_ready);
    }
    if (g_guard_9_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_guard_9_is_ready))) != 0u) {
        g_08D772C8 = data_08CD798C;
        g_08D772C4 = &g_linked_type_info_node_2;
        g_08D772C0 = 0u;
        cxa_guard_release(game, &g_guard_9_is_ready);
    }
    return &g_08D772C0;
}

// Adjusts this by -0x28 and jumps to 08C45CC0.
GT_FUNCTION(0x08C45CB8u, func_08C45CB8, Word, (Game &game, u32)) {
    return func_08C45CC0(game);
}

// The same as 08C45B60.
GT_FUNCTION(0x08C45CC0u, func_08C45CC0, Word, (Game &game)) {
    return func_08C45B60(game);
}

GT_FUNCTION(0x08C45CC8u, Class_08CD7738_destroy_from_part, Word, (Game &game, u32 self)) {
    return Class_08CD7738_destroy(game, self + 0xFFFFFFD8u);
}

GT_FUNCTION(0x08C45CD0u, Class_08CD7738_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CD7738_destroy_and_free(game, self + 0xFFFFFFD8u);
}

// Thunk: adjusts this by -0xD4.
GT_FUNCTION(0x08C45CD8u, Class_08CD78F8_destroy_from_part, Word, (Game &game, u32 self)) {
    return Class_08CD78F8_destroy(game, self - 0xD4u);
}

// Destructor: leaves the base's tables and destroys the base.
GT_FUNCTION(0x08C45CE0u, Class_08CD78F8_destroy, Word, (Game &game, Ptr<Object_08AFA88C> self)) {
    self->fD4 = methods_08CBF428;
    self->f0 = methods_08CD78F8;
    return func_08AFB12C(game, pointer_cast<Object_08AFA5C0>(self));
}

GT_FUNCTION(0x08C45CFCu, func_08C45CFC, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0xCu;
}

GT_FUNCTION(0x08C45D74u, func_08C45D74, Word, (Game &, u32 object)) {
    return object;
}

// field_getter rows
GT_FUNCTION(0x08C45D7Cu, func_08C45D7C, Word, (Game &game, Ptr<Object_08C45D7C> self)) {
    return self->f0;
}

GT_FUNCTION(0x08C45D84u, func_08C45D84, Word, (Game &game, Ptr<Object_08C45D84> self)) {
    return self->f0;
}

GT_FUNCTION(0x08C45D8Cu, func_08C45D8C, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C45D94u, func_08C45D94, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C45D9Cu, func_08C45D9C, Word, (Game &, Ptr<Vector4> first)) {
    return first;
}

GT_FUNCTION(0x08C45DA4u, func_08C45DA4, Word, (Game &, Ptr<Vector4> first)) {
    return first;
}

GT_FUNCTION(0x08C45DACu, func_08C45DAC, DoubleWord, (Game &, u32 low_word, u32 high_word)) {
    return pair(low_word, high_word);
}

// func_08C45DC0(a0, f12) -> the pair (the float's bits, a0) in v0 / v1.
GT_FUNCTION(0x08C45DC0u, func_08C45DC0, DoubleWord, (Game &, u32 a0, float step)) {
    return pair(std::bit_cast<u32>(step), a0);
}

GT_FUNCTION(0x08C45DD8u, func_08C45DD8, Word, (Game &, u32 object)) {
    return object;
}

GT_FUNCTION(0x08C45DE0u, func_08C45DE0, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(std::bit_cast<u32>(f0), a0);
}

GT_FUNCTION(0x08C45DF8u, func_08C45DF8, Word, (Game &, Ptr<Object_08C45DF8> object)) {
    return object;
}

GT_FUNCTION(0x08C45E00u, func_08C45E00, DoubleWord, (Game &, u32 slot, float half_value)) {
    return pair(slot, bits_of(half_value));
}

GT_FUNCTION(0x08C45E18u, func_08C45E18, DoubleWord, (Game &, u32 a0, Ptr<Object_08BAE2B0> a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45E2Cu, func_08C45E2C, DoubleWord, (Game &, u32 low_word, u32 high_word)) {
    return pair(low_word, high_word);
}

// func_08C45E40 / func_08C45DE0(a, x): the pair (the bits of x, a).
GT_FUNCTION(0x08C45E40u, func_08C45E40, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(std::bit_cast<u32>(f0), a0);
}

GT_FUNCTION(0x08C45E58u, func_08C45E58, DoubleWord, (Game &, Ptr<Object_08C45E58> maximum, u32 a1)) {
    return pair(maximum, a1);
}

GT_FUNCTION(0x08C45E6Cu, func_08C45E6C, DoubleWord, (Game &, Ptr<Object_08C45E6C> minimum, u32 a1)) {
    return pair(minimum, a1);
}

GT_FUNCTION(0x08C45E80u, func_08C45E80, DoubleWord, (Game &, u32 from, u32 to)) {
    return pair(from, to);
}

GT_FUNCTION(0x08C45E94u, func_08C45E94, DoubleWord, (Game &, u32 low_word, u32 high_word)) {
    return pair(low_word, high_word);
}

// func_08C45EA8(a0, f12) -> the pair (a0, the float's bits) in v0 / v1 (through a stack word).
GT_FUNCTION(0x08C45EA8u, func_08C45EA8, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(a0, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C45EC0u, func_08C45EC0, Word, (Game &, Ptr<Object_08AFD67C> object)) {
    return object;
}

GT_FUNCTION(0x08C45EC8u, func_08C45EC8, DoubleWord, (Game &, Ptr<Object_08AFD67C> a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45EDCu, func_08C45EDC, DoubleWord, (Game &, u32 low_word, u32 high_word)) {
    return pair(low_word, high_word);
}

// func_08C45EF0 / func_08C45FE0(a, x): the pair (the bits of x, a) — x goes through the stack as a float.
GT_FUNCTION(0x08C45EF0u, func_08C45EF0, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(std::bit_cast<u32>(f0), a0);
}

GT_FUNCTION(0x08C45F08u, func_08C45F08, DoubleWord, (Game &, u32 low_word, u32 high_word)) {
    return pair(low_word, high_word);
}

GT_FUNCTION(0x08C45F1Cu, func_08C45F1C, DoubleWord, (Game &, u32 low_word, u32 high_word)) {
    return pair(low_word, high_word);
}

GT_FUNCTION(0x08C45F30u, func_08C45F30, DoubleWord, (Game &, Ptr<Object_08AFD524> low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C45F44u, func_08C45F44, DoubleWord, (Game &, Ptr<Vector4> a0, Ptr<Vector4> a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45F58u, func_08C45F58, DoubleWord, (Game &, u32 low, Ptr<Vector4> high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C45F6Cu, func_08C45F6C, DoubleWord, (Game &, u32 low_word, u32 high_word)) {
    return pair(low_word, high_word);
}

GT_FUNCTION(0x08C45F80u, func_08C45F80, DoubleWord, (Game &, Ptr<Object_08BAE2B0> low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C45F94u, func_08C45F94, Word, (Game &, u32 object)) {
    return object;
}

GT_FUNCTION(0x08C45F9Cu, func_08C45F9C, Word, (Game &, u32 object)) {
    return object;
}

GT_FUNCTION(0x08C45FA4u, func_08C45FA4, DoubleWord, (Game &, u32 a0, u32 scene)) {
    return pair(a0, scene);
}

GT_FUNCTION(0x08C45FB8u, func_08C45FB8, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C45FCCu, func_08C45FCC, DoubleWord, (Game &, Ptr<Object_08BAE2B0> a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45FE0u, func_08C45FE0, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(std::bit_cast<u32>(f0), a0);
}

GT_FUNCTION(0x08C45FF8u, func_08C45FF8, DoubleWord, (Game &, Ptr<Object_08AFD67C> a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C4600Cu, func_08C4600C, DoubleWord, (Game &, u32 low_word, u32 high_word)) {
    return pair(low_word, high_word);
}

GT_FUNCTION(0x08C46020u, func_08C46020, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C46034u, func_08C46034, DoubleWord, (Game &, Ptr<Object_08AFD524> low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C46048u, func_08C46048, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C4605Cu, is_vector_nonzero, Word, (Game &game, Ptr<Vector3> self)) {
    const float zero = 0.0f;
    float component = self->x;
    if (component == zero) { component = self->y;  if (!(component == zero)) return 1u; else { component = self->z; return component == zero ? 0u : 1u; } }
    return 1u;
}

GT_FUNCTION(0x08C460A8u, is_nonzero, Word, (Game &game, Ptr<Vector3> self)) {
    GT_FRAME(0x10u);
    return is_vector_nonzero(game, self);
}

// get_vector_length(vector) -> sqrt of func_08BBBEC4(vector, vector) (f0).
GT_FUNCTION(0x08C460C4u, get_vector_length, Float, (Game &game, Ptr<Object_08C460C4> vector)) {
    GT_FRAME(0x10u);
    const float answer = func_08BBBEC4(game, address_of(vector->f0), address_of(vector->f0));
    return std::sqrt(answer);
}

// The 3x3 rotation matrix of the quaternion q = {x, y, z, w}, rows written to `out`. Plain float adds, subtracts and multiplies in the order of the
// original.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08C460E4u, convert_quaternion_to_matrix3_2, Void, (Game &game, Ptr<Object_08C460E4> out, Ptr<Vector4> q)) {
    const float z = q->z, y = q->y, x = q->x, w = q->w;
    const float z2 = z + z, y2 = y + y, x2 = x + x;
    const float zz2 = hot::psp_mul(z, z2), yy2 = hot::psp_mul(y, y2), xx2 = hot::psp_mul(x, x2);
    const float wx2 = hot::psp_mul(w, x2), wz2 = hot::psp_mul(w, z2);
    const float xy2 = hot::psp_mul(y, x2), wy2 = hot::psp_mul(w, y2), xz2 = hot::psp_mul(z, x2);
    const float one_less_xx = 1.0f - xx2;
    const float yz2 = hot::psp_mul(z, y2);
    const float one_less_zz = 1.0f - zz2, one_less_yy = 1.0f - yy2;
    const float m4 = xy2 + wz2, m8 = xz2 - wy2, m14 = wx2 + yz2;
    const float m20 = one_less_xx - yy2, m0 = one_less_yy - zz2, m10 = one_less_zz - xx2;
    const float mC = xy2 - wz2, m18 = xz2 + wy2, m1C = yz2 - wx2;
    out->m22 = m20;
    out->m00 = m0;
    out->m10 = mC;
    out->m20 = m18;
    out->f4 = m4;
    out->f10 = m10;
    out->m21 = m1C;
    out->m02 = m8;
    out->m12 = m14;
}

// The 4x4 matrix of the quaternion {x, y, z, w} with `translation` in the last row, written to `out`; the fourth column is 0, 0, 0, 1.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08C46184u, build_transform_matrix, Void, (Game &game, Ptr<Object_08C46184> out, Ptr<Vector4> quaternion, Ptr<Vector3> translation)) {
    const float qz = quaternion->z, qy = quaternion->y, qx = quaternion->x, qw = quaternion->w;
    const float z2 = qz + qz, y2 = qy + qy, x2 = qx + qx;
    const float xx2 = hot::psp_mul(qx, x2), yy2 = hot::psp_mul(qy, y2), zz2 = hot::psp_mul(qz, z2);
    const float xy2 = hot::psp_mul(qy, x2), xz2 = hot::psp_mul(qz, x2), yz2 = hot::psp_mul(qz, y2);
    const float wx2 = hot::psp_mul(qw, x2), wy2 = hot::psp_mul(qw, y2), wz2 = hot::psp_mul(qw, z2);
    const float one = 1.0f;
    const float diagonal_x = one - yy2 - zz2;
    const float diagonal_y = one - zz2 - xx2;
    const float diagonal_z = one - xx2 - yy2;
    const float xy_minus_wz = xy2 - wz2, xy_plus_wz = xy2 + wz2;
    const float xz_minus_wy = xz2 - wy2, xz_plus_wy = xz2 + wy2;
    const float yz_minus_wx = yz2 - wx2, yz_plus_wx = wx2 + yz2;
    const float tz = translation->z, tx = translation->x, ty = translation->y;
    out->m33 = one;
    out->f0 = diagonal_x;
    out->f10 = xy_minus_wz;
    out->m20 = xz_plus_wy;
    out->f30 = tx;
    out->m01 = xy_plus_wz;
    out->m11 = diagonal_y;
    out->m21 = yz_minus_wx;
    out->m31 = ty;
    out->m02 = xz_minus_wy;
    out->m12 = yz_plus_wx;
    out->m22 = diagonal_z;
    out->f38 = tz;
    out->fC = 0u;
    out->f1C = 0u;
    out->f2C = 0u;
}

// out->xyz = v->xyz turned by the quaternion q (x, y, z, w); the fourth word of v is copied over
GT_FUNCTION(0x08C4624Cu, rotate_vector_by_quaternion_2, Void, (Game &game, Ptr<Object_08C4624C> out, Ptr<Vector4> q, Ptr<Object_08C4624C_2> v)) {
    const float qz = q->z, qy = q->y, qx = q->x, qw = q->w;
    const float zz = hot::psp_mul(qz, qz), yy = hot::psp_mul(qy, qy), xx = hot::psp_mul(qx, qx);
    const float zw = hot::psp_mul(qz, qw), xw = hot::psp_mul(qx, qw), xy = hot::psp_mul(qx, qy);
    const float yw = hot::psp_mul(qy, qw), xz = hot::psp_mul(qx, qz), yz = hot::psp_mul(qy, qz);
    const float half = 0.5f;
    // half of the rotation matrix
    const float m11 = (half - zz) - xx;
    const float m00 = (half - yy) - zz;
    const float m10 = xy + zw;
    const float m20 = xz - yw;
    const float m21 = xw + yz;
    const float m22 = (half - xx) - yy;
    const float m01 = xy - zw;
    const float vx = v->f0;
    const float vy = v->f4;
    const float vz = v->z;
    float half_z = hot::psp_mul(vx, m20);
    const float z_from_y = hot::psp_mul(vy, m21);
    float half_x = hot::psp_mul(vx, m00);
    const float x_from_y = hot::psp_mul(vy, m01);
    float half_y = hot::psp_mul(vx, m10);
    const float y_from_y = hot::psp_mul(vy, m11);
    const float m02 = xz + yw;
    const float m12 = yz - xw;
    half_x = half_x + x_from_y;
    half_y = half_y + y_from_y;
    const float z_from_z = hot::psp_mul(vz, m22);
    const float x_from_z = hot::psp_mul(vz, m02);
    half_z = half_z + z_from_y;
    const float y_from_z = hot::psp_mul(vz, m12);
    half_x = half_x + x_from_z;
    half_z = half_z + z_from_z;
    half_y = half_y + y_from_z;
    out->x = half_x + half_x;
    out->f8 = half_z + half_z;
    out->y = half_y + half_y;
    out->w = v->w;
}

// Dot product of two 4-float vectors at a0 and a1: f0 = ((x0*y0 + x1*y1) + x2*y2) + x3*y3, summed in that order.
GT_FUNCTION(0x08C46324u, compute_dot_product4, Float, (Game &game, Ptr<Vector4> a, Ptr<Vector4> b)) {
    const float p0 = hot::psp_mul(a->x, b->x);
    const float p1 = hot::psp_mul(a->y, b->y);
    const float p2 = hot::psp_mul(a->z, b->z);
    const float p3 = hot::psp_mul(a->w, b->w);
    return ((p0 + p1) + p2) + p3;
}

GT_FUNCTION(0x08C46364u, func_08C46364, Float, (Game &game, Ptr<Vector4> a0, Ptr<Vector4> a1)) {
    return compute_dot_product4(game, a0, a1);
}

// The inverse of a 3x3 matrix (m0..m8 row-major), as its adjugate times 1 / determinant; a determinant of exactly 0 leaves the output untouched.
GT_FUNCTION(0x08C4636Cu, invert_matrix3, Void, (Game &game, Ptr<Object_08C4636C> out, Ptr<Object_08C4636C_1> in)) {
    const float m6 = in->m20;
    const float m3 = in->fC;
    const float m4 = in->f10;
    const float neg_m6 = -m6;
    const float m7 = in->m21;
    const float m2 = in->m02;
    const float m1 = in->m01;
    const float m5 = in->m12;
    const float m0 = in->m00;
    const float m8 = in->m22;
    const float m3_m7 = hot::psp_mul(m3, m7);
    const float m4_neg_m6 = hot::psp_mul(m4, neg_m6);
    const float m1_m6 = hot::psp_mul(m1, m6);
    const float m0_m7 = hot::psp_mul(m0, m7);
    const float m1_m3 = hot::psp_mul(m1, m3);
    const float m0_m4 = hot::psp_mul(m0, m4);
    // the six products of three elements, added one after another
    const float determinant = hot::psp_mul(m2, m4_neg_m6) + hot::psp_mul(m2, m3_m7) + hot::psp_mul(m5, m1_m6) - hot::psp_mul(m5, m0_m7) -
                              hot::psp_mul(m8, m1_m3) + hot::psp_mul(m8, m0_m4);
    const float cofactor0 = hot::psp_mul(m4, m8) - hot::psp_mul(m7, m5);
    const float cofactor1 = hot::psp_mul(m2, m7) - hot::psp_mul(m1, m8);
    const float cofactor2 = hot::psp_mul(m1, m5) - hot::psp_mul(m4, m2);
    const float cofactor3 = hot::psp_mul(m5, m6) - hot::psp_mul(m3, m8);
    const float cofactor4 = hot::psp_mul(m2, neg_m6) + hot::psp_mul(m0, m8);
    const float cofactor5 = hot::psp_mul(m2, m3) - hot::psp_mul(m0, m5);
    const float cofactor6 = m4_neg_m6 + m3_m7;
    const float cofactor7 = m1_m6 - m0_m7;
    const float cofactor8 = m0_m4 - hot::psp_mul(m3, m1);
    if (determinant == 0.0f) return;
    const float inverse = 1.0f / determinant;
    out->f20 = hot::psp_mul(inverse, cofactor8);
    out->m00 = hot::psp_mul(inverse, cofactor0);
    out->fC = hot::psp_mul(inverse, cofactor3);
    out->m20 = hot::psp_mul(inverse, cofactor6);
    out->m01 = hot::psp_mul(inverse, cofactor1);
    out->f10 = hot::psp_mul(inverse, cofactor4);
    out->m21 = hot::psp_mul(inverse, cofactor7);
    out->m02 = hot::psp_mul(inverse, cofactor2);
    out->m12 = hot::psp_mul(inverse, cofactor5);
}

GT_FUNCTION(0x08C464ACu, func_08C464AC, Void, (Game &game, Ptr<Object_08C4636C> out, Ptr<Object_08C4636C_1> in)) {
    invert_matrix3(game, out, in);
}

// func_08C464B4: a plain jump to 0x08C464AC.
GT_FUNCTION(0x08C464B4u, func_08C464B4, Void, (Game &game, Ptr<Object_08C4636C> out, Ptr<Object_08C4636C_1> in)) {
    func_08C464AC(game, out, in);
}

// Adds the three floats of `b` to `a`: a[i] += b[i] (a[0] first, then a[1], then a[2]).
GT_FUNCTION(0x08C46508u, add_to_vector3, Void, (Game &game, Ptr<Object_08BAE2B0> a, Ptr<Vector3> b)) {
    const float step_x = b->x;
    const float x = a->x;
    const float y = a->y;
    const float z = a->z;
    a->x = x + step_x;
    const float step_y = b->y;
    a->y = y + step_y;
    const float step_z = b->z;
    a->z = z + step_z;
}

// The larger of `first` and `second`, component by component, for three floats
GT_FUNCTION(0x08C4653Cu, get_componentwise_max, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 3u; ++i) {
        const float left = first[i];
        const float right = second[i];
        out[i] = right < left ? left : right;
    }
}

// get_componentwise_min: out[i] = first[i] < second[i] ? first[i] : second[i]; get_componentwise_max: out[i] = second[i] < first[i] ? first[i] : second[i].
GT_FUNCTION(0x08C46594u, get_componentwise_min, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 3u; ++i) {
        const float left = first[i];
        const float right = second[i];
        out[i] = left < right ? left : right;
    }
}

// `first` minus `second`, component by component, for four floats
GT_FUNCTION(0x08C46658u, subtract_vector4_2, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 4u; ++i) out[i] = first[i] - second[i];
}

// out = first + second, four components
GT_FUNCTION(0x08C4669Cu, add_vector4_2, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 4u; ++i) out[i] = first[i] + second[i];
}

// out[i] = *scale * vector[i], four components
GT_FUNCTION(0x08C466E0u, scale_vector4_2, Void, (Game &game, Ptr<float> out, Ptr<float> scale, Ptr<float> vector)) {
    const float factor = *scale;
    for (u32 i = 0; i < 4u; ++i) out[i] = hot::psp_mul(factor, vector[i]);
}

// out[i] = *scale * vector[i], three components
GT_FUNCTION(0x08C46718u, scale_vector3_2, Void, (Game &game, Ptr<float> out, Ptr<float> scale, Ptr<float> vector)) {
    const float factor = *scale;
    for (u32 i = 0; i < 3u; ++i) out[i] = hot::psp_mul(factor, vector[i]);
}

// 0x08C46744: scales the four floats at a1 by the float at factor's address into a0; f0 keeps the last factor read.
GT_FUNCTION(0x08C46744u, multiply_vector4_by_scalar, Void, (Game &game, Ptr<Vector4> out, Ptr<Vector4> in, Ptr<float> factor)) {
    const float scale = *factor;
    float scaled_component = hot::psp_mul(scale, in->x);
    out->x = scaled_component;
    float component = hot::psp_mul(scale, in->y);
    out->y = component;
    scaled_component = hot::psp_mul(scale, in->z);
    out->z = scaled_component;
    component = in->w;
    const float scaled_w = hot::psp_mul(scale, component);
    out->w = scaled_w;
}

// normalize_vector4(this, q): n = sqrt(func_08C46364(q)) (a float); the frame holds 1 / n and multiply_vector4_by_scalar(this, q, &frame) ends the function. v0 / v1 / f0 are
// that call's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08C4677Cu, normalize_vector4, Void, (Game &game, Ptr<Vector4> self, Ptr<Vector4> other)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    const float length = func_08C46364(game, other, other);
    const float root = std::sqrt(length);
    local_0 = 1.0f / root;
    multiply_vector4_by_scalar(game, self, other, &local_0);
}

GT_FUNCTION(0x08C467D4u, func_08C467D4, Word, (Game &, Ptr<Vector4> first)) {
    return first;
}

// set_transposed(this, other): when this == other the result matrix is built in a temporary (transpose_matrix3(&temp, other), nine words) and copied over this
// (four words at a time, then the last one); otherwise transpose_matrix3(this, other) writes it directly. v0 / leftover_word are the callee's when the arguments differ;
// when they are the same v0 = the last word copied and leftover_word = the sixth word of the temporary.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): this == other, the whole temporary-and-copy path (the `bne` falls through into the call with a0 = sp
// from its delay slot; the loop copies four words per round for two rounds, then the ninth word). The routes only call it with two different matrices.
GT_FUNCTION(0x08C467DCu, set_transposed, Void, (Game &game, Ptr<Object_08C467DC> self, Ptr<float> other)) {
    GT_FRAME(0x40u);
    if (self != other) {
        transpose_matrix3(game, address_of(self->matrix), other);
        return;
    }
    transpose_matrix3(game, frame.at(0u), other);
    u32 source = frame.at(0u);
    Ptr<Object_08C467DC> destination = self;
    do {
        const u32 w0 = word(game, source);
        const u32 w1 = word(game, source + 4u);
        const u32 w2 = word(game, source + 8u);
        const u32 w3 = word(game, source + 0xCu);
        bits(destination->matrix) = w0;
        destination->w1 = w1;
        destination->w2 = w2;
        destination->w3 = w3;
        const u32 leftover_word = w1;
        source += 0x10u;
        ++destination;
    } while (source != frame.at(0x20u));
    const u32 last = word(game, source);
    bits(destination->matrix) = last;
}

// erase_list_node(out, list, it) -> out (a leaf): steps the iterator past it->+0xC: the list's count (+4) goes down; the
// next index n is the signed halfword at it->+8->+6. With a node c = it->+0xC, c->+6 = n, and when n is -1 the list's
// +2 becomes c's index (from list->+8->+0, 8-byte nodes); without one the list's +0 = n, and its +2 = n when n is -1.
// out = {+4: it->+4, +8: the node at index n (0 when n < 0), +0xC: c}.
GT_FUNCTION(0x08C46854u, erase_list_node, Void, (Game &game, Ptr<Object_08C46854> out, Ptr<Object_08C46854_1> list, Ptr<Object_08C46854_2> it)) {
    const u32 next = static_cast<u32>(static_cast<s32>(static_cast<s16>((it->node->f6))));
    const Ptr<Object_08C46854_current> current = it->current;
    list->count -= 1u;
    if (current != 0u) {
        current->next = next;
        if (next == 0xFFFFFFFFu) list->tail = static_cast<u32>(signed_of(current - list->f8->f0) >> 3);
    } else {
        list->head = next;
        if (next == 0xFFFFFFFFu) list->tail = next;
    }
    const u32 node = signed_of(next) < 0 ? 0u : list->f8->f0 + (next << 3);
    const u32 link = it->f4;
    out->fC = current;
    out->link = link;
    out->node = node;
}

// erase_large_list_node(out, list, it) -> out (a leaf): erase_list_node's iterator step for 0x54-byte nodes linked at +0x52: the
// list's count (+4) goes down; n = it->+8->+0x52; with a node c = it->+0xC, c->+0x52 = n and when n is -1 the list's +2
// becomes c's index ((c - list->+8->+0) / 4, divided exactly by 21 as the low word of the multiply by 0x3CF3CF3D); without
// one the list's +0 = n, and its +2 = n when n is -1. out = {+4: it->+4, +8: node n (0 when n < 0), +0xC: c}.
GT_FUNCTION(0x08C46CB0u, erase_large_list_node, Void, (Game &game, Ptr<Object_08C46CB0> out, Ptr<Object_08C46CB0_1> list, Ptr<Object_08C46CB0_2> it)) {
    const u32 next = static_cast<u32>(static_cast<s32>(static_cast<s16>((it->node->f52))));
    const Ptr<Object_08C46CB0_current> current = it->current;
    list->count -= 1u;
    if (current != 0u) {
        current->next = next;
        if (next == 0xFFFFFFFFu) {
            const u32 quarters = static_cast<u32>(signed_of(current - list->table->f0) >> 2);
            list->index = quarters * 0x3CF3CF3Du;
        }
    } else {
        list->next = next;
        if (next == 0xFFFFFFFFu) list->index = next;
    }
    const u32 node = signed_of(next) < 0 ? 0u : list->table->f0 + next * 0x54u;
    const u32 link = it->f4;
    out->current = current;
    out->link = link;
    out->f8 = node;
}

GT_FUNCTION(0x08C46D64u, func_08C46D64, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C46DA4u, func_08C46DA4, Void, (Game &game, Ptr<Object_08C46DA4> self, u32 value)) {
    self->fEE = static_cast<u16>(value);
}

GT_FUNCTION(0x08C46F94u, func_08C46F94, Void, (Game &, u32 cursor, Ptr<Object_08C46F94_1> last)) {
    while (cursor != last) cursor += 0x2u;
}

GT_FUNCTION(0x08C46FD4u, func_08C46FD4, Void, (Game &, u32 cursor, Ptr<Object_08C46F94_1> last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C47014u, func_08C47014, Void, (Game &, Ptr<Object_08AFD524> cursor, Ptr<Object_08C46E38_1> last)) {
    while (cursor != last) ++cursor;
}

GT_FUNCTION(0x08C47024u, func_08C47024, Void, (Game &, Ptr<Object_08B014BC_1> cursor, Ptr<Object_08C46F94_1> last)) {
    while (cursor != last) ++cursor;
}

GT_FUNCTION(0x08C47034u, copy_large_records, Word, (Game &game, Ptr<Object_08C46F94_1> begin, Ptr<Object_08C46F94_1> end, Ptr<Object_08B014BC_1> dest)) {
    // Copies the records of [begin, end) to `dest` — 0x54 bytes each, written as five groups of four words and the
    // word at +0x50 — skipping the stores while `dest` is null; returns the destination after the last record.
    for (u32 source = begin; source != end; source += 0x54u, ++dest) {
        if (dest == 0u) continue;
        for (u32 offset = 0u; offset != 0x50u; offset += 0x10u) {
            const u32 w0 = word(game, source + offset);
            const u32 w1 = word(game, source + offset + 4u);
            const u32 w2 = word(game, source + offset + 8u);
            const u32 w3 = word(game, source + offset + 0xCu);
            put(game, dest + offset, w0);
            put(game, dest + offset + 4u, w1);
            put(game, dest + offset + 8u, w2);
            put(game, dest + offset + 0xCu, w3);
        }
        dest->records[0u].f50 = word(game, source + 0x50u);
    }
    return dest;
}

GT_FUNCTION(0x08C470A4u, func_08C470A4, Void, (Game &, Ptr<Object_08C470A4> cursor, u32 last)) {
    while (cursor != last) ++cursor;
}

// Copies the 6-byte records from a0 up to a1 to the destination a2 (skipped when it is null), both advancing; v0 is the destination's end.
GT_FUNCTION(0x08C470B4u, copy_six_byte_records, Word, (Game &game, Ptr<Object_08C470B4> source, u32 end, Ptr<Object_08C470A4> destination)) {
    if (source != end) {
        do {
            const Ptr<Object_08C470B4> next = source + 6u;
            if (destination != 0u) {
                const u32 half_at_4 = source->f4;
                const u32 half_at_0 = source->f0;
                const u32 half_at_2 = source->f2;
                destination->f4 = half_at_4;
                destination->f0 = half_at_0;
                destination->f2 = half_at_2;
            }
            source = next;
            ++destination;
        } while (source != end);
    }
    return destination;
}

GT_FUNCTION(0x08C470F4u, func_08C470F4, Void, (Game &, Ptr<Object_08C470F4> cursor, u32 last)) {
    while (cursor != last) ++cursor;
}

// Copies the 8-byte records from value up to a1 to a2, four halfwords each; with a null destination the record is skipped but the
// destination still advances. v0 is the destination after the last record.
GT_FUNCTION(0x08C47104u, copy_eight_byte_records_2, Word, (Game &game, Ptr<Object_08C470F4> value, u32 end, Ptr<Object_08C470F4> destination)) {
    for (Ptr<Object_08C470F4> source = value; source != end; ++source) {
        if (destination != 0u) {
            const u16 h0 = source->f0;
            const u16 h1 = source->f2;
            const u16 h2 = source->f4;
            const u16 h3 = source->f6;
            destination->f0 = h0;
            destination->f2 = h1;
            destination->f4 = h2;
            destination->f6 = h3;
        }
        ++destination;
    }
    return destination;
}

// --- 0x08C47728 ---
// A vector of 6-byte elements (1.5 words: two halfwords and a halfword, copied with lwl/lwr): a0 = the vector
// (begin/end/capacity at +0/+4/+8), a1 = the insertion position, a2 = the element. With room it copies the last
// element over the end, shifts the tail right and stores the element; without, it reallocates at twice the count
// (or 1) and copies through 08C470B4 / 08C470A4. v0 is the value's first word in place, the new capacity in the
// grow path.
GT_FUNCTION(0x08C47728u, insert_six_byte_element, Void, (Game &game, Ptr<Object_08C47728> self, Ptr<Object_08C47728_1> position, Ptr<Object_08C47728_2> value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u16, local_8, 8u);
    const Ptr<Object_08C47728_end> end = self->end;
    if (end == self->capacity) {
        const Ptr<Object_08C470A4> begin = self->begin;
        const u32 count = static_cast<u32>(static_cast<s64>((static_cast<s32>((static_cast<s32>((end - begin))) >> 1))) * static_cast<s64>((-1431655765)));
        if (count == 0x2AAAAAAAu) throw_length_error(game, text_08CB4AD4);
        u32 length = 1u;
        u32 bytes = 6u;
        if (count != 0u) {
            length = count * 2u;
            bytes = length < count ? 0xFFFFFFFCu : 6u * length;  // the overflow arm allocates 0xFFFFFFFC
        }
        const Ptr<Object_08C470A4> buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
        const Ptr<Object_08C47728_middle> middle = copy_six_byte_records(game, pointer_cast<Object_08C470B4>(self->begin), position, buffer);
        if (middle != 0u) {
            middle->f4 = value->f4;
            middle->f0 = u16_at(game, value);
            middle->f2 = u16_at(game, value + 2u);
        }
        const Ptr<Object_08C47728_end> new_end = copy_six_byte_records(game, pointer_cast<Object_08C470B4>(position), self->end, address_of(middle->f6));
        func_08C470A4(game, self->begin, self->end);
        if (self->begin != 0u) gt_libc_free(game, self->begin);
        self->capacity = buffer + bytes;
        self->end = new_end;
        self->begin = buffer;
        return;
    }

    // Room left: the last element is copied over the end, then the tail moves right and the element goes in.
    if (end != 0u) {
        const Ptr<Object_08C47728_last> last = end - 6u;
        end->f4 = last->f4;
        end->f0 = last->f0;
        end->f2 = last->f2;
    }
    const Ptr<Object_08C47728_destination> destination = self->end - 6u;
    const u32 shifts = static_cast<u32>(static_cast<s64>((static_cast<s32>((static_cast<s32>((destination - position))) >> 1))) * static_cast<s64>((-1431655765)));
    self->end = self->end + 6u;  // the asm bumps the end before reading the value
    local_4 = value->f0;
    local_8 = value->f4;
    if (static_cast<s32>(shifts) > 0) {
        u32 source = destination;
        u32 target = destination;
        for (u32 moved = 0u; moved != shifts; moved += 1u) {
            source -= 6u;
            Ptr<Object_08C47728_destination>(target)->f0 = Ptr<Object_08C47728_destination>(source)->f0;
            Ptr<Object_08C47728_destination>(target)->f2 = Ptr<Object_08C47728_destination>(source)->f2;
            Ptr<Object_08C47728_destination>(target)->f4 = Ptr<Object_08C47728_destination>(source)->f4;
            target -= 6u;
        }
    }
    position->f0 = local_4;
    position->f4 = local_8;
}

// erase_small_list_node(out, state, args) -> out, after: state[1] (count) decremented; v = the halfword at args[2] + 4 is recorded (as state's halfword +0
// and, when v is -1, +2 when args[3] is null; else in the halfword args[3] + 4 and, when v is -1, the index (args[3] - *state[2]) / 6 in state's
// halfword +2); out = {+4: args[1], +8: *state[2] + 6 v (0 when v is negative), +12: args[3]}.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): args[3] set (the halfword args[3] + 4 and, for v == -1, the index (args[3] - *state[2]) / 6).
GT_FUNCTION(0x08C47DFCu, erase_small_list_node, Void, (Game &game, Ptr<Object_08C47DFC> out, Ptr<Object_08C47DFC_1> state, Ptr<Object_08C47DFC_2> args)) {
    const Ptr<Object_08C47DFC_source> source = args->source;
    const u32 count = state->count;
    const Ptr<Object_08C47DFC_end> end = args->end;
    const s32 value = source->f4;
    state->count = count - 1u;
    if (end == 0u) {
        state->index = static_cast<u32>(value);
        if (value == -1) state->f2 = static_cast<u32>(value);
    } else {
        end->next = static_cast<u32>(value);
        if (value == -1) {
            const u32 begin = state->table_pointer->f0;
            const s32 halves = static_cast<s32>(end - begin) >> 1;
            state->f2 = static_cast<u32>(halves) * 0xAAAAAAABu;
        }
    }
    u32 element = 0u;
    if (value >= 0) element = state->table_pointer->f0 + static_cast<u32>(value) * 6u;
    out->end = end;
    out->f4 = args->f4;
    out->element = element;
}

} // namespace gt::game
