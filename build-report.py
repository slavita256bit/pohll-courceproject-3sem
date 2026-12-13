#!/usr/bin/env python3
"""Обновить список исходников приложения и собрать отчёт."""

import glob
import json
from pathlib import Path
import re
import subprocess


ROOT = Path(__file__).resolve().parent
EXTENSIONS = {".h", ".cpp", ".tpp"}
SOURCE_LIST = re.compile(r"#let application-sources = \((.*?)\n\)", re.DOTALL)
PATTERN = re.compile(r'^\s*(?://\s*)?"([^"]+)"\s*,\s*$', re.MULTILINE)


def source_catalog(root: Path, configuration: str) -> dict[str, list[str]]:
    match = SOURCE_LIST.search(configuration)
    if not match:
        raise ValueError("Не найден список application-sources в listings.typ")

    patterns = PATTERN.findall(match.group(1))
    if not patterns:
        raise ValueError("Список application-sources пуст")

    catalog = {}
    seen = set()
    for pattern in patterns:
        if pattern in seen:
            raise ValueError(f"Маска повторяется: {pattern}")
        seen.add(pattern)
        matches = glob.glob(pattern, root_dir=root, recursive=True)
        files = set()
        for match_path in matches:
            path = root / match_path
            if path.is_dir():
                files.update(file.relative_to(root).as_posix()
                             for file in path.rglob("*")
                             if file.is_file() and file.suffix in EXTENSIONS)
            elif path.is_file() and path.suffix in EXTENSIONS:
                files.add(path.relative_to(root).as_posix())
        catalog[pattern] = sorted(files)
    return catalog


def main() -> None:
    config = (ROOT / "listings.typ").read_text(encoding="utf-8")
    catalog = source_catalog(ROOT, config)
    (ROOT / "listing-files.json").write_text(
        json.dumps(catalog, ensure_ascii=False, indent=2) + "\n",
        encoding="utf-8",
    )
    subprocess.run(["typst", "compile", "main.typ"], cwd=ROOT, check=True)


if __name__ == "__main__":
    main()
