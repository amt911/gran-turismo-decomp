// Structured rewrites of functions from 08A50250 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A50250 {

using namespace gt::game::structured;

// Registers a handler (a1) under the name at 0x80460008 (a null a1 is ignored): 0x08B0C5C0(a1, 0, 0x80460008, 0). Answers 0.
void func_08A50250(Runtime &rt, AllegrexContext &ctx) {
    const u32 handler = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0x80460008u);
    if (handler == 0u) return;
    call(rt, ctx, 0x08B0C5C0u, {handler, 0u, 0x80460008u, 0u});
    give(ctx, 0u);
}

// Dispatches on the 16-bit field at a1 + 4: zero calls 0x08A4F73C on the object's +0x10 (or its +8 when that is null);
// otherwise 0x08A50F48 on its +0xC child (0x20 when there is none), or 0x08A4F5C0 then 0x08A4F73C on its +8 object.
void func_08A50288(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 kind = u16_at(rt, argument(ctx, 1) + 4u);
    if (kind == 0u) {
        const u32 inner = word(rt, self + 0x10u);
        if (inner != 0u) {
            call(rt, ctx, 0x08A4F73Cu, {inner});
            return;
        }
        call(rt, ctx, 0x08A4F73Cu, {word(rt, self + 8u)});
        return;
    }
    const u32 child = word(rt, self + 0xCu);
    if (child != 0u) {
        call(rt, ctx, 0x08A50F48u, {child});
        return;
    }
    const u32 packed = call(rt, ctx, 0x08A4F5C0u, {0x20u});
    const u32 owner = word(rt, self + 8u);
    put16(rt, frame.at(0x14u), self);
    put(rt, frame.at(0u), packed);
    put16(rt, frame.at(4u), u16_at(rt, frame.at(0x14u)));
    put(rt, frame.at(0x10u), packed);
    call(rt, ctx, 0x08A4F73Cu, {owner, frame.at(0u), packed});
}

// Resets a0's +0x10 to its +8 and, with a key a1, walks the list at a0 + 0x14 (sentinel a0 + 0x18, payload at node + 0x10):
// the first payload whose first word 0x08B35FD8 compares equal to the key is stored at +0x10. Answers 1.
void func_08A506B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self + 0x10u, word(rt, self + 8u));
    if (key != 0u && word(rt, self + 0x28u) != 0u) {
        const u32 sentinel = self + 0x18u;
        u32 node = word(rt, self + 0x20u);
        while (node != sentinel) {
            const u32 item = word(rt, node + 0x10u);
            const u32 match = call(rt, ctx, 0x08B35FD8u, {word(rt, item), key});
            if (match == 0u) {
                put(rt, self + 0x10u, item);
                break;
            }
            node = call(rt, ctx, 0x08B5F16Cu, {node});
        }
    }
    give(ctx, 1u);
}

// Shuts down the global object at word(0x08CF68E8): releases its +0x6C, closes ids 0x8002 and 2, then tail-calls 0x08B58874(0x6D).
void func_08A50CB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 global = word(rt, 0x08CF68E8u);
    GuestFrame frame(ctx, 0x10u);
    const u32 resource = word(rt, global + 0x6Cu);
    if (resource != 0u) call(rt, ctx, 0x08B56940u, {resource});
    call(rt, ctx, 0x08B54FB8u, {0x8002u});
    call(rt, ctx, 0x08B54FB8u, {2u});
    tail_call(ctx, 0x08B58874u, {0x6Du});
}

// Answers 0xFFFF, or with priority a1 0xFFFF tail-calls 0x08B28DCC (phase a0 = 1) or 0x08B28DC4 (phase 0) on 0x08CF6D34.
void func_08A50F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B28DCCu, {0x08CF6D34u});
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) tail_call(ctx, 0x08B28DC4u, {0x08CF6D34u});
}

