# Names, step 3, second part: destructors, constructors and shapes

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:executing-plans. Steps use checkboxes.

**Goal:** the functions that every class has in the same shape get their name from a script. **Spec:** `docs/superpowers/specs/2026-12-29-names-design.md`, step 3.
**Architecture:** `tools/registered.py` (destructors, from the method tables) and `tools/shape_names.py` with `config/shapes.tsv` (one rule for each shape) add lines to `config/names.tsv`.

## Rules

- A rule names a function only through the class of a function that it calls. When two classes are called, there is no name.
- A class that nobody knows is called by its table (`Class_08CBCDC0`); `tools.progress` counts those apart. Never count them as understood.
- A constructor: called with memory that was just asked for, puts the table of a class, and the memory has the size of that class. The three together. Without the size, a destructor whose first write the compiler took out looks the same.
- `self - 56` is the object around a part; `self + 56` is a part. They are two shapes: the first is of the class, the second is of another one.

## Tasks

- [x] 1. The first two places of the 1,706 method tables: 1,173 destructors.
- [x] 2. Constructors (167), the functions that register the members of a class (199), and 11 rules for shapes (1,620).
- [x] 3. `same_code` over all the sources, tests, verdict.
- [x] 4. The places of the tables that only a family has (windows, actors, events), in `config/class_places.tsv`: read in several classes, as the first 30. 15 more places, 230 methods. About 950 methods are left in 231 places, most of them with one to three methods each: the model
  of step 5 names those better, one by one. Clear in part and left out: F0 and F4 of `hObject`, 148, 14C, 188 and 18C of `mNode`, 20C, 214 and 224 of `mWidget`.
- [ ] 5. Shapes with no class to take: what gives a field, a global or a constant. First decide what they are called: the name has to say more than the code does, or they stay with their address and count as such.
