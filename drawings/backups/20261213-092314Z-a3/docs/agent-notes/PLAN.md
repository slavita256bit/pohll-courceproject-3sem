# Course project plan

## Qt application

- [x] Review the assignment, Typst chapters 1–3, data notes, and both `lab7` at `13e51a8` and its worktree edits. The lab selects the type before showing field-specific actions, uses typed owning trees and generator traversal, and separates filters and file handling from the entry point. The marketplace retains its own comparator-enabled tree and typed property conditions.
- [x] Set up the C++23 Qt 6 Widgets target `marketplace`. Keep the entry point in `src/`, the Qt widgets in `src/ui/`, the lab types in `src/containers/`, the domain classes in `src/model/`, and the file classes in `src/storage/`. CMake, the algorithm example, and the Typst listing use the folder layout.
- [x] Build a Russian-language buyer catalog with sample data. The window opens at the laptop leaf and supports title and brand search, filtering by warranty, and price sorting. The card grid adapts to window width. Each card opens a detail dialog with photo, description, stock and warranty. Sample prices use kopecks for display.
- [x] Add an image path to Product. Demo JPEGs are copied beside the build output under `assets/products/`. The UI resolves relative paths against the executable directory and uses a placeholder for an absent or unreadable image. File serialization and the data directory for user-supplied photos are pending.
- [x] Build on Linux with Qt 6.10.3, GCC 15.2, and Clang 21. Verify layout at two window widths, parent and empty categories, warranty and text filters, sort order, product details, and fallback for empty, absent, or invalid photos. Windows is pending.
- [ ] Agree on root encoding and category lookup, then implement persisted categories and inherited property collection. Wire category-specific controls and finish the other sort criteria with the existing temporary tree.
- [ ] Agree on record codecs, product ID lookup, concurrent updates, and undo before implementing file-backed edits. Use the existing File hierarchy and the file groups in section 2.1.
- [ ] Implement account and role workflows, carts, checkout, seller confirmation, ratings, and replies. Reconcile checkout and the other report algorithms with the implemented behavior.
- [ ] Finish section 2.3 and the drawings from reviewed declarations. Capture actual results for chapter 4 and complete the conclusion.

Open the root `CMakeLists.txt` in Qt Creator or CLion and run the `marketplace` target with a Qt 6 kit and a C++23 compiler whose standard library provides `std::generator`. On this Linux workstation, the following commands build and run the project from the course repository.

```sh
cmake -S . -B /tmp/pohll-marketplace-gcc-build -G Ninja -DCMAKE_CXX_COMPILER=/usr/bin/g++
cmake --build /tmp/pohll-marketplace-gcc-build
/tmp/pohll-marketplace-gcc-build/marketplace
```

### Sample photos

The five JPEGs in [assets/products](../../assets/products) are illustrative catalog photos created with the built-in ImageGen tool. The generation prompt was:

> Use case: product-mockup. Generate one landscape 3:2 contact sheet divided into exactly three equal columns and two equal rows for a desktop marketplace demo. Six equal square cells, each with a separate centered isolated photorealistic electronics catalog photo surrounded by at least 12% empty padding on all sides. Uniform very pale cool off-white backdrop for all cells, soft studio shadows, straight-on or very slight three-quarter product photography. No grid outlines or gutters, no text, numbers, labels, logos or watermark. Top left silver thin laptop with blue abstract gradient on display, top center dark silver laptop with red-purple abstract gradient on display, top right black business laptop with a dark navy geometric display. Bottom left premium thin 24-inch office monitor on sleek pedestal with mint and navy abstract wallpaper, bottom center slim dark gaming monitor on V stand with purple and blue abstract wallpaper, bottom right leave completely empty. Absolutely no crossing between cells. Clarity, realistic industrial materials, consistent artificial studio photograph.

## Priorities

- Move the bibliography from references.typ to Hayagriva YAML (refs.yml) and use the built-in Typst bibliography with the bsuir-core style. Preserve citation keys and check numbering by first citation, access dates, and entries that are still uncited.
- [x] Switch this project's bsuir-core submodule to the chibixar fork at `9a0e29c`, enable the zone axes on both flowcharts, and fill the three Russian drawing title blocks.

## Where work stopped

