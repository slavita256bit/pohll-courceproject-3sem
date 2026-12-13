#import "bsuir-core/lib.typ": appendices, appendix, drawing-sheet
#import "drawings/classes.typ": diagram
#import "drawings/order-flow.typ": order-flow, order-grid
#import "drawings/filter-flow.typ": filter-flow, filter-grid

#show: appendices

#let drawing-font = "Arial"

#let course-drawing(number, body, title: [], ..options) = {
  // Короткие подписи в строках штампа высотой 5 мм.
  show table.cell.where(y: 3, colspan: 3).or(
    table.cell.where(y: 3, colspan: 2), table.cell.where(y: 7),
    table.cell.where(x: 0, y: 5, colspan: 2), table.cell.where(x: 0, y: 6, colspan: 2),
  ): it => align(center + horizon, text(size: 9pt, it.body))
  // Средняя из трёх ячеек под графой «Лит.» в штампе bsuir-core.
  show table.cell.where(x: 7, y: 4, rowspan: 3): it => align(center + horizon, text(size: 9pt)[Т])
  drawing-sheet(
    lang: "ru",
    font: drawing-font,
    title: text(size: 10pt, title),
    doc-code: text(size: 12pt)[БДУІР КР 6-05-0611-05 305 ПД#number],
    author: text(size: 9pt)[Ермаков],
    reviewer: text(size: 9pt)[Ковальчук],
    group: text(size: 11pt)[ЭВМ, гр. 550503],
    ..options,
    body,
  )
}

#let flowchart-sheet = course-drawing.with(
  paper: "a3",
  grid: true,
  grid-label-size: 9pt,
  grid-subrows: false,
  grid-row-align: "center",
  grid-origin-align: true,
)

#appendix[Диаграмма классов] <app-class-diagram>

#course-drawing(1, paper: "a1", flipped: true, title: [Диаграмма классов])[
  #align(center, diagram(scale: 120%))
]

#appendix[Схема алгоритма оформления заказа] <app-order-flow>

#flowchart-sheet(2, title: [Схема алгоритма оформления заказа], ..order-grid)[
  #order-flow(font: drawing-font)
]

#appendix[Схема алгоритма фильтрации товаров] <app-filter-flow>

#flowchart-sheet(3, title: [Схема алгоритма фильтрации товаров], ..filter-grid)[
  #filter-flow(font: drawing-font)
]

#appendix[Листинг программы] <app-listing>

// #include "listings.typ"
