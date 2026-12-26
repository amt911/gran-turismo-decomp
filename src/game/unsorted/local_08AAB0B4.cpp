// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 slot) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

} // namespace

// Reads a versioned record from the stream at self + 4 into self's map or string vector.
// Handles versions below 13 (map entries), 13 (drops one number), and 14+ (string vector).
// self is the record object; out is passed to func_08AA9B68 before func_08AA97D4(self).
GT_FUNCTION(0x08AAB0B4u, func_08AAB0B4, Void, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x60u);
    put(game, frame.at(0x24u), out);
    const auto stream = [&] {
        const u32 object = word(game, self + 4u);
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    const auto number = [&] { return func_08A71C1C(game, stream()); };
    const auto virtual_call = [&](u32 object, u32 slot, std::initializer_list<u32> args) {
        return call_virtual(game, object, slot, args).v0;
    };
    const u32 version = number();
    put(game, self + 0x44u, version);
    if (version < 0xDu) {
        u32 count;
        if (version < 0xCu) {
            func_08AA9D84(game, self);
            count = word(game, self + 0x44u);
        } else {
            func_08AAA2C0(game, self);
            count = number();
        }
        const u32 map = self + 8u;
        const u32 end = self + 0xCu;
        const u32 key = frame.at(0xCu);
        if (count != 0u) put(game, frame.at(0x28u), end);
        for (u32 i = 0; i < count; ++i) {
            const u32 source = stream();
            func_08C33360(game, key, source);
            const u32 value = number();
            const u32 found = func_08C316C8(game, map, key);
            if (found == word(game, frame.at(0x28u))) {
                const u32 node = static_cast<u32>(func_08B62344(game, 0xCu));
                put(game, frame.at(0x20u), node);
                put(game, node + 8u, value);
                put(game, node + 4u, 0u);
                put(game, node, 0x08CD5368u);
                const u32 position = func_08C31D6C(game, map, key);
                u32 entry = position;
                bool insert = position == found;
                if (!insert) {
                    const u32 mine = word(game, key);
                    const u32 theirs = word(game, position + 0x10u);
                    const u32 my_length = word(game, mine - 0xCu);
                    const u32 their_length = word(game, theirs - 0xCu);
                    put(game, frame.at(0x10u), my_length);
                    put(game, frame.at(0x14u), their_length);
                    const u32 shorter = their_length < my_length ? their_length : my_length;
                    const u32 compared = gt_libc_memcmp(game, mine, theirs, shorter);
                    const u32 order = compared != 0u ? compared : my_length - their_length;
                    insert = static_cast<s32>(order) < 0;
                }
                if (insert) {
                    func_08B88F44(game, frame.at(0x18u), key);
                    put(game, frame.at(0x1Cu), 0u);
                    entry = func_08C335FC(game, map, position, frame.at(0x18u));
                    release_string(game, frame.at(0x18u));
                }
                put(game, entry + 0x14u, word(game, frame.at(0x20u)));
            }
            release_string(game, key);
        }
    } else if (version < 0xEu) {
        func_08AAA2C0(game, self);
        number();
    } else {
        func_08AAA2C0(game, self);
        const u32 target = func_08C31354(game, stream());
        u32 object = stream();
        const u32 saved = virtual_call(object, 0x118u, {object});
        object = stream();
        virtual_call(object, 0x114u, {object, target});
        const u32 count = number();
        const u32 vector = self + 0x38u;
        const u32 begin = word(game, vector);
        const u32 size = (word(game, vector + 4u) - begin) >> 2u;
        put(game, frame.at(4u), 0x08D74FDCu);
        if (count < size)
            func_08C311E0(game, vector, begin + count * 4u, word(game, self + 0x3Cu));
        else
            func_08C30F28(game, vector, word(game, self + 0x3Cu), count - size, frame.at(4u));
        release_string(game, frame.at(4u));
        for (u32 i = 0; i < count; ++i) {
            const u32 slot = word(game, self + 0x38u) + i * 4u;
            const u32 source = stream();
            func_08C33360(game, frame.at(8u), source);
            func_08B855E0(game, slot, frame.at(8u));
            release_string(game, frame.at(8u));
        }
        object = stream();
        virtual_call(object, 0x114u, {object, saved});
    }
    func_08AA9B68(game, self, word(game, frame.at(0x24u)));
    func_08AA97D4(game, self);
}

} // namespace gt::game
