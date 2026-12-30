# A name for everything: design of phase 5

**Goal:** a person who opens a source of the game can tell what each function, class and field is for, without looking anything up.

**Status:** approved by the user on 2026-12-29: a name of ours counts as a name, and the ones that come from the game are counted apart; the classes go first. Each step gets its own plan. It does not change what the game does: a name leaves the compiled instructions as they are,
and that is how each step is checked.

## Where it stands (measured on 2026-12-29)

| | Total | With a name |
| --- | --- | --- |
| Functions | 35,913 | 1,828 (5.1 %) |
| Classes (structs) | 21,569 | 10 |
| Fields | 48,013 | 44 |
| Global variables in use | 3,448 | few |

It looks worse than it is, because most of it repeats:

- **Functions of the same shape.** The 34,085 without a name have 15,707 shapes (the same code with other numbers). 512 shapes cover 16,397 functions; 48 cover 10,674. One name for the shape, plus the
  class it belongs to, names them all.
- **Classes counted many times.** Each function has a struct of its own for the object it receives, even when a hundred functions receive the same one. That is why there are 21,569.
- **10,484 functions without a name are in one of the 1,706 method tables** (9,370 in only one). The table says which class a function belongs to and which method it is.
- **The game brings the names of 190 classes**: at start it registers each script class with its name as text (`mRaceDisplayFace`, `mPaintingBooth`, `mReplayInfo`, `mScrollbar`…). Their tables have 149 places
  and share the meaning of each place: naming place `0x24` once (`get_class`) names it in the 199 tables.

## Two kinds of names

The original names of most functions are **not in the program**: Sony's tools took them out, and nobody can recover them. So a name is one of these, and the table says which:

1. **From the game**: a text in the program, the script binding, an import of the PSP, or a library whose source is public (libstdc++, libgcc, newlib).
2. **Ours**: says what the function does, taken from its code and from who calls it (`insert_float_into_vector`, `draw_text_with_temporary_value`). It is a description, and it is marked as one.

This widens the rule "names only with evidence" of `AGENTS.md`: for a name of ours the evidence is the code of the function itself, as in `config/render.tsv`. If the code does not show what the
data is for, the name says what is done with it (`copy_four_words`) and invents nothing.

## Approaches

1. **By hand, reading** (as for the renderer's 149): the best names, about 50 an hour. 34,000 would take months.
2. **A model names each function on its own**: fast, but the same class would get many different words, and the names would not fit together.
3. **From the structure down** (recommended): first the classes and their methods from the tables, then the shapes, and only then the functions that are left, by a model that already sees the names of
   what is around. Each step makes the next one better, and most names come from a script.

A trial of the last part of (3): 60 functions at random, no names around them. Claude Sonnet 5.6 named them in 31 s (28,700 tokens read, 5,000 written): 42 marked "sure", 17 "likely" and one "guess".

DeepSeek V4.1 Flash, with the same page: 59 of the 60 in 76 s. Most say the same with vaguer words, but it is "sure" of nearly all, also of one that is plainly wrong (`08BEF0EC` writes the same word many times, and it
called it `copy_word_array`). So its own "sure" is worth nothing: it serves as the second reader below, or its names need one.

## Steps

Each one is a pull request, or several, that can be merged on its own.

1. **The table and its tool.** `config/names.tsv`: address, name, class, kind (`game`, `library`, `ours`), evidence. `tools/names.py` writes the names into the definitions, the calls and the
   headers, refuses two equal names, and `--check` fails if the source and the table differ. `symbol_addrs.txt`, `render.tsv` and `platform.tsv` stay as they are; it reads them. An old name
   (`func_08B64654`) still finds its function: the address stays in the first line, and mods hook by address.
2. **Classes.** `config/classes.tsv`: method table, class, parent, where the name comes from. The 190 of the game first; the others get theirs from what they are (`FunctionBinding`, `StringStream`) or, until somebody
   knows, `Class_08CD4120`. Then all the methods of a class receive the same struct: a script joins them (21,569 structs should become a few thousand). *Measured on 2026-12-30: the game names 199 classes, not 190; and joining by class takes only about 150 structs
   away, because most are what one single function knows of its object. So this step counts the functions that belong to a class with a name, 2,789 so far, and not the structs.*
3. **Methods and shapes.** The meaning of each place in the big families of tables (about 300 places), and one name for each of the 512 biggest shapes: getters, setters, constructors, forwarders, containers.
   Expected: 20,000 of the 34,000 functions.
4. **Libraries.** libstdc++, libgcc, newlib and Sony's sound library: compared with the public source where there is one.
5. **The rest, by a model**, from the functions that call nobody upwards, so each one is read with the names of what it calls. About 13,000 functions, 7 million tokens read with Sonnet.
6. **Fields and globals**, with the structs already joined: named after the getters and setters, the texts, and what is done with them; those without a clue keep `f14`.

## How it is checked

- **Nothing changes**: `tools.same_code` over all the sources, every function `same`. One that is not `same` is an error of the step.
- **Names from the game** are read from the program by a script; a test compares the table with the texts.
- **Names of ours**: a second reader that has not seen the name gets the function and three names (the right one and two of its neighbours) and has to choose. Under 95 % on a sample of 300, the step is
  not merged. The second reader is another model than the one that wrote the name; where it costs nothing it reads them all, and not a sample. The first use of this check is on names that are wrong on purpose.
- **A function that 20 or more others call** gets its name read by hand, and by calling it if its code leaves a doubt.
- "guess" is not a name: those keep their address and are listed.

## What "finished" means

- Every function has a name of one of the two kinds, except the listed ones without a clue; at most 5 % of them.
- `tools.progress` gives the share with a name, and apart the share whose name comes from the game.
- Fields: every field of the classes that mods use (car, race, camera, menus, sound) and, of the others, those with a clue.

## Risks

- **A wrong name is worse than none.** Hence the kinds, the choice test and the list of those without a clue.
- **Conflicts** with the other branches: a rename touches thousands of lines. The tool writes the names from the table, so a branch in conflict takes main's sources and runs the tool again.
- **Mods**: they use the named interface and addresses, not the names of the sources. `tools/mods_together_check.sh` runs on step 1.

## Left for the plan of each step

The columns of the tables, which shapes count as one, the texts for the model, and the sizes of the pull requests.
