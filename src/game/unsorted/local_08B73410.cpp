// Functions that share the helpers of this file.
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies the 0x99C-byte state block from one address to another.
static void copy_state_200(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x99Cu; offset += 4u) put(game, to + offset, word(game, from + offset));
}

// Stack blocks made by opcode 10; each stays until the function returns, newest first so sp is restored in reverse.
struct StackBlocks {
    struct Node {
        VariableFrame frame;
        Node *previous;
        Node(Game &game, u32 bytes, Node *prev) : frame(game, bytes), previous(prev) {}
    };
    Node *top = nullptr;
    ~StackBlocks() {
        while (top != nullptr) {
            Node *previous = top->previous;
            delete top;
            top = previous;
        }
    }
    u32 push(Game &game, u32 bytes) {
        top = new Node(game, bytes, top);
        return top->frame.base();
    }
};

} // namespace

// Bytecode interpreter: runs the code in [position, end) into the state block `state` while its clock (+0x9AC) is below
// the limit at limits+0x4D0. Opcodes fill the 8-byte {value, type} entries at the start of the block; 10 / 11 push and pop
// the whole block.
GT_FUNCTION(0x08B73410u, func_08B73410, Void, (Game &game, u32 position, u32 end, u32 limits, u32 state)) {
    Frame frame(game, 0x40u);
    const u32 locals = frame.at(0u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu},
                                               {20u, 0x30u}, {21u, 0x34u}, {30u, 0x38u}, {31u, 0x3Cu}});
    StackBlocks stack_blocks;
    put(game, state + 0x998u, 0u);
    if (!(position < end)) return;
    u32 clock = word(game, state + 0x9ACu);
    if (!(clock < word(game, limits + 0x4D0u))) return;
    u32 spare_block = 0u;
    for (;;) {
        const u32 opcode = u8_at(game, position);
        const u32 family = opcode & 0xC0u;
        u32 next = position + 1u;
        if (family == 0x40u) {
            put(game, state + 0x9ACu, clock + (opcode & 0x3Fu) * word(game, state + 0x9B8u));
        } else if (family == 0x80u) {
            const u32 slot = opcode & 0x3Fu;
            put(game, locals, slot);
            next = func_08B727A4(game, next, locals + 4u);
            const u32 value = word(game, state + 0x9B4u) * word(game, locals + 4u);
            const u32 entry = state + word(game, locals) * 8u;
            put(game, entry + 4u, 1u);
            put(game, entry, value);
        } else if (family == 0xC0u) {
            const u32 slot = opcode & 0x3Fu;
            put(game, state + slot * 8u + 4u, 0u);
            put(game, locals, slot);
        } else if (opcode >= 0x30u) {
            (void)func_08B77B04(game);
            return;
        } else {
            switch (opcode) {
            case 0u:
                break;
            case 1u: {
                const u32 mode = u8_at(game, state + 0x9C0u);
                const u32 found = func_08B72704(game, mode, limits);
                next = func_08B72830(game, mode, found, next, state + 0x9ACu);
                break;
            }
            case 2u:
                put(game, state + 0x9ACu, clock + u8_at(game, next) * word(game, state + 0x9B8u));
                next = position + 2u;
                break;
            case 3u: {
                const u32 delta = u8_at(game, next) | (u8_at(game, next + 1u) << 8);
                put(game, state + 0x9ACu, clock + delta * word(game, state + 0x9B8u));
                next = position + 3u;
                break;
            }
            case 4u: {
                const u32 scale = word(game, state + 0x9B8u);
                put(game, state + 0x9ACu, clock + unaligned_word(game, next) * scale);
                next = position + 5u;
                break;
            }
            case 5u:
            case 47u: {
                const u32 after_slot = func_08B727A4(game, next, locals);
                next = func_08B727A4(game, after_slot, locals + 4u);
                const u32 product = word(game, state + 0x9B4u) * word(game, locals + 4u);
                const u32 entry = state + word(game, locals) * 8u;
                put(game, entry + 4u, 1u);
                put(game, entry, opcode == 47u ? 0u - product : product);
                break;
            }
            case 6u:
            case 7u:
            case 8u:
                next = func_08B727A4(game, next, locals);
                put(game, state + word(game, locals) * 8u + 4u, 0u);
                break;
            case 9u: {
                const u32 after_slot = func_08B727A4(game, next, locals);
                next = func_08B727A4(game, after_slot, locals + 0xCu);
                const u32 entry = state + word(game, locals) * 8u;
                put(game, entry, word(game, locals + 0xCu));
                put(game, entry + 4u, 2u);
                break;
            }
            case 10u: {
                u32 block = spare_block;
                if (block != 0u) {
                    spare_block = word(game, block + 0x998u);
                } else {
                    block = stack_blocks.push(game, 0x9B0u);
                }
                copy_state_200(game, block, state);
                put(game, state + 0x998u, block);
                break;
            }
            case 11u: {
                const u32 block = word(game, state + 0x998u);
                copy_state_200(game, state, block);
                put(game, block + 0x998u, spare_block);
                spare_block = block;
                break;
            }
            case 12u: {
                const u32 after_first = func_08B727A4(game, next, state + 0x9A0u);
                next = func_08B727A4(game, after_first, locals + 4u);
                const u32 value = word(game, locals + 4u);
                put(game, state + 0x9A8u, 1u);
                put(game, state + 0x99Cu, value);
                break;
            }
            case 13u:
                next = func_08B727A4(game, next, state + 0x9A0u);
                put(game, state + 0x9A8u, 1u);
                break;
            case 14u:
                next = func_08B727A4(game, next, locals + 4u);
                put(game, state + 0x99Cu, word(game, locals + 4u));
                break;
            case 15u: {
                put(game, state + 0x9A4u, next);
                put(game, state + 0x9A8u, 2u);
                const u32 after = func_08B727A4(game, next, locals + 4u);
                next = after + word(game, locals + 4u);
                break;
            }
            case 16u: {
                const u32 data = func_08B727A4(game, next, locals);
                const u32 entry = state + word(game, locals) * 8u;
                put(game, entry + 4u, 3u);
                put(game, entry, data);
                const u32 after = func_08B727A4(game, data, locals + 4u);
                next = after + word(game, locals + 4u);
                break;
            }
            case 17u: {
                const u32 after_slot = func_08B727A4(game, next, locals);
                next = func_08B727D8(game, after_slot, locals + 8u);
                const u32 value = word(game, state + 0x9B4u) * word(game, locals + 8u);
                const u32 entry = state + word(game, locals) * 8u;
                put(game, entry + 4u, 1u);
                put(game, entry, value);
                break;
            }
            case 18u: {
                const u32 after_first = func_08B727A4(game, next, state + 0x9A0u);
                next = func_08B727D8(game, after_first, state + 0x99Cu);
                put(game, state + 0x9A8u, 1u);
                break;
            }
            case 19u:
                next = func_08B727D8(game, next, state + 0x99Cu);
                break;
            case 45u:
                // Entries 0x10..0x1F become 0, 4, 8, ... of type 1.
                for (u32 index = 0x10u; index < 0x20u; ++index) {
                    put(game, state + index * 8u, (index - 0x10u) * 4u);
                    put(game, state + index * 8u + 4u, 1u);
                    put(game, locals, index + 1u);
                }
                break;
            case 46u:
                next = func_08B727A4(game, next, limits + 0x4E4u);
                break;
            default:
                (void)func_08B77B04(game);
                return;
            }
        }
        if (!(next < end)) break;
        clock = word(game, state + 0x9ACu);
        if (!(clock < word(game, limits + 0x4D0u))) break;
        position = next;
    }
}

} // namespace gt::game
