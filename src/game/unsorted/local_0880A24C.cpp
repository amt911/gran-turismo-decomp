// Functions that share the helpers of this file.
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/modules.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 drop_string(Game &game, Frame &frame, u32 data, u32 empty, u32 release) {
    u32 result = 0u;
    const u32 representation = data - 0xCu;
    result = data;
    if (representation == empty) return result;
    const s32 remaining = static_cast<s32>((result = func_08B60804(game, data - 4u, 0xFFFFFFFFu)));
    if (remaining <= 0) return call_address(game, release, {representation, frame.at(0u)}).v0;
    return result;
}

struct HalfAngles {
    float s0, c0, s1, c1, s2, c2;
};

HalfAngles half_angles(Game &game, float f0, float second, float third, Frame &frame) {
    const float half = 0.5f;
    const float next_f0 = f0 * half;
    func_08B498AC(game, frame.at(0u), frame.at(4u), next_f0);
    const float next_f0_2 = second * half;
    func_08B498AC(game, frame.at(8u), frame.at(0xCu), next_f0_2);
    const float next_f0_3 = third * half;
    func_08B498AC(game, frame.at(0x10u), frame.at(0x14u), next_f0_3);
    return {float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)), float_at(game, frame.at(0xCu)),
            float_at(game, frame.at(0x10u)), float_at(game, frame.at(0x14u))};
}

void compose_angles(Game &game, u32 out, float f0_given, float f1_given, float f2_given, bool subtract_first, bool subtract_third, bool subtract_second, bool subtract_fourth) {
    Frame frame(game, 0x40u);
    const HalfAngles h = half_angles(game, f0_given, f1_given, f2_given, frame);
    const float f6 = h.s0 * h.c1;
    const float f5 = h.c1 * h.c0;
    const float f4 = h.s0 * h.s1;
    const float f1 = h.c0 * h.s1;
    const float f7 = h.c2 * f5;
    const float f3 = h.c2 * f1;
    const float f8 = f6 * h.s2;
    const float f9 = h.s2 * f4;
    const float f6b = f6 * h.c2;
    const float f1b = f1 * h.s2;
    const float f0 = h.c2 * f4;
    const float f2 = h.s2 * f5;
    put_float(game, out + 4u, subtract_first ? f3 - f8 : f3 + f8);
    put_float(game, out + 0xCu, subtract_second ? f7 - f9 : f7 + f9);
    put_float(game, out, subtract_third ? f6b - f1b : f6b + f1b);
    put_float(game, out + 8u, subtract_fourth ? f0 - f2 : f0 + f2);
}

// 0x0880A330: constructor (a0 = the object): base constructor 0x08A02B98, vtables 0x08CB9C78 / 0x08CB9ED0, a 28-byte member from 0x08B62344
// (zeroed words, 100.0 at +0x10 and +0x14, 1.0 at +0x18) kept in +0x118 and the one-time static at 0x08D74FE0 (guard 0x08B6441C /
// 0x08B64494, record at 0x08D74FE8 with vtable 0x08CBBCD0) linked into +0x11C.
u32 construct_with_member(Game &game, u32 self) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x20u);
    constexpr u32 kGuard = &g_08D74FE0;
    constexpr u32 kRecord = &g_08D74FE8;
    func_08A02B98(game, self);
    put(game, self, methods_08CB9C78);
    put(game, self + 0x38u, methods_08CB9ED0);
    const u32 member = static_cast<u32>(func_08B62344(game, 0x1Cu));
    put_float(game, member + 0x14u, 100.0f);
    put_float(game, member + 0x18u, 1.0f);
    put(game, member, 0u);
    put(game, member + 4u, 0u);
    put(game, member + 8u, 0u);
    put(game, member + 0xCu, 0u);
    put_float(game, member + 0x10u, 100.0f);
    put(game, self + 0x118u, member);
    answer = static_cast<u32>(s8_at(game, kGuard)); result = answer;
    if (answer == 0u) {
        if ((result = static_cast<u32>(func_08B6441C(game, kGuard))) != 0u) {
            put(game, kRecord, methods_08CBBCD0);
            result = static_cast<u32>(func_08B64494(game, kGuard));
        }
    }
    put(game, self + 0x11Cu, kRecord);
    return result;
}

