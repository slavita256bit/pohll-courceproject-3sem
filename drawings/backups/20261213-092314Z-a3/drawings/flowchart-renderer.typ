#import "../bsuir-core/src/block-schemes/lib.typ" as blocks

#let grid-step(data) = (data.canvas.width / data.grid.cols, data.canvas.height / data.grid.rows)

#let draw-flowchart(data, font: "Arial") = {
  let (col-step, row-step) = grid-step(data)
  let grid = blocks.grid-layout(col-step: col-step * 1mm, row-step: row-step * 1mm,
    unit: data.grid.unit * 1mm)
  let constructors = (
    terminal: blocks.terminal,
    process: blocks.process,
    predefined: blocks.predefined,
    decision: blocks.decision,
    "input-output": blocks.input-output,
  )

  let lines(body, emphasis: none) = {
    for (index, line) in body.split("\n").enumerate() {
      if index > 0 { linebreak() }
      if emphasis != none and emphasis.text in line {
        for (part, fragment) in line.split(emphasis.text).enumerate() {
          if part > 0 { text(size: emphasis.size * 1pt, emphasis.text.replace(" ", "\u{a0}")) }
          text(fragment)
        }
      } else { text(line) }
    }
  }

  let nodes = (:)
  for item in data.nodes {
    // Позиции в миллиметрах сохраняют совместимость с редактором Diagramator.
    let col = int(calc.floor(item.position.x / col-step)) + 1
    let row = int(calc.floor(item.position.y / row-step)) + 1
    let (x, y) = (grid.cell)(col, row)
    assert(
      col <= data.grid.cols and row <= data.grid.rows and
        (x, y) == (item.position.x * 1mm, item.position.y * 1mm),
      message: "Блок должен находиться в центре зоны: " + item.id,
    )
    let body = lines(item.text, emphasis: item.at("emphasis", default: none))
    if "textSize" in item { body = text(size: item.textSize * 1pt, body) }
    let node = if item.kind == "connector" {
      blocks.connector(x, y, body, diameter: grid.connector-diameter)
    } else {
      constructors.at(item.kind)(x, y, body, width: grid.block-width,
        height: if item.kind == "terminal" { grid.terminal-height } else { grid.block-height })
    }
    nodes.insert(item.id, node)
  }

  let port(point) = blocks.port(nodes.at(point.node), point.side)
  let offset(position, origin) = (origin.at(0) + position.x * 1mm, origin.at(1) + position.y * 1mm)
  let junctions = (:)
  for item in data.junctions {
    let origin = if "anchor" in item { port(item.anchor) } else { (0mm, 0mm) }
    junctions.insert(item.id, offset(item.position, origin))
  }

  let items = nodes.values()
  for route in data.routes {
    let points = route.points.map(point => {
      if "junction" in point { junctions.at(point.junction) }
      else if "node" in point { port(point) }
      else { offset(point, (0mm, 0mm)) }
    })
    items.push(blocks.route(..points, arrow: route.arrow))
  }
  for item in data.labels {
    let (x, y) = offset(item.position, port(item.anchor))
    items.push(blocks.label(x, y, item.text, width: item.width * 1mm))
  }
  for item in data.comments {
    let (leader, note) = blocks.attached-comment(nodes.at(item.node), lines(item.text), side: item.side,
      gap: item.gap * 1mm, width: item.width * 1mm, height: item.height * 1mm)
    let dy = item.at("dy", default: 0) * 1mm
    assert(calc.abs(dy) < note.height / 2, message: "Линия должна доходить до скобки комментария")
    items += (leader, note + (y: note.y + dy))
  }

  set text(hyphenate: false)
  let (width, height) = (grid.size)(data.grid.cols, data.grid.rows)
  blocks.scheme(width: width, height: height, font: font, text-size: data.canvas.textSize * 1pt,
    stroke: 0.45pt, arrow-size: 1.5mm, ..items)
}

#let flowchart-grid(data) = (
  grid-step: grid-step(data).map(step => step * 1mm),
  grid-cols: data.grid.cols,
  grid-rows: data.grid.rows,
)
