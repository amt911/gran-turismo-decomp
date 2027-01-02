// Functions from 08C70000 on, in address order.
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"

namespace gt::game {

using namespace structured;

// Ors added_flags into the flags at +0xC of the base at a0 plus the vtable offset -0xC; returns a0.
GT_FUNCTION(0x08C70034u, set_flag_bits_2, Word, (Game &game, Ptr<Object_08C70034> self, u32 added_flags)) {
    const u32 table = self->method_table;
    const Ptr<Object_08C70034_base> base = self + word(game, table + 0xFFFFFFF4u);
    const u32 flags = base->flags | added_flags;
    base->flags = flags;
    return self;
}

// clear_flag_bits_2 with other constants:
GT_FUNCTION(0x08C70054u, clear_flag_bits_3, Word, (Game &game, Ptr<u32> self, u32 bits)) {
    const u32 mask = ~bits;
    const Ptr<Object_08C70054_base> base = self + word(game, *self - 0xCu);
    const u32 state = base->flags & mask;
    base->flags = state;
    return self;
}

GT_FUNCTION(0x08C7030Cu, func_08C7030C, Word, (Game &game, u32 stream)) {
    return flush_stream(game, stream);
}

// Copies the two-word pair at `pair` into the sub-object at self + first[-3] (first = pair[0]), then calls
// 0x08C54A7C with that sub-object and the third argument.
GT_FUNCTION(0x08C7089Cu, func_08C7089C, Word, (Game &game, Ptr<Object_08C7089C> self, Ptr<Object_08C7089C_1> pair_value, u32 argument_value)) {
    const u32 first = pair_value->f0;
    const u32 second = pair_value->f4;
    {
        GT_FRAME(0x10u);
        self->f0 = first;
        put(game, self + word(game, first - 0xCu), second);
        const u32 inner = self + word(game, self->f0 - 0xCu);
        return Ios_init(game, inner, argument_value);
    }
}

// Copies the pair {word, word+4} from a1 into the object at a0 + word(a1[0] - 0xC); returns nothing.
GT_FUNCTION(0x08C70988u, copy_pair_by_table_offset, Void, (Game &game, Ptr<Object_08C70988> self, Ptr<Object_08C70988_1> src)) {
    const u32 first = src->f0;
    const u32 second = src->f4;
    const u32 offset = word(game, first - 0xCu);
    self->f0 = first;
    put(game, self + offset, second);
}

GT_FUNCTION(0x08C709A4u, func_08C709A4, Void, (Game &game, Ptr<Object_08C709A4> self)) {
    const u32 offset = word(game, self->method_table - 0xCu);
    func_08C709B8(game, self + offset);
}

GT_FUNCTION(0x08C709B8u, func_08C709B8, Void, (Game &game, Ptr<Object_08C6FF80> self)) {
    self->method_table = methods_08CDBD94;
    const u32 value = methods_08CDB088;
    const Ptr<Object_08C6FF80> answer = self;
    const Ptr<Object_08B6534C> subobject = address_of(self->subobject);
    answer->subobject.method_table = value;
    destroy_callback_list_and_reference(game, subobject);
}

GT_FUNCTION(0x08C709DCu, func_08C709DC, Void, (Game &game, Ptr<Object_08C709A4> self)) {
    const u32 offset = word(game, self->method_table - 0xCu);
    destroy_and_delete_3(game, self + offset);
}

// Installs the vtables at +0 and +4, constructs the member at +4, then tail-calls the base destructor with self.
GT_FUNCTION(0x08C709F0u, destroy_and_delete_3, Void, (Game &game, Ptr<Object_08C6FF80> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDBD94;
        self->subobject.method_table = methods_08CDB088;
        destroy_callback_list_and_reference(game, address_of(self->subobject));
    }
    operator_delete(game, self);
}

// Installs a vtable and writes the second word at the offset the vtable gives.
GT_FUNCTION(0x08C70A34u, install_vtable_and_word, Word, (Game &game, Ptr<Object_08C70A34> self, Ptr<Object_08C70A34_1> object)) {
    const u32 table = object->method_table;
    const u32 value = object->f4;
    const u32 offset = word(game, table - 12u);
    self->f0 = table;
    put(game, self + offset, value);
    return offset;
}

// self is the object, value the value to accept: builds a temporary at sp+0x20 via construct_stream_sentry and, through the virtual
// slot 3 (or slot 4 for flag values 0x40 and 8) of the holder at +0x80 of the sub-object, asks it to accept the value; a
// non-zero answer sets bit 0 of the sub-object's +0x14 through Ios_clear. The tail clears the +0x2000 flag path via
// has_uncaught_exception. Returns self in v0.
GT_FUNCTION(0x08C70A50u, write_integer_to_stream, Word, (Game &game, Ptr<Object_08C70A50> self, u32 value)) {
    GT_FRAME(0x50u);
    construct_stream_sentry(game, frame.at(0x20u), self);
    catching(game, [&] {
        if (u8_at(game, frame.at(0x20u)) != 0u) {
            const u32 vtable = self->method_table;
            const u32 offset = word(game, vtable - 0xCu);
            const Ptr<Object_08C70A50_base_object> base_object = self + offset;
            Ptr<Object_08C70A50_base_object> object = base_object;
            if (base_object->f75 == 0u) {
                base_object->fill_char = func_08C5477C(game, base_object, 0x20u);
                base_object->f75 = 1u;
                object = self + word(game, self->method_table - 0xCu);
            }
            const u32 selector = static_cast<u32>(base_object->fill_char);
            const u32 flags = object->flags & 0x4Au;
            const Ptr<Object_08C70A50_holder> holder = object->f80;
            if (holder == 0u) {
                throw_bad_cast(game);
                begin_catch(game, 0u);
                const Ptr<Object_08C70A50_sub> sub = self + word(game, self->method_table - 0xCu);
                const u32 field = sub->f14 | 1u;
                if ((sub->f10 & 1u) == 0u) end_catch(game);
                sub->f14 = field;
            } else {
                const u32 position = object->position;
                const bool high_slot = flags == 0x40u || flags == 0x08u;
                const Ptr<Object_08C70A50_scratch> scratch = high_slot ? frame.at(0x18u) : frame.at(0x08u);
                scratch->f4 = position < 1u ? 1u : 0u;
                scratch->position = position;
                const u32 table = holder->method_table;
                const u32 method = word(game, table + (high_slot ? 0x10u : 0x0Cu));
                high_word_before(game, position);  // a method that leaves v1 alone answers with the position
                const GuestResult result = call_pointer(game, method, {holder, scratch, object, selector, value, table});
                const u32 answer = result.v0;
                const u32 flag = result.v1;
                const Ptr<Object_08C70A50_copy> copy = high_slot ? frame.at(0x10u) : frame.at(0x00u);
                put(game, frame.at(0x34u), flag);
                copy->f0 = answer;
                put(game, frame.at(0x30u), answer);
                copy->f4 = flag;
                if ((flag & 0xFFu) != 0u) {
                    const Ptr<Object_08C70A50_sub_v2> sub = self + word(game, self->method_table - 0xCu);
                    Ios_clear(game, pointer_cast<Object_08C54CFC>(sub), sub->f14 | 1u);
                }
            }
        }
    }, [&](u32 exception) { mark_stream(game, self, exception); });
    const Ptr<u32> handle = word(game, frame.at(0x24u));
    const Ptr<Object_08C70A50_head> head = handle + word(game, *handle - 0xCu);
    if ((head->flags & 0x2000u) != 0u && has_uncaught_exception(game) == 0u) {
        const Ptr<u32> base = word(game, frame.at(0x24u));
        const Ptr<Object_08C70A50_sub_v3> sub = base + word(game, *base - 0xCu);
        const u32 slot_object = sub->f78;
        if (slot_object != 0u && call_virtual(game, slot_object, 0x18u, {slot_object}).v0 == 0xFFFFFFFFu) {
            const Ptr<u32> again = word(game, frame.at(0x24u));
            const Ptr<Object_08C70A50_ios> ios = again + word(game, *again - 0xCu);
            Ios_clear(game, pointer_cast<Object_08C54CFC>(ios), ios->flags | 1u);
        }
    }
    return self;
}

GT_FUNCTION(0x08C70D24u, func_08C70D24, Word, (Game &game, u32 self, u32 value)) {
    return write_integer_to_stream(game, self, value);
}

// Picks the unsigned or signed form of a short by the stream base flags and formats it.
GT_FUNCTION(0x08C70D2Cu, write_short_to_stream, Word, (Game &game, Ptr<Object_08C70D2C> stream, u32 number)) {
    const u32 wide = static_cast<u32>(static_cast<s32>(static_cast<s16>(number)));
    const u32 vtable = stream->method_table;
    const Ptr<Object_08C70D2C_base> base = stream + word(game, vtable - 0xCu);
    const u32 flags = base->flags;
    const u32 mode = flags & 0x4Au;
    const bool as_unsigned = mode == 0x40u || mode == 0x8u;
    return write_integer_to_stream(game, pointer_cast<Object_08C70A50>(stream), as_unsigned ? (wide & 0xFFFFu) : wide);
}

GT_FUNCTION(0x08C70FD8u, func_08C70FD8, Word, (Game &game, u32 base, u32 offset)) {
    return write_unsigned_long_to_stream(game, base, offset);
}

GT_FUNCTION(0x08C70FE0u, func_08C70FE0, Word, (Game &game, u32 a0, u32 a1)) {
    return write_unsigned_long_to_stream(game, a0, a1 & 0xFFFFu);
}

// Guarded call of the virtual at slot 0x8 of the object's host (derived + 0x80) with a byte value; sets state bit 0 when the call
// reports failure or the stream's buffer cannot sync. Returns `object`.
GT_FUNCTION(0x08C70FE8u, write_bool_to_stream, Word, (Game &game, Ptr<u32> object, u32 value)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u8, local_4, 4u);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    construct_stream_sentry(game, frame.at(0x10u), object);
    catching(game, [&] {
        if (u8_at(game, frame.at(0x10u)) != 0u) {
            const Ptr<Object_08C70FE8_derived> derived = object + word(game, *object - 0xCu);
            const u32 host = derived->host;
            if (host == 0u) throw_bad_cast(game);  // throws std::bad_cast
            const u32 count = derived->f78;
            const u32 empty = count < 1u ? 1u : 0u;
            if (derived->f75 == 0u) {
                derived->fill_char = func_08C5477C(game, derived, 0x20u);
                derived->f75 = 1u;
            }
            const u32 local = frame.at(8u);
            put(game, local, count);
            put8(game, local + 4u, empty);
            const u32 fill = static_cast<u32>(derived->fill_char);
            const GuestResult result = call_virtual(game, host, 0x8u, {host, local, derived, fill, value & 0xFFu});
            local_0 = result.v0;
            local_20 = result.v0;
            local_24 = result.v1;
            local_4 = result.v1;
            if ((result.v1 & 0xFFu) != 0u) {
                const Ptr<Object_08C70FE8_owner> owner = object + word(game, *object - 0xCu);
                Ios_clear(game, pointer_cast<Object_08C54CFC>(owner), owner->flags | 1u);
            }
        }
    }, [&](u32 exception) { mark_stream(game, object, exception); });
    const Ptr<u32> guard = word(game, frame.at(0x14u));
    const Ptr<Object_08C70FE8_stream> stream = guard + word(game, *guard - 0xCu);
    if ((stream->fC & 0x2000u) == 0u) return object;
    if (has_uncaught_exception(game) != 0u) return object;
    const Ptr<u32> again = word(game, frame.at(0x14u));
    const Ptr<Object_08C70FE8_inner> inner = again + word(game, *again - 0xCu);
    const u32 held = inner->held;
    if (held == 0u) return object;
    if (call_virtual(game, held, 0x18u, {held}).v0 != 0xFFFFFFFFu) return object;
    const Ptr<u32> last = word(game, frame.at(0x14u));
    const Ptr<Object_08C70FE8_base> base = last + word(game, *last - 0xCu);
    Ios_clear(game, pointer_cast<Object_08C54CFC>(base), base->f14 | 1u);
    return object;
}

