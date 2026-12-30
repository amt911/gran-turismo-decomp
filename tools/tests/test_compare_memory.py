"""tools.compare_memory: the memory of two forms of the game, where only one keeps its local variables in the emulated stacks."""

from __future__ import annotations

import struct
from pathlib import Path

from tools.compare_memory import BASE, differences, main, read_stacks

STACK = (BASE + 0x2000, BASE + 0x3000)


def memory(words: dict[int, int], size: int = 0x4000) -> bytes:
    out = bytearray(size)
    for address, value in words.items():
        struct.pack_into("<I", out, address - BASE, value)
    return bytes(out)


def test_the_same_memory():
    assert differences(memory({BASE + 8: 5}), memory({BASE + 8: 5}), [STACK]) == []


def test_a_changed_word_outside_the_stacks_is_told():
    assert differences(memory({BASE + 8: 5}), memory({BASE + 8: 6}), [STACK]) == [(BASE + 8, 5, 6)]


def test_the_stacks_themselves_are_left_out():
    assert differences(memory({STACK[0]: 5, STACK[1] - 4: 7}), memory({}), [STACK]) == []
    assert differences(memory({STACK[1]: 5}), memory({}), [STACK]) == [(STACK[1], 5, 0)]


def test_a_pointer_to_a_variable_is_one_whichever_stack_it_is_in():
    left = memory({BASE + 0x10: STACK[0] + 0x40})
    assert differences(left, memory({BASE + 0x10: 0x00223450}), [STACK]) == []
    assert differences(left, memory({BASE + 0x10: BASE + 0x40}), [STACK]) == [(BASE + 0x10, STACK[0] + 0x40, BASE + 0x40)]
    assert differences(memory({BASE + 0x10: 1}), memory({BASE + 0x10: 0x00223450}), [STACK]) == [(BASE + 0x10, 1, 0x00223450)]
    assert differences(memory({BASE + 0x10: STACK[1]}), memory({BASE + 0x10: 0x04000000}), [STACK]) == [(BASE + 0x10, STACK[1], 0x04000000)]


def test_a_frame_that_stays_in_the_emulated_stack_is_at_another_depth():
    left = memory({BASE + 0x10: STACK[0] + 0x40})
    assert differences(left, memory({BASE + 0x10: STACK[0] + 0x60}), [STACK]) == []


def test_a_pointer_to_a_variable_in_the_middle_of_two_words():
    """The rest of a text's buffer, copied from a byte that is not a multiple of four: it holds what was in the frame, an address among it."""
    def around(pointer: int, last: int = 0x5A) -> bytes:
        return bytes(16) + b"Z" + struct.pack("<I", pointer) + bytes([0x5A, 0x5A, last]) + bytes(8)

    left = around(STACK[0] + 0x1B0)
    assert differences(left, around(STACK[0] + 0xC70), [STACK]) == []
    assert differences(left, around(0x00223450), [STACK]) == []
    assert [d[0] for d in differences(left, around(BASE + 0x40), [STACK])] == [BASE + 16]
    assert [d[0] for d in differences(left, around(STACK[0] + 0xC70, last=0), [STACK])] == [BASE + 20]  # beside the pointer


def test_memories_of_two_sizes_do_not_compare():
    assert differences(bytes(8), bytes(4), []) == [(BASE, 8, 4)]


def test_the_list_of_stacks_and_the_program(tmp_path: Path, capsys):
    (tmp_path / "a.bin").write_bytes(memory({STACK[0]: 1, BASE: 3}))
    (tmp_path / "b.bin").write_bytes(memory({BASE: 3}))
    (tmp_path / "s.txt").write_text(f"{STACK[0]:08x} {STACK[1]:08x}\n")
    assert read_stacks(tmp_path / "s.txt") == [STACK]
    assert main([str(tmp_path / "a.bin"), str(tmp_path / "b.bin"), str(tmp_path / "s.txt")]) == 0
    (tmp_path / "b.bin").write_bytes(memory({BASE: 4}))
    assert main([str(tmp_path / "a.bin"), str(tmp_path / "b.bin"), str(tmp_path / "s.txt")]) == 1
    assert "1 words differ" in capsys.readouterr().out


def test_the_memory_of_the_lists_is_left_out_when_it_is_said(tmp_path: Path):
    """Without lists of commands nobody writes there, and the words that say where the open list goes stay behind."""
    lists = BASE + 0x1000
    for name, words in {"a": {lists: 5, BASE + 0x3800: 9}, "b": {BASE + 0x3800: 9}, "c": {BASE + 0x3800: 8}}.items():
        (tmp_path / name).write_bytes(memory(words))
    (tmp_path / "stacks").write_text("")
    (tmp_path / "lists").write_text(f"{lists:x} {lists + 0x100:x}\n")
    a, b, c, stacks, where = (str(tmp_path / name) for name in ("a", "b", "c", "stacks", "lists"))
    assert main([a, b, stacks]) == 1
    assert main([a, b, stacks, "--lists", where]) == 0
    assert main([a, c, stacks, "--lists", where]) == 1
