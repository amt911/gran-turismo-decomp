"""tools.render_names: the functions of the game's graphics library by name (config/render.tsv), their headers and the calls to them."""

from __future__ import annotations

import re
from dataclasses import replace
from pathlib import Path

import pytest

from tools.render_names import SOUND, Function, bodies, calls_in, commands_of, header, main, problems, read_library, read_table, rewrite, symbols, table_text

ROOT = Path(__file__).resolve().parents[2]

SCISSOR = Function(0x08B58978, "set_scissor", "void", "writes ScissorStart ScissorEnd")
SIDE = Function(0x08B587EC, "culled_side", "u32", "read: what set_culled_side keeps")
SIZE = Function(0x08B54288, "size_on_screen", "float", "read: how far two points are on the screen")
NOTHING = Function(0x08B55098, "-", "-", "does nothing")
TABLE = {f.address: f for f in (SCISSOR, SIDE, SIZE, NOTHING)}
SOURCES = {
    "pixels": 'GT_FUNCTION(0x08B58978u, PspLists_set_scissor, Void, (Game &game, u32 x, u32 y)) {\n}\n'
              "GT_FUNCTION(0x08B587ECu, PspLists_culled_side, Word, (Game &game)) {\n}\nGT_FUNCTION(0x08B59728u, func_08B59728, Word, (Game &game)) {\n}\n",
    "visibility": "GT_FUNCTION(0x08B54288u, PspLists_size_on_screen, Float, (Game &game, Ptr<Vector3> point)) {\n}\n",
    "drawing": "GT_FUNCTION(0x08B55098u, func_08B55098, Void, (Game &)) {\n}\n"}
LIBRARY = read_library(SOURCES)
CALLED = set(TABLE)
COMMANDS = {"ScissorStart", "ScissorEnd", "Dither0"}


def test_the_table_is_read_as_it_is_written():
    assert read_table(table_text(TABLE)) == TABLE


def test_a_line_with_other_columns_is_refused():
    with pytest.raises(ValueError, match="line 2"):
        read_table("# a comment\n08B58978\tset_scissor\n")


def test_a_table_that_is_right_has_no_problems():
    assert problems(TABLE, LIBRARY, CALLED, COMMANDS) == []


@pytest.mark.parametrize(("wrong", "said"), [
    (replace(SIDE, name="set_scissor"), "two functions are called set_scissor"),
    (replace(SIDE, evidence=""), "08B587EC culled_side: no evidence"),
    (replace(NOTHING, evidence=""), "08B55098: no reason"),
    (replace(SIDE, address=0x08B00000), "08B00000 culled_side: it is not a function of the library"),
    (replace(SIDE, name="Culled"), "Culled is no name"),
    (replace(SIDE, evidence="because"), "culled_side: the evidence is `writes COMMAND...`, `numbers: ...` or `read: ...`"),
    (replace(SCISSOR, evidence="writes ScissorStart Cissors"), "set_scissor: no command Cissors"),
    (replace(SCISSOR, evidence="writes"), "set_scissor: it writes no command"),
    (replace(SIZE, result="u32"), "size_on_screen: it gives a float"),
    (replace(SCISSOR, result="u32"), "set_scissor: it gives nothing"),
    (replace(SIDE, name="side_drawn"), "side_drawn: its source calls it PspLists_culled_side")])
def test_what_is_wrong_in_a_line_is_said(wrong: Function, said: str):
    assert any(said in p for p in problems({**TABLE, wrong.address: wrong}, LIBRARY, CALLED, COMMANDS))


def test_a_function_that_the_game_calls_and_has_no_line():
    assert problems(TABLE, LIBRARY, {*CALLED, 0x08B59728}, COMMANDS) == ["08B59728: the game calls it and it is not in the table"]


def test_a_word_that_nobody_reads_may_be_left():
    assert problems({**TABLE, SIDE.address: replace(SIDE, result="void")}, LIBRARY, CALLED, COMMANDS) == []


def test_an_address_has_one_line():
    line = "08B58978\tset_scissor\tvoid\twrites ScissorStart\n"
    with pytest.raises(ValueError, match="line 2: 08B58978 is there already"):
        read_table(line + line)