// 0x08C71F74 (a0 = the stream object (iostream-like virtual base at its vtable[-3]), a1 = a value; v0 = a0): after 0x08C70314(&sentry, stream) the byte at frame + 0
// says whether the stream was ready; the second frame word is the stream the sentry works on. Ready with a value: 0x08B6065C(value, [base + 0x78]) = 0 sets error
// bits 4; ready without one, or not ready with none, sets bit 1; both go through 0x08C54CFC(base, bits | [base + 0x14]). When the flag word at base + 0xC has
// the bit 0x2000 and 0x08B62318() answers 0, the virtual +0x18 of the object at [sentry stream base + 0x78] runs and an answer of -1 sets bit 1 the same way.
GT_FUNCTION(0x08C71F74u, insert_stream_buffer, Word, (Game &game, Ptr<u32> stream, u32 value)) {
    GT_FRAME(0x20u);
    const auto virtual_base = [&](Ptr<u32> object) { return object + word(game, *object - 0xCu); };
    construct_stream_sentry(game, frame.at(0u), stream);
    catching(game, [&] {
        const bool ready = u8_at(game, frame.at(0u)) != 0u;
        u32 error_bits = 0u;
        bool failed = false;
        if (ready) {
            if (value == 0u) {
                error_bits = 1u;
                failed = true;
            } else if (copy_stream_buffer(game, value, word(game, virtual_base(stream) + 0x78u)) == 0u) {
                error_bits = 4u;
                failed = true;
            }
        } else if (value == 0u) {
            error_bits = 1u;
            failed = true;
        }
        if (failed) {
            const Ptr<Object_08C71F74_base> base = virtual_base(stream);
            Ios_clear(game, pointer_cast<Object_08C54CFC>(base), error_bits | base->f14);
        }
    }, [&](u32 exception) { mark_stream(game, stream, exception); });
    const Ptr<u32> sentry_stream = word(game, frame.at(4u));
    if ((word(game, virtual_base(sentry_stream) + 0xCu) & 0x2000u) == 0u) return stream;
    if (has_uncaught_exception(game) != 0u) {
        return stream;
    }
    const Ptr<Object_08C71F74_target> target = word(game, virtual_base(word(game, frame.at(4u))) + 0x78u);
    if (target == 0u) {
        return stream;
    }
    if (call_pointer(game, target->method_table->f18, {target}).v0 == 0xFFFFFFFFu) {
        const Ptr<Object_08C71F74_base_v2> base = virtual_base(word(game, frame.at(4u)));
        Ios_clear(game, pointer_cast<Object_08C54CFC>(base), base->f14 | 1u);
    }
    return stream;
}

