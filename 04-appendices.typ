#import "bsuir-core/lib.typ": appendices, appendix, drawing-sheet, vedomost, vedomost-section
#import "drawings/classes.typ": diagram
#import "drawings/order-flow.typ": order-flow, order-grid
#import "drawings/filter-flow.typ": filter-flow, filter-grid
#import "listings.typ": application-listing, application-sources

#show: appendices

#let drawing-font = "Arial"

#let course-drawing(number, body, title: [], ..options) = {
  // Короткие подписи в строках штампа высотой 5 мм.
  show table.cell.where(y: 3, colspan: 3).or(
    table.cell.where(y: 3, colspan: 2), table.cell.where(y: 7),
    table.cell.where(x: 0, y: 5, colspan: 2), table.cell.where(x: 0, y: 6, colspan: 2),
  ): it => align(center + horizon, text(size: 9pt, it.body))
  // Средняя из трёх ячеек под графой `Лит.` в штампе bsuir-core.
  show table.cell.where(x: 7, y: 4, rowspan: 3): it => align(center + horizon, text(size: 9pt)[Т])
  drawing-sheet(
    lang: "ru",
    font: drawing-font,
    title: text(size: 10pt, title),
    doc-code: text(size: 12pt)[БГУИР КР 6-05-0611-05 305 ПД#number],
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

#course-drawing(1, paper: "a3", flipped: true, title: [Диаграмма классов])[
  #place(top + center, diagram(scale: 58%))
]

#appendix[Схема алгоритма оформления заказа `Buyer::place_order()`] <app-order-flow>

#flowchart-sheet(2, title: [Схема алгоритма оформления заказа \ `Buyer::place_order()`], ..order-grid)[
  #order-flow(font: drawing-font)
]

#appendix[Схема алгоритма фильтрации товаров `CategoryProducts::filter()`] <app-filter-flow>

#flowchart-sheet(3, title: [Схема алгоритма фильтрации товаров \ `CategoryProducts::filter()`], ..filter-grid)[
  #filter-flow(font: drawing-font)
]

#[
  // Фиксированные поля: при зеркальных полях код листинга смещался на
  // чётных и нечётных страницах. Слева — 20 мм, чтобы у длинных строк кода
  // было больше ширины.
  #set page(margin: (left: 20mm, right: 15mm, top: 20mm, bottom: 20mm + 18pt))
  #appendix[Листинг программы] <app-listing>

  В приложении приведены исходные файлы приложения, сгруппированные по классам: за заголовочным файлом следуют файлы его реализации. В начале находятся контейнеры и итераторы, классы исключений, проверка входных данных и файловое хранение, далее -- остальные классы модели и точка входа. Заголовочный файл контейнера BinaryTree приведен в @lst-binary-tree[листинге].
  #if "src/ui/*" in application-sources [
    В конце приведены исходные файлы окон и элементов интерфейса.
  ]

  #application-listing()
]

#appendix[#box[Ведомость документов]] <app-documents>

#let register-code(suffix) = [#text(size: 10pt)[БГУИР КР 6-05-0611-05 305 #suffix]]

#vedomost(
  lang: "ru",
  font: drawing-font,
  doc-code: text(size: 12pt)[БГУИР КР 6-05-0611-05 305 Д1],
  author: text(size: 9pt)[Ермаков],
  reviewer: text(size: 9pt)[Ковальчук],
  group: text(size: 11pt)[ЭВМ, гр. 550503],
  lit: "Т",
  rows: (
    ([], [], []),
    vedomost-section[Графические документы],
    (register-code[ПД1], [Диаграмма классов], [А3]),
    (register-code[ПД2], [Схема алгоритма оформления заказа], [А3]),
    ([], [Buyer::place_order()], []),
    (register-code[ПД3], [Схема алгоритма фильтрации товаров], [А3]),
    ([], [CategoryProducts::filter()], []),
    ([], [], []),
    vedomost-section[Текстовые документы],
    (register-code[ПЗ], [Пояснительная записка],
      context {
        // Страницы ПЗ — до первого приложения (А): лист задания исключён из
        // счётчика, приложения А–Г идут после ПЗ и не должны входить в неё.
        let first-appendix = counter(page).at(query(<app-class-diagram>).first().location()).first()
        [#(first-appendix - 1) с.]
      }),
    ([], [Листинг программы (приложение Г)],
      context {
        // Страницы листинга — от приложения Г до ведомости (приложение Д).
        let from = counter(page).at(query(<app-listing>).first().location()).first()
        let to = counter(page).at(query(<app-documents>).first().location()).first()
        [#(to - from) с.]
      }),
  ),
)