def test_the_commands_of_the_evidence():
    assert commands_of("writes Dither0 Dither0+1 0x8F Light0=1 ViewMatrix*12") == [("Dither0", 0), ("Dither0", 1), ("0x8F", 0), ("Light0", 0), ("ViewMatrix", 0)]
    assert commands_of("numbers: x") == commands_of("read: x") == []


def test_a_header():
    assert header("pixels", "What decides.", TABLE, LIBRARY) == """\
// What decides. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// read: what set_culled_side keeps
inline u32 culled_side(Game &game) { return game::PspLists_culled_side(game); }

// writes ScissorStart ScissorEnd
inline void set_scissor(Game &game, u32 x, u32 y) { game::PspLists_set_scissor(game, x, y); }

}  // namespace gt::render
"""


def test_the_types_of_a_header_are_in_the_games_namespace():
    text = header("visibility", "Size.", TABLE, LIBRARY)
    assert "inline float size_on_screen(Game &game, Ptr<game::Vector3> point) { return game::PspLists_size_on_screen(game, point); }" in text


def test_a_header_has_no_long_lines():
    long = replace(SCISSOR, name="set_scissor_" + "x" * 60)
    place = LIBRARY[SCISSOR.address]
    library = {**LIBRARY, SCISSOR.address: replace(place, definition=replace(place.definition, name=f"PspLists_{long.name}"))}
    assert max(map(len, header("pixels", "W.", {**TABLE, SCISSOR.address: long}, library).splitlines())) <= 160


BEFORE = """\
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB6.hpp"

namespace gt::game {
// func_08B58978 cuts.
GT_FUNCTION(0x08000010u, func_08000010, Void, (Game &game)) {
    func_08B58978(game, 1u, func_08B587EC(game));
    func_08B55098(game);
}
}
"""


def test_the_calls_get_their_names():
    after = rewrite(BEFORE, TABLE, LIBRARY)
    assert "    render::set_scissor(game, 1u, render::culled_side(game));\n    func_08B55098(game);\n" in after
    assert "// render::set_scissor cuts.\n" in after
    assert after.startswith('#include "gt/functions/08B5.hpp"\n#include "gt/game/typed.hpp"\n#include "gt/globals/08CB6.hpp"\n#include "gt/render/pixels.hpp"\n\n')
    assert rewrite(after, TABLE, LIBRARY) == after


def test_the_header_of_the_functions_goes_when_nobody_needs_it():
    after = rewrite(BEFORE.replace("    func_08B55098(game);\n", ""), TABLE, LIBRARY)
    assert "gt/functions/08B5.hpp" not in after
    assert "gt/functions/08B5.hpp" in rewrite(BEFORE.replace("func_08B55098", "func_08B5EA98"), TABLE, LIBRARY)


def test_inside_the_library_they_have_the_name_of_the_library():
    assert rewrite("    func_08B58978(game, 1u, 2u);  // func_08B587EC\n", TABLE, LIBRARY, inside=True) == "    PspLists_set_scissor(game, 1u, 2u);  // PspLists_culled_side\n"


def test_the_symbols():
    old = "// head\nA::b = 0x08000010; // why\nfunc_x = 0x08B587EC; // other\nPspLists::old = 0x08B58978; // config/render.tsv\nZ::z = 0x08C00000; // why\n"
    assert symbols(old, TABLE) == ("// head\nA::b = 0x08000010; // why\nfunc_x = 0x08B587EC; // other\n"
                                   "PspLists::size_on_screen = 0x08B54288; // config/render.tsv\nPspLists::culled_side = 0x08B587EC; // config/render.tsv\n"
                                   "PspLists::set_scissor = 0x08B58978; // config/render.tsv\nZ::z = 0x08C00000; // why\n")
    assert symbols(symbols(old, TABLE), TABLE) == symbols(old, TABLE)


def test_the_real_tree_is_as_the_table_says():
    assert main(["--check"]) == 0


