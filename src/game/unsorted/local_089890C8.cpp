// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08C47208 / 0x08C47338: the search over an array of words that unrolls by four: the first element in [a0, a1) equal to the
// word a2 points at (its address), else a1. A range of less than four elements is looked at by its element count, so a count
// of 0 or less answers a1 without reading a2.
u32 find_unrolled(Game &game, u32 first, u32 last, u32 value_address) {
    const s32 blocks = static_cast<s32>(last - first) >> 4;
    u32 cursor = first;
    if (blocks > 0) {
        const u32 value = word(game, value_address);
        for (s32 block = 0; block < blocks; ++block) {
            for (u32 lane = 0u; lane < 4u; ++lane) {
                if (word(game, cursor) == value) {
                    return cursor;
                }
                cursor += 4u;
            }
        }
    }
    const s32 remaining = static_cast<s32>(last - cursor) >> 2;
    if (remaining >= 1 && remaining <= 3) {
        const u32 value = word(game, value_address);
        for (s32 index = 0; index < remaining; ++index) {
            if (word(game, cursor) == value) {
                return cursor;
            }
            cursor += 4u;
        }
    }
    return last;
}

struct HintInsert {
    u32 insert_unique;   // (tree, key)
    u32 insert_at;       // (tree, x, y, key)
};

s32 string_order(Game &game, u32 left, u32 right) {
    const u32 left_length = word(game, left - 0xCu);
    const u32 right_length = word(game, right - 0xCu);
    const u32 shorter = right_length < left_length ? right_length : left_length;
    const u32 result = gt_libc_memcmp(game, left, right, shorter);
    return static_cast<s32>(result != 0u ? result : left_length - right_length);
}

u32 insert_with_hint(Game &game, u32 tree, u32 position, u32 key, const HintInsert &callees) {
    const auto insert_unique = [&]() { return call_address(game, callees.insert_unique, {tree, key}).v0; };
    const auto insert_at = [&](u32 x, u32 y) { return call_address(game, callees.insert_at, {tree, x, y, key}).v0; };
    if (position == tree + 4u) {
        if (word(game, tree + 0x14u) != 0u) {
            const u32 last = word(game, tree + 0x10u);
            if (string_order(game, word(game, last + 0x10u), word(game, key)) < 0) return insert_at(0u, last);
        }
        return insert_unique();
    }
    if (string_order(game, word(game, key), word(game, position + 0x10u)) < 0) {
        if (position == word(game, tree + 0xCu)) return insert_at(position, position);
        const u32 before = func_08B5F174(game, position);
        if (string_order(game, word(game, before + 0x10u), word(game, key)) >= 0) return insert_unique();
        if (word(game, before + 0xCu) != 0u) return insert_at(position, position);
        return insert_at(0u, before);
    }
    if (string_order(game, word(game, position + 0x10u), word(game, key)) >= 0) return position;
    if (word(game, tree + 0x10u) == position) return insert_at(0u, position);
    const u32 after = func_08B5F100(game, position);
    if (string_order(game, word(game, key), word(game, after + 0x10u)) >= 0) return insert_unique();
    if (word(game, position + 0xCu) != 0u) return insert_at(after, after);
    return insert_at(0u, position);
}

struct StaticRow {
    u32 entry;
    u32 name;
    u32 pair_source;
};

struct StaticInit {
    u32 frame_size;
    u32 s0;
    u32 s1;
    bool s0_before_first_call;
    u32 object;
    u32 name;
    u32 size;
    u32 first_a3;
    u32 first_t0;
    u32 first_t1;
    u32 second_a2;
    u32 second_a3;
    u32 row_callee;
    const StaticRow *rows;
    u32 row_count;
};

u32 static_init(Game &game, u32 argument0, u32 argument1, const StaticInit &init) {
    u32 result = 0u;
    u32 kept_s0 = 0u;
    Frame frame(game, init.frame_size);
    if (argument0 != 1u) return 1u;
    if (init.s0_before_first_call) kept_s0 = init.s0;
    if (argument1 != 0xFFFFu) return 0xFFFFu;
    func_08A92114(game, init.object + 0x10u, init.name, init.size, init.first_a3, init.first_t0, init.first_t1);
    kept_s0 = init.s0;
    result = func_0897D534(game, init.object, init.name, init.second_a2, init.second_a3);
    for (u32 row = 0u; row < init.row_count; ++row) {
        const StaticRow &entry = init.rows[row];
        const u32 pair_value = frame.at((init.row_count - 1u - row) * 8u);
        const u32 low = word(game, entry.pair_source);
        const u32 high = word(game, entry.pair_source + 4u);
        put(game, pair_value, low);
        put(game, pair_value + 4u, high);
        result = call_address(game, init.row_callee, {entry.entry, entry.name, pair_value, init.object, low, high}).v0;
    }
    return result;
}

const StaticRow kRows089890C8[] = {{0x08CF433Cu, 0x08CA397Cu, 0x08C8C0F0u}, {0x08CF432Cu, 0x08CA3990u, 0x08C8C0E8u},
                                   {0x08CF431Cu, 0x08CA3994u, 0x08C8C0E0u}, {0x08CF430Cu, 0x08CA399Cu, 0x08C8C0D8u},
                                   {0x08CF42FCu, 0x08CA39A4u, 0x08C8C0D0u}};

