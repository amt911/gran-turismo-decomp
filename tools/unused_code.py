"""Takes away what a conversion to real parameters leaves behind: old bodies that no registration names, helpers and constants
that nothing uses any more, and the files that hold nothing else.

    python -m tools.unused_code [--dry-run] src

A definition stays while its name appears anywhere else in its file, or, when other files may use it (it is not `static` nor in a
nameless namespace), anywhere else in the tree. What is generated or registers functions through a macro of its own is not touched:
only definitions `type name(...) {` and `constexpr type kName` at the start of a line are looked at.
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from collections.abc import Mapping, Sequence
from pathlib import Path

from tools.direct_calls import _with_comment, closing, masked

_WORD = re.compile(r"\b[A-Za-z_]\w*\b")
_FUNCTION = re.compile(r"^(?:\[\[maybe_unused\]\] |static |inline |constexpr )*(?!return\b|else\b|using\b|namespace\b|struct\b|class\b|enum\b)[\w:<>]+[ *&]+(\w+)\([^;{}]*\)(?: const| noexcept)* \{", re.MULTILINE)
_CONSTANT = re.compile(r"^(?:inline |static )*constexpr [\w:<>, ]+ (k\w+)(?:\[[^\]\n]*\])* ?(?==|\{)", re.MULTILINE)
_REGISTRATION = re.compile(r"^[ \t]*(?!GT_DECLARE)[A-Z][A-Z0-9_]*\((?:0x)?[0-9A-F]{8}u?\b", re.MULTILINE)


def _nameless(clean: str) -> list[tuple[int, int]]:
    return [(m.start(), closing(clean, m.end() - 1)) for m in re.finditer(r"^namespace \{", clean, re.MULTILINE)]


def _end(clean: str, at: int) -> int:
    """After the `;` of a constant."""
    depth = 0
    for index in range(at, len(clean)):
        depth += (clean[index] in "([{") - (clean[index] in ")]}")
        if clean[index] == ";" and depth == 0:
            return clean.index("\n", index) + 1 if "\n" in clean[index:] else index + 1
    return len(clean)


def _start(text: str, at: int) -> int:
    """Where a definition begins: with its `template <...>` and its comment."""
    line = text.rfind("\n", 0, max(at - 1, 0)) + 1
    if at and re.match(r"template <[^\n]*>\n", text[line:at]):
        at = line
    return _with_comment(text, at)


def words_of(text: str) -> Counter[str]:
    """How often each word appears. In a file of functions with real parameters func_X is the new function, never an old body."""
    clean = masked(text)
    words = Counter(_WORD.findall(clean))
    if re.search(r"^GT_FUNCTION\w*\(", clean, re.MULTILINE):
        words = Counter({word: count for word, count in words.items() if not re.fullmatch(r"func_[0-9A-F]{8}", word)})
    return words


def without_unused(text: str, elsewhere: Mapping[str, int]) -> tuple[str, list[str]]:
    """The text without the definitions that nothing uses, and their names. `elsewhere`: how often a word appears in other files."""
    gone: list[str] = []
    while True:
        clean = masked(text)
        used = Counter(_WORD.findall(clean))
        inner = _nameless(clean)
        found: dict[str, list[tuple[int, int]]] = {}
        own: Counter[str] = Counter()
        for match in _FUNCTION.finditer(clean):
            end = closing(clean, match.end() - 1) + 1
            found.setdefault(match[1], []).append((match.start(), end))
            own[match[1]] += len(re.findall(rf"\b{match[1]}\b", clean[match.start():end]))
        for match in _CONSTANT.finditer(clean):
            found.setdefault(match[1], []).append((match.start(), _end(clean, match.start())))
            own[match[1]] += 1
        cuts = []
        for name, spans in found.items():
            here = all("static " in clean[a:clean.index("(", a) if "(" in clean[a:b] else b] or name.startswith("k") or any(x < a < y for x, y in inner) for a, b in spans)
            if used[name] == own[name] and (here or not elsewhere.get(name)) and name != "main":
                cuts += [(_start(text, a), b) for a, b in spans]
                gone.append(name)
        if not cuts:
            return re.sub(r"\n{3,}", "\n\n", text), gone
        for start, end in sorted(cuts, reverse=True):
            text = text[:start] + text[end + len(re.match(r"\n*", text[end:])[0]):]


def is_empty(text: str) -> bool:
    """Only comments, includes, namespaces, `using`, macros and types that nobody can use from outside are left."""
    clean = re.sub(r"^#(?:[^\n]*\\\n)*[^\n]*$", "", masked(text), flags=re.MULTILINE)
    return not _REGISTRATION.search(clean) and not _FUNCTION.search(clean) and not re.search(r"^(?:const |extern |static |std::|template|\w+ \w+(?: =|\{|;))", re.sub(r"^using [^\n]*$", "", clean, flags=re.MULTILINE), re.MULTILINE)


def clean_tree(files: Mapping[Path, str], others: Sequence[str]) -> dict[Path, str | None]:
    """The files that change: their new text, or None for the ones that go."""
    words = {path: words_of(text) for path, text in files.items()}
    total: Counter[str] = Counter()
    for text in others:
        total.update(words_of(re.sub(r"^GT_DECLARE\w*\([^\n]*", "", text, flags=re.MULTILINE)))
    for one in words.values():
        total.update(one)
    changed: dict[Path, str | None] = {}
    now = dict(files)
    todo = set(files)
    while todo:
        again = set()
        for path in sorted(todo):
            text = now[path]
            if re.search(r"^GT_FUNCTION\w*\(", text, re.MULTILINE):
                continue
            new, gone = without_unused(text, total - words[path])
            if not gone and not is_empty(new):
                continue
            final = None if is_empty(new) else new
            counts = words_of(new) if final is not None else Counter()
            total = total - words[path] + counts
            lost = {name for name in words[path] if not counts[name]}
            words[path] = counts
            changed[path] = final
            now[path] = final or ""
            again |= {other for other in files if other != path and changed.get(other, "") is not None and any(name in lost and words[other][name] == total[name] > 0 for name in words[other])} if final is None else set()
        todo = again
    return changed


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.unused_code", description=__doc__.splitlines()[0])
    parser.add_argument("tree", type=Path)
    parser.add_argument("--headers", type=Path, nargs="*", default=[Path("include"), Path("host"), Path("tests")])
    parser.add_argument("--dry-run", action="store_true", help="print, change nothing")
    args = parser.parse_args(argv)
    files = {path: path.read_text() for path in sorted(args.tree.rglob("*.cpp"))}
    others = [path.read_text() for top in (args.tree, *args.headers) if top.exists() for path in sorted(top.rglob("*")) if path.suffix in (".hpp", ".h") or path.suffix == ".cpp" and top != args.tree]
    changed = clean_tree(files, others)
    lines = 0
    for path, text in changed.items():
        lines += files[path].count("\n") - (text or "").count("\n")
        if args.dry_run:
            continue
        if text is None:
            path.unlink()
        else:
            path.write_text(text)
    print(f"unused code: {sum(text is None for text in changed.values())} files go, {sum(text is not None for text in changed.values())} get shorter, {lines} lines less")
    return 0


if __name__ == "__main__":
    sys.exit(main())
