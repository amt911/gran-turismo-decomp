from tools.global_names import Name, choose, names_text, read_names, rename, renamed_table, words
from tools.globals import Global

TABLE = {0x08CDE09C: Global(0x08CDE09C, "global", "float", "g_08CDE09C"),
         0x08CB6B88: Global(0x08CB6B88, "table", "u32", "methods_08CB6B88"),
         0x08D00000: Global(0x08D00000, "global", "u32", "g_08D00000")}


def one(address, name, kind="ours", why="read"):
    return Name(address, name, kind, why)


def test_the_file_is_read_as_it_is_written():
    names = {0x08CDE09C: one(0x08CDE09C, "g_throttle_weight")}
    assert read_names(names_text(names)) == names


def test_a_name_keeps_the_word_that_says_what_it_is():
    good, left = choose([one(0x08CDE09C, "g_throttle_weight"), one(0x08D00000, "throttle_weight"), one(0x08CB6B88, "g_methods")], TABLE, {}, set())
    assert list(good) == [0x08CDE09C] and [why for _, why in left] == ["does not begin with g_", "does not begin with methods_"]


def test_two_with_one_name_get_none():
    good, left = choose([one(0x08CDE09C, "g_weight"), one(0x08D00000, "g_weight")], TABLE, {}, set())
    assert not good and [why for _, why in left] == ["two with one name"] * 2


def test_a_word_that_the_sources_have_is_refused():
    good, left = choose([one(0x08CDE09C, "g_weight")], TABLE, {}, {"g_weight"})
    assert not good and left[0][1] == "the sources have that word"


def test_what_is_no_name_is_refused():
    wrong = [one(0x08CDE09C, "g_"), one(0x08CDE09C, "g_two words"), one(0x08CDE09C, "g_value"), one(0x08CDE09C, "g_08CDE09C_flag"), one(0x08777777, "g_far")]
    assert [choose([w], TABLE, {}, set())[1][0][1] for w in wrong] == ["is no word", "is no word", "says nothing", "says nothing", "nobody uses that address"]


def test_one_that_has_a_name_keeps_it():
    old = {0x08CDE09C: one(0x08CDE09C, "g_weight", "game")}
    good, left = choose([one(0x08CDE09C, "g_other"), one(0x08D00000, "g_weight")], TABLE, old, set())
    assert not good and [why for _, why in left] == ["has a name", "two with one name"]


def test_the_name_goes_where_the_word_is_whole():
    source = "g_08CDE09C + my_g_08CDE09C + &g_08CDE09C; // g_08CDE09C\n"
    assert rename(source, {"g_08CDE09C": "g_weight"}) == "g_weight + my_g_08CDE09C + &g_weight; // g_weight\n"
    assert rename(source, {}) == source


def test_the_table_changes_with_it_also_a_second_time():
    names = {0x08CDE09C: one(0x08CDE09C, "g_weight")}
    table, changes = renamed_table(TABLE, names)
    assert table[0x08CDE09C].name == "g_weight" and changes == {"g_08CDE09C": "g_weight"} and table[0x08D00000] == TABLE[0x08D00000]
    assert renamed_table(table, names) == (table, {})
    assert renamed_table(table, {0x08CDE09C: one(0x08CDE09C, "g_pedal_weight")})[1] == {"g_weight": "g_pedal_weight"}


def test_the_words_of_a_source():
    assert words(["int g_a = b1;"]) == {"int", "g_a", "b1"}
