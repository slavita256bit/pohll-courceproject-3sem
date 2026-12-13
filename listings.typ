#import "bsuir-core/lib.typ": code-file

#let code-font = "Consolas"
#let code-size = 10pt
#let code-stretch = 62.5%
#let tab-size = 2
#let columns = 77

#let tree-header = "src/containers/BinaryTree.h"

#let wrap-code-line(line) = {
  let indent = line.match(regex("^ *")).text.len()
  let continuation = if line.trim(at: start).starts-with("//") {
    " " * indent + "// "
  } else {
    " " * calc.min(indent + 2 * tab-size, 16)
  }
  let rest = line
  let lines = ()
  while rest.clusters().len() > columns {
    let chars = rest.clusters()
    let prefix = chars.slice(0, columns)
    let space = prefix.rev().position(ch => ch == " ")
    let comma = prefix.rev().position(ch => ch == ",")
    let cut = if comma != none and comma < 10 and chars.at(columns - comma) == " " {
      columns - comma
    } else if space != none and space < 24 {
      columns - 1 - space
    } else {
      columns
    }
    lines.push(chars.slice(0, cut).join())
    rest = continuation + chars.slice(cut).join().trim(at: start)
  }
  (lines + (rest,)).join("\n")
}

#let format-listing(source) = {
  let trailing-comment = regex("^([ ]*)(.+?) {2,}(//.*)$")
  let lab-banner = regex("(?ms)^/\\*\\r?\\nЛабораторная работа .*?\\*/\\r?\\n(?:\\r?\\n)?")
  source.replace(lab-banner, "").replace("\t", " " * tab-size)
    .trim(at: end).split("\n").map(line => {
    let spaces = line.match(regex("^ *")).text.len()
    let indent = " " * (calc.quo(spaces, 4) * tab-size + calc.rem(spaces, 4))
    let body = line.slice(spaces)
    let comment = body.match(trailing-comment)
    if comment == none { return wrap-code-line(indent + body) }

    let (_, code, explanation) = comment.captures
    let compact = indent + code + " " + explanation
    if compact.clusters().len() <= columns { return compact }
    wrap-code-line(indent + explanation) + "\n" + wrap-code-line(indent + code)
  }).join("\n")
}

#let listing-code(path) = raw(format-listing(read(path)), lang: "cpp", block: true)

#let listing-style(body) = {
  set raw(theme: none)
  show raw.where(block: true): set text(font: code-font, size: code-size, stretch: code-stretch)
  show raw.where(block: true): set par(leading: 1.5pt)
  body
}

#let tree-listing() = listing-style[
  #figure(
    listing-code(tree-header),
    kind: raw,
    numbering: "1",
    caption: [Заголовочный файл контейнера BinaryTree],
  ) <lst-binary-tree>
]

#let source-file(path) = listing-style(code-file(path, body: format-listing(read(path))))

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

#let application-listing() = {
  let selected = application-sources.map(pattern => source-catalog.at(pattern)).flatten()
    .filter(path => path != tree-header and path != "src/model/catalog/ProductSortEntry.h")
  // Папка ui, если включена, печатается после остальных исходников.
  let ui = selected.filter(path => path.starts-with("src/ui/"))
  let main = selected.filter(path => not path.starts-with("src/ui/"))
  for group in (main, ui) {
    let headers = group.filter(path => path.ends-with(".h"))
    let implementations = group.filter(path => not path.ends-with(".h"))
    for path in headers + implementations {
      source-file(path)
    }
  }
}