// 0x0880A330: constructor (a0 = the object): base constructor 0x08A02B98, vtables 0x08CB9C78 / 0x08CB9ED0, a 28-byte member from 0x08B62344
// (zeroed words, 100.0 at +0x10 and +0x14, 1.0 at +0x18) kept in +0x118 and the one-time static at 0x08D74FE0 (guard 0x08B6441C /
// 0x08B64494, record at 0x08D74FE8 with vtable 0x08CBBCD0) linked into +0x11C.
void construct_with_member_void(Game &game, u32 self) {
    u32 answer = 0u;
    GT_FRAME(0x20u);
    constexpr u32 kGuard = &g_08D74FE0;
    constexpr u32 kRecord = &g_08D74FE8;
    func_08A02B98(game, self);
    put(game, self, methods_08CB9C78);
    put(game, self + 0x38u, methods_08CB9ED0);
    const u32 member = static_cast<u32>(func_08B62344(game, 0x1Cu));
    put_float(game, member + 0x14u, 100.0f);
    put_float(game, member + 0x18u, 1.0f);
    put(game, member, 0u);
    put(game, member + 4u, 0u);
    put(game, member + 8u, 0u);
    put(game, member + 0xCu, 0u);
    put_float(game, member + 0x10u, 100.0f);
    put(game, self + 0x118u, member);
    answer = static_cast<u32>(s8_at(game, kGuard));
    if (answer == 0u) {
        if (static_cast<u32>(func_08B6441C(game, kGuard)) != 0u) {
            put(game, kRecord, methods_08CBBCD0);
            func_08B64494(game, kGuard);
        }
    }
    put(game, self + 0x11Cu, kRecord);
}

// 0x088730B0: sets bit 2 of the flags at *(a0 + 0x5C) + 0x100 from on_word, clears the four words at +0x110, and stores the string a2 into the
// string member at +0x108 (0x08B35F60 length, 0x08B945C4 assign) or, when a2 is null or empty, resets it from the empty string
// (0x08B958A8) and drops the temporary (representation compared with 0x08D75298, freed by 0x08B93554).
void set_flag_and_text(Game &game, u32 self, u32 on_word, u32 text) {
    u32 answer = 0u;
    u32 kept_s0 = 0u;
    const u32 on = on_word & 0xFFu;
    Frame frame(game, 0x20u);
    constexpr u32 kEmpty = data_08D75298;
    const u32 settings = word(game, self + 0x5Cu);
    put(game, settings + 0x100u, (word(game, settings + 0x100u) & ~4u) | ((on & 1u) << 2));
    const u32 block = word(game, self + 0x5Cu);
    put(game, block + 0x110u, 0u);
    put(game, block + 0x110u + 0xCu, 0u);
    put(game, block + 0x110u + 4u, 0u);
    put(game, block + 0x110u + 8u, 0u);
    bool has_text = false;
    if (text != 0u) {
        answer = static_cast<u32>(s8_at(game, text));
        if (answer != 0u) {
            kept_s0 = word(game, self + 0x5Cu);
            has_text = true;
        }
    }
    if (has_text) {
        const u32 length = gt_libc_strlen(game, text);
        kept_s0 = kept_s0 + (0x108u);
        func_08B945C4(game, kept_s0, text, length);
    } else {
        const u32 member = word(game, self + 0x5Cu) + 0x108u;
        put(game, frame.at(4u), kEmpty + 0xCu);
        func_08B958A8(game, frame.at(4u), member);
        drop_string(game, frame, word(game, frame.at(4u)), kEmpty, 0x08B93554u);
    }
}

