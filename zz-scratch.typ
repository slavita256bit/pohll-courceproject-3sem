#set page(width: 210mm, height: 297mm, margin: (left: 30mm, right: 15mm, top: 20mm, bottom: 20mm))
#set text(font: "Times New Roman", size: 14pt, lang: "ru")
#set par(leading: 4pt, spacing: 4pt)
#set block(spacing: 4pt)
#let blank = 22pt
#let avail = 210mm - 45mm

Текст до рисунка.

#block(width: 100%, above: blank, below: blank, breakable: false,
  pad(left: -30mm, right: -15mm,
    align(center, block(width: avail, {
      set par(first-line-indent: 0pt, justify: false)
      align(center, rect(width: 100pt, height: 40pt, fill: black))
      v(blank - 4pt, weak: true)
      align(center, [Рисунок 1 – Тест])
    }))))

Текст после рисунка.
