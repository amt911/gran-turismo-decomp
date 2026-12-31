// Functions that share the helpers of this file.
#include "gt/globals/08CE0.hpp"
#include "gt/types/08B2.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct CallRegs {
    u32 second;
    u32 third;
    u32 fourth;
    u32 fifth;
    u32 sixth;
    u32 seventh;
    u32 eighth;
};
struct Reader {
    Game &game;
    u32 obj;
    u32 buf = 0;
    u32 ptr = 0;
    u32 end = 0;
    u32 window = 0;
    u32 out = 0;
    u32 out_end = 0;
    s32 count = 0;
    u32 wpos = 0;
    bool explicit_regs = false;

    u32 u16at(u32 a) { return u16_at(game, a); }
    void reload() {
        buf = word(game, obj + 4u);
        ptr = word(game, obj + 8u);
        end = word(game, obj + 0xCu);
        window = word(game, obj + 0x10u);
        out = word(game, obj + 0x18u);
        out_end = word(game, obj + 0x1Cu);
        count = static_cast<std::int16_t>(u16at(obj + 0x20u));
        wpos = u16at(obj + 0x22u);
    }
    void spill() {
        put(game, obj + 4u, buf);
        put(game, obj + 8u, ptr);
        put(game, obj + 0xCu, end);
        put(game, obj + 0x18u, out);
        put(game, obj + 0x1Cu, out_end);
        put16(game, obj + 0x20u, static_cast<std::uint16_t>(count));
        put16(game, obj + 0x22u, static_cast<std::uint16_t>(wpos));
    }
    void call_slot_plain(u32 slot) { call_virtual(game, obj, slot * 4u, {obj}); }
    void call_slot_regs(u32 slot, const CallRegs &regs) {
        if (!explicit_regs) {
            call_slot_plain(slot);
            return;
        }
        call_virtual(game, obj, slot * 4u, {obj, regs.second, regs.third, regs.fourth,
                                             regs.fifth, regs.sixth, regs.seventh, regs.eighth});
    }
    // count was negative and has had 16 added: take the next halfword (asking the input to refill when it is used up).
    void top_up_plain() {
        if (ptr == end) {
            spill();
            call_slot_plain(2u);
            reload();
        }
        buf |= u16at(ptr) << (static_cast<u32>(count) & 31u);
        ptr += 2u;
    }
    void drop_plain(u32 bits) {
        buf >>= (bits & 31u);
        count -= static_cast<s32>(bits);
        if (count < 0) {
            count += 16;
            top_up_plain();
        }
    }
    void top_up_regs(const CallRegs &regs) {
        if (ptr == end) {
            spill();
            call_slot_regs(2u, regs);
            reload();
        }
        buf |= u16at(ptr) << (static_cast<u32>(count) & 31u);
        ptr += 2u;
    }
    template <typename Regs>
    void drop_regs(u32 bits, Regs regs) {
        const u32 old_count = static_cast<u32>(count);
        const u32 old_buf = buf;
        buf >>= (bits & 31u);
        count -= static_cast<s32>(bits);
        if (count < 0) {
            count += 16;
            top_up_regs(regs(old_count, static_cast<u32>(count), old_buf, buf));
        }
    }
};
constexpr u32 kOrderTable = data_08CE0C50;
constexpr u32 kLengthBase = data_08CE0BD4;
constexpr u32 kDistBase = data_08CE0B5C;

} // namespace