// 0x08891194: initialises the record a0: fields +0x1C = 1, +0x20 = 2 and zeros, then three entries (+0x2C / +0x38 / +0x5C zero, a member
// from 0x08B62344(8) prepared by 0x0888F3CC at +0x44, the constant 0x481907FF at +0x50, a zero byte at +0x68 + i) and the tail fields
// (+0x74 = 1, bytes +0x6B / +0x6C and word +0x70 zero). v0 = 1.
u32 init_entry_record(Game &game, u32 self) {
    constexpr u32 kConstant = 0x481907FFu;
    GT_FRAME(0x20u);
    put(game, self + 0x1Cu, 1u);
    put(game, self + 0x20u, 2u);
    put(game, self + 0x18u, 0u);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    for (u32 index = 0u; index != 3u; ++index) {
        const u32 entry = self + 4u * index;
        put(game, entry + 0x2Cu, 0u);
        put(game, entry + 0x38u, 0u);
        const u32 member = static_cast<u32>(func_08B62344(game, 8u));
        func_0888F3CC(game, member);
        put(game, entry + 0x44u, member);
        put(game, entry + 0x50u, kConstant);
        put(game, entry + 0x5Cu, 0u);
        put8(game, self + index + 0x68u, 0u);
    }
    put(game, self + 0x74u, 1u);
    put8(game, self + 0x6Bu, 0u);
    put8(game, self + 0x6Cu, 0u);
    put(game, self + 0x70u, 0u);
    return 1u;
}

// 0x08891194: initialises the record a0: fields +0x1C = 1, +0x20 = 2 and zeros, then three entries (+0x2C / +0x38 / +0x5C zero, a member
// from 0x08B62344(8) prepared by 0x0888F3CC at +0x44, the constant 0x481907FF at +0x50, a zero byte at +0x68 + i) and the tail fields
// (+0x74 = 1, bytes +0x6B / +0x6C and word +0x70 zero). v0 = 1.
void init_entry_record_void(Game &game, u32 self) {
    constexpr u32 kConstant = 0x481907FFu;
    GT_FRAME(0x20u);
    put(game, self + 0x1Cu, 1u);
    put(game, self + 0x20u, 2u);
    put(game, self + 0x18u, 0u);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    for (u32 index = 0u; index != 3u; ++index) {
        const u32 entry = self + 4u * index;
        put(game, entry + 0x2Cu, 0u);
        put(game, entry + 0x38u, 0u);
        const u32 member = static_cast<u32>(func_08B62344(game, 8u));
        func_0888F3CC(game, member);
        put(game, entry + 0x44u, member);
        put(game, entry + 0x50u, kConstant);
        put(game, entry + 0x5Cu, 0u);
        put8(game, self + index + 0x68u, 0u);
    }
    put(game, self + 0x74u, 1u);
    put8(game, self + 0x6Bu, 0u);
    put8(game, self + 0x6Cu, 0u);
    put(game, self + 0x70u, 0u);
}

// 0x088F4AB8: four rounds over the table at *(a0 + 4) (count word +0x404, 4-byte slots from the base): while the count + 0x10 is at most
// 0x100 the next slot is reserved (0x10 stored at slot + 4), 0x088F587C fills the entry at slot + 8 for (a1, round) and, when its float at
// +0x2C exceeds 0.01, the count is raised by the slot's halfword. v0 follows the last step as the asm leaves it.
void fill_table_entries(Game &game, u32 self, u32 argument_value) {
    u32 kept_s5 = 0u;
    u32 kept_s4 = 0u;
    u32 kept_s1 = 0u;
    float kept_f20 = 0.0f;
    GT_FRAME(0x30u);
    kept_s5 = 0x10u;
    kept_s4 = 4u;
    kept_s1 = 0u;
    kept_f20 = 0.01f;
    u32 table = word(game, self + 4u);
    for (;;) {
        u32 count = word(game, table + 0x404u);
        const u32 slot = table + (count << 2);
        count += 0x10u;
        const u32 entry = slot + 8u;
        if (count < 0x101u) {
            put(game, slot + 4u, kept_s5);
            if (entry != 0u) {
                func_088F587C(game, entry, argument_value, kept_s1);
                if (kept_f20 < float_at(game, entry + 0x2Cu)) {
                    const u32 current = word(game, self + 4u);
                    const u32 now = word(game, current + 0x404u);
                    const u32 address = (now << 2) + current;
                    put(game, current + 0x404u, now + u16_at(game, address + 4u));
                }
            }
        }
        kept_s1 = kept_s1 + (1u);
        if (kept_s1 == kept_s4) break;
        table = word(game, self + 4u);
    }
}

