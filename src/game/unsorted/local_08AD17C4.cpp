// Functions that share the helpers of this file.
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// self, source = four floats (w, x, y, z): builds four rows with 0x08B4A6A0 in the frame, adds 1 to the diagonal, zeros the upper-right
// terms and the bottom row's first three, stores the matrix at self + 0x40 and hands it to 0x08B4E994 with entry self[+0x1C0] of self + 0x80.
GT_FUNCTION(0x08AD17C4u, func_08AD17C4, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x60u);
    const Saved saved(game, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {31u, 0x4Cu}});
    save_floats(game, frame, 0x50u, 1u);
    const u32 matrix = self + 0x40u;
    const float w = float_at(game, source);
    const float x = float_at(game, source + 4u);
    const float y = float_at(game, source + 8u);
    const float z = float_at(game, source + 0xCu);
    put_float(game, frame.at(0x34u), x);
    put_float(game, frame.at(0x38u), y);
    put_float(game, frame.at(0x3Cu), z);
    for (u32 row = 0u; row < 0x30u; row += 0x10u) {
        put_float(game, frame.at(row), w);
        put_float(game, frame.at(row + 4u), x);
        put_float(game, frame.at(row + 8u), y);
        put_float(game, frame.at(row + 0xCu), z);
    }
    put_float(game, frame.at(0x30u), w);
    func_08B4A6A0(game, frame.at(0x00u), psp_mul(w, -2.0f));
    func_08B4A6A0(game, frame.at(0x10u), psp_mul(float_at(game, source + 4u), -2.0f));
    func_08B4A6A0(game, frame.at(0x20u), psp_mul(float_at(game, source + 8u), -2.0f));
    func_08B4A6A0(game, frame.at(0x30u), psp_mul(float_at(game, source + 0xCu), -2.0f));
    // The original reads every word of the frame before it writes the matrix, which may overlap the frame.
    const float m00 = float_at(game, frame.at(0x00u)) + 1.0f;
    const float m11 = float_at(game, frame.at(0x14u)) + 1.0f;
    const float m22 = float_at(game, frame.at(0x28u)) + 1.0f;
    const float m01 = float_at(game, frame.at(0x04u));
    const float m02 = float_at(game, frame.at(0x08u));
    const float m10 = float_at(game, frame.at(0x10u));
    const float m12 = float_at(game, frame.at(0x18u));
    const float m20 = float_at(game, frame.at(0x20u));
    const float m21 = float_at(game, frame.at(0x24u));
    const float m30 = float_at(game, frame.at(0x30u));
    const float m31 = float_at(game, frame.at(0x34u));
    const float m32 = float_at(game, frame.at(0x38u));
    put_float(game, matrix + 0x00u, m00);
    put_float(game, matrix + 0x04u, m01);
    put_float(game, matrix + 0x08u, m02);
    put_float(game, matrix + 0x10u, m10);
    put_float(game, matrix + 0x14u, m11);
    put_float(game, matrix + 0x18u, m12);
    put_float(game, matrix + 0x20u, m20);
    put_float(game, matrix + 0x24u, m21);
    put_float(game, matrix + 0x28u, m22);
    put_float(game, matrix + 0x2Cu, 0.0f);
    put_float(game, matrix + 0x30u, m30);
    put_float(game, matrix + 0x34u, m31);
    put_float(game, frame.at(0x00u), m00);
    put_float(game, frame.at(0x14u), m11);
    put_float(game, frame.at(0x28u), m22);
    put_float(game, frame.at(0x3Cu), 1.0f);
    put(game, frame.at(0x0Cu), 0u);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put_float(game, matrix + 0x0Cu, 0.0f);
    put_float(game, matrix + 0x1Cu, 0.0f);
    put_float(game, matrix + 0x38u, m32);
    put_float(game, matrix + 0x3Cu, 1.0f);
    const u32 index = word(game, self + 0x1C0u);
    func_08B4E994(game, self, matrix, self + index * 80u + 0x80u);
}

// Registers a request record on self: a virtual +0x98 check, a lookup at self + 0x154, then a block on the stack filled with the
// arguments is sent to 0x08B42A90 (negative ninth argument, on the stack) or 0x08B411D4. payload adds its data to the block.
GT_FUNCTION(0x08B42E74u, func_08B42E74, Void, (Game &game, u32 self, u32 raw_first, u32 raw_second, u32 raw_third, u32 fourth, u32 fifth,
                                                     u32 payload, u32 raw_byte)) {
    const Frame fixed(game, 0x50u);
    const SavedAndReloaded saved(game, fixed,
                      {{30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {19u, 0x2Cu}, {18u, 0x28u},
                       {31u, 0x44u}, {21u, 0x34u}, {20u, 0x30u}, {17u, 0x24u}, {16u, 0x20u}});
    VariableFrame frame(game, 0u);  // the same stack pointer, for the block whose size is known only here
    const u32 first = static_cast<u32>(static_cast<s32>(static_cast<s16>(raw_first)));
    const u32 second = static_cast<u32>(static_cast<s32>(static_cast<s16>(raw_second)));
    const u32 third = static_cast<u32>(static_cast<s32>(static_cast<s16>(raw_third)));
    const u32 byte_arg = raw_byte & 0xFFu;
    VisibleRegisters visible(game);
    visible.set(8u, frame.at(0u));
    visible.set(6u, fourth);
    visible.set(7u, fifth);
    visible.set(3u, payload);
    visible.set(2u, self);
    put(game, frame.at(0x0u), first);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x8u), third);
    put(game, frame.at(0xCu), byte_arg);
    const u32 answer = call_virtual(game, self, 0x98u, {self, first, second, third, fourth, fifth, payload, byte_arg}).v0;
    if (static_cast<s32>(answer) < 2) return;
    const u32 record = func_08B3EBD0(game, self + 0x154u, word(game, frame.at(0x4u)));
    if (record == 0u) return;
    visible.set(1u, record);
    const u32 size = payload == 0u ? 0x18u : word(game, record) + 0x18u;
    visible.set(5u, size);
    const u32 block = frame.alloca_bytes(size, 0x1Eu, 4u);
    gt_libc_memset(game, block, 0u, size);
    const u32 sign = word(game, frame.at(0x50u)) >> 31;
    const u32 flag = payload != 0u ? 1u : 0u;
    visible.set(0u, block);
    visible.set(4u, sign);
    const u32 stored_first = word(game, frame.at(0x0u));
    put(game, block + 0x10u, fourth);
    put16(game, block + 8u, stored_first);
    const u32 stored_second = word(game, frame.at(0x4u));
    put(game, block + 0x14u, fifth);
    put16(game, block + 0xAu, stored_second);
    const u32 stored_third = word(game, frame.at(0x8u));
    put8(game, block + 0xEu, flag);
    put16(game, block + 0xCu, stored_third);
    const u32 stored_byte = word(game, frame.at(0xCu));
    put8(game, block, sign);
    put8(game, block + 0xFu, stored_byte);
    put(game, block + 4u, 0xFFFFFFFFu);
    if (flag != 0u) gt_libc_memcpy(game, block + 0x18u, payload, word(game, record));
    const u32 seventh = word(game, frame.at(0x50u));
    if (sign != 0u) {
        func_08B42A90(game, self, 0x4E27u, block, size, 0u, 1u, 0u, 0u);
    } else {
        func_08B411D4(game, self, seventh, 0x4E27u, block, size, 1u);
    }
}

} // namespace gt::game
