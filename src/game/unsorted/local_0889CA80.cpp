// Functions that share the helpers of this file.
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void retain(Game &game, u32 value) {
    if (value == 0u) return;
    put(game, value + 4u, word(game, value + 4u) + 1u);
}

void release(Game &game, u32 value) {
    if (value == 0u) return;
    const u32 count = word(game, value + 4u);
    put(game, value + 4u, count - 1u);
    if (count != 1u) return;
    {
        std::initializer_list<u32> arguments = {value};
        const u32 table = word(game, value);
        const u32 function = word(game, table + 0x08u);
        const GuestResult result = call_pointer(game, function, arguments, {});
    }
    const u32 weak = word(game, value + 8u);
    put(game, value + 8u, weak - 1u);
    if (weak == 1u) {
                        std::initializer_list<u32> arguments = {value};
                        const u32 table = word(game, value);
                        const u32 function = word(game, table + 0x0Cu);
                        const GuestResult result = call_pointer(game, function, arguments, {});
                    }
}

} // namespace

GT_FUNCTION(0x0889CA80u, func_0889CA80, Void, (Game &game, u32 out, u32 host, u32 block_a, u32 block_b, u32 a4, u32 user)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x80u);
    const u32 flag = a4 & 0xFFu;
    const u32 buffer = frame.at(0x24u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0xBA0u));
    func_08BACF7C(game, object, block_a, block_b);
    put(game, out, object);
    const u32 control = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, control + 4u, 1u);
    put(game, control, 0x08CC23B8u);
    put(game, control + 8u, 1u);
    put(game, control + 0xCu, object);
    put(game, out + 4u, control);
    // control == 0 would run the half-built object's destructor (0x0889C358..0x0889C6DC): see the header.
    func_08B8E380(game, out + 4u, object, object);

    {
        std::initializer_list<u32> arguments = {host};
        const u32 table = word(game, host);
        const u32 function = word(game, table + 0x104u);
        const u32 result = call_pointer(game, function, arguments, {}).v0;
        answer = result;
    }
    const u32 name_owner = answer;
    auto name = [&](u32 kind) { func_088A0DD4(game, kind, 0u, name_owner, buffer, 0x20u); };
    // a {object, control} pair_value at frame + at, control retained; returns the frame address of the pair_value
    auto pair_value = [&](u32 at) {
        const u32 obj = word(game, out);
        const u32 ctl = word(game, out + 4u);
        put(game, frame.at(at), obj);
        put(game, frame.at(at + 4u), ctl);
        retain(game, ctl);
        return obj;
    };

    name(flag == 0u ? 4u : 5u);
    u32 obj = pair_value(0x1Cu);
    func_0890A188(game, obj + 0x20u, block_a, buffer, 0x08CA08BCu, 0u, user, frame.at(0x1Cu));
    release(game, word(game, frame.at(0x20u)));

    name(flag == 0u ? 6u : 7u);
    obj = pair_value(0x14u);
    func_0890A78C(game, obj + 0x28u, block_a, buffer, 0u, user, frame.at(0x14u));
    release(game, word(game, frame.at(0x18u)));

    name(0xAu);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    func_08BAC9EC(game, word(game, out) + 0x58u, block_a, buffer, 0x08CA08C4u, user, 0x08BAC228u, 0x10u, frame.at(0xCu));
    release(game, word(game, frame.at(0x10u)));

    {
        std::initializer_list<u32> arguments = {host};
        const u32 table = word(game, host);
        const u32 function = word(game, table + 0xFCu);
        const u32 result = call_pointer(game, function, arguments, {}).v0;
        answer_2 = result;
    }
    if (answer_2 == 0u) return;
    name(3u);
    obj = pair_value(4u);
    func_0890A78C(game, obj + 0x60u, block_b, buffer, 0u, user, frame.at(4u));
    release(game, word(game, frame.at(8u)));
}

} // namespace gt::game