const StaticRow kRows089CA7B0[] = {{0x08CF4F2Cu, 0x08CA66A8u, 0x08C8CCB8u}, {0x08CF4F1Cu, 0x08CA66B0u, 0x08C8CCB0u},
                                   {0x08CF4F0Cu, 0x08CA66BCu, 0x08C8CCA8u}, {0x08CF4EFCu, 0x08CA66CCu, 0x08C8CCA0u},
                                   {0x08CF4EECu, 0x08CA66D8u, 0x08C8CC98u}};

const StaticRow kRows0899D690[] = {{0x08CF4784u, 0x08CA48ACu, 0x08C8C4A4u}, {0x08CF4774u, 0x08CA48B8u, 0x08C8C49Cu},
                                   {0x08CF4764u, 0x08CA48CCu, 0x08C8C494u}, {0x08CF4754u, 0x08CA48DCu, 0x08C8C48Cu},
                                   {0x08CF4744u, 0x08CA48E4u, 0x08C8C484u}, {0x08CF4734u, 0x08CA48E8u, 0x08C8C47Cu},
                                   {0x08CF4724u, 0x08CA48ECu, 0x08C8C474u}, {0x08CF4714u, 0x08CA48F4u, 0x08C8C46Cu}};

const StaticRow kRows089F63BC[] = {{0x08CF5A6Cu, 0x08CA8378u, 0x08C8D9D4u}, {0x08CF5A5Cu, 0x08CA8380u, 0x08C8D9CCu},
                                   {0x08CF5A4Cu, 0x08CA838Cu, 0x08C8D9C4u}, {0x08CF5A3Cu, 0x08CA8398u, 0x08C8D9BCu},
                                   {0x08CF5A2Cu, 0x08CA83A0u, 0x08C8D9B4u}, {0x08CF5A1Cu, 0x08CA83A8u, 0x08C8D9ACu},
                                   {0x08CF5A0Cu, 0x08CA83B4u, 0x08C8D9A4u}, {0x08CF59FCu, 0x08CA83B8u, 0x08C8D99Cu}};

} // namespace

GT_FUNCTION(0x089890C8u, func_089890C8, Word, (Game &game, u32 a0, u32 a1)) {
    static const StaticInit init{0x40u, 0x08CA0000u, 0x08CF0000u, true, 0x08CF42D0u, 0x08CA3970u, 0x200u, 0x08988EECu,
                                 0x0898A0C0u, 0x08988F10u, 0x0898AB10u, 0x0898AACCu, 0x08BEFD08u, kRows089890C8, 5u};
    return static_init(game, a0, a1, init);
}

GT_FUNCTION(0x0899D690u, func_0899D690, Word, (Game &game, u32 a0, u32 a1)) {
    static const StaticInit init{0x50u, 0x08CF0000u, 0x08CA0000u, false, 0x08CF46E8u, 0x08CA48A0u, 0x170u, 0x0899D014u,
                                 0x0899E65Cu, 0x0899D038u, 0x0899E22Cu, 0x0899E1E8u, 0x08BF40C0u, kRows0899D690, 8u};
    return static_init(game, a0, a1, init);
}

GT_FUNCTION(0x089CA7B0u, func_089CA7B0, Word, (Game &game, u32 a0, u32 a1)) {
    static const StaticInit init{0x40u, 0x08CA0000u, 0x08CF0000u, true, 0x08CF4EC0u, 0x08CA66A0u, 0x170u, 0x089CA6D4u,
                                 0x089CAF80u, 0x089CA6F8u, 0x089CB144u, 0x089CB100u, 0x08C01DC0u, kRows089CA7B0, 5u};
    return static_init(game, a0, a1, init);
}

GT_FUNCTION(0x089F63BCu, func_089F63BC, Word, (Game &game, u32 a0, u32 a1)) {
    static const StaticInit init{0x50u, 0x08CF0000u, 0x08CB0000u, false, 0x08CF59D0u, 0x08CA836Cu, 0xA0u, 0x089F60F8u,
                                 0x089F7534u, 0x089F611Cu, 0x089F7098u, 0x089F6F30u, 0x08C0B584u, kRows089F63BC, 8u};
    return static_init(game, a0, a1, init);
}

GT_FUNCTION(0x08B94A58u, func_08B94A58, Word, (Game &game, Ptr<Object_0896BF44> a0, Ptr<Object_08B5F174> a1, Ptr<Object_08B94A58_2> a2)) {
    const HintInsert & callees = {0x08B948FCu, 0x08B947FCu};
    Frame frame(game, 0x60u);
    return insert_with_hint(game, a0, a1, a2, callees);
}

GT_FUNCTION(0x08C47208u, func_08C47208, Word, (Game &game, Ptr<u32> first, u32 last, u32 value_address)) {
    return find_unrolled(game, first, last, value_address);
}

GT_FUNCTION(0x08C47338u, func_08C47338, Word, (Game &game, Ptr<u32> first, u32 last, u32 value_address)) {
    return find_unrolled(game, first, last, value_address);
}

} // namespace gt::game
