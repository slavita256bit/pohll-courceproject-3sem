#let code-font = "Consolas"
#let code-size = 9pt
#let min-code-size = 8pt
#let tab-size = 2
#let columns = 93

#let format-listing(source) = {
  let trailing-comment = regex("^([ \\t]*)([^ \\t/\"'][^/\"']*?)[ \\t]+(//.*)$")
  let lab-banner = regex("(?ms)^/\\*\\r?\\nЛабораторная работа .*?\\*/\\r?\\n(?:\\r?\\n)?")
  source.replace(lab-banner, "").replace("\t", " " * tab-size)
    .replace(regex("\\n+$"), "").split("\n").map(line => {
    let comment = line.match(trailing-comment)
    if comment == none { return line }
    let (indent, code, explanation) = comment.captures
    let compact = indent + code + " " + explanation
    if compact.clusters().len() <= columns { return compact }
    indent + explanation + "\n" + indent + code
  }).join("\n")
}

#let source-file(path) = {
  block(width: 100%, sticky: true, above: 6pt, below: 4pt,
    align(center, strong([Код файла #path])),
  )
  block(width: 100%, breakable: true, above: 0pt, below: 4pt, {
    set text(font: code-font, size: code-size)
    set par(first-line-indent: 0pt, justify: false, leading: 2pt)
    set raw(theme: none)
    show raw: set text(font: code-font, size: code-size)
    show raw.line: line => {
      let count = line.text.replace("\n", "").clusters().len()
      set text(size: calc.max(min-code-size,
        calc.min(code-size, code-size * columns / calc.max(1, count))))
      line.body
    }
    raw(format-listing(read(path)), lang: "cpp", block: true)
  })
}

#let model-headers = (
  "src/containers/BinaryTree.h",
  "src/containers/BinaryTreeIterator.h",
  "src/model/catalog/CategoryProducts.h",
)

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
    .filter(path => path != "src/model/catalog/ProductSortEntry.h")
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
