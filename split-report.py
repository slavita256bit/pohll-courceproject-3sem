#!/usr/bin/env python3
"""Разрезать main.pdf на части для печати.

Части (страницы определяются по содержимому и формату, не по номерам):
- build/coursework-a4.pdf -- пояснительная записка: все страницы A4, кроме листа задания
  и листинга;
- build/task-sheet.pdf -- лист задания: страницы между титульным листом и содержанием,
  печатается двусторонним на одном листе;
- build/listing.pdf -- листинг программы (Приложение Г), печатается двусторонним;
- build/drawings-a3.pdf -- чертежи: все страницы не-A4 (A3).
"""

from pathlib import Path

import fitz

ROOT = Path(__file__).resolve().parent
SOURCE = ROOT / "main.pdf"
OUT_DIR = ROOT / "build"

A4_PORTRAIT = (595.28, 841.89)  # pt
CONTENTS_MARK = "СОДЕРЖАНИЕ"
TASK_MARK = "ЗАДАНИЕ"
# Заголовки приложений в верхнем регистре есть только на страницах-заголовках,
# в содержании они набраны обычным регистром.
LISTING_MARKS = ("ПРИЛОЖЕНИЕ", "Листинг программы")
VEDOMOST_MARKS = ("ПРИЛОЖЕНИЕ", "Ведомость документов")


def is_a4_portrait(page: fitz.Page) -> bool:
    w, h = page.rect.width, page.rect.height
    return abs(w - A4_PORTRAIT[0]) < 2 and abs(h - A4_PORTRAIT[1]) < 2


def find_page(doc: fitz.Document, start: int, marks: tuple[str, ...]) -> int:
    for i in range(start, doc.page_count):
        text = doc[i].get_text()
        if all(mark in text for mark in marks):
            return i
    raise ValueError(f"Не найдена страница: {marks}")


def main() -> None:
    doc = fitz.open(SOURCE)
    contents = find_page(doc, 1, (CONTENTS_MARK,))
    if contents < 2 or TASK_MARK not in doc[1].get_text():
        raise ValueError("Не удалось определить границы листа задания")

    task_pages = list(range(1, contents))          # между титулом и содержанием
    listing_start = find_page(doc, contents, LISTING_MARKS)
    vedomost_start = find_page(doc, listing_start + 1, VEDOMOST_MARKS)
    listing_pages = list(range(listing_start, vedomost_start))  # от приложения Г до приложения Д
    drawing_pages = [i for i in range(doc.page_count) if not is_a4_portrait(doc[i])]

    skip = set(task_pages) | set(listing_pages) | set(drawing_pages)
    coursework_pages = [i for i in range(doc.page_count) if i not in skip]

    OUT_DIR.mkdir(exist_ok=True)
    parts = {
        "coursework-a4.pdf": coursework_pages,
        "task-sheet.pdf": task_pages,
        "listing.pdf": listing_pages,
        "drawings-a3.pdf": drawing_pages,
    }
    for name, pages in parts.items():
        out = fitz.open()
        for i in pages:
            out.insert_pdf(doc, from_page=i, to_page=i)
        out.save(OUT_DIR / name)
        print(f"{name}: {len(pages)} стр. "
              f"({', '.join(str(i + 1) for i in pages[:5])}{'…' if len(pages) > 5 else ''})")


if __name__ == "__main__":
    main()
