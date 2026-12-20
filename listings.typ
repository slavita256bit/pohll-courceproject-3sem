#import "bsuir-core/lib.typ": code-file

#let code-font = "Consolas"
#let code-size = 9pt
#let code-stretch = 62.5%
#let short-tail = 3
#let tab-size = 2
#let tree-header = "src/containers/BinaryTree.h"

// Строковые и символьные литералы рассматриваются как одно целое.
#let code-token = regex("//.*|\"(?:\\\\.|[^\"\\\\])*\"|'(?:\\\\.|[^'\\\\])*'|[(),{}]| +|[^ \"'(),{}/]+|.")

#let wrap-code-line(line, columns) = {
  if line.clusters().len() <= columns + short-tail { return line }

  let indent = line.match(regex("^ *")).text.len()
  let comment = line.trim(at: start).starts-with("//")
  let prefix = " " * indent
  let tokens = line.trim(at: start).matches(if comment { regex(" +|[^ ]+") } else { code-token })
    .map(token => token.text)
  let lines = ()
  let start = 0
  let open = ()
  while start < tokens.len() {
    let remaining = prefix + tokens.slice(start).join()
    if remaining.clusters().len() <= columns + short-tail {
      lines.push(remaining)
      break
    }
    let count = prefix.len()
    let last = none
    let comma = none
    let brace = none
    let parenthesis = none
    let brackets = open
    let stop = start
    for i in range(start, tokens.len()) {
      let token = tokens.at(i)
      let width = token.clusters().len()
      if token.starts-with(" ") and i > start {
        last = (i + 1, brackets, count)
      }
      if count + width > columns and i > start { break }
      count += width
      stop = i + 1
      if not comment {
        if token == "(" {
          brackets.push(count)
          parenthesis = (stop, brackets, count)
        } else if token == ")" and brackets.len() > 0 {
          let _ = brackets.pop()
        } else if token == "," {
          last = (stop, brackets, count)
          comma = last
        } else if token == "{" {
          brace = (stop, brackets, count)
        }
      }
    }
    if stop == tokens.len() {
      lines.push(prefix + tokens.slice(start).join())
      break
    }

    let (next, nesting, _) = if comma != none and comma.at(2) >= columns - 18 {
      comma
    } else if brace != none and brace.at(2) >= columns - 26 {
      brace
    } else if last != none and last.at(2) >= columns - 26 {
      last
    } else if parenthesis != none {
      parenthesis
    } else if last != none {
      last
    } else {
      (stop, brackets, count)
    }
    lines.push(prefix + tokens.slice(start, next).join().trim(at: end))
    start = next
    while start < tokens.len() and tokens.at(start).starts-with(" ") { start += 1 }
    open = nesting
    let continuation = indent + 2 * tab-size
    if open.len() > 0 {
      // Совмещаем начало строки с первым аргументом, если для него есть место.
      let anchor = open.last()
      let remaining = tokens.slice(start).join().clusters().len()
      let limit = calc.max(calc.quo(columns, 2), columns - remaining)
      continuation = calc.max(continuation, calc.min(anchor, limit))
    }
    prefix = if comment { " " * indent + "// " } else { " " * continuation }
  }
  lines.join("\n")
}

#let listing-columns(width) = {
  let sample = text(font: code-font, size: code-size, stretch: code-stretch, "0" * 10)
  calc.floor(width / (measure(sample).width / 10))
}

#let format-listing(source, columns) = {
  let lab-banner = regex("(?ms)^/\\*\\r?\\nЛабораторная работа .*?\\*/\\r?\\n(?:\\r?\\n)?")
  source.replace(lab-banner, "").replace("\t", " " * tab-size)
    .trim(at: end).split("\n").map(line => {
    let spaces = line.match(regex("^ *")).text.len()
    let indent = " " * (calc.quo(spaces, 4) * tab-size + calc.rem(spaces, 4))
    let body = line.slice(spaces)
    let comment = body.matches(code-token).find(token => token.text.starts-with("//"))
    if comment == none or comment.start == 0 { return wrap-code-line(indent + body, columns) }

    let code = body.slice(0, comment.start).trim(at: end)
    let compact = indent + code + " " + comment.text
    if compact.clusters().len() <= columns + short-tail { return compact }
    wrap-code-line(indent + comment.text, columns) + "\n" + wrap-code-line(indent + code, columns)
  }).join("\n")
}

