// Structured rewrites of functions from 0886F2DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886F2DC {

using namespace gt::game::structured;

namespace {

// Drops the text at `data` whose header sits 0xC bytes before it (0x08D75298 is the shared empty text and is never
// counted); `scratch` is the caller's frame base handed to 0x08B93554. Leaves 0x08D75298 in v0 unless 0x08B93554 runs.
static void release_text_514(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 kEmptyText = data_shared_empty_cell;
    const u32 header = data - 0xCu;
    give(ctx, kEmptyText);
    if (header == kEmptyText) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B93554u, {header, scratch});
}

} // namespace

} // namespace st_0886F2DC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0886F2DC;

// Resets `self` (a0): sets the vtable 0x08CBF948, calls virtual slot 0x2C of the child at self[0xC][0x80] and clears
// it, calls virtual slot 0 with (object, self[0xC]) for the object at self[0x10] and clears both fields, then sets the
// vtable 0x08CBF428. Leaves 0x08CBF428 in v0.
GT_FUNCTION(0x0887104Cu, Class_08CBF948_destroy, Word, (Game &game, Ptr<Object_08870210> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    self->method_table = methods_08CBF948;
    const Ptr<Object_08870218_child> child = self->owner->child;
    if (child != 0u) {
        call_virtual(game, child, 0x2Cu, {child});
        self->owner->child = 0u;
    }
    const Ptr<u32> object = self->f10;
    if (object != 0u) {
        call_virtual(game, object, 0u, {object, self->owner});
        self->owner = 0u;
        self->f10 = 0u;
    }
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

// Walks the 0x14-byte records from 0x08C891F0 while their first word (a name) is non-null, calling 0x08B7B8C4(name, a1)
// for each; returns the first record whose call gives 0, or 0 when the walk ends.
GT_FUNCTION(0x08875330u, find_member_function_by_name, Word, (Game &game, u32, Ptr<u8> key)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {31u, 0xCu}, {16u, 0x0u}});
    Ptr<Object_08875330_result> record = &g_member_function_record;
    Ptr<u8> name = record->name;
    while (name != 0u) {
        const u32 result = static_cast<u32>(libc_strcasecmp(game, name, key));
        if (result == 0u) {
            return record;
        }
        ++record;
        name = record->name;
    }
    return 0u;
}

// Looks up `name` (a1) in `self` (a0) with 0x088756F0; when found and not tagged by 0x08C9FF94 nor 0x08C9FF90 (each test
// through 0x0886A950), tail-calls 0x0886AB7C(found).
GT_FUNCTION(0x088757ECu, shut_down_named_object, Void, (Game &game, Ptr<Object_088756F0> self, Ptr<u8> name)) {
    Ptr<Object_0886AB7C> found = 0u;
    bool release = false;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        found = find_by_name_and_qualifier(game, self, 0u, name);
        if (found == 0u) return;
        if (compare_object_tag_string(game, found, text_08C9FF94) != 0u) return;
        if (compare_object_tag_string(game, found, text_08C9FF90) != 0u) return;
        release = true;
    }
    if (release) shut_down_2(game, found);
}

// Initialises the stream `self` (a0) with the word (a1) at +0, clears +4 and +8, constructs the members at +0x10,
// +0x3E0 and +0x814, then tail-calls 0x088763E8(self+0x82C).
GT_FUNCTION(0x0887661Cu, initialize_stream_with_value, Word, (Game &game, Ptr<Object_0887661C> self, u32 value)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    self->f0 = value;
    self->f4 = 0u;
    self->f8 = 0u;
    reset_members(game, address_of(self->members));
    set_default_settings_3(game, address_of(self->settings));
    Class_08CBFE58_construct(game, address_of(self->f814));
    frame.close();
    return reset_five_shared_entries(game, address_of(self->shared_entries));
}

// Reads the temporary text at frame+4 (built by 0x08AB85F0, its key by 0x08AB856C) into a float through 0x08B77BF4 and
// 0x08B71EC8; when the temporary's count at +0xC is positive, finds 0x08CA0074 in the `factory` (a0) with 0x088757B0
// and applies the float to its +0xC through 0x08AF4458. Then releases the temporary.
GT_FUNCTION(0x08877354u, set_child_field_of_view_command, Void, (Game &game, Ptr<Object_088756F0> factory, u32 text)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08AB85F0, local_4, 4u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    Tokenizer_start(game, &local_4, text);
    const Ptr<u8> key = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&local_4));
    const u64 pair = func_08B77BF4(game, key);
    const float value = double_to_float(game, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
    if (signed_of(local_4.count) > 0) {
        const Ptr<Object_08877354_found> found = find_named_child_two(game, factory, text_08CA0074);
        if (found != 0u) func_08AF4458(game, address_of(found->field_of_view), value);
    }
    release_text_514(game.rt, game.ctx, local_4.f0, frame.at(0u));
}

} // namespace gt::game