- The title page, assignment sheet, contents, introduction, literature review, and references are drafted. Section 2.1 and the reference to the class diagram in 2.2 are drafted. Section 2.3 remains to be written from reviewed class declarations. Sections 3.1 and 3.2 and three appendix drawings have preliminary drafts. Section 4 and the conclusion are pending.
- Section 2.1 lists four individual files and two groups of files for products and orders. It has nested tables for categories, products, and orders, plus tables for cart items and reviews. The `users.bin` field list was omitted at the student's request because the file inventory already identifies its contents. One TODO comment about containers remains in the source.
- `src/` contains copies of the student's `BinaryTree`, its traversal code, and `String` from the semester 2 lab. `src/` has draft `Account → User → Buyer/Seller/Administrator` declarations and records for products, categories, reviews, carts, and orders. `CategoryProducts` contains a product tree for one category. Product property values use a class hierarchy chosen by the student and a map keyed by property ID. The temporary sorting tree uses FilteredProduct with a comparator supplied at construction. The demonstration defines the comparator, including ID order for equal keys and missing values last. Property comparison, lookup and ProductFilter are implemented. Most other model operations are declarations. The category property collection and cart and order item lists use `std::vector` as a working choice. Initial values such as `parent_id = 0` are placeholders and do not establish a root-category encoding. Diagramator's source analyzer is used for preliminary checks.
- The filtering diagram uses a temporary tree of entries referring to products in the category tree. Its missing-value branch follows the configurable default in `src/model/catalog/FilterSettings.h`. ProductFilter::matches() implements the per-product predicate. The order diagram includes coordinated access around stock checks and updates. The mechanism and recovery from file-write failures remain open.
- The revised flowcharts use the provisional methods `Buyer::place_order()` and `CategoryProducts::filter()`. Most actions in the drawings are proposed function calls to match the instructor’s convention. The filtering diagram uses the implemented PropertyValue comparison operators and Product::get_property_value(). The traversal helper labels and checkout helpers are provisional. `update_stock()` must process every order item; `save_order()` represents saving both the order and updated stocks, with failure recovery still open. `clear_result()` assumes the output tree is emptied before filtering; confirm this contract when implementing. Keep traversal and comparison helpers practical for the custom tree and iterator rather than mechanically creating wrappers for every block. The drawings need reconciliation with the code; the filtering drawing expands the matching logic inline; `ProductFilter::matches()` implements the same inner loop. The checkout method returns `bool` in the draft, but the meanings of its return values and recovery from partial write failures are not agreed and are not shown as settled behavior. Reconcile the drawings with the implementations and their return paths later.
- Flowchart variable names that do not appear in the C++ declarations are provisional. The filter decision allow_missing combines INCLUDE_PRODUCTS_WITH_MISSING_PROPERTY with the check that the property is optional.
- Appendix А is a Diagramator-generated class diagram. Б and В are portrait A3 flowcharts for checkout and filtering, with a shared 8 × 21 grid and 30 × 15 mm ordinary blocks spaced one vertical grid step apart. Their blocks are centered in the grid cells without per-block zone labels. Dashed leaders connect the comments to their blocks. The class diagram is on A1 landscape. The drawings remain preliminary and must be reconciled as the code is developed. The revised class layout and manual connection anchors are saved in `src/diagramator.json`. The report export excludes Composition and Dependency, matching the selected visibility in Diagramator. The current dev build applies these switches to the canvas and resets them when restarted. The current Typst exporter centers the template label on the upper right corner, matching the editor. Older exporter builds may place it entirely above the box. Its save and export actions can still write unfiltered relations, so compare the export with the selected visibility after saving from the editor.
- Assignment schedule for 2026. Issued 15 September. Task selection and section 1 due 1 October, sections 2–3 due 1 November, results and conclusion due 1 December, sources due 11 December, report and drawings due 15 December, and defense 21–28 December.
- The report's `listings.typ` reads and formats model headers from their folders under `src/`. Its inclusion in Appendix Г is currently commented out. Update the product record table and class drawing for the image path once the storage and class drafts are reconciled.

## Draft stepwise algorithms

- [Runnable demonstration of all four algorithms](../../examples/algorithms.cpp) uses the lab BinaryTree and String with sample model types. Checkout stores orders in memory and coordinates calls within a process. The model types, file storage and coordination across application instances still need to be integrated.

- Types in the report that lack C++ declarations are working choices. In particular, SortCriterion, SortDirection, SortValue and the sorted output container describe the draft, not the implemented API. The checkout output status names the declared bool return. Its mapping to branches remains open. The report uses provisional names for undeclared locals and sorting inputs. The tree is temporary, filtered is its input, and left and right are keys computed by the comparator. Reconcile the names with the implementation.

- `Category::collect_properties()` is declared but not implemented. The report draft assumes that `result` is cleared first and characteristics are collected from the selected category towards the root. Confirm the output-list contract, category lookup and handling of inconsistent parent references during implementation.
- The demonstration sorts through a second BinaryTree<FilteredProduct> with a custom comparator, zero for unrated products, missing optional values last in either direction and product ID for ties. The Qt catalog combines property filtering and price ordering in one temporary tree, with product ID for ties. Cards refer to products in the owning category trees. Discard the cards before replacing or removing products when catalog editing is implemented. Reconcile the report's two-tree algorithm when the other criteria are integrated.