def test_commands_go_out_through_one_place():
    """Only include/gt/render/output.hpp adds to the open list. What is left: lists.cpp opens and closes the list, and texture_copies.cpp leaves in it a block that
    the chip jumps over now and is called later."""
    left = {"lists.cpp": 2, "texture_copies.cpp": 3}  # words written in each: the jump over an inner list, and over that block
    found = {}
    for source in sorted((ROOT / "src" / "render" / "psp_lists").glob("*.cpp")):
        words = re.findall(r"->word\[[^]]*\]\s*=", source.read_text(encoding="utf-8"))
        if words:
            found[source.name] = len(words)
    assert found == left


# The sound library of the game: the same tool with another record.

KEY_ON = Function(0x08B83DE8, "key_on", "u32", "calls sas_set_key_on")
PITCH = Function(0x08B83FA4, "set_pitch", "void", "calls sas_set_pitch")
SOUND_TABLE = {f.address: f for f in (KEY_ON, PITCH)}
SOUND_SOURCES = {"voices": "GT_FUNCTION(0x08B83DE8u, SoundLibrary_key_on, Word, (Game &game, u32 voice)) {\n    return platform::sas_set_key_on(game, kBlock, voice);\n}\n"
                           "GT_FUNCTION(0x08B83FA4u, SoundLibrary_set_pitch, Void, (Game &game, u32 voice, u32 pitch)) {\n    platform::sas_set_pitch(game, kBlock, voice, pitch);\n}\n"}
SOUND_LIBRARY = read_library(SOUND_SOURCES)


def test_the_sound_library_has_its_own_folder_names_and_headers():
    made = header("voices", "The voices.", SOUND_TABLE, SOUND_LIBRARY, SOUND)
    assert "namespace gt::sound {" in made and "config/sound.tsv" in made and '#include "gt/functions/08B8.hpp"' in made and "render" not in made.replace("tools/render_names.py", "")
    assert "inline u32 key_on(Game &game, u32 voice) { return game::SoundLibrary_key_on(game, voice); }" in made
    text = '#include "gt/functions/08B8.hpp"\n\nvoid f(Game &game) { func_08B83DE8(game, 3u); func_08B58978(game, 0u, 0u); }\n'
    assert rewrite(text, SOUND_TABLE, SOUND_LIBRARY, library_of=SOUND) == (
        '#include "gt/sound/voices.hpp"\n\nvoid f(Game &game) { sound::key_on(game, 3u); func_08B58978(game, 0u, 0u); }\n')
    assert symbols("", SOUND_TABLE, SOUND) == "SoundLibrary::key_on = 0x08B83DE8; // config/sound.tsv\nSoundLibrary::set_pitch = 0x08B83FA4; // config/sound.tsv\n"
    assert table_text(SOUND_TABLE, SOUND).startswith("# The functions of the game's sound library") and read_table(table_text(SOUND_TABLE, SOUND)) == SOUND_TABLE


def test_a_call_that_the_table_says_has_to_be_in_the_source():
    calls = {a: calls_in(text) for text in SOUND_SOURCES.values() for a, text in bodies(text).items()}
    assert calls == {0x08B83DE8: {"sas_set_key_on"}, 0x08B83FA4: {"sas_set_pitch"}}
    assert problems(SOUND_TABLE, SOUND_LIBRARY, set(SOUND_TABLE), (), SOUND, calls) == []
    wrong = {**SOUND_TABLE, KEY_ON.address: replace(KEY_ON, evidence="calls sas_set_key_off")}
    assert problems(wrong, SOUND_LIBRARY, set(wrong), (), SOUND, calls) == ["key_on: its source does not call sas_set_key_off"]
    nothing = {**SOUND_TABLE, KEY_ON.address: replace(KEY_ON, evidence="calls")}
    assert problems(nothing, SOUND_LIBRARY, set(nothing), (), SOUND, calls) == ["key_on: the evidence is `calls FUNCTION...` or `read: ...`"]
    drawing = {**SOUND_TABLE, KEY_ON.address: replace(KEY_ON, evidence="writes ScissorStart")}
    assert problems(drawing, SOUND_LIBRARY, set(drawing), {"ScissorStart"}, SOUND, calls) == ["key_on: the evidence is `calls FUNCTION...` or `read: ...`"]