#let listing-style(columns, body) = {
  set raw(theme: none)
  show raw.where(block: true): set text(font: code-font, size: code-size, stretch: code-stretch)
  show raw.where(block: true): set par(leading: 1.5pt)
  // Умещаем короткий остаток в строку, слегка уменьшая её кегль.
  show raw.line: line => {
    let length = line.text.clusters().len()
    if length > columns and length <= columns + short-tail {
      text(size: code-size * columns / length, line.body)
    } else {
      line.body
    }
  }
  body
}

#let tree-listing() = [
  #figure(
    layout(size => {
      let columns = listing-columns(size.width)
      listing-style(columns, raw(format-listing(read(tree-header), columns), lang: "cpp", block: true))
    }),
    kind: raw,
    numbering: "1",
    caption: [Заголовочный файл контейнера BinaryTree],
  ) <lst-binary-tree>
]

#let source-file(path) = layout(size => {
  let columns = listing-columns(size.width)
  listing-style(columns, code-file(path, body: format-listing(read(path), columns)))
})

// Перед компиляцией обновить маски и PDF командой python3 build-report.py.
#let application-sources = (
  "src/containers/*",
  "src/errors/*",
  "src/model/*",
  "src/storage/*",
  "src/main.cpp",
  // "src/ui/*",
)

// Список файлов создаётся build-report.py и используется также в Scribe.
#let source-catalog = json("listing-files.json")

// Имя класса по пути файла: расширение отбрасывается, файлы одного класса
// (заголовок и реализации) печатаются рядом.
#let unit-key(path) = {
  let ext = path.matches(regex("\.[^./]+$"))
  if ext == none { path } else { path.slice(0, ext.first().start) }
}

// Порядок файлов внутри класса: заголовок, затем .cpp и .tpp.
#let extension-rank(path) = {
  if path.ends-with(".h") { 0 } else if path.ends-with(".cpp") { 1 } else { 2 }
}

// Классы, о которых спрашивают на сдаче, печатаются в начале листинга:
// контейнеры и итераторы, исключения, валидация, файловое хранение.
// Остальные классы следуют в исходном порядке масок.
#let priority-units = (
  "src/containers/BinaryTree",
  "src/containers/BinaryTreeIterator",
  "src/containers/String",
  "src/errors/Error",
  "src/errors/ErrorFile",
  "src/errors/InputError",
  "src/errors/ContainerError",
  "src/model/validation",
  "src/storage/File",
  "src/storage/BinaryFile",
  "src/storage/TextFile",
  "src/storage/input",
)

// Файлы, которые не печатаются в приложении: BinaryTree.h приведён в разделе 2.1,
// Utf8.h -- служебный хелпер без собственного класса (исключён по просьбе студента).
#let excluded-files = (tree-header, "src/model/catalog/ProductSortEntry.h", "src/containers/Utf8.h")

#let order-sources(paths) = {
  let units = ()
  for path in paths {
    let key = unit-key(path)
    if key not in units { units.push(key) }
  }
  paths.map(path => {
    let key = unit-key(path)
    let priority = priority-units.position(unit => unit == key)
    let rank = if priority == none {
      priority-units.len() + units.position(unit => unit == key)
    } else {
      priority
    }
    (rank * 10 + extension-rank(path), path)
  }).sorted(key: item => item.first()).map(item => item.last())
}

#let application-listing() = {
  let selected = application-sources.map(pattern => source-catalog.at(pattern)).flatten()
    .filter(path => path not in excluded-files)
  // Папка ui, если включена, печатается после остальных исходников.
  let ui = selected.filter(path => path.starts-with("src/ui/"))
  let main = selected.filter(path => not path.starts-with("src/ui/"))
  for group in (main, ui) {
    for path in order-sources(group) {
      source-file(path)
    }
  }
}
