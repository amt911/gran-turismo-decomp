# Fields and globals: implementation plan

> **For agentic workers:** superpowers:executing-plans (native, one session). Steps use checkbox syntax.

**Goal:** the fields of the game's objects have names: first the words that the game itself gives them, then what the code does with them.

**Architecture:** `tools.registered` (step 3) says that a function loads, reads or writes the attribute `visible` of `mWidget`. When that function touches one field of its object, the field is `visible`. For this the
function must receive the struct of its class, so the structs of one class are joined first, with the `join` lines that `config/types_by_hand.tsv` already has. A model names what is left.

**Tech stack:** Python 3 (repo `.venv`), pytest, clang (`tools.same_code`). **Spec:** `docs/superpowers/specs/2026-12-29-names-design.md`, step 6.

## What was measured first (2026-12-30)

- 1,215 registered functions are in no method table, so nobody had said their class. None contradicts a table. Functions of a class with a name: 2,790 → 4,005.
- They receive 547 other structs as their object. 366 join the struct of their class with no contradiction; 149 say something else of one field (most: a word against a float or a pointer), 30 are longer than the class, 2 are of two classes.
- 836 of the functions are of an attribute or a property. 271 touch one field of a struct; 477 receive the object as a number (`u32 self`) and write its places by hand.
- 256 fields have a word of the game already; 5 have two words, and get none.

## Global constraints

- A name or a join never changes the compiled instructions: `tools.same_code` says `same` for every function.
- Two structs are joined only when no field of one contradicts the other. A contradiction is listed, not settled by the tool.
- A field gets one word of the game or none: two different words for one place are listed. A flag inside a word is not the field: `(self->fE0 >> 4) & 15` names nothing.
- A class has the fields of its parent: a word that `mWidget` gives to a place is the word of that place in the classes below, and it is written once.
- The game's word is written as the game writes it. Names of a model are told apart in the reason, as in step 5.

## Review focus

- A setter that writes the field of a part (`self->f80->f30`): the word is of the part, not of the object.
- A getter that gives a constant or calls another getter: no field.
- A property that two classes have with one name in different places: both keep it, each in its struct.
- A field that is an array or a struct of its own (`Vector4`): the word is for the whole.
- A name that is a word of C++ (`default`, `class`) or of a macro: refused.

## Task 1: the class of the registered functions

**Files:** `tools/classes.py`, `tools/tests/test_classes.py`. `classes_of_functions` also takes what `config/names.tsv` says that the game registers for a class. The tables win.
- [x] Test: a registered function that no table has is of its class; one that a table gives to another class stays with the table; a class that is not in `config/classes.tsv` gives nothing.
- [x] `tools.progress` counts them.

## Task 2: the other structs of a class

**Interfaces:** `joins(classes, whose, types) -> tuple[list[str], list[str]]`: `join` lines for `types_by_hand.tsv`, and the contradictions. `renamed` accepts that several structs become one that has the fields of all.
- [x] Tests: two that agree join; one with another kind in a place, one that overlaps, one that is too long do not; a struct that a child receives joins the one of the child.
- [x] 233 joins (5,038 functions, all the same). Over the game; `tools.types --check`; `tools.same_code` over every changed source.

## Task 3: objects received as a number

**Measured again after task 2:** nearly all of the 477 are bridges for the scripts: `(out, source, mode, arguments)`. They do not receive the object, so there is nothing to convert. What is left are about
twenty that give the address of a field (`return self + 204u`), and task 4 reads those as they are.

The 477 functions with `u32 self`: the parameter gets the type, and `word(game, self + 0x80u)` becomes `self->f80`, as in the typed-memory stage.
- [ ] By script where the access is one of the known ones; the rest listed.
- [ ] `tools.same_code`; what is not the same is left as it was.

## Task 4: the words of the game

**Files:** create `tools/field_names.py`, `tools/tests/test_field_names.py`. It writes `field` lines with the function that says it as the reason.
- [x] Tests: the review focus above, one by one. The word is decided for the class, and every struct of the class and of its children that has that place gets it.
- [x] 117 attributes with a place, 210 fields; 4 places with two words are left. Over the game; the sources, `same_code`, the tool tests, a sample read by hand.

## Task 5: the rest by a model

DeepSeek V4.1 Flash (CoralBricks) names the fields of a struct from all the functions that use them, with their names; Claude reads a sample. Under 95 % on 300 it is not merged. What has no clue keeps `f14`.
- [x] Only structs that three functions or more use: 6,039 fields.
- [x] The globals, the same way: 3,411 names (`tools/global_names.py`).
- [x] The second pass over all the fields ended: 97.5 % of 5,370. 55 names that it did not choose are out again.
- [x] Second batch, structs that one or two functions use, only what the second pass chose: 4,241 fields more. A line can now reach a struct by a variable of a function or by the field of another (`places_of`); before, 1,937 of them had no way to be written.
- [x] The other fields of structs of one function: 9,466 more, only what the second pass was asked about and chose (sure 98.4 % of 8,154, likely 96.4 % of 12,478). 28,039 functions keep the same instructions. 19,937 of 47,778 fields have a name; the others give no clue, or the second pass did not choose their name.