// Loads a sprite strip (a0 = object, a1 = file name): opens the file through the import helpers (0x08C7AC70/0x08C7AC78/
// 0x08C7AC90/0x08C7ACA0/0x08C7ACB8) under the heap lock 0x08CF6D34, reads the descriptor, derives the byte geometry
// (width, height, bounds at +8..+0xB and the box at +0x14), allocates the strip (+0xC), its row table (+0x10) and flags
// (+0x28) and starts the worker (0x08B2E7DC) stored at +0x2C. v0 is the last call's (the failed allocation's or the
// start call's).
void func_08A511E0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kLock = 0x08CF6D34u;
    constexpr u32 kName = 0x08CAF38Cu;
    constexpr u32 kWorkerEntry = 0x08A5176Cu;
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x1F0u);
    const u32 status = frame.at(0u);
    const u32 descriptor = frame.at(0x14u);

    call(rt, ctx, 0x08B36018u, {descriptor, 0u, 0xA8u});
    call(rt, ctx, guest::heap_lock, {kLock});
    if (word(rt, 0x08D69524u) == 0xBu) {
        const u32 made = call(rt, ctx, 0x08C7AC90u, {source, kName, 0u, status});
        put(rt, self, made);
        if (word(rt, status) != 0u) put(rt, self, 0u);
    }
    if (word(rt, self) == 0u) {
        put16(rt, frame.at(0x2Eu), 1u);
        put16(rt, frame.at(0x28u), 0u);
        put16(rt, frame.at(0x2Au), 0u);
        const u32 found = call(rt, ctx, 0x08C7AC70u, {source, descriptor, status});
        if (word(rt, status) != 0u) {
            call(rt, ctx, guest::heap_unlock, {kLock});
            return;
        }
        const u32 opened = call(rt, ctx, 0x08C7ACA0u, {source, found, 0u, status});
        put(rt, self, opened);
        if (word(rt, status) != 0u) {
            call(rt, ctx, guest::heap_unlock, {kLock});
            return;
        }
    }
    put16(rt, frame.at(0x2Eu), 3u);
    put16(rt, frame.at(0x28u), 0u);
    put16(rt, frame.at(0x2Au), 0u);
    const u32 found = call(rt, ctx, 0x08C7AC70u, {source, descriptor, status});
    if (word(rt, status) != 0u) {
        call(rt, ctx, guest::heap_unlock, {kLock});
        return;
    }
    const u32 opened = call(rt, ctx, 0x08C7ACA0u, {source, found, 0u, status});
    put(rt, self + 4u, opened);
    if (word(rt, status) != 0u) {
        call(rt, ctx, guest::heap_unlock, {kLock});
        return;
    }
    u32 handle = word(rt, self);
    if (handle == 0u) handle = opened;
    if (handle != 0u) {
        const u32 read = call(rt, ctx, 0x08C7AC78u, {handle, frame.at(0xBCu)});
        put(rt, status, read);
        if (read != 0u) {
            call(rt, ctx, guest::heap_unlock, {kLock});
            return;
        }
    }
    call(rt, ctx, guest::heap_unlock, {kLock});
    const u32 configured = call(rt, ctx, 0x08C7ACB8u, {source, 5u});
    put(rt, status, configured);
    if (configured != 0u) return;

    const float left = float_at(rt, frame.at(0xECu));
    const float top = -float_at(rt, frame.at(0xF0u));
    const u32 height = u16_at(rt, frame.at(0x10Eu));
    const u32 width = u16_at(rt, frame.at(0x10Cu));
    const u32 left_word = static_cast<u32>(trunc_word(left));
    const u32 top_word = static_cast<u32>(trunc_word(top));
    const u32 right = left_word + 1u;
    const u32 below = top_word + 1u;
    put8(rt, self + 9u, height);
    put8(rt, self + 8u, width);
    put8(rt, self + 0xAu, right);
    put8(rt, self + 0xBu, below);
    put8(rt, self + 0x15u, height - below);
    const u32 width_byte = u8_at(rt, self + 8u);
    put8(rt, self + 0x14u, 0u);
    put8(rt, self + 0x16u, width_byte);
    const u32 height_byte = u8_at(rt, self + 9u);
    put16(rt, self + 0x18u, word(rt, frame.at(0xDCu)));
    put8(rt, self + 0x17u, height_byte);
    put16(rt, self + 0x1Au, 0u);

    u32 stride = u8_at(rt, self + 8u);
    if ((stride & 3u) != 0u) {
        do {
            stride = (stride + 1u) & 0xFFu;
        } while ((stride & 3u) != 0u);
        put8(rt, self + 8u, stride);
    }
    const u32 rows = u8_at(rt, self + 9u);
    const u32 lines = u16_at(rt, self + 0x1Cu);
    const u32 row_bytes = ((stride >> 1) * rows + 0xFu) & 0xFFF0u;
    put16(rt, self + 0x1Eu, row_bytes);
    const u32 strip = call(rt, ctx, guest::memalign, {0x10u, row_bytes * lines});
    put(rt, self + 0xCu, strip);
    if (strip == 0u) return;

    const u32 table = call(rt, ctx, guest::memalign, {0x10u, u16_at(rt, self + 0x1Cu) * 2u});
    put(rt, self + 0x10u, table);
    if (table == 0u) return;
    call(rt, ctx, 0x08B36018u, {table, 0u, u16_at(rt, self + 0x1Cu) * 2u});

    const u32 count = u16_at(rt, self + 0x1Cu);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, count - 1u);
    const u32 flags = call(rt, ctx, guest::memalign, {0x10u, count});
    put(rt, self + 0x28u, flags);
    if (flags == 0u) return;
    call(rt, ctx, 0x08B36018u, {flags, 1u, u16_at(rt, self + 0x1Cu)});

    put(rt, frame.at(0x08u), 0x4000u);
    put(rt, frame.at(0x0Cu), kWorkerEntry);
    put(rt, frame.at(0x10u), self);
    put(rt, frame.at(0x04u), 0u);
    const u32 priority_class = call(rt, ctx, 0x08B2E314u, {1u, 0u});
    const u32 priority = call(rt, ctx, 0x08B2E134u, {priority_class});
    const u32 worker = call(rt, ctx, 0x08B2E7DCu, {frame.at(0x0Cu), frame.at(0x04u), priority});
    put(rt, self + 0x2Cu, worker);
    call(rt, ctx, 0x08B2E214u, {worker});
}