## Section 2.1 TODOs

These items correspond to the original six comments in [the source](../../02-functional-design.typ#L32). The order below reflects dependencies.

| Status | Source TODO | What needs to happen |
| --- | --- | --- |
| Done | Reference `<tab-data-files>` | Added the reference before the file table. |
| Done | Consider one seller | The student chose one seller for the entire application. The order is confirmed as a whole. The draft no longer stores seller IDs in product records or divides orders into seller shares. |
| In progress | Split storage | The student chose binary product files by category and binary order files by buyer, named by ID in separate directories. Products do not move between categories. Section 2.1 uses `products/<id>.bin` and `orders/<id>.bin` as working directory names. Categories are neither deleted nor hidden. Product ID lookup and concurrent file updates remain to be designed. |
| Done | Turn field lists into tables | Converted the cart-item and review lists to tables. The user record remains omitted as previously requested. |
| In progress | Choose containers | The student chose the lab `BinaryTree` and `String`. Determine their application and required adaptation, then agree on STL usage and custom algorithms. |
| Done | Remove or relocate the commented limits table | The student chose limits for the application and asked to keep them outside the explanatory note. They are recorded in the [data notes](section-2-1-plan.md). |

After agreeing on storage, check the file inventory, record layouts, and prose against the selected model. Keep unfinished choices here or in the data notes. Compile the full report and check table numbering, links, and page fit after the edits.

## Typst package migration

The report imports `stp` and `title-page` through the Git submodule at `bsuir-core`, now on the chibixar fork. Initialize it after cloning with `git submodule update --init`. The title and assignment sheet are placed before `stp` to retain their layout. The 18 pt line step is explicit because the package currently defaults to 16 pt. Project list rules follow `stp` so that simple lists receive punctuation and complex lists receive numbers. Old formatting rules overridden by `stp` were removed after a page-by-page comparison of the rendered PDF, extracted text and link counts. The 18 pt step between simple-list items and the footer position were checked in the PDF. The contents page number is suppressed, with numbering displayed from the introduction onward.

## Backlog

- PyCharm preview is being handled by the student in another chat. See [the preview notes](scribe-preview-fix.md).
- Revisit nested lists and lettered items for cross-references if needed. Current list overrides cover the flat lists used in the report.
- If the contents grows to multiple pages, check that page numbers are hidden on all its pages.
- The source list includes Qt Creator documentation and the department guide without active citations in the report. Section 1.3 also lacks the planned explanation of the chosen environment. Resolve these together when writing resumes, preserving first-citation order.

## Remaining work

1. Finish the data model and section 2.1. Confirm file formats, record relationships, validation, history, shared-file access, and undo scope with the student where those choices affect the design. Keep field-length limits outside the explanatory note.
2. Draft the application classes in `src/` in parallel with section 2. Develop a meaningful hierarchy with at least three levels of inheritance. Generate the UML class drawing with Diagramator at `/home/slavita/Documents/typst-projects/diagramator` for 2.2. In 2.3, reproduce the actual class declarations with comments. The code is initially a diagram draft and will later be moved into the Qt project and improved to match the labs.
3. In section 3.1, draw two important methods: placing an order and filtering products by category and characteristics. Use `bsuir-core/src/block-schemes` and ГОСТ 19.701-90. In 3.2, describe two different methods step by step with explicit transitions: collecting inherited category properties and sorting the result list by the selected criterion. Keep diagrams and prose consistent with the draft code. Prepare the required two flowchart drawings in the appendices.
4. For chapter 4, capture inputs and results from the running application. Write the conclusion with launch requirements and actual limitations. Complete the appendices with the three required drawings and applicable submission materials.
5. Check the complete PDF against the assignment sheet and СТП. Verify page numbering, references and captions, layout, and report length.

The frames and title blocks are in the report. Review the fit again after any changes to the diagrams.

## Handoff sources

- Claude Code project conversations from September and the historical `CLAUDE.md` in Git describe the initial scope, written style, and the instructor's oral notes. The longer local Claude Code transcript starts with session ID `30f42d08`.
- Codex project conversations from 11–12 October are stored under the earlier workspace spelling `phll-courceproject-3sem`. They record the assignment-photo edits, decisions about 2.1, formatting checks, and preview work. The main October session starts with `01a12c70`.
- The current Typst sources and Git commits `c8e68a7` and `3f7efed` establish the latest report state. The six comments in `c8e68a7` postdate the earlier data-layout discussion.
