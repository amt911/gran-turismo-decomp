# Names, step 3, first part: what the game registers

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:executing-plans. Steps use checkboxes.

**Goal:** every function that the game gives away together with a text or a class gets its name, read by a script.
**Spec:** `docs/superpowers/specs/2026-12-29-names-design.md`, step 3. **Architecture:** `tools/registered.py` reads the registrations from the program and writes lines of `config/names.tsv`; `tools.names --write` does the rest.

## Measured before (2026-12-30)

- 512 shapes (the same instructions with other constants) cover 19,447 functions, as the design expected. 10,840 functions have a shape of their own.
- **The design did not see this:** 453 functions without a name are registered by the game with one, nearly all of them attributes of its script classes (`08B878E8`, `08B8D51C`). The old tables only had the methods.
- Each of the 199 classes has the same set of functions around it: the one that makes it, fills it, forgets it, gives it, and the method that says the class of an object. About 1,000 functions.

So this goes first: it is exact and needs no model. The shapes and the places of the method tables come after it, in a plan of their own.

## Constraints

- A name comes from a register whose value the code says **since the last call**; one that is not known is left out and counted, never guessed.
- `game`: the text of the game is the name, as it is written (`RearSpringRate`). `ours`: our word for the role, with the class of the game in front.
- The old tables win: a function that they name is left alone. Two texts for one function: the first one registered, and the evidence says the other.
- `tools.same_code`: every function `same`.

## Tasks

- [x] 1. `Program.calls` forgets the registers that a call or an instruction it does not follow may change. `tools.classes --check` still gives the 199.
- [x] 2. `tools/registered.py`: attributes and methods with their class, from the function that registers them. Tests with a small program made by hand.
- [x] 3. The roles: `make_class`, `fill_class`, `forget_class`, `enlist_class`, `the_class`, `get_class`.
- [x] 4. The places of the method tables that all the classes have from `hObject`: `config/class_places.tsv` says what each one is for (30 places). Added while doing it: the size of the object, place 14, is the registered one in the
  199 classes, so these places can be told exactly. The places that only the windows, the actors and so on have are for the next part.
- [x] 5. Write them, `tools.names --write`, `same_code` over all the sources, docs, verdict.

## Review focus

- A handler that two classes register. - An attribute and a method with the same name in one class. - A text that is a word of C++ (`default`, `delete`). - A register left over from the call before. - A second run changes nothing.

## Result

- 2,792 names: 444 of the game and 2,348 of ours, all with the class of the game in front. With the ones of before, 4,667 of the 36,009 functions have a name.
- Left without a name: 354 of the 1,882 calls that register, whose text or function the code does not say for certain (many of those functions are in the older tables), and places 08, 18, 20, 64 and 8C to 98, which are not clear.
- `tools.same_code` said `different` for 22 functions first: a table inside a function has the name of the function in its symbol. Corrected with a test.