// 0x08931D70: updates the pair (a2, a3) kept at +8 / +0xC of a0 (-1, -1 = none): returns 0 for a request of (-1, -1), 1 when the pair is the
// stored one, and otherwise validates it with 0x089368DC (0 on failure), runs 0x08931B58, re-registers it (0x08936584) and returns 1 when
// the stored word pair at *(a0 + 4) is (-1, -1) and else whether 0x08931CA0 reports success.
u32 update_pair(Game &game, u32 self, u32 context, u32 first, u32 second) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    GT_FRAME(0x20u);
    if (first == 0xFFFFFFFFu) {
        if (second == 0xFFFFFFFFu) return 0u;
    }
    answer = word(game, self + 8u);
    if (answer == first) {
        answer_2 = word(game, self + 0xCu);
        const bool same = answer_2 == second;
        if (same) return 1u;
    }
    const u32 object = func_089363FC(game);
    const bool valid = func_089368DC(game, object, context, first, second) != 0u;
    if (!valid) return 0u;
    func_08931B58(game, self);
    const u32 target = func_089363FC(game);
    const u32 stored = word(game, self + 4u);
    func_08936584(game, target, context, first, second, stored);
    const u32 current = word(game, self + 4u);
    put(game, self + 8u, first);
    put(game, self + 0xCu, second);
    const u32 stored_first = word(game, current);
    const u32 stored_second = word(game, current + 4u);
    if (stored_first == 0xFFFFFFFFu) {
        const bool both = stored_second == 0xFFFFFFFFu;
        if (both) return 1u;
    }
    return func_08931CA0(game, self, context, stored_first, stored_second) != 0u ? 1u : 0u;
}

// 0x089CF9D4: walks backwards from the index kept at +0x198 over the entries the flags at +0x14C allow (bit 2 skips the check, bit 1 allows
// wrapping through 0x089CE124): for a1 accepted entries 0x089CF084 / 0x089CF978 decide, and the final index is applied with 0x089CE914;
// returns 0 when the index did not move and 1 otherwise.
u32 step_back_entries(Game &game, u32 self, u32 limit) {
    u32 kept_s2 = 0u;
    GT_FRAME(0x20u);
    kept_s2 = 0u;
    u32 index = word(game, self + 0x198u);
    u32 current = index;
    if (static_cast<s32>(limit) > 0) {
        u32 flags = word(game, self + 0x14Cu);
        for (;;) {
            index -= 1u;
            if ((flags & 4u) == 0u) {
                if (static_cast<s32>(index) < 0) {
                    if ((flags & 2u) == 0u) {
                        current = word(game, self + 0x198u);
                        index = 0u;
                        break;
                    }
                    index = func_089CE124(game, self) - 1u;
                }
                current = word(game, self + 0x198u);
                const bool same = index == current;
                if (same) return 0u;
            }
            const u32 accepted = func_089CF084(game, self, index);
            if (accepted != 0u) {
                const u32 confirmed = func_089CF978(game, self, index);
                if (confirmed == 0u) {
                    flags = word(game, self + 0x14Cu);
                    continue;
                }
            }
            kept_s2 = kept_s2 + (1u);
            if (limit == kept_s2) {
                current = word(game, self + 0x198u);
                break;
            }
            flags = word(game, self + 0x14Cu);
        }
    }
    if (index == current) {
        return 0u;
    } else {
        func_089CE914(game, self, index);
        return 1u;
    }
}

