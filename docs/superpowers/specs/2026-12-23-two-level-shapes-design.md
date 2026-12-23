# Input shapes with objects inside objects

**Approved by the user on 2026-12-23** ("te doy el visto bueno sobre los dos niveles, siempre que mejore la velocidad").

## Why

A synthetic-case shape (`config/synth_shapes.txt`) lays out one block for a register and up to four for global words. A field can hold a pointer, but
what that pointer leads to is random. Of the 206 functions the drafting model gave up on, 122 need a block whose field points at a second block with
known contents: an object whose table is one level down, a list node that points back at its head. Those functions are never compared.

## What

- `obj:NAME=struct:SIZE` declares one more block (NAME: 1-8 characters of `a-z 0-9 _`; at most 6 per line; SIZE 1..1024). The `field:` words after it
  belong to it, as they do for `reg:` and `global:`.
- `field:+OFFSET=obj:NAME` or `obj:NAME+OFF` writes the address of that block (plus OFF, inside it). Any block's field may name any object of the line,
  also one declared later, another object or itself: depth and cycles need nothing more.
- Errors, as for the rest of the grammar: a name used and not declared, declared twice, declared and never used, OFF outside the block, a seventh object.

## Several registers in one line

**Approved by the user on 2026-12-23** ("venga me parece bien"). A line may hold up to four `reg:` words, each for a different register, with its own
size and fields. In 96 drafts the model wanted two argument objects laid out and the grammar kept one. The same register twice, or a fifth, is an error.

A register may also point inside a named object, `reg:aX=obj:NAME+OFF` (added while measuring, same rules as in a field). 49 of the 331 functions still
without a case are jumps that move `this` back (`a0 - 0x38`) to a second base class: with `struct:` a register is always the start of its block, so the
words before it were random. Such a `reg:` has no fields of its own.

`rest=KIND` gives a kind to every word of a block that no field names, so a layout like "an object full of zeros" is one word instead of 128 fields.

## Generic layouts, tried by a script

No model and no asm: a script gives every pending function the same layout (an object of zeros, one whose members are empty containers, strings, objects
with a real table...) and the comparison says which ones the original completes. The first, zeros, compared 69 of 329 functions in a minute with no
mismatch. These lines say so in their comment, because nobody read the asm for them: they prove less than a shape derived from it (a null member often
means the short path).

## Where a case faulted

The report of a case the original could not run now names the function entered last and the last return address. The list it printed before is a scan of
the stack from `sp`: for a function without a frame it shows what an earlier call left there. 203 of about 310 faults named `08B33300`, which none of the
three read by hand reaches.

## What does not change


A line without `obj:` and with one `reg:` draws the same random numbers in the same order, so its cases are those of today. v1 cases, corpus recipes and the comparison are
not touched. A shape chooses inputs only: a wrong one makes the original fault (nothing compared), never a false match.

## When it stays

It must make verification faster (the user's condition). Measured on the functions still without a compared case, before the PR:

- functions compared per round of the drafting model, against the round before it (119 of 421, and 67 new in the last one);
- the time of a full scene, which must not grow.

If neither the first improves nor the second holds, the feature does not go in.

## Alternative considered

Nested braces (`field:+0x8={struct:32 +0x0=word:...}`): no names needed, but it cannot express a list that points back at its head, and the parser splits
on spaces today.