// ostream::put(stream, character): stores the low byte through the stream buffer (at the virtual base + 0x78) or overflows it; a failed
// write sets the error bit of the stream state. Then the sentry on the frame syncs the buffer if asked to. Returns the stream.
GT_FUNCTION(0x08C72194u, put_character_2, Word, (Game &game, Ptr<u32> stream, u32 character)) {
    GT_FRAME(0x20u);
    const auto stream_part = [&](Ptr<u32> object) { return object + word(game, *object - 0xCu); };
    const auto set_error = [&](Ptr<Object_08C72194_part_set_error> part) { Ios_clear(game, pointer_cast<Object_08C54CFC>(part), part->f14 | 1u); };
    construct_stream_sentry(game, frame.at(0u), stream);
    catching(game, [&]() {
        if (u8_at(game, frame.at(0u)) != 0u) {
            const Ptr<Object_08C72194_buffer> buffer = word(game, stream_part(stream) + 0x78u);
            const Ptr<Object_08C72194_put_pointer> put_pointer = buffer->put_pointer;
            const u32 end_pointer = buffer->end_pointer;
            if (put_pointer < end_pointer) {
                // The original compares the zero-extended byte with -1 here, which never matches.
                put_pointer->character = character & 0xFFu;
                buffer->put_pointer = buffer->put_pointer + 1u;
            } else {
                const u32 answer = call_virtual(game, buffer, 0x34u, {buffer, character & 0xFFu}).v0;
                if (answer == 0xFFFFFFFFu) set_error(stream_part(stream));
            }
        }
    }, [&](u32 exception) {
        mark_stream(game, stream, exception);
    });
    const Ptr<Object_08C72194_part> part = stream_part(word(game, frame.at(4u)));
    if ((part->fC & 0x2000u) != 0u && has_uncaught_exception(game) == 0u) {
        const u32 buffer = word(game, stream_part(word(game, frame.at(4u))) + 0x78u);
        if (buffer != 0u && call_virtual(game, buffer, 0x18u, {buffer}).v0 == 0xFFFFFFFFu) set_error(stream_part(word(game, frame.at(4u))));
    }
    return stream;
}

// 0x08C501D8: j 0x08C50034; nop
// 0x08C723C0: j 0x08C72194; addu a1, zero, zero
GT_FUNCTION(0x08C723C0u, func_08C723C0, Word, (Game &game, u32 stream)) {
    return put_character_2(game, stream, 0x0u);
}

// ---- 0x08C723C8: 0x08C5477C(this + *(vtable - 0xC), 0xA); 0x08C72194(this, that); tail 0x08C7030C(that). ----
GT_FUNCTION(0x08C723C8u, end_line_and_flush, Word, (Game &game, Ptr<Object_08C723C8> self)) {
    const u32 vtable = self->method_table;
    const u32 offset = word(game, vtable - 0xCu);
    u32 second;
    {
        GT_FRAME(0x10u);
        const u32 first = func_08C5477C(game, self + offset, 0xAu);
        second = put_character_2(game, address_of(self->method_table), first);
    }
    return func_08C7030C(game, second);
}

