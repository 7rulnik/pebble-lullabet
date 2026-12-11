#!/usr/bin/env python3
"""Check the word lists in src/c against the word rules. Exit 1 on any violation."""

import re
import sys
from pathlib import Path

SRC = Path(__file__).resolve().parent.parent / "src" / "c"
MIN_LEN, MAX_LEN = 5, 6

# file: (alphabet as a regex class, letters few words start with)
LISTS = {
    "words_ru.c": ("А-Я", set("ЬЪЫЙЁЩ")),
    "words_en.c": ("A-Z", set("XQ")),
}

failed = False
for name, (alphabet, banned) in LISTS.items():
    body = (SRC / name).read_text(encoding="utf-8").split("WORDS[] = {", 1)[1].split("};", 1)[0]
    body = re.sub(r"//[^\n]*", "", body)
    words = re.findall(r'"([^"]*)"', body)

    errors = []
    seen = set()
    for w in words:
        if not re.fullmatch(f"[{alphabet}]+", w):
            errors.append(f"{w}: only uppercase {alphabet} allowed")
        if not MIN_LEN <= len(w) <= MAX_LEN:
            errors.append(f"{w}: length {len(w)} outside {MIN_LEN}–{MAX_LEN}")
        if set(w) & banned:
            errors.append(f"{w}: contains {''.join(sorted(set(w) & banned))}")
        if len(set(w)) != len(w):
            errors.append(f"{w}: repeated letter")
        if w in seen:
            errors.append(f"{w}: duplicate")
        seen.add(w)

    for e in errors:
        print(f"{name}: {e}", file=sys.stderr)
    print(f"{name}: {len(words)} words, {len(errors)} problems")
    failed |= bool(errors)

sys.exit(1 if failed else 0)
