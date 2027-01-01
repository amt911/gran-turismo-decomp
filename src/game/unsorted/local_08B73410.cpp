// Functions that share the helpers of this file.
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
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
GT_FUNCTION(0x08B73410u, run_timed_bytecode, Void, (Game &game, Ptr<Object_08B73410> position, u32 end, Ptr<Object_08B63574_1> limits, Ptr<Object_08B73410_3> state)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32[4], locals, 0u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu},
                                               {20u, 0x30u}, {21u, 0x34u}, {30u, 0x38u}, {31u, 0x3Cu}});
    StackBlocks stack_blocks;
    state->f998 = 0u;
    if (!(position < end)) return;
    u32 clock = state->clock;
    if (!(clock < limits->index)) return;
    Ptr<Object_08B73410_block> spare_block = 0u;
    for (;;) {
        const u32 opcode = position->opcode;
        const u32 family = opcode & 0xC0u;
        Ptr<Object_08B73410> next = position + 1u;
        if (family == 0x40u) {
            state->clock = clock + (opcode & 0x3Fu) * state->clock_scale;
        } else if (family == 0x80u) {
            const u32 slot = opcode & 0x3Fu;
            locals[0] = slot;
            next = read_unsigned_varint_2(game, address_of(next->opcode), address_of(locals[1]));
            const Ptr<u8> value = state->operand.f0 * locals[1];
            const Ptr<Object_08B73410_entry> entry = address_of(state->locals[locals[0]]);
            entry->f4 = 1u;
            entry->f0 = value;
        } else if (family == 0xC0u) {
            const u32 slot = opcode & 0x3Fu;
            state->locals[slot].f4 = 0u;
            locals[0] = slot;
        } else if (opcode >= 0x30u) {
            (void)func_08B77B04(game);
            return;
        } else {
            switch (opcode) {
            case 0u:
                break;
            case 1u: {
                const u32 mode = state->mode;
                const u32 found = get_encoded_value_base_2(game, mode, limits);
                next = read_encoded_value_2(game, mode, found, address_of(next->opcode), state + 0x9ACu);
                break;
            }
            case 2u:
                state->clock = clock + next->opcode * state->clock_scale;
                next = position + 2u;
                break;
            case 3u: {
                const u32 delta = u32(next->opcode) | (u32(next->f1) << 8);
                state->clock = clock + delta * state->clock_scale;
                next = position + 3u;
                break;
            }
            case 4u: {
                const u32 scale = state->clock_scale;
                state->clock = clock + unaligned_word(game, next) * scale;
                next = position + 5u;
                break;
            }
            case 5u:
            case 47u: {
                const Ptr<u8> after_slot = read_unsigned_varint_2(game, address_of(next->opcode), address_of(locals[0]));
                next = read_unsigned_varint_2(game, after_slot, address_of(locals[1]));
                const u32 product = state->operand.f0 * locals[1];
                const Ptr<Object_08B73410_entry> entry = address_of(state->locals[locals[0]]);
                entry->f4 = 1u;
                entry->f0 = opcode == 47u ? 0u - product : product;
                break;
            }
            case 6u:
            case 7u:
            case 8u:
                next = read_unsigned_varint_2(game, address_of(next->opcode), address_of(locals[0]));
                state->locals[locals[0]].f4 = 0u;
                break;
            case 9u: {
                const Ptr<u8> after_slot = read_unsigned_varint_2(game, address_of(next->opcode), address_of(locals[0]));
                next = read_unsigned_varint_2(game, after_slot, address_of(locals[3]));
                const Ptr<Object_08B73410_entry> entry = address_of(state->locals[locals[0]]);
                entry->f0 = locals[3];
                entry->f4 = 2u;
                break;
            }
            case 10u: {
                Ptr<Object_08B73410_block> block = spare_block;
                if (block != 0u) {
                    spare_block = block->f998;
                } else {
                    block = stack_blocks.push(game, 0x9B0u);
                }
                copy_state_200(game, block, state);
                state->f998 = block;
                break;
            }
            case 11u: {
                const Ptr<Object_08B73410_block> block = state->f998;
                copy_state_200(game, state, block);
                block->f998 = spare_block;
                spare_block = block;
                break;
            }
            case 12u: {
                const Ptr<u8> after_first = read_unsigned_varint_2(game, address_of(next->opcode), state + 0x9A0u);
                next = read_unsigned_varint_2(game, after_first, address_of(locals[1]));
                const u32 value = locals[1];
                state->f9A8 = 1u;
                state->f99C.f0 = value;
                break;
            }
            case 13u:
                next = read_unsigned_varint_2(game, address_of(next->opcode), state + 0x9A0u);
                state->f9A8 = 1u;
                break;
            case 14u:
                next = read_unsigned_varint_2(game, address_of(next->opcode), address_of(locals[1]));
                state->f99C.f0 = locals[1];
                break;
            case 15u: {
                state->next = next;
                state->f9A8 = 2u;
                const u32 after = read_unsigned_varint_2(game, address_of(next->opcode), address_of(locals[1]));
                next = after + locals[1];
                break;
            }
            case 16u: {
                const Ptr<u8> data = read_unsigned_varint_2(game, address_of(next->opcode), address_of(locals[0]));
                const Ptr<Object_08B73410_entry> entry = address_of(state->locals[locals[0]]);
                entry->f4 = 3u;
                entry->f0 = data;
                const u32 after = read_unsigned_varint_2(game, data, address_of(locals[1]));
                next = after + locals[1];
                break;
            }
            case 17u: {
                const Ptr<u8> after_slot = read_unsigned_varint_2(game, address_of(next->opcode), address_of(locals[0]));
                next = read_signed_varint_2(game, after_slot, pointer_cast<Object_08B727D8_1>(&locals[2]));
                const Ptr<u8> value = state->operand.f0 * locals[2];
                const Ptr<Object_08B73410_entry> entry = address_of(state->locals[locals[0]]);
                entry->f4 = 1u;
                entry->f0 = value;
                break;
            }
            case 18u: {
                const Ptr<u8> after_first = read_unsigned_varint_2(game, address_of(next->opcode), state + 0x9A0u);
                next = read_signed_varint_2(game, after_first, address_of(state->f99C));
                state->f9A8 = 1u;
                break;
            }
            case 19u:
                next = read_signed_varint_2(game, next, address_of(state->f99C));
                break;
            case 45u:
                // Entries 0x10..0x1F become 0, 4, 8, ... of type 1.
                for (u32 index = 0x10u; index < 0x20u; ++index) {
                    state->locals[index].f0 = (index - 0x10u) * 4u;
                    state->locals[index].f4 = 1u;
                    locals[0] = index + 1u;
                }
                break;
            case 46u:
                next = read_unsigned_varint_2(game, address_of(next->opcode), limits + 0x4E4u);
                break;
            default:
                (void)func_08B77B04(game);
                return;
            }
        }
        if (!(next < end)) break;
        clock = state->clock;
        if (!(clock < limits->index)) break;
        position = next;
    }
}

} // namespace gt::game
