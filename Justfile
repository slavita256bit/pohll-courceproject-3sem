# Собрать отчёт: обновить листинги, скомпилировать Typst, нарезать PDF на части.
compile:
    python3 build-report.py
    typst compile main.typ
    python3 split-report.py
