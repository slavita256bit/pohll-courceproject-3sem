#import "bsuir-core/lib.typ": no-page-number

#let course-project-title() = {
  no-page-number()
  set par(first-line-indent: 0pt, justify: false)
  set text(font: "Times New Roman", size: 14pt, hyphenate: false)
  set block(spacing: 0pt)

  block(width: 100%, height: 100%, breakable: false)[
    #align(center)[
      #block[Министерство образования Республики Беларусь]
      #v(32pt)
      #block[Учреждение образования «Белорусский государственный университет \
      информатики и радиоэлектроники»]
    ]

    #v(32pt)
    #grid(
      columns: 1fr,
      row-gutter: 16pt,
      [Факультет компьютерных систем и сетей],
      [Кафедра электронных вычислительных машин],
      [Дисциплина: Программирование на языках высокого уровня],
    )

    #v(1fr)
    #align(center)[
      #block[ПОЯСНИТЕЛЬНАЯ ЗАПИСКА \
      к курсовому проекту \
      на тему]
      #v(16pt)
      #block[«Маркетплейс»]
      #v(16pt)
      #block[БГУИР КР 6-05-0611-05 305 ПЗ]
    ]

    #v(1fr)
    #align(right)[
      #block(width: 52%, align(left)[
        #block[Студент: гр. 550503 Ермаков В. С.]
        #v(28pt)
        #block[Руководитель: старший \
        преподаватель Ковальчук А. М.]
      ])
    ]

    #v(1fr)
    #align(center)[МИНСК 2026]
  ]
  pagebreak(weak: true)
}