// 0x08A175B4: tears down the static at 0x08CF6240 (0x08B344E0 on the lock 0x08CF6250 first, 0x08B3457C last): when the object pointer is
// set it is cleared, the string at +0x08CF6244 is reset (0x08BEEF60, dropped), the handle at 0x08CF6248 is released (0x08A5B930), the object
// is shut down (0x08B0EA58) and its virtual +4 is called.
void tear_down_static(Game &game) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    constexpr u32 kPointer = &g_08CF6240;
    constexpr u32 kText = &g_08CF6244;
    gt_libc_page_heap_heap_lock(game, &g_08CF6250);
    const u32 object = word(game, kPointer);
    if (object != 0u) {
        put(game, kPointer, 0u);
        put(game, frame.at(4u), &g_08D74FDC);
        func_08BEEF60(game, frame.at(4u), kText);
        drop_string(game, frame, word(game, frame.at(4u)), &g_08D74FD0, 0x08B8542Cu);
        const u32 handle = word(game, kText + 4u);
        if (handle != 0u) gt_core_object_release_weak(game, handle);
        put(game, kText + 4u, 0u);
        func_08B0EA58(game, object);
        answer = word(game, object);
        kept_v1 = word(game, answer + 4u);
        call_address(game, kept_v1, {object});
    }
    gt_libc_page_heap_heap_unlock(game, &g_08CF6250);
}

// 0x08ACAC58: opens the object a1 for a0: a null object or a failed check (0x08ACA4BC) gives the error code 0x80001000; otherwise the
// steps 0x08ACA460, 0x08AD3F40 and 0x08ACA754 (a0, the context, a stack record) run and, when they succeed, the record is turned into a
// handle (platform::np_drm_set_licensee_key; an error goes through 0x08ACA144), registered at +4 (0x08B3412C) and linked into +0x22C (0x08ACAC0C, 0x08ACA3C8). v0 is the code.
u32 open_object(Game &game, u32 context, u32 object) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    u32 code = context;
    if (object == 0u) {
        code = 0x80001000u;
    } else {
        const bool missing = func_08ACA4BC(game, object) == 0u;
        if (missing) {
            code = 0x80001000u;
        } else {
            func_08ACA460(game, object);
            const u32 step = func_08AD3F40(game);
            code = func_08ACA754(game, context, step, &local_0);
            if (static_cast<s32>(code) >= 0) {
                const s32 handle = platform::np_drm_set_licensee_key(game, address_of(local_0));
                if (handle < 0) {
                    code = func_08ACA144(game, handle);
                } else {
                    const u32 registered = func_08B3412C(game);
                    put(game, object + 4u, registered);
                    code = func_08ACAC0C(game, object + 8u);
                    if (static_cast<s32>(code) >= 0) func_08ACA3C8(game, object + 0x22Cu, object + 8u);
                }
            }
        }
    }
    return code;
}

