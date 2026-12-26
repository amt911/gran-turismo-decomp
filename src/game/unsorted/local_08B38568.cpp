// Functions that share the helpers of this file.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void string_push_back(Game &game, u32 out, u32 character) {
    u32 data = word(game, out);
    u32 size = word(game, data - 0xCu);
    const u32 grown = size + 1u;
    if (word(game, data - 0x8u) < grown || signed_of(word(game, data - 4u)) > 0) {
        func_08C75840(game, out, grown);
        data = word(game, out);
        size = word(game, data - 0xCu);
    }
    put8(game, data + size, static_cast<u8>(character));
    const u32 terminator = u8_at(game, 0x08CDBE28u);
    const u32 base = word(game, out);
    put(game, base - 0xCu, grown);
    put(game, base - 4u, 0u);
    put8(game, base + grown, static_cast<u8>(terminator));
}

u32 call_own_slot(Game &game, u32 object, u32 offset) {
    const u32 table = word(game, object);
    const u32 function = word(game, table + offset);
    return call_pointer(game, function, {object}).v0;
}

void vector_push_pair(Game &game, u32 vector, u32 first, u32 second, u32 scratch) {
    put(game, scratch, first);
    put(game, scratch + 4u, second);
    const u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        func_08C4F48C(game, vector, end, scratch);
        return;
    }
    if (end != 0u) {
        put(game, end, first);
        put(game, end + 4u, second);
        put(game, vector + 4u, word(game, vector + 4u) + 8u);
    } else {
        put(game, vector + 4u, 8u);
    }
}

void release_slot(Game &game, u32 slot) {
    const u32 object = word(game, slot);
    if (object == 0u) return;
    const u32 count = word(game, object + 4u) - 1u;
    put(game, object + 4u, count);
    if (count == 0u) call_own_slot(game, object, 0x4u);
}

void acquire_slot(Runtime &rt, u32 slot) {
    const u32 object = word(rt, slot);
    if (object != 0u) put(rt, object + 4u, word(rt, object + 4u) + 1u);
}

} // namespace

// 0x08B38568 (a0 = object, a1 = source): builds the object's function table. The frame's two temporaries (sp+0 and
// sp+8, each {vtable, intrusive pointer}) and the third at sp+0x18 are set up, 08B39804(sp+8, sp+0x10, source) fills
// them, and a null sp+0xC takes the 08B3A3D0(0x08CB5568) error path with v0 = 0. Otherwise the table at object+4 gets
// (08B37B44(sp+8) + 2) zeroed words, object+8 / +0xC are two 08B37B34(object) answers handed to 08B38160, the sp+0xC
// pointer moves to sp+4's object with an acquire after its release, sp+0's object takes its vtable 0x08CDA8F8 and
// releases sp+4, and the 0x10-byte result is allocated: +0xC = 08B3D4B8(object), +8 = the entry count of the
// object+0x14 list (16 bytes each), +4 = 8-byte records (word = the entry's +0xC, byte +4 = the entry's +8, the
// entry's +9 cleared). Both temporaries are released through their vtable 0x08CDA8F8 and v0 = the result.
GT_FUNCTION(0x08B38568u, func_08B38568, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x50u);

    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x10u), word(game, self));
    put(game, frame.at(0x1Cu), 0x08CDA8E8u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x20u), 0u);
    func_08B39804(game, frame.at(0x8u), frame.at(0x10u), source);
    if (word(game, frame.at(0xCu)) == 0u) {
        func_08B3A3D0(game, 0x08CB5568u);
        put(game, frame.at(0x8u), 0x08CDA8F8u);
        release_slot(game, frame.at(0xCu));
        put(game, frame.at(0x1Cu), 0x08CDA8F8u);
        release_slot(game, frame.at(0x20u));
        return 0u;
    }
    const u32 words = func_08B37B44(game, frame.at(0x8u)) + 2u;
    put(game, self + 4u, static_cast<u32>(func_08B6461C(game, words << 2)));
    if (static_cast<s32>(words) > 0) {
        for (u32 index = 0u; index < words; ++index) put(game, word(game, self + 4u) + index * 4u, 0u);
    }
    put(game, self + 8u, func_08B37B34(game, self));
    const u32 second = func_08B37B34(game, self);
    put(game, self + 0xCu, second);
    func_08B38160(game, self, frame.at(0x8u), word(game, self + 8u), second);

    put(game, frame.at(0u), 0x08CDA908u);
    put(game, frame.at(0x4u), 0u);  // 088B38654: the first temporary's pointer is emptied
    release_slot(game, frame.at(0xCu));
    put(game, frame.at(0xCu), word(game, frame.at(0x4u)));
    acquire_slot(game, frame.at(0xCu));
    put(game, frame.at(0u), 0x08CDA8F8u);
    release_slot(game, frame.at(0x4u));

    const u32 result = func_08B3D4B8(game, self);
    func_08B3846C(game, self);
    const u32 made = static_cast<u32>(func_08B62344(game, 0x10u));
    func_08B37710(game, made);
    const u32 list = self + 0x14u;
    put(game, made + 0xCu, result);
    put(game, made + 8u, static_cast<u32>(static_cast<s32>(word(game, list + 4u) - word(game, list)) >> 4));
    const s32 entries = static_cast<s32>(word(game, list + 4u) - word(game, list)) >> 4;
    if (entries != 0) {
        const u32 records = static_cast<u32>(func_08B6461C(game, static_cast<u32>(entries) << 3));
        for (u32 index = 0u; index < static_cast<u32>(entries); ++index) {
            put(game, records + index * 8u, 0u);
            put8(game, records + index * 8u + 4u, 0u);
        }
        put(game, made + 4u, records);
        for (u32 index = 0u; index < static_cast<u32>(entries); ++index) {
            const u32 from = word(game, list) + index * 0x10u;
            const u32 to = word(game, made + 4u) + index * 8u;
            put8(game, to + 4u, u8_at(game, from + 8u));
            put(game, to, word(game, from + 0xCu));
            put8(game, from + 9u, 0u);
        }
    }
    put(game, frame.at(0x8u), 0x08CDA8F8u);
    release_slot(game, frame.at(0xCu));
    put(game, frame.at(0x1Cu), 0x08CDA8F8u);
    release_slot(game, frame.at(0x20u));
    return made;
}

