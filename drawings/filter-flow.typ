#import "flowchart-renderer.typ": draw-flowchart, flowchart-grid

#let data = json("filter-flow.json")
#let filter-grid = flowchart-grid(data)
#let filter-flow(font: "Arial") = draw-flowchart(data, font: font)