// 0x08ADE0E4: destructor-like unlink (a0 = the object, a1 = the delete flag): when bit 0 of the byte at +0x8F is set the object at +0x90 is
// notified (virtual +0x18 with a1 = 1 when a1 is set, then its field +4 is called with a0), the handles at +0x12 / +0x22 (halfwords, signed)
// are released (0x08ADC230 / 0x08ADA528), +0xC is cleared, 0x08AEB808 runs, the node is unlinked from its list and re-inserted after the
// sentinel at 0x08D40688 (0x08AEB82C last).
u32 destroy_node(Game &game, u32 self, u32 flag) {
    u32 answer_6 = 0u;
    u32 answer_5 = 0u;
    u32 answer_4 = 0u;
    u32 answer_3 = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    GT_FRAME(0x10u);
    answer = u8_at(game, self + 0x8Fu) & 1u;
    if (answer != 0u) {
        if (flag == 0u) {
            answer_3 = word(game, self + 0x90u);
        } else {
            low_word_before(game, word(game, self + 0x90u)); answer_2 = word(game, self + 0x90u); answer_3 = answer_2;
            kept_v1 = word(game, answer_2 + 0x18u);
            if (kept_v1 != 0u) {
                call_address(game, kept_v1, {self, 1u});
                answer_3 = word(game, self + 0x90u);
            }
        }
        answer_4 = word(game, answer_3 + 4u);
        if (answer_4 != 0u) call_pointer(game, answer_4, {self});
    }
    const u32 next_a0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x12u)))));
    if (static_cast<s32>(next_a0) >= 0) func_08ADC230(game, next_a0);
    const u32 next_a0_2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x22u)))));
    if (static_cast<s32>(next_a0_2) >= 0) func_08ADA528(game, next_a0_2);
    put(game, self + 0xCu, 0u);
    func_08AEB808(game);
    const u32 next = word(game, self);
    constexpr u32 kSentinel = &g_08D40688;
    if (next != self) {
        answer_5 = word(game, self + 4u);
        put(game, next + 4u, answer_5);
        const u32 previous = word(game, self + 4u);
        kept_v1 = previous;
        put(game, self + 4u, self);
        put(game, previous, next);
        put(game, self, self);
    }
    const u32 head = word(game, kSentinel);
    kept_v1 = head;
    put(game, self + 4u, kSentinel);
    put(game, head + 4u, self);
    answer_6 = word(game, self + 4u);
    put(game, self, head);
    put(game, answer_6, self);
    return func_08AEB82C(game);
}

// 0x08BB191C: sift-up of a heap of word pointers (a0 = array, a1 = the hole index, a2 = the root index, a3 = the value, t0 = the compare
// function): while the hole is below the root and compare(parent, value) holds, the parent moves down; the value is stored at the final
// slot.
void heap_sift_up(Game &game, u32 array, u32 hole_start, u32 root, u32 value, u32 compare) {
    GT_FRAME(0x20u);
    const u32 adjusted = (hole_start - 1u) + ((hole_start - 1u) >> 31);
    u32 slot = array + (hole_start << 2);
    u32 parent = static_cast<u32>(static_cast<s32>(adjusted) >> 1);
    u32 hole = hole_start;
    if (static_cast<s32>(root) < static_cast<s32>(hole_start)) {
        low_word_before(game, parent << 2);
        for (;;) {
            slot = array + (parent << 2);
            const u32 verdict = call_address(game, compare, {word(game, slot), value}).v0;
            const u32 before = parent - 1u;
            const u32 hole_address = (hole << 2) + array;
            const u32 next_parent = static_cast<u32>(static_cast<s32>(before + (before >> 31)) >> 1);
            if (verdict == 0u) {
                slot = array + (hole << 2);
                break;
            }
            const u32 moved = word(game, slot);
            const bool continue_up = static_cast<s32>(root) < static_cast<s32>(parent);
            hole = parent;
            put(game, hole_address, moved);
            if (!continue_up) break;
            parent = next_parent;
        }
    }
    put(game, slot, value);
}