// Pumps the strip's ring (a0): under the heap lock it walks from word(a0 + 0x24) down to the next entry, and for each
// pending entry calls 0x08C7ACB0 on the handle then 0x08C7ACA8 on the row descriptor, marking it done and stepping the
// cursor back; after the walk it unlocks, calls 0x08B28C44(a0 + 0x30) and repeats until byte +0x5C is set. Answers that byte.
void func_08A5159C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kLock = 0x08CF6D34u;
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x80u);
    put8(rt, self + 0x5Cu, 0u);
    u32 done = 0u;
    do {
        call(rt, ctx, guest::heap_lock, {kLock});
        const u32 start = word(rt, self + 0x24u);
        const u32 count = u16_at(rt, self + 0x1Cu);
        u32 stop = start + 1u;
        if (stop >= count) stop -= count;
        u32 current = start;
        for (;;) {
            const u32 flags = u8_at(rt, word(rt, self + 0x28u) + current);
            if (((flags ^ 1u) & 1u) != 0u) {
                const u32 entry = u16_at(rt, word(rt, self + 0x10u) + current * 2u);
                if (entry != 0u) {
                    u32 object = word(rt, self);
                    if (((flags >> 1) & 3u) == 3u) {
                        const u32 other = word(rt, self + 4u);
                        if (other != 0u) object = other;
                    }
                    if (object != 0u) {
                        call(rt, ctx, 0x08C7ACB0u, {object, entry, frame.at(0x18u)});
                        const u32 record = word(rt, self + 0xCu) + current * u16_at(rt, self + 0x1Eu);
                        const u32 middle = u8_at(rt, self + 9u);
                        const u32 first = u8_at(rt, self + 8u);
                        const u32 last = u8_at(rt, self + 0xBu);
                        const u32 shifted = word(rt, frame.at(0x20u)) << 6;
                        const u32 adjustment = (middle - word(rt, frame.at(0x24u)) - last) << 6;
                        put16(rt, frame.at(0x10u), first >> 1);
                        put(rt, frame.at(0x14u), record);
                        put16(rt, frame.at(0xCu), first & 0xFFu);
                        put16(rt, frame.at(0xEu), middle & 0xFFu);
                        put(rt, frame.at(4u), shifted);
                        put(rt, frame.at(8u), adjustment);
                        put(rt, frame.at(0u), 0u);
                        put16(rt, frame.at(0x12u), 0u);
                        call(rt, ctx, 0x08C7ACA8u,
                             {object, u16_at(rt, word(rt, self + 0x10u) + current * 2u), frame.at(0u), 0u, 0u, first, middle, shifted});
                    }
                    const u32 mark = word(rt, self + 0x28u) + current;
                    put8(rt, mark, u8_at(rt, mark) | 1u);
                    if (word(rt, self + 0x24u) != 0u) put(rt, self + 0x24u, current - 1u);
                    else put(rt, self + 0x24u, u16_at(rt, self + 0x1Cu) - 1u);
                }
            }
            if (stop == current) break;
            current = current != 0u ? current - 1u : u16_at(rt, self + 0x1Cu) - 1u;
        }
        call(rt, ctx, guest::heap_unlock, {kLock});
        call(rt, ctx, 0x08B28C44u, {self + 0x30u});
        done = u8_at(rt, self + 0x5Cu);
    } while (done == 0u);
    give(ctx, done);
}