// Decodes the compressed stream described by the object's reader fields, building and using Huffman tables.
// Returns 1 after a final block is flushed successfully, or 0 on failure.
GT_FUNCTION(0x08B25968u, inflate_compressed_stream, Word, (Game &game, Ptr<Object_08B24DA4> self)) {
    GT_FRAME(0x1A0u);
    const u32 sp = frame.at(0u);
    auto set8 = [&](Ptr<u8> a, u32 v) { *a = v; };
    Reader r{game, self};
    u32 result = 0;

    r.count = static_cast<std::int16_t>(r.u16at(self + 0x20u));
    self->f22 = 0u;
    r.buf = self->buffer;
    r.ptr = self->ptr;
    r.end = self->end;
    r.window = self->window;
    r.out = self->output;
    r.out_end = self->output_end;
    r.wpos = 0;
    if (r.count < 0) {
        r.count += 16;
        if (r.ptr == r.end) {
            self->count = static_cast<std::uint16_t>(r.count);
            self->ptr = r.end;
            r.call_slot_plain(2u);
            r.reload();
        }
        r.buf |= r.u16at(r.ptr) << (static_cast<u32>(r.count) & 31u);
        r.ptr += 2u;
    }

    bool failed = false;
    if (self->f28 != 0u) {
        const u32 first = r.buf & 0xFFFFu;
        r.drop_plain(16);
        if (first == 0x8B1Fu) {
            const u32 method = r.buf & 0xFFu;
            r.drop_plain(8);
            if (method != 8u) {
                failed = true;
            } else {
                const u32 flags = r.buf & 0xFFu;
                r.drop_plain(8);
                for (int i = 0; i < 6; ++i) r.drop_plain(8);
                const u32 extra = r.buf & 0xFFFFu;
                if (flags & 4u) {
                    for (u32 i = 0; i != extra; ++i) r.drop_plain(8);
                }
                if (flags & 8u) {
                    u32 c;
                    do {
                        c = r.buf & 0xFFu;
                        r.drop_plain(8);
                    } while (c != 0u);
                }
                if (flags & 0x10u) {
                    u32 c;
                    do {
                        c = r.buf & 0xFFu;
                        r.drop_plain(8);
                    } while (c != 0u);
                }
                if (flags & 2u) {
                    r.drop_plain(8);
                    r.drop_plain(8);
                }
            }
        } else {
            const u32 second = r.buf & 0xFFFFu;
            r.drop_plain(16);
            r.drop_plain(16);
            r.drop_plain(16);
            const u32 magic = first | (second << 16);
            if (magic != 0xFFF7EEC5u && magic != 0xFEFDDB45u) failed = true;
        }
    }

    u32 final_a1 = 0u;
    while (!failed) {
        const u32 final_block = r.buf & 1u;
        put(game, sp + 0x160u, final_block);
        r.drop_regs(1, [&](u32 old_count, u32 new_count, u32, u32) {
            return CallRegs{new_count, old_count, final_block, r.ptr, 0u, r.out, 0u};
        });
        const u32 kind = r.buf & 3u;
        r.drop_regs(2, [&](u32 old_count, u32, u32, u32 new_buf) {
            return CallRegs{old_count, 0u, new_buf, r.ptr, 0u, r.out, 0u};
        });
        if (kind == 2u) {
            const u32 hlit = (r.buf & 0x1Fu) + 0x101u;
            r.drop_regs(5, [&](u32 old_count, u32 new_count, u32 old_buf, u32) {
                return CallRegs{new_count, 0u, old_buf, r.ptr, 0u, r.out, old_count};
            });
            const u32 hdist = (r.buf & 0x1Fu) + 1u;
            r.drop_regs(5, [&](u32 old_count, u32 new_count, u32, u32) {
                return CallRegs{old_count, 0u, new_count, r.ptr, 0u, r.out, 0u};
            });
            const u32 hclen = (r.buf & 0xFu) + 4u;
            r.drop_regs(4, [&](u32 old_count, u32 new_count, u32, u32 new_buf) {
                return CallRegs{new_count, new_buf, old_count, r.ptr, 0u, r.out, 0u};
            });
            for (u32 i = 0; i < hclen; ++i) {
                set8(sp + u8_at(game, kOrderTable + i), r.buf & 7u);
                r.drop_regs(3, [&](u32 old_count, u32 new_count, u32, u32 new_buf) {
                    return CallRegs{old_count, new_buf, 0u, r.ptr, 0u, r.out, new_count};
                });
            }
            for (u32 i = hclen; i < 19u; ++i) set8(sp + u8_at(game, kOrderTable + i), 0u);
            Ptr<Object_08B24DF8> table = self->table;
            r.spill();
            const s32 used = static_cast<s32>(build_huffman_table(game, table, 0x600u, sp, 0x13u, 7u, 0u, 0u));
            r.explicit_regs = true;
            if (used < 0) { failed = true; break; }
            const Ptr<u8> lens = sp + 0x1Eu;
            const Ptr<Object_08B25968_clen_table> clen_table = address_of(table->clen_table);
            s32 remaining = static_cast<s32>(hlit + hdist);
            r.reload();
            Ptr<u8> writer = lens;
            u32 prev = 0;
            while (remaining > 0) {
                const Ptr<Object_08B25968_clen_table> entry = clen_table + ((r.buf & 0x7Fu) << 2);
                const u32 sym = r.u16at(entry);
                const u32 len = entry->length;
                r.count -= static_cast<s32>(len);
                r.buf >>= (len & 31u);
                if (r.count < 0) {
                    r.count += 16;
                    r.top_up_regs(CallRegs{r.buf, 0u, r.ptr, r.end, 0u, r.out, static_cast<u32>(r.count)});
                }
                if (sym < 16u) {
                    set8(writer, sym);
                    ++writer;
                    --remaining;
                    prev = sym;
                    continue;
                }
                u32 repeat;
                if (sym == 16u) {
                    repeat = (r.buf & 3u) + 3u;
                    r.drop_regs(2, [&](u32 old_count, u32 new_count, u32, u32 new_buf) {
                        return CallRegs{new_buf, new_count, r.ptr, r.end, 0u, r.out, old_count};
                    });
                } else if (sym == 17u) {
                    repeat = (r.buf & 7u) + 3u;
                    r.drop_regs(3, [&](u32 old_count, u32 new_count, u32, u32 new_buf) {
                        return CallRegs{new_buf, new_count, r.ptr, r.end, 0u, r.out, old_count};
                    });
                    prev = 0;
                } else if (sym == 18u) {
                    repeat = (r.buf & 0x7Fu) + 11u;
                    r.drop_regs(7, [&](u32 old_count, u32 new_count, u32, u32 new_buf) {
                        return CallRegs{new_buf, new_count, r.ptr, r.end, 0u, r.out, old_count};
                    });
                    prev = 0;
                } else {
                    failed = true;
                    break;
                }
                if (remaining < static_cast<s32>(repeat)) { failed = true; break; }
                for (u32 k = 0; k < repeat; ++k) set8(address_of(writer[k]), prev);
                writer += repeat;
                remaining -= static_cast<s32>(repeat);
            }
            if (failed) break;
            table = self->table;
            r.spill();
            const s32 lit_used = static_cast<s32>(build_huffman_table(game, table, 0x600u, lens, hlit, 9u, kLengthBase, 0x101u));
            if (lit_used < 0) { failed = true; break; }
            const Ptr<Object_08B24DF8_entry> dist_table = address_of(table->entries[lit_used]);
            const s32 dist_used = static_cast<s32>(
                build_huffman_table(game, pointer_cast<Object_08B24DF8>(dist_table), 0x600u - static_cast<u32>(lit_used), address_of(lens[hlit]), hdist, 6u, kDistBase, 0u));
            if (dist_used < 0) { failed = true; break; }
            if (inflate_huffman_block(game, self, table, pointer_cast<Object_08B2531C_2>(dist_table)) == 0u) { failed = true; break; }
            r.reload();
        } else if (kind == 0u) {
            r.drop_regs(static_cast<u32>(r.count) & 7u, [&](u32 old_count, u32 new_count, u32 old_buf, u32) {
                return CallRegs{new_count, old_count, old_buf, r.ptr, 0u, r.out, old_count};
            });
            const u32 length = r.buf & 0xFFFFu;
            r.drop_regs(16, [&](u32, u32 new_count, u32, u32 new_buf) {
                return CallRegs{new_count, new_count - 16u, r.ptr, r.ptr, new_buf, r.out, new_count};
            });
            const u32 inverse = r.buf & 0xFFFFu;
            r.drop_regs(16, [&](u32, u32 new_count, u32 old_buf, u32 new_buf) {
                return CallRegs{new_count, new_count, new_buf, r.ptr, old_buf, r.out, new_count};
            });
            if (length != (inverse ^ 0xFFFFu)) { failed = true; break; }
            const u32 wpos_a1 = r.wpos + 1u;
            final_a1 = wpos_a1;
            for (u32 i = 0; i != (length & 0xFFFFu) ; ++i) {
                const u32 byte = r.buf & 0xFFu;
                put8(game, r.out, byte);
                if (r.window != 0u) {
                    put8(game, r.window + r.wpos, byte);
                    r.wpos = (r.wpos + 1u) & 0x7FFFu;
                }
                ++r.out;
                if (r.out == r.out_end) {
                    r.spill();
                    r.call_slot_regs(3u, CallRegs{wpos_a1, static_cast<u32>(r.count), r.buf, r.ptr,
                                                  0u, r.out, 0u});
                    r.reload();
                }
                r.drop_regs(8, [&](u32, u32 new_count, u32, u32 new_buf) {
                    return CallRegs{wpos_a1, new_count, new_buf, r.ptr, 0u, r.out, 0u};
                });
            }
        } else if (kind == 1u) {
            u32 p = sp + 0x1Eu;
            for (; p < sp + 0xAEu; ++p) set8(p, 8u);
            for (; p < sp + 0x11Eu; ++p) set8(p, 9u);
            for (; p < sp + 0x136u; ++p) set8(p, 7u);
            for (; p < sp + 0x13Eu; ++p) set8(p, 8u);
            for (u32 q = sp; q < sp + 0x1Eu; ++q) set8(q, 5u);
            const Ptr<Object_08B24DF8> table = self->table;
            r.spill();
            const u32 used = build_huffman_table(game, table, 0x600u, sp + 0x1Eu, 0x120u, 9u, kLengthBase, 0x101u);
            r.explicit_regs = true;
            const Ptr<Object_08B24DF8_entry> dist_table = address_of(table->entries[used]);
            build_huffman_table(game, pointer_cast<Object_08B24DF8>(dist_table), 0x600u - used, sp, 0x1Eu, 5u, kDistBase, 0u);
            if (inflate_huffman_block(game, self, table, pointer_cast<Object_08B2531C_2>(dist_table)) == 0u) { failed = true; break; }
            r.reload();
        } else {
            failed = true;
            break;
        }
        if (word(game, sp + 0x160u) != 0u) {
            r.spill();
            r.call_slot_regs(3u, CallRegs{final_a1, static_cast<u32>(r.count), r.buf, r.ptr,
                                          0u, r.out, 0u});
            result = 1u;
            break;
        }
    }
    return failed ? 0u : result;
}

} // namespace gt::game