// 0x08B38E74 (a0 = text state): takes the first token from 08B38938; '^' picks the "true" flag and reads the next
// token, ']' is the invalid-start error message 0x08CB55CC, and end of text the 0x08CB55B0 one. Otherwise a 0x18-byte
// result (vtable 0x08CD93D8, +0x14 = the flag) is allocated and the loop reads a token: a plain token pushes
// {previous, previous}; '-' followed by ']' pushes {previous, previous} and {0x2D, 0x2D} and ends the parse; '-' followed
// by anything else pushes {previous, token} and reads on. A ']' token ends the parse, end of text errors through the
// result's slot 4. Success releases the owner at text state +0x10, stores the result at +0x10 and returns 0 (v0 = v1 = 0).
GT_FUNCTION(0x08B38E74u, func_08B38E74, Word, (Game &game, u32 text)) {
    Frame frame(game, 0x40u);

    u32 previous = func_08B38938(game, text);
    if (previous == 0xFFFFFFFFu) {
        {
            const u32 answer = func_08B388D4(game, 0x08CB55B0u);
            return answer;
        }
    }
    u32 flag = 1u;  // s3: 1 unless the text starts with '^'
    if (previous == 0x5Eu) {
        flag = 0u;
        previous = func_08B38938(game, text);
        if (previous == 0xFFFFFFFFu) {
            {
                const u32 answer = func_08B388D4(game, 0x08CB55B0u);
                return answer;
            }
        }
    }
    if (previous == 0x5Du) {  // ']'
        {
            const u32 answer = func_08B388D4(game, 0x08CB55CCu);
            return answer;
        }
    }
    const u32 made = static_cast<u32>(func_08B62344(game, 0x18u));
    const u32 vector = made + 8u;
    put(game, made, 0x08CD93D8u);
    put(game, made + 4u, 0u);
    put(game, made + 8u, 0u);
    put(game, made + 0xCu, 0u);
    put(game, made + 0x10u, 0u);
    put8(game, made + 0x14u, flag);
    if (previous == 0xFFFFFFFFu) {  // unreachable, the branch exists in the original: 08B38F18
        call_own_slot(game, made, 0x4u);
        {
            const u32 answer = func_08B388D4(game, 0x08CB55B0u);
            return answer;
        }
    }
    for (;;) {
        u32 current = func_08B38938(game, text);
        if (current == 0xFFFFFFFFu) {  // 08B39090
            call_own_slot(game, made, 0x4u);
            {
                const u32 answer = func_08B388D4(game, 0x08CB55B0u);
                return answer;
            }
        }
        if (current != 0x2Du) {  // not '-'
            vector_push_pair(game, vector, previous, previous, frame.at(0x0u));
        } else {
            const u32 after = func_08B38938(game, text);
            if (after == 0xFFFFFFFFu) {  // 08B390B4, through the result's slot 4
                call_own_slot(game, made, 0x4u);
                {
                    const u32 answer = func_08B388D4(game, 0x08CB55B0u);
                    return answer;
                }
            }
            if (after == 0x5Du) {  // ']': the second pair closes the parse
                vector_push_pair(game, vector, previous, previous, frame.at(0x18u));
                vector_push_pair(game, vector, 0x2Du, 0x2Du, frame.at(0x10u));
                break;  // 08B38FD0 / 08B38FE0 go straight to the success path 08B390DC
            }
            vector_push_pair(game, vector, previous, after, frame.at(0x8u));
            current = func_08B38938(game, text);  // 08B39024
        }
        if (current == 0x5Du) break;
        if (current == 0xFFFFFFFFu) {
            call_own_slot(game, made, 0x4u);
            {
                const u32 answer = func_08B388D4(game, 0x08CB55B0u);
                return answer;
            }
        }
        previous = current;
    }
    // success path 08B390DC
    const u32 slot = text + 0xCu;
    const u32 old = word(game, slot + 4u);
    if (old != 0u) {
        const u32 count = word(game, old + 4u) - 1u;
        put(game, old + 4u, count);
        if (count == 0u) call_own_slot(game, old, 0x4u);
    }
    put(game, slot + 4u, made);
    put(game, made + 4u, word(game, made + 4u) + 1u);
    return 0u;
}