// 0x08843978: for a count a2 > 0 copies a 0x88-byte block: the object behind the handle slot of 0x088435A8 (null message 0x08C9C7CC) is
// asked for the destination (0x08843404), the slot released (0x08A5B9EC), the same is done for the source with a3, and the block is copied
// 16 bytes at a time with the last eight bytes at +0x80. v0 = the source word at +0x84.
void copy_block(Game &game, u32 a1, u32 count, u32 holder) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) <= 0) return;
    GT_LOCAL(u32, first_slot, 4u);
    func_088435A8(game, &first_slot, a1);
    u32 object = first_slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 destination = func_08843404(game, object);
    gt_core_holder_destroy(game, &first_slot);
    func_088435A8(game, &local_0, holder);
    object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    u32 source = func_08843404(game, object);
    gt_core_holder_destroy(game, &local_0);
    u32 to = destination;
    const u32 end = source + 0x80u;
    do {
        const u32 w0 = word(game, source);
        const u32 w1 = word(game, source + 4u);
        const u32 w2 = word(game, source + 8u);
        const u32 w3 = word(game, source + 0xCu);
        put(game, to, w0);
        source += 0x10u;
        to += 0x10u;
        put(game, to - 0xCu, w1);
        put(game, to - 8u, w2);
        put(game, to - 4u, w3);
    } while (source != end);
    const u32 last_high = word(game, source + 4u);
    const u32 last_low = word(game, source);
    put(game, to + 4u, last_high);
    put(game, to, last_low);
}

} // namespace

// func_0880A330 with other constants:
GT_FUNCTION(0x0880A24Cu, func_0880A24C, Word, (Game &game, Ptr<Object_08809BB0> self)) {
    return construct_with_member(game, self);
}

GT_FUNCTION(0x0880A330u, func_0880A330, Void, (Game &game, Ptr<Object_08809BB0> self)) {
    construct_with_member_void(game, self);
}

GT_FUNCTION(0x08843978u, MRaceBuildParameter_deepCopy, Void, (Game &game, u32, u32 a1, u32 count, u32 holder)) {
    copy_block(game, a1, count, holder);
}

GT_FUNCTION(0x088730B0u, func_088730B0, Void, (Game &game, Ptr<Object_08872150> self, u32 on_word, u32 text)) {
    set_flag_and_text(game, self, on_word, text);
}

GT_FUNCTION(0x08891194u, func_08891194, Void, (Game &game, Ptr<Object_08891194> self)) {
    init_entry_record_void(game, self);
}

// func_08891194 with other constants:
GT_FUNCTION(0x088912D4u, func_088912D4, Word, (Game &game, Ptr<Object_088912D4> self)) {
    return init_entry_record(game, self);
}

GT_FUNCTION(0x088F4AB8u, func_088F4AB8, Void, (Game &game, Ptr<Object_088F4AB8> self, Ptr<Car> argument_value)) {
    fill_table_entries(game, self, argument_value);
}

GT_FUNCTION(0x08931D70u, func_08931D70, Word, (Game &game, Ptr<Object_08838DA8> self, u32 context, u32 first, u32 second)) {
    return update_pair(game, self, context, first, second);
}

GT_FUNCTION(0x089CF9D4u, func_089CF9D4, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 limit)) {
    return step_back_entries(game, self, limit);
}

GT_FUNCTION(0x08A175B4u, func_08A175B4, Void, (Game &game)) {
    tear_down_static(game);
}

GT_FUNCTION(0x08ACAC58u, func_08ACAC58, Word, (Game &game, u32 context, Ptr<Object_08ACA460> object)) {
    return open_object(game, context, object);
}

GT_FUNCTION(0x08ADE0E4u, func_08ADE0E4, Word, (Game &game, Ptr<Object_08ADDF88> self, u32 flag)) {
    return destroy_node(game, self, flag);
}

GT_FUNCTION(0x08B4CA94u, func_08B4CA94, Void, (Game &game, Ptr<Vector4> out, float f0_given, float f1_given, float f2_given)) {
    compose_angles(game, out, f0_given, f1_given, f2_given, true, true, false, false);
}

GT_FUNCTION(0x08B4CD24u, func_08B4CD24, Void, (Game &game, Ptr<Vector4> out, float f0_given, float f1_given, float f2_given)) {
    compose_angles(game, out, f0_given, f1_given, f2_given, true, false, true, false);
}

GT_FUNCTION(0x08BB191Cu, func_08BB191C, Void, (Game &game, Ptr<Object_08BB191C> array, u32 hole_start, u32 root, u32 value, u32 compare)) {
    heap_sift_up(game, array, hole_start, root, value, compare);
}

} // namespace gt::game