// Checks a lookup (0x08C70314 frame, self, key) and calls the virtual +0x30 with (value, key); a mismatch sets the state
// error bit. Then the sentry's sync/exception check runs. v0 = self.
GT_FUNCTION(0x08C7240Cu, write_characters_2, Word, (Game &game, Ptr<u32> self, u32 value, u32 key)) {
    GT_FRAME(0x20u);
    const auto part = [&](Ptr<u32> object) { return object + word(game, *object - 0xCu); };
    const auto set_error = [&](Ptr<Object_08C7240C_p_set_error> p) { Ios_clear(game, pointer_cast<Object_08C54CFC>(p), p->f14 | 1u); };
    const auto finish = [&]() -> u32 {
        const Ptr<u32> sentry = word(game, frame.at(4u));
        if ((word(game, part(sentry) + 0xCu) & 0x2000u) != 0u && has_uncaught_exception(game) == 0u) {
            const u32 buffer = word(game, part(word(game, frame.at(4u))) + 0x78u);
            if (buffer != 0u && call_virtual(game, buffer, 0x18u, {buffer}).v0 == 0xFFFFFFFFu) {
                set_error(part(word(game, frame.at(4u))));
            }
        }
        return self;
    };
    construct_stream_sentry(game, frame.at(0u), self);
    if (u8_at(game, frame.at(0u)) != 0u) {
        catching(game, [&] {
            const u32 target = word(game, part(self) + 0x78u);
            const u32 answer = call_virtual(game, target, 0x30u, {target, value, key}).v0;
            if (answer != key) set_error(part(self));
        }, [&](u32 exception) {
            mark_stream(game, self, exception);
        });
    }
    return finish();
}

// Formats the record of self (length +8 >= 2, byte +0x75 marking a cached byte +0x74) into a stack buffer and asks the
// object at +0x78 through virtual +0x30; a mismatch sets the state error bit, then count +8 is cleared. Then the sentry's
// sync/exception check runs. v0 = self.
GT_FUNCTION(0x08C72614u, insert_character_2, Word, (Game &game, Ptr<u32> self, u32 character)) {
    GT_FRAME(0x50u);
    const auto part = [&](Ptr<u32> object) { return object + word(game, *object - 0xCu); };
    const auto set_error = [&](Ptr<Object_08C72614_p_set_error> p) { (void)Ios_clear(game, pointer_cast<Object_08C54CFC>(p), p->flags | 1u); };
    const u32 flag_slot = frame.at(0u);
    const u32 sentry_slot = frame.at(4u);
    GT_LOCAL(u8, char_slot, 0x10u);
    const auto finish = [&]() {
        const Ptr<u32> sentry = word(game, sentry_slot);
        if ((word(game, part(sentry) + 0xCu) & 0x2000u) != 0u && has_uncaught_exception(game) == 0u) {
            const u32 buffer = word(game, part(word(game, sentry_slot)) + 0x78u);
            if (buffer != 0u && call_virtual(game, buffer, 0x18u, {buffer}).v0 == 0xFFFFFFFFu) {
                set_error(part(word(game, sentry_slot)));
            }
        }
        return self;
    };
    char_slot = character;
    (void)construct_stream_sentry(game, flag_slot, self);
    return catching(game, [&]() -> u32 {
        if (u8_at(game, flag_slot) != 0u) {
            const Ptr<Object_08B659B4> record = part(self);
            const u32 count = record->width;
            const auto send = [&](u32 piece, u32 kept) {
                const Ptr<Object_08C72614_p_set_error> target = part(self);
                const u32 object = target->f78;
                if (call_virtual(game, object, 0x30u, {object, piece, kept}).v0 != kept) set_error(target);
                put(game, part(self) + 8u, 0u);
            };
            if (static_cast<s32>(count) >= 2) {
                if (record->has_fill == 0u) {
                    record->fill_char = func_08C5477C(game, record, 0x20u);
                    record->has_fill = 1u;
                }
                Frame piece_frame(game, (count + 0x1Eu) & ~0xFu);
                const u32 piece = piece_frame.at(0u);
                (void)write_padded_number(game, record, static_cast<u32>(record->fill_char), piece, &char_slot, count, 1u, 0u);
                send(piece, count);
                return finish();
            }
            send(address_of(char_slot), 1u);
        }
        return finish();
    }, [&](u32 exception) -> u32 {
        mark_stream(game, self, exception);
        return finish();
    });
}

GT_FUNCTION(0x08C72BD4u, func_08C72BD4, Word, (Game &game, u32 stream, u32 text)) {
    return insert_c_string(game, stream, text);
}

GT_FUNCTION(0x08C72BDCu, func_08C72BDC, Word, (Game &game, u32 stream, u32 text)) {
    return insert_c_string(game, stream, text);
}

GT_FUNCTION(0x08C72BE4u, func_08C72BE4, Void, (Game &game, Ptr<Object_08C5457C> self)) {
    self->method_table = methods_08CDBDF0;
    release_reference_3(game, address_of(self->locale));
}

GT_FUNCTION(0x08C72BF8u, Streambuf_destroy, Void, (Game &game, Ptr<Object_08C5457C> self)) {
    self->method_table = methods_08CDBDF0;
    release_reference_3(game, address_of(self->locale));
}

GT_FUNCTION(0x08C72C0Cu, Streambuf_destroy_and_free, Void, (Game &game, Ptr<Object_08C5457C> self)) {
    self->method_table = methods_08CDBDF0;
    {
        GT_FRAME(0x10u);
        release_reference_3(game, address_of(self->locale));
    }
    operator_delete(game, self);
}

// 0x08C72C44 (a0 = object, object): copy_shared_reference(a0, object + 0x1C) runs, then v0 = a0.
GT_FUNCTION(0x08C72C44u, get_shared_reference, Word, (Game &game, u32 self, Ptr<Object_08C72C44_1> object)) {
    Ptr<Object_08B5C450> second = address_of(object->f1C);
    GT_FRAME(0x10u);
    copy_shared_reference(game, self, second);
    return self;
}