// 0x08B5C4B0 (a0 = output string wrapper, a1 = record): writes the shared empty string to out[0] and builds
// "name0=value0;name1=value1;..." from the six-entry name table *(*(record)+0x10) and the static name list at
// *(0x08C95ED8). A null first name appends a single '*' at the current size instead; a zero second name appends the
// first name alone; the loop compares the table's adjacent names and, when all five pairs match, appends the first
// name alone too. Every append is 0x08C75AF8(out, text, length) after 0x08B35F60(text). v0 = out on every path.
GT_FUNCTION(0x08B5C4B0u, func_08B5C4B0, Word, (Game &game, u32 out, u32 record)) {
    Frame frame(game, 0x30u);

    const u32 descriptor = word(game, record);
    const u32 names = word(game, descriptor + 0x10u);
    put(game, out, 0x08D77498u + 0xCu);  // the shared empty string's data (its header starts at 0x08D77498)
    const u32 first = word(game, names);
    if (first == 0u) {
        func_08C74FAC(game, out, 0u, word(game, 0x08D77498u), 1u, 0x2Au);
        return out;
    }
    bool differing = false;
    u32 matched = 0u;
    if (word(game, names + 4u) != 0u) {
        u32 entry = names;
        for (;;) {
            const u32 compared = gt_libc_strcmp(game, word(game, entry), word(game, entry + 4u));
            ++matched;
            if (compared != 0u) {
                differing = true;
                break;
            }
            if (matched == 5u) break;
            entry += 4u;
        }
    }
    if (!differing) {
        const u32 length = gt_libc_strlen(game, first);
        func_08C74DD8(game, out, first, length);
        return out;
    }
    func_08C75840(game, out, 0x80u);
    const u32 static_names = word(game, 0x08C95ED8u);
    {
        const u32 name = word(game, static_names);
        const u32 length = gt_libc_strlen(game, name);
        func_08C75AF8(game, out, name, length);
    }
    string_push_back(game, out, 0x3Du);  // '='
    {
        const u32 value = word(game, word(game, word(game, record) + 0x10u));
        const u32 length = gt_libc_strlen(game, value);
        func_08C75AF8(game, out, value, length);
    }
    for (u32 offset = 4u; offset != 0x18u; offset += 4u) {
        string_push_back(game, out, 0x3Bu);  // ';'
        const u32 name = word(game, word(game, 0x08C95ED8u) + offset);
        const u32 length = gt_libc_strlen(game, name);
        func_08C75AF8(game, out, name, length);
        string_push_back(game, out, 0x3Du);  // '='
        const u32 value = word(game, word(game, word(game, record) + 0x10u) + offset);
        const u32 value_length = gt_libc_strlen(game, value);
        func_08C75AF8(game, out, value, value_length);
    }
    return out;
}

} // namespace gt::game
