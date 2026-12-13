#import "flowchart-renderer.typ": draw-flowchart, flowchart-grid

#let data = json("order-flow.json")
#let order-grid = flowchart-grid(data)
#let order-flow(font: "Arial") = draw-flowchart(data, font: font)