// Rounds offset (a1) up to the alignment the object (a0) reports through its virtual +0x124.
void func_08A527E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 offset = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 align = call_virtual(rt, ctx, self, 0x124u, {self});
    const u32 mask = align - 1u;
    give(ctx, (offset + mask) & ~mask);
}

// Compares the 4 bytes at a0 + 0x38 with the text a2 through 0x08C1D1AC(a0 + 0x38, a2): answers 1 when the 4 bytes at
// a0 + 0x3C differ from its result.
void func_08A5356C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08C1D1ACu, {self + 0x38u, other});
    give(ctx, (self + 0x3Cu) ^ result ? 1u : 0u);
}

// Sets up the object (a0): formats a text into frame +4 (0x08B85EB8), passes it to the object's virtual +0x108, drops the
// text, stores a new weak handle at +0x38, installs three handlers and copies the pairs at 0x08C8E9C0 / 0x08C8E9B8 into
// 0x08C1DCAC(object, 0x08CAF5B4, ...). v0 is the last call's.
void func_08A53D4C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CAF5A0u, frame.at(1u)});
    call_pointer(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != kEmptyString) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A5261Cu);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A54FA4u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A53C58u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CAF5ACu, 0x08A53814u});
    put(rt, frame.at(0x10u), word(rt, 0x08C8E9C0u));
    put(rt, frame.at(0x14u), word(rt, 0x08C8E9C4u));
    put(rt, frame.at(8u), word(rt, 0x08C8E9B8u));
    put(rt, frame.at(0xCu), word(rt, 0x08C8E9BCu));
    call(rt, ctx, 0x08C1DCACu, {object, 0x08CAF5B4u, frame.at(0x10u), frame.at(8u)});
}

// Builds and installs an entry for every node of the list at a0 + 0x44 (sentinel a0 + 0x3C): the object at node + 0x14
// gives the key word(object + 0x10) + word(a1 + 0x1C), or + word(word(a1 + 0x18) + 0xC) when that is zero; 0x08A57B54
// builds the entry on the frame, 0x08A56974 takes it and 0x08A5B9EC destroys it. After the walk v0 is the sentinel
// the last 0x08B5F16C answered (the end pointer); an empty list returns with v0 untouched.
void func_08A54718(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 end = self + 0x3Cu;
    u32 node = word(rt, self + 0x44u);
    if (node == end) return;
    do {
        const u32 object = word(rt, node + 0x14u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF594u});
        const u32 base = word(rt, object + 0x10u);
        u32 key;
        if (word(rt, holder + 0x1Cu) != 0u) {
            key = word(rt, holder + 0x1Cu) + base;
        } else {
            const u32 table = word(rt, holder + 0x18u);
            if (table == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF540u});
            key = word(rt, table + 0xCu) + base;
        }
        const u32 entry_object = word(rt, node + 0x14u);
        if (entry_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF594u});
        call(rt, ctx, 0x08A57B54u, {frame.at(0u), entry_object + 0xCu, holder + 0x18u, key});
        const u32 built = word(rt, frame.at(0u));
        if (built == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF5E0u});
        call(rt, ctx, 0x08A56974u, {built});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
        node = call(rt, ctx, 0x08B5F16Cu, {node});
    } while (node != end);
    give(ctx, end);
}

} // namespace st_08A50250
} // namespace gt::game

GT_DECOMP(0x08A50250u, gt::game::st_08A50250::func_08A50250, gt::ReturnKind::Word);
GT_DECOMP(0x08A50288u, gt::game::st_08A50250::func_08A50288, gt::ReturnKind::Word);
GT_DECOMP(0x08A506B8u, gt::game::st_08A50250::func_08A506B8, gt::ReturnKind::Word);
GT_DECOMP(0x08A50CB0u, gt::game::st_08A50250::func_08A50CB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A50F70u, gt::game::st_08A50250::func_08A50F70, gt::ReturnKind::Word);
GT_DECOMP(0x08A511E0u, gt::game::st_08A50250::func_08A511E0, gt::ReturnKind::Word);
GT_DECOMP(0x08A5159Cu, gt::game::st_08A50250::func_08A5159C, gt::ReturnKind::Word);
GT_DECOMP(0x08A527E8u, gt::game::st_08A50250::func_08A527E8, gt::ReturnKind::Word);
GT_DECOMP(0x08A5356Cu, gt::game::st_08A50250::func_08A5356C, gt::ReturnKind::Word);
GT_DECOMP(0x08A53D4Cu, gt::game::st_08A50250::func_08A53D4C, gt::ReturnKind::Word);
GT_DECOMP(0x08A54718u, gt::game::st_08A50250::func_08A54718, gt::ReturnKind::Word);