GT_FUNCTION(0x08C72C70u, func_08C72C70, Word, (Game &game, Ptr<Object_08C72C70> self)) {
    const Ptr<Object_08C72C70_vtable> vtable = self->method_table;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

// 0x08C72CF8 (a0 = destination, a1 = pointer to the object whose virtual +0x14 runs, a2 = an 8-word descriptor): the descriptor
// is copied to the stack at sp, the virtual gets (sp + 0x20, a1, sp) and the words it leaves at sp+0x20..0x3C are copied to the
// destination's +0..+0x1C; v0 = the destination.
GT_FUNCTION(0x08C72CF8u, call_virtual_with_descriptor, Word, (Game &game, Ptr<u32> destination, Ptr<Object_08C72CF8_1> holder, Ptr<u32> descriptor)) {
    GT_FRAME(0x50u);
    const Ptr<Object_08C72CF8_object> object = holder->f0;
    u32 values[8];
    for (u32 index = 0u; index < 8u; ++index) {
        values[index] = descriptor[index];
        put(game, frame.at(index * 4u), values[index]);
    }
    low_word_before(game, values[0]); call_address(game, object->function_address, {frame.at(0x20u), holder, frame.at(0u)});
    u32 output[8];
    for (u32 index = 0u; index < 8u; ++index) output[index] = word(game, frame.at(0x20u + index * 4u));
    for (u32 index = 0u; index < 8u; ++index) destination[index] = output[index];
    return destination;
}

GT_FUNCTION(0x08C72DB0u, func_08C72DB0, Word, (Game &game, Ptr<Object_08C72DB0> self)) {
    const Ptr<Object_08C72DB0_vtable> vtable = self->method_table;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08C72DC4u, func_08C72DC4, Word, (Game &game, Ptr<Object_08C72DC4> self)) {
    return self->f8;
}

GT_FUNCTION(0x08C72DCCu, func_08C72DCC, Word, (Game &game, Ptr<Object_08C72DCC> self)) {
    return self->fC;
}

// Adds amount to the field at +8.
GT_FUNCTION(0x08C72DD4u, func_08C72DD4, Word, (Game &game, Ptr<Object_08C72DD4> object, u32 amount)) {
    const u32 value = object->f8 + amount;
    object->f8 = value;
    return value;
}

GT_FUNCTION(0x08C72DE4u, func_08C72DE4, Word, (Game &game, Ptr<Object_08C72DE4> self)) {
    const Ptr<Object_08C72DE4_vtable> vtable = self->method_table;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08C72DF8u, func_08C72DF8, Word, (Game &game, Ptr<Object_08C72DF8> self)) {
    return self->f4;
}

GT_FUNCTION(0x08C72E00u, func_08C72E00, Word, (Game &game, Ptr<Object_08C72E00> self)) {
    return self->f18;
}

GT_FUNCTION(0x08C72E08u, func_08C72E08, Word, (Game &game, Ptr<Object_08C72E08> self)) {
    return self->f14;
}

// Adds amount to the word at self+0x14; returns the sum.
GT_FUNCTION(0x08C72E10u, func_08C72E10, Word, (Game &game, Ptr<Object_08C72E10> self, u32 amount)) {
    const u32 sum = self->f14 + amount;
    self->f14 = sum;
    return sum;
}

GT_FUNCTION(0x08C72E20u, func_08C72E20, Word, (Game &game, Ptr<Object_08C72E20> self)) {
    const Ptr<Object_08C72E20_vtable> vtable = self->method_table;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

// Constructor: vtable, six zero words, then the member at +0x1C.
GT_FUNCTION(0x08C72E34u, Streambuf_construct_3, Void, (Game &game, Ptr<Object_08C5457C> self)) {
    self->method_table = methods_08CDBDF0;
    self->read_base = 0u;
    self->f8 = 0u;
    self->read_end = 0u;
    self->write_base = 0u;
    self->write_position = 0u;
    self->write_end = 0u;
    retain_global_object_reference(game, address_of(self->locale));
}

// Streambuf_construct_3 with other constants:
GT_FUNCTION(0x08C72E64u, Streambuf_construct_4, Void, (Game &game, Ptr<Object_08C5457C> self)) {
    self->method_table = methods_08CDBDF0;
    self->read_base = 0u;
    self->f8 = 0u;
    self->read_end = 0u;
    self->write_base = 0u;
    self->write_position = 0u;
    self->write_end = 0u;
    retain_global_object_reference(game, address_of(self->locale));
}

GT_FUNCTION(0x08C72E94u, func_08C72E94, Void, (Game &game, Ptr<Object_08C72E94> self, u32 first, u32 second, u32 third)) {
    self->fC = third;
    self->f4 = first;
    self->f8 = second;
}

GT_FUNCTION(0x08C72EA4u, func_08C72EA4, Word, (Game &game, Ptr<Object_08C72EA4> self)) {
    return self->f10;
}

// Initialises three fields.
GT_FUNCTION(0x08C72EACu, func_08C72EAC, Void, (Game &game, Ptr<Object_08C72EAC> object, u32 start_value, u32 value)) {
    object->f18 = value;
    object->f10 = start_value;
    object->f14 = start_value;
}

GT_FUNCTION(0x08C72EBCu, Streambuf_imbue, Void, (Game &)) {
}

GT_FUNCTION(0x08C72EC4u, Streambuf_setbuf, Word, (Game &, u32 first)) {
    return first;
}

// Initialises the record: two -1 words and six zeros; returns it.
GT_FUNCTION(0x08C72ECCu, Streambuf_seekpos, Word, (Game &game, Ptr<Object_08C5457C> self)) {
    self->method_table = 0xFFFFFFFFu;
    self->read_base = 0xFFFFFFFFu;
    for (u32 offset = 0x8u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    return self;
}

GT_FUNCTION(0x08C72EFCu, Streambuf_sync, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C72F04u, Streambuf_showmanyc, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C72F0Cu, Streambuf_overflow, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// Copy constructor: copies the fields, then tail-calls the member copy at +0x1C.
GT_FUNCTION(0x08C72F14u, Streambuf_construct, Word, (Game &game, Ptr<Object_08C5457C> self, Ptr<Object_08C72F14_1> source)) {
    const Ptr<Object_0880D054_2> last = source->f14;
    const Ptr<Object_0880D054_2> first = source->f4;
    const Ptr<Object_0880D054_2> second = source->f8;
    self->write_position = last;
    const Ptr<Object_0880D054_2> third = source->fC;
    const Ptr<Object_0880D054_2> fourth = source->f10;
    const Ptr<Object_0880D054_2> fifth = source->f14;
    self->method_table = methods_08CDBDF0;
    self->read_base = first;
    self->f8 = second;
    self->read_end = third;
    self->write_base = fourth;
    self->write_end = fifth;
    return copy_shared_reference(game, address_of(self->locale), address_of(source->f1C));
}

// Streambuf_construct with other constants:
GT_FUNCTION(0x08C72F60u, Streambuf_construct_2, Word, (Game &game, Ptr<Object_08C5457C> self, Ptr<Object_08C72F60_1> source)) {
    const Ptr<Object_0880D054_2> last = source->last;
    const Ptr<Object_0880D054_2> first = source->f4;
    const Ptr<Object_0880D054_2> second = source->f8;
    self->write_position = last;
    const Ptr<Object_0880D054_2> third = source->fC;
    const Ptr<Object_0880D054_2> fourth = source->f10;
    const Ptr<Object_0880D054_2> fifth = source->last;
    self->method_table = methods_08CDBDF0;
    self->read_base = first;
    self->f8 = second;
    self->read_end = third;
    self->write_base = fourth;
    self->write_end = fifth;
    return copy_shared_reference(game, address_of(self->locale), address_of(source->f1C));
}

GT_FUNCTION(0x08C72FACu, func_08C72FAC, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C72FB4u, Streambuf_underflow, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C72FBCu, Streambuf_pbackfail, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// Next byte of a buffered stream; the virtual refill (slot +0x28) when it is empty.
GT_FUNCTION(0x08C7303Cu, read_next_byte, Word, (Game &game, Ptr<Object_08C7303C> self)) {
    const Ptr<Object_08C7303C_cursor> cursor = self->f8;
    if (cursor < self->end) {
        const u32 result = cursor->f0;
        self->f8 = cursor + 1u;
        return result;
    }
    const Ptr<Object_08C7303C_vtable> vtable = self->method_table;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self, cursor, cursor + 1u}).v0;
}

// Pops one byte from a buffered stack, or asks the virtual refill when empty.
GT_FUNCTION(0x08C730E4u, unget_byte, Word, (Game &game, Ptr<Object_08C730E4> self)) {
    const u32 top = self->top;
    const u32 bottom = self->bottom;
    if (bottom < top) {
        self->top = top - 1u;
        return u8_at(game, top - 1u);
    }
    const Ptr<Object_08C730E4_vtable> vtable = self->method_table;
    const u32 target = vtable->method;
    low_word_before(game, target);
    return call_pointer(game, target, {self, 0xFFFFFFFFu, top, top - 1u}).v0;
}

// Writes one byte to a buffered stream, or calls the virtual overflow when full.
GT_FUNCTION(0x08C7311Cu, write_byte, Word, (Game &game, Ptr<Object_08C7311C> self, u32 input_byte)) {
    const Ptr<Object_08C7311C_at_> at = self->cursor;
    const u32 end = self->end;
    const u32 character = static_cast<u32>(static_cast<s32>(static_cast<s8>(input_byte)));
    if (at < end) {
        at->f0 = static_cast<u8>(character);
        const Ptr<Object_08C7311C_at_> next = self->cursor + 1u;
        self->cursor = next;
        return character & 0xFFu;
    }
    const Ptr<Object_08C7311C_vtable> vtable = self->method_table;
    const u32 target = vtable->method;
    low_word_before(game, target);
    return call_pointer(game, target, {self, character & 0xFFu}).v0;
}

// Streambuf_seekpos with other constants:
GT_FUNCTION(0x08C7324Cu, Streambuf_seekoff, Word, (Game &game, Ptr<Object_08C5457C> self)) {
    self->method_table = 0xFFFFFFFFu;
    self->read_base = 0xFFFFFFFFu;
    for (u32 offset = 0x8u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    return self;
}

GT_FUNCTION(0x08C73484u, func_08C73484, Word, (Game &game, Ptr<Object_08C73484> self)) {
    return self->f0;
}

// Stores a1 and returns it.
GT_FUNCTION(0x08C7348Cu, func_08C7348C, Word, (Game &game, Ptr<Object_08C7348C> self, u32 value)) {
    self->f0 = value;
    return value;
}

// The top bit of the field at +8.
GT_FUNCTION(0x08C73498u, func_08C73498, Word, (Game &game, Ptr<Object_08C73498> self)) {
    return self->f8 >> 31;
}

// The constant 0x3FFFFFFC.
GT_FUNCTION(0x08C734A4u, func_08C734A4, Word, (Game &)) {
    return 0x3FFFFFFCu;
}

// func_088E77B4 with other constants:
GT_FUNCTION(0x08C734B0u, func_08C734B0, Word, (Game &game, Ptr<Object_08C734B0> self)) {
    return (static_cast<s32>(self->f8) > 0) ? 1u : 0u;
}

GT_FUNCTION(0x08C734BCu, func_08C734BC, Word, (Game &, u32 self)) {
    return self + 12u;
}

GT_FUNCTION(0x08C734C4u, func_08C734C4, Word, (Game &game, Ptr<Object_08C734C4> self)) {
    self->f8 = 4294967295u;
    return 4294967295u;
}

GT_FUNCTION(0x08C734D0u, func_08C734D0, Word, (Game &)) {
    return &g_empty_string_rep;
}

GT_FUNCTION(0x08C734DCu, func_08C734DC, Void, (Game &game, Ptr<Object_08C734DC> self)) {
    self->f8 = 0u;
}

GT_FUNCTION(0x08C734E4u, func_08C734E4, Word, (Game &game, Ptr<Object_08C734E4> self)) {
    return self->f0 + static_cast<std::uint32_t>(-12);
}

// The first word plus offset.
GT_FUNCTION(0x08C734F0u, func_08C734F0, Word, (Game &game, Ptr<Object_08C734F0> self, u32 offset)) {
    const u32 base = self->base;
    return base + offset;
}

GT_FUNCTION(0x08C734FCu, func_08C734FC, Word, (Game &game, Ptr<Object_08C734FC> self)) {
    return self->f0;
}

GT_FUNCTION(0x08C73504u, func_08C73504, Word, (Game &game, Ptr<Object_08C73504> self)) {
    return self->f0;
}

GT_FUNCTION(0x08C7350Cu, func_08C7350C, Word, (Game &game, Ptr<Object_08C7350C> self)) {
    return word(game, self->f0 + 0xFFFFFFF4u);
}

GT_FUNCTION(0x08C73518u, func_08C73518, Word, (Game &game, Ptr<Object_08C73518> self)) {
    return word(game, self->f0 + 0xFFFFFFF4u);
}

GT_FUNCTION(0x08C73524u, func_08C73524, Word, (Game &game, Ptr<Object_08C73524> self)) {
    return word(game, self->f0 + 0xFFFFFFF8u);
}

// Characters left after the position, at most the count asked for.
GT_FUNCTION(0x08C73564u, func_08C73564, Word, (Game &game, Ptr<Object_08C73564> self, u32 position, u32 wanted)) {
    const u32 data = self->f0;
    const u32 left = word(game, data - 0xCu) - position;
    const bool shorter = wanted < left;
    return shorter ? wanted : left;
}

// The object adjusted by the offset stored 12 bytes before its vtable.
GT_FUNCTION(0x08C7357Cu, func_08C7357C, Word, (Game &game, Ptr<Object_08C7357C> self)) {
    const u32 table = self->table;
    return table + word(game, table - 0xCu);
}

// True when the word 12 bytes before the table is zero.
GT_FUNCTION(0x08C7358Cu, func_08C7358C, Word, (Game &game, Ptr<Object_08C7358C> self)) {
    const u32 table = self->table;
    return word(game, table - 0xCu) < 1u ? 1u : 0u;
}

// TypeInfo_do_catch with other constants:
GT_FUNCTION(0x08C73730u, func_08C73730, Word, (Game &game, Ptr<Object_08C73730> self, Ptr<Object_08C73730_1> object)) {
    const u32 left = self->f0;
    const u32 right = object->f0;
    return left == right ? 1u : 0u;
}

GT_FUNCTION(0x08C73744u, func_08C73744, Word, (Game &game, Ptr<Object_08C73744> self, Ptr<Object_08C73744_1> object)) {
    const u32 left = self->left;
    const u32 right = object->right;
    return left == right ? 1u : 0u;
}

// Copies one byte for a length of 1, else jumps to the general copy.
GT_FUNCTION(0x08C73758u, copy_bytes_3, Word, (Game &game, Ptr<Object_0880D054_2> dest, Ptr<u8> from, u32 count)) {
    if (count != 1u) {
        return gt_libc_memcpy(game, dest, from, count);
    }
    const u32 byte = *from;
    dest->buffer[0u] = static_cast<u8>(byte);
    return byte;
}

// Copies the byte at source to a0 when count == 1, else tail-calls gt_libc_memmove.
GT_FUNCTION(0x08C73774u, move_bytes, Word, (Game &game, Ptr<u8> self, Ptr<u8> source, u32 count)) {
    if (count == 1u) {
        const u32 value = *source;
        *self = value;
        return value;
    }
    return gt_libc_memmove(game, self, source, count);
}

GT_FUNCTION(0x08C737B8u, func_08C737B8, Word, (Game &game, Ptr<Object_08C737B8> self)) {
    return self->f0;
}

// Returns *(word at self) + the word at that address - 0xC.
GT_FUNCTION(0x08C737C0u, func_08C737C0, Word, (Game &game, Ptr<Object_08C737C0> self)) {
    const u32 base = self->base;
    return base + word(game, base - 0xCu);
}

// find_last_of(c, pos) over a copy-on-write string.
GT_FUNCTION(0x08C737D0u, find_last_character, Word, (Game &game, Ptr<Object_08C737D0> self, u32 character, u32 position)) {
    const u32 data = self->f0;
    const u32 length = word(game, data - 0xCu);
    const s32 wanted = static_cast<s8>(character);
    u32 result = 0xFFFFFFFFu;
    if (length != 0u) {
        u32 last = length - 1u;
        if (position < last) last = position;
        for (u32 index = last + 1u; index != 0u; --index) {
            if (s8_at(game, data + index - 1u) == wanted) {
                result = index - 1u;
                break;
            }
        }
    }
    return result;
}

// find_last_not_of(c, pos) over a copy-on-write string.
GT_FUNCTION(0x08C7388Cu, find_last_other_character, Word, (Game &game, Ptr<Object_08C7388C> self, u32 character, u32 position)) {
    const u32 data = self->f0;
    const u32 length = word(game, data - 0xCu);
    const s32 unwanted = static_cast<s8>(character);
    u32 result = 0xFFFFFFFFu;
    if (length != 0u) {
        u32 last = length - 1u;
        if (position < last) last = position;
        u32 address = data + last;
        u32 checked = 0u;
        do {
            if (*Ptr<s8>{address} != unwanted) {
                result = last - checked;
                break;
            }
            --address;
            ++checked;
        } while (checked != last + 1u);
    }
    return result;
}

GT_FUNCTION(0x08C738DCu, func_08C738DC, Word, (Game &)) {
    return &g_empty_string_rep;
}

// True when the address lies outside the string's buffer.
GT_FUNCTION(0x08C738E8u, is_outside_string_buffer, Word, (Game &game, Ptr<Object_08C738E8> self, u32 address)) {
    const u32 data = self->f0;
    u32 outside = 0u;
    if (address < data || data + word(game, data - 0xCu) < address) outside = 1u;
    return outside;
}

GT_FUNCTION(0x08C73918u, func_08C73918, Word, (Game &game, Ptr<Object_08C73918> self)) {
    return self->f0;
}

// 0x08C73920 (a0 = string, a1 / a3 = the two arguments of 0x08B36170, a2 = the start position): walks backwards from
// min(a2, length - a3) (the length is the word at data - 0xC) while 0x08B36170(data + position, a1, a3) answers non-zero,
// and answers the position where it answers 0, or -1 when a3 is longer than the string or the walk runs out.
GT_FUNCTION(0x08C73920u, find_last_substring_2, Word, (Game &game, Ptr<Object_08C73920> self, Ptr<Object_08838DA8_1> other, u32 position, u32 count)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_10, 0x10u);
    const u32 data = self->f0;
    const u32 length = word(game, data - 0xCu);
    if (length < count) {
        return 0xFFFFFFFFu;
    }
    const u32 last = length - count;
    local_10 = position;
    local_0 = last;
    const u32 start = position < last ? position : last;  // `movz $v0, $sp, $a2`: the frame word unless a2 is below it
    local_10 = start;
    u32 current = local_10;  // `lw $s0, 0x10($sp)`: the position is lived in the frame
    for (;;) {
        if (gt_libc_memcmp(game, data + current, other, count) == 0u) break;
        const u32 next = current - 1u;
        local_10 = next;
        current = local_10;
        if (current == 0xFFFFFFFFu) break;
    }
    return current;
}

// Three-way comparison of two copy-on-write strings.
GT_FUNCTION(0x08C739D0u, compare_strings_2, Word, (Game &game, Ptr<Object_08C739D0> self, Ptr<Object_08C739D0_1> object, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08838DA8_1> left = self->left;
    const Ptr<Object_08838DA8_1> right = object->right;
    const u32 left_length = word(game, left - 0xCu);
    const u32 right_length = word(game, right - 0xCu);
    put(game, frame.at(0u), left_length);
    const Ptr<Object_08C739D0_shorter> shorter = right_length < left_length ? frame.at(4u) : frame.at(0u);
    put(game, frame.at(4u), right_length);
    u32 result = gt_libc_memcmp(game, left, right, shorter->f0);
    if (result == 0u) result = left_length - right_length;
    return result;
}

// 0x08C73A98 (a0 = string, a1 = the string 0x08B79998 gets, a2 = the first position, a3 = its third argument): when the
// count is non-zero and the position is below the length (the word at data - 0xC), tests the signed byte at data + position
// forward until 0x08B79998 answers non-zero, and answers that position, else -1. A zero count answers -1 before the data
// word is read at all: dereferencing a0 first walked the arena at +0 (the earlier draft faulted at address 0).
GT_FUNCTION(0x08C73A98u, find_first_in_set, Word, (Game &game, Ptr<Object_08C73A98> self, Ptr<u8> other, u32 position, u32 count)) {
    GT_FRAME(0x20u);
    if (count == 0u) {
        return 0xFFFFFFFFu;
    }
    u32 data = self->f0;
    while (position < word(game, data - 0xCu)) {
        const u32 character = static_cast<u32>(s8_at(game, data + position));
        if (find_byte_in_memory(game, other, character, count) != 0u) {
            return position;
        }
        data = self->f0;
        ++position;
    }
    return 0xFFFFFFFFu;
}

// 0x08C73CA4: calls 0x08B35F60(a1, a1, a2), then tail-calls 0x08C735D0(a0, a1, a2, result) with the caller's own arguments.
GT_FUNCTION(0x08C73CA4u, find_c_string, Word, (Game &game, u32 self, u32 first, u32 third)) {
    u32 derived = 0u;
    {
        GT_FRAME(0x10u);
        derived = gt_libc_strlen(game, first);
    }
    return find_substring_3(game, self, first, third, derived);
}

// 0x08C73CF4: v0 = lookup(a1) becomes the fourth argument of the tail call (a0, a1, a2 pass through).
GT_FUNCTION(0x08C73CF4u, find_last_substring_3, Word, (Game &game, u32 self, Ptr<Object_08838DA8_1> key, u32 third)) {
    GT_FRAME(0x10u);
    const u32 answer = gt_libc_strlen(game, key);
    frame.close();
    return find_last_substring_2(game, self, key, third, answer);
}

// 0x08C73D44: the same shape as 0x08C73CF4, a different tail target.
GT_FUNCTION(0x08C73D44u, find_first_of_c_string, Word, (Game &game, u32 self, Ptr<u8> key, u32 third)) {
    GT_FRAME(0x10u);
    const u32 answer = gt_libc_strlen(game, key);
    frame.close();
    return find_first_in_set(game, self, key, third, answer);
}

// 0x08C73D94: the same shape as 0x08C73CF4, a different tail target.
GT_FUNCTION(0x08C73D94u, find_last_in_set_2, Word, (Game &game, u32 self, Ptr<u8> key, u32 third)) {
    GT_FRAME(0x10u);
    const u32 answer = gt_libc_strlen(game, key);
    frame.close();
    return find_last_in_set(game, self, key, third, answer);
}

// 0x08C73DE4 (a0 = string object, a1 = needle, a2 = position): v0 = needle's length, then the search tail call
// 0x08C73C00(this, needle, position, length). The tail target answers v0.
GT_FUNCTION(0x08C73DE4u, find_first_not_of_c_string, Word, (Game &game, u32 self, Ptr<u8> needle, u32 position)) {
    u32 length;
    {
        GT_FRAME(0x10u);
        length = gt_libc_strlen(game, needle);
    }
    return find_first_not_in_set(game, self, needle, position, length);
}

// 0x08C73E34: the same shape as 0x08C73DE4, searching backwards (tail call 0x08C7366C).
GT_FUNCTION(0x08C73E34u, find_last_not_in_set_2, Word, (Game &game, u32 self, Ptr<u8> needle, u32 position)) {
    u32 length;
    {
        GT_FRAME(0x10u);
        length = gt_libc_strlen(game, needle);
    }
    return find_last_not_in_set(game, self, needle, position, length);
}

// Copies one word and returns the destination.
GT_FUNCTION(0x08C73F3Cu, func_08C73F3C, Word, (Game &game, Ptr<Object_08C73F3C> self, Ptr<Object_08C73F3C_1> object)) {
    const u32 value = object->f0;
    self->f0 = value;
    return self;
}

// Sets the length of a string and writes the terminator.
GT_FUNCTION(0x08C73F64u, set_length_and_terminate, Word, (Game &game, Ptr<Object_08C73F64> self, u32 length)) {
    const u8 terminator = g_text_terminator;
    const Ptr<Object_08C73F64_result> end = self + length;
    self->f8 = 0u;
    self->length = length;
    end->fC = terminator;
    return end;
}

} // namespace gt::game
