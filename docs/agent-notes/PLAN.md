# Course project plan

## Current file-I/O status

- Implemented and approved: fixed-width UTF-8 slots in lab-table style with no file header, top-level record counter, tabs, or extra columns. Content widths in code points: IDs 6, category and property names 24, other text 80, property count 2, type/required flags 1, cart quantity 10. Every numeric and text field is left-aligned and followed by one space (`COLUMN_GAP_WIDTH = 1`), including the last field. `Input::Slot<T>` uses `>>`/`<<` and `std::format`; `readline` and `setw` are not used. `TextFile<T>` and `BinaryFile<T>` remain templates, and tree traversal remains `std::generator`.
- `.lock` and `.tmp` are removed. Saving is direct to the target file; only one application instance is supported, and a failed direct write can lose the previous contents. `FileLock.h`, `FileLock.cpp`, and the existing `data/.lock` were deleted with explicit permission.
- Working text data was migrated; binary files remained byte-identical. Backup: `/home/slavita/Documents/typst-projects/pohll-courceproject-3sem/build/Desktop-Debug/data-backup-before-slots`. Final verification passed: CMake build; `SLOT TEST OK`; independent `MIGRATION SCRIPT OK`; two `MIGRATION CXX OK` round-trips with 9 categories, 1 user, 1 cart item, and 42 products; isolated `sample-catalog` generation; offscreen smoke until the expected timeout after data initialization; and no new `.lock`/`.tmp` files. `build-report.py` compiled the 107-page PDF, and the affected pages were checked as text and images. Scoped `git diff --check` and JSON validation passed; intentional slot padding in the three migrated text files and the binary PDF were excluded from the whitespace check.
- Lab-column migration passed independent conversion and C++ round-trip checks for both working data directories. Backups: `build/Desktop-Debug/data-backup-before-lab-columns-f5grt4wb` and `cmake-build-debug/data-backup-before-lab-columns-w4ezyhms`. Text semantics matched; all 10 binary SHA-256 hashes remained unchanged.
- Property names are limited to 24 code points; migration backups are `build/Desktop-Debug/data-backup-before-property24-k9a042m0` and `cmake-build-debug/data-backup-before-property24-cb9z5j5f`. C++ round-trip passed and binary hashes stayed unchanged.
- The column separator is now one space (`COLUMN_GAP_WIDTH = 1`). All six active text files were migrated after dry-run and C++ round-trip checks; backups are `build/Desktop-Debug/data-backup-before-gap1-mixw_ntn` and `cmake-build-debug/data-backup-before-gap1-4t0scgso`. Non-text hashes and demo orders/reviews stayed unchanged. Historical backups were not migrated.
- UTF-8 decoding is centralized in `src/containers/Utf8.h` (`utf8::is_continuation`, `utf8::code_point_bytes`, `utf8::count_code_points`), shared by `String::length()` and `Input::read_slot`. Behavior is unchanged: verified by identical record dumps of both data directories before/after, slot round-trip and malformed-UTF-8 unit checks, ASan, and builds of both configurations. Delimited formats and `>>`-based parsing were rejected: values contain spaces and slot width is counted in code points.
- Stream error signaling is centralized in `Input::fail(stream)` (src/storage/input.h): all 19 former `setstate(failbit)` sites in input.cpp/input.tpp/PropertyValue.cpp/PropertyDefinition.cpp now call it. Semantics unchanged (operators still signal via stream state, TextFile/BinaryFile still convert to ErrorFile once per record); verified by identical data dumps, slot/binary-string unit checks, ASan, and both builds. Throwing exceptions directly from readers was rejected: it would break the lab-style `>>` chains.
- The `namespace input` block was converted to `class Input final` (src/storage/input.h) per user request: static `read_slot`/`write_slot`/`fail`/`read_string`/`write_string`/`read_number`/`write_number` and a nested `class Slot` with a constructor (no structs left). All `input::` usages became `Input::` (61 sites). Slot `>>`/`<<` operators and binary fstream operators remain free templates at global scope — operators cannot be class members; they are found via ADL because `Input::Slot` is declared globally. Gap helpers stay file-local in input.cpp (`input_helpers`). Behavior verified identical: both builds, unit tests, ASan, and byte-identical data dumps.
- `build/Desktop-Debug/data` contains demo buyer `demo`/`demo` (ID 2), two orders and two reviews. Full backup: `build/Desktop-Debug/data-backup-before-demo-sales-TBlkTO`. Sixteen unused image copies were removed with backup `build/Desktop-Debug/data-backup-before-image-cleanup-zm4919ga`; source `assets/products` is unchanged and may be copied back by a build.
- Older entries below, including `FileLock`, `File::replace`, and concurrent-access proposals, are retained as history and are superseded by this section.

## Document register (Appendix Д)

- Per user request (2026-12-20): the «Текстовые документы» section now matches the instructor-approved practice report (studing-practice/main.typ) and the СТП 01-2024 Appendix Д example -- a single `ПЗ` row whose page count is `counter(page).final()` (total pages of the whole bound report, including appendices and the register itself; the task sheet is excluded from numbering, so the total is the last counter value, 104). The previous split («ПЗ 34 с.» = main text only, plus a separate «Листинг программы» row with an empty designation) was removed. Graphical documents keep their ПД1–ПД3 rows with A3 format; section order (graphical first) matches the practice report.

## Report listing order (Appendix Г)

- Per user request (2026-12-20, before printing): the listing groups files by class -- each .h is immediately followed by its .cpp/.tpp -- and the classes asked about at the defense come first. Source: Telegram export `ChatExport_2026-12-20/result.json` (messages of Matvey 2026-12-19 and Стас 2026-12-20): exceptions, containers and iterators, validation, files/storage, class diagram. Order is defined by `priority-units` in listings.typ: BinaryTree, BinaryTreeIterator, String, Error, ErrorFile, InputError, ContainerError, validation, File, BinaryFile, TextFile, input; the rest follow in mask order. `BinaryTree.h` stays only in section 2.1, so the appendix opens with `BinaryTree.tpp`. `src/containers/Utf8.h` is excluded from printing at user request (helper without its own class) via `excluded-files` in listings.typ; it stays in listing-files.json because the masks still cover it. Demo-catalog sources (`examples/catalog/SampleCatalog.*`, `sample_catalog.cpp`) are already outside every mask, so Samples never enter the listing. The intro sentence of Appendix Г in 04-appendices.typ describes the new order. Delimited formats and moving files in the src tree were not part of the request.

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

- Раздел 4 написан по состоянию кода на 13.12.2026. Приложение собрано, вход, каталог, поиск, корзина, оформление заказа и сохранение заказа после повторного запуска проверены на изолированных демонстрационных данных. Снимки получены из работающего приложения. После дальнейших изменений интерфейса или поведения нужно повторно проверить описание и снимки.
- Снимки раздела 4 обновлены после расширения стартового каталога: шесть ноутбуков, разделение мониторов на офисные и игровые, заказ из трёх товаров. Начальные товары создаются при отсутствии файла каталога, существующие данные не изменяются. В примере `main (3).pdf` полезен последовательный показ действия и его результата, в `report (5).pdf` раздела 4 пока нет.
- Раздел 2.3 сверен с текущими заголовками: удалены описания Qt и отсутствующих хранилищ, уточнены данные и методы остальных классов. Имена классов и методов в тексте выделяются стандартным шрифтом встроенного кода Typst. При дальнейших изменениях кода повторить сверку.
- Открытый вопрос формата: чтение строкового поля до пробела не сохраняет имена, адреса и названия с пробелами и пустые значения. Возможная альтернатива длине -- поля в кавычках с экранированием, при этом потребуется согласовать поддержку уже сохранённых файлов.

- [x] Apply the relevant [instructor feedback](instructor-review.md). The assignment, data examples, class descriptions, four algorithm descriptions, code listing, document register and section 4 are present. Update the class drawing and complete the conclusion separately.
- Move the bibliography from references.typ to Hayagriva YAML (refs.yml) and use the built-in Typst bibliography with the bsuir-core style. Preserve citation keys and check numbering by first citation, access dates, and entries that are still uncited.
- [x] Switch this project's bsuir-core submodule to the chibixar fork at `9a0e29c`, enable the zone axes on both flowcharts, and fill the three Russian drawing title blocks.

## Where work stopped

- The title page, assignment sheet, contents, introduction, literature review, and references are drafted. Section 2.1 and the reference to the class diagram in 2.2 are drafted. Section 2.3 remains to be written from reviewed class declarations. Sections 3.1 and 3.2 and three appendix drawings have preliminary drafts. Section 4 and the conclusion are pending.
- Section 2.1 lists four individual files and two groups of files for products and orders. It has nested tables for categories, products, and orders, plus tables for cart items and reviews. The `users.bin` field list was omitted at the student's request because the file inventory already identifies its contents. One TODO comment about containers remains in the source.
- `src/` contains copies of the student's `BinaryTree`, its traversal code, and `String` from the semester 2 lab. `src/` has draft `Account → User → Buyer/Seller/Administrator` declarations and records for products, categories, reviews, carts, and orders. `CategoryProducts` contains a product tree for one category. Product property values use a class hierarchy chosen by the student and a map keyed by property ID. The temporary sorting tree uses FilteredProduct with a comparator supplied at construction. The demonstration defines the comparator, including ID order for equal keys and missing values last. Property comparison, lookup and ProductFilter are implemented. Most other model operations are declarations. The category property collection and cart and order item lists use `std::vector` as a working choice. Initial values such as `parent_id = 0` are placeholders and do not establish a root-category encoding. Diagramator's source analyzer is used for preliminary checks.
- The filtering diagram uses a temporary tree of entries referring to products in the category tree. Its missing-value branch follows the configurable default in `src/model/catalog/FilterSettings.h`. ProductFilter::matches() implements the per-product predicate. The order diagram includes coordinated access around stock checks and updates. The mechanism and recovery from file-write failures remain open.
- The revised flowcharts use the provisional methods `Buyer::place_order()` and `CategoryProducts::filter()`. Most actions in the drawings are proposed function calls to match the instructor’s convention. The filtering diagram uses the implemented PropertyValue comparison operators and Product::get_property_value(). The traversal helper labels and checkout helpers are provisional. `update_stock()` must process every order item; `save_order()` represents saving both the order and updated stocks, with failure recovery still open. `clear_result()` assumes the output tree is emptied before filtering; confirm this contract when implementing. Keep traversal and comparison helpers practical for the custom tree and iterator rather than mechanically creating wrappers for every block. The drawings need reconciliation with the code; the filtering drawing expands the matching logic inline; `ProductFilter::matches()` implements the same inner loop. The checkout method returns `bool` in the draft, but the meanings of its return values and recovery from partial write failures are not agreed and are not shown as settled behavior. Reconcile the drawings with the implementations and their return paths later.
- Flowchart variable names that do not appear in the C++ declarations are provisional. In the filter drawing, a present value is checked by matches(). For an absent value, matched takes the value of allow_missing, the combination of INCLUDE_PRODUCTS_WITH_MISSING_PROPERTY and an optional property. The common decision then sends a successful check to the next condition and a failed check to the next product. This draws the two checks from ProductFilter::matches() as a single decision without a lettered connector.
- Appendix А is a Diagramator-generated class diagram. Б and В are portrait A3 flowcharts for checkout and filtering, with a shared 8 × 21 grid and 30 × 15 mm ordinary blocks spaced one vertical grid step apart. Their blocks are centered in the grid cells without per-block zone labels. Dashed leaders connect the comments to their blocks. The class diagram is on A3 landscape (ПД1, `diagram(scale: 48%)`), regenerated headlessly on 2026-12-13 -- see the status note below. The revised class layout and manual connection anchors are saved in `src/diagramator.json`. The report export excludes Aggregation, Dependency and Composition, matching `hiddenRelationTypes` in `src/diagramator.json`. The current dev build applies these switches to the canvas and resets them when restarted. The current Typst exporter centers the template label on the upper right corner, matching the editor. Older exporter builds may place it entirely above the box. Its save and export actions can still write unfiltered relations, so compare the export with the selected visibility after saving from the editor.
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

## Статус выполнения плана доработки (coursework-refactor-plan.md)

- Этап 1: `CategoryProducts::filter(filter, text_search)` возвращён в модель (невладеющие указатели, проверка активности и `ProductFilter::matches`, текстовый критерий -- вызываемый объект). Вызывается из `MainWindow::update_catalog()` и из `examples/algorithms.cpp`; рейтинг хранится в `FilteredProduct` рядом со ссылкой. Проверено тестом `FILTER OK` и примером.
- Этап 2: все записи -- одна операция под одним `FileLock` со свежим чтением затронутых данных: `checkout()` сохраняет только каталог/заказы/корзину; `undo_last()` перечитывает и сохраняет только затронутую коллекцию; `change_password()` и регистрация перечитывают `users.txt` под lock; операции админки выполняются в `AdminWindow` через `run_locked` (свежее чтение + правка + сохранение одной коллекции). `save_cart()` бросает ошибку вызывающему, сообщение об успехе -- только после успешной записи. Проверено тестом `CHECKOUT OK` (два последовательных заказа со свежим чтением -- номера не дублируются, чужие аккаунты не затираются).
- Этап 3: при смене аккаунта закрываются админка, окно товара, корзина и заказы прежней роли, стек отмены очищается; отмена входа сохраняет сессию; при потере роли администратора открытая админка закрывается. Решение студента: панель администратора видит только администратор, продавец в UI не представлен -- `Seller` удалён полностью, роль `Seller` убрана из `Role` (значения `Buyer = 1`, `Administrator = 3` сохранены для совместимости с файлами), операции продавца перешли к `Administrator`.
- Этап 4: в `MainWindow` проверки типа контрола собраны в методах `FilterControl::is_active/reset/add_condition`; в `AdminWindow` обработчики кнопок вынесены в именованные методы `add_product`/`edit_product`/…
- Этап 5: записка синхронизирована с кодом -- `Seller` убран из `class-descriptions.typ`, `02-functional-design.typ`, `main.typ`, `drawings/classes.typ` и `src/diagramator.json` (бокс, рёбра, connections), устаревший `FilterCondition` убран с диаграммы, боксы `Administrator`/`CategoryProducts`/`ProductFilter`/`FilteredProduct` приведены к фактическим полям и методам (включая `filter()` и `get_rating()`), `listing-files.json` очищен от Seller, в `03-program-modules.typ` обновлено описание `filter()` и шагов `update_catalog()`, добавлено заключение в `04-results.typ`. `typst compile main.typ` проходит без ошибок. Диаграмма классовПравлена вручную (Diagramator -- браузерный, CLI нет); при следующем открытии в редакторе стоит перегенерировать. В обзоре аналогов (01, источники) «продавец» оставлен -- это про сравниваемые площадки.
- Диаграмма классов перегенерирована headless (2026-12-13, без GUI Diagramator): `cargo run -p diagram-core --example analyze -- src` (doxygen → IR) → применение `src/diagramator.json` (позиции, hidden, anchors; `class*FilterCondition` переименованы в `struct*FilterCondition`) → размеры боксов по метрикам Arial как в `measureClass` → маршруты рёбер родным роутером `src/entities/diagram/lib/routing.ts` через `node --experimental-strip-types` → `cargo run -p diagram-core --example typst -- style.json < ir.json` → `drawings/classes.typ` (в сгенерированный файл возвращена shrink-to-fit `_row` из прежней ручной правки). Вид: 33 класса (прежний набор + иерархия `Error`; `String`, UI, `Catalog`/`History`/`Change`/`PropertyOperand`/`FileLock` скрыты) и 19 связей -- наследование 12, ассоциации 7; `hiddenRelationTypes` = aggregation + dependency + composition (как в прежнем проекте). Блоки сгруппированы вручную по кластерам в духе прежней раскладки. Лист остался А3, масштаб 48% (`04-appendices.typ`). Промежуточные варианты и старый файл -- в `drawings/backups/20261213-160707Z-a3/` и `drawings/backups/20261213-161545Z-a3/`.

## Собственный шаблон Variant (замена std::variant)

- Новый `src/containers/Variant.{h,tpp}`: шаблон `Variant<Ts...>` с буфером значения и номером типа; API: конструктор/присваивание от любого из `Ts`, `get<T>()` (бросает `ContainerError` с `InvalidIndex` при чужом типе), `holds<T>()`, `index()`, `visit(visitor)` (const и non-const). Определения шаблона -- в .tpp, как у BinaryTree.
- Используется вместо `std::variant` во всех трёх местах: `Change::record/previous` (`Variant<Product, Review, User>`), `PropertyOperand::value`, `FilterConditionValue`. `std::get` → `.get<T>()`, `std::visit` → `.visit(...)`.
- Проверено тестом `VARIANT OK`; в отчёте обновлены описания (02, class-descriptions) и диаграмма классов (бокс Variant добавлен в classes.typ и diagramator.json).

## Чистка заголовков от тел методов

Правило: в .h остаются только конструкторы, `= delete/= default`, объявления friend-операторов и шаблоны (.tpp). Перенесены в .cpp: `String::~String()` → `String.cpp`, friend `operator>>/<<` для `PropertyDefinition` → `PropertyDefinition.cpp`, для `CartItem` → `Cart.cpp` (однострочниками в конце файла). Сканер по всем .h больше не находит тел методов вне конструкторов и шаблонов.

## std::set для позиций заказа

`Order::items` переведён с `std::vector<OrderItem>` на `std::set<OrderItem>` (порядок по `OrderItem::operator<` -- ID товара, без повторов; `add_item` → `insert`). В `input.h` добавлены trait `is_set` и перегрузки `write_field`/`read_field` для `std::set` (бинарный формат заказа не изменился по структуре: count + записи). Регрессия зелёная, отчёт и диаграмма обновлены.

## Порядок методов: с комментарием выше, без -- ниже

Во всех классах (.h) и на file scope (.cpp) методы, у которых есть комментарий, стоят выше методов без комментария (стабильно внутри группы; поля данных и access-specifier не перемещаются). Применено скриптом ко всем src: например, в User.h const-перегрузки find_user_* ушли ниже закомментированных, в User.cpp `save_users` с комментарием -- выше однострочников без комментариев. Сборка чистая, регрессия зелёная.

## Удаление неиспользуемых методов

По результатам сканка всех методов классов: удалены `File::finish_read`, `ContainerError::get_number` (заодно поле `number` и геттер -- параметр конструктора остался безымянным), `validation::check_phone` и `validation::check_positive` ( нигде не вызывались). `File::replace` оказался используемым (вызов `replace()` внутри `TextFile`/`BinaryFile` при атомарной записи) -- оставлен. Методы лабораторных контейнеров (`String`, `BinaryTree`) не трогаем -- они участвуют в защите. Регрессия зелёная.

## Расширение демонстрационных данных и рефакторинг UI

- `build_sample_catalog()` переписан: 11 категорий (добавлены «Наушники», «Чехлы», «Клавиатуры и мыши», у мониторов/смартфонов/планшетов/наушников -- собственные характеристики: диагональ, объём памяти, Bluetooth), 23 товара. Файлы `categories.txt` (фиксированная ширина 80) и `products/<id>.bin` генерируются из этого метода при первом запуске -- проверено по сгенерированным файлам и скриншоту главного окна.
- Рефакторинг: в `AdminWindow` пять повторов вставки строки таблицы собраны в file-local helper `insert_row(table, row, id, cells)`; в `build_sample_catalog` -- helper `add_product` с необязательным `extra`-свойствами и обёртки `add_monitor`/`add_phone`/`add_tablet`/`add_headphones`.
- В `04-results.typ` обновлено число товаров категории «Ноутбуки» (семь). UI-тест обновлён под 7 карточек. Сборка чистая, все тесты зелёные, typst компилируется.

## Удаление Variant/std::variant из программы (remove-variant-task.md)

- `PropertyOperand` хранит и удаляет значение по указателю `PropertyValue*` с виртуальными `clone()` и `write_binary()`; rule-of-five в .cpp (копия через clone, перемещение через exchange). Бинарный формат type + value сохранён.
- `ProductFilter`: абстрактный `FilterCondition` (защищённое `definition`, чистые `clone()`/`matches()`) + 4 наследника; хранение `std::map<int, FilterCondition*>` -- одно условие на характеристику, замена по ID без обхода; глубокая копия фильтра через clone. Правило отсутствующего необязательного свойства сохранено.
- `Change`: вместо `Variant<Product, Review, User>` -- явные поля `product/previous_product`, `review/previous_review`, `user/previous_user` + `kind`, `category_id`, `had_previous`, `cart`; `apply_undo` -- friend-функция в History.cpp.
- Вызовы в MainWindow/examples/тестах: `add_condition(new XxxFilterCondition(...))`.
- Файлы `src/containers/Variant.{h,tpp}` выведены из CMakeLists и листинга; удалены с диска по разрешению студента (AGENTS.md).
- Отчёт: `class-descriptions.typ` (Variant убран; описания PropertyValue/PropertyOperand/FilterCondition*/ProductFilter/Change обновлены), `02-functional-design.typ` (переписан абзац о контейнерах), `drawings/classes.typ` (бокс Variant убран, добавлен абстрактный бокс FilterCondition с 4 рёбрами наследования, обновлены боксы условий/ProductFilter/PropertyValue), `src/diagramator.json` (classVariant убран из positions/collapsed/hidden, structFilterCondition перемещён), `listing-files.json` очищен. `typst compile main.typ` проходит, диаграмма проверена на странице приложения А.
- Картинки товаров: 16 JPEG с Wikimedia Commons (with iiurlwidth=640) лежат в `assets/products/`, копируются в `data/images/` при сборке; проверены скриншотами категорий (Ноутбуки/Смартфоны/Наушники/Мониторы/Клавиатуры и мыши).
- Проверено: чистая сборка без предупреждений, тесты MODEL/STRING/STORAGE/USERS/AUTH/FILTER/CHECKOUT/VARIANT/CATALOG/UI/UI5 OK, пример algorithms, smoke-запуск (exit 124). Глубокое копирование фильтра и PropertyOperand, замена условия по ID, remove_condition, клон-независимость -- в filter_test.

## Change: разные типы записей для отмены изменений

- Было: один `Change` со всеми полями сразу (product/previous_product, review/previous_review, user/previous_user, cart) + enum Kind. Стало: абстрактный `Change` (виртуальные `target()` и `undo(UndoContext&)`), шаблонный `RecordChange<T>` (record/previous/had_previous/category_id) для товара/отзыва/аккаунта и `CartChange` для корзины. Kind убран: добавление = `had_previous=false`, редактирование/удаление = восстановление `previous`. Всё в `src/model/History.h`/`.cpp`.
- Отмена -- перегрузками `undo_record(const Product&/Review&/User&, …)` в History.cpp (выбор по типу T), `target_of(const T&)` -- целевая коллекция для перезагрузки/сохранения в MainWindow. `Catalog::apply_undo` убран -- отмена товара целиком в History.cpp.
- `History` хранит записи в `std::stack<Change*>`. При очистке записи удаляются. Копирование запрещено. Метод pop() извлекает запись, а вызывающий код удаляет ее или возвращает в стек; в `MainWindow::undo_last` при ошибке правка возвращается в стек, иначе удаляется. Умные указатели не используются.
- Call sites: `history->push(new RecordChange<Product>(product, std::move(previous), true, category_id))`, `new CartChange(cart.get_items())` и т.п. (Buyer, Administrator, Catalog).
- Проверено: чистая сборка без предупреждений (-Wall -Wextra -Wpedantic), все тесты зелёные, плюс scratch-тест undo_test: отмена добавления/редактирования/удаления товара, отзыва и аккаунта, корзины -- UNDO OK, под ASAN утечек/двойного удаления нет. model_test переведён на новый API (pop_change проверяет target()).
- Отчёт: class-descriptions.typ (Change/RecordChange/CartChange/History), 02-functional-design.typ; typst компилируется. Диаграмма классов не менялась (бокс Change скрыт).

## Первый запуск без каталога data + отдельный запуск демо-каталога

- `build_sample_catalog()` вынесена из `MainWindow` в свободную функцию `build_sample_catalog(Catalog&)` -- `src/model/catalog/SampleCatalog.{h,cpp}`.
- Новая `initialize_data(directory)` (`src/model/init_data.{h,cpp}`): вызывается в `main.cpp` под FileLock при старте; создаёт отсутствующие файлы -- users.txt (только admin/admin), демо-каталог (categories.txt + products/*.bin), пустые replies.bin, orders/, carts.txt. Существующие файлы не перезаписываются (идемпотентно). Fallback в `MainWindow::load_catalog()` сохранён (каталог удалили при существующих users).
- Новая консольная цель CMake `sample-catalog` (`examples/sample_catalog.cpp`): `sample-catalog [каталог]` перегенерирует демо-каталог; в CLion -- отдельная run configuration. Модельные исходники вынесены в `MODEL_SOURCES`, общие для обеих целей.
- Проверено: `sample-catalog /tmp/demo1` создал каталог (11 категорий); scratch init_test: initialize_data на пустом каталоге создаёт все файлы, users.txt -- только admin с паролем admin, каталог грузится, повторный вызов идемпотентен -- INIT OK. Вся регрессия зелёная, smoke=124, typst компилируется. listing-files.json и 03-program-modules.typ обновлены.

## Убрано поле «имя» пользователя

- `User`: удалены поле `name`, параметр конструктора, `get_name()`, параметр `register_user`; формат `users.txt` — id, логин, хеш пароля, роль, телефон, адрес (старый файл с колонкой имени нужно regenerировать — переименовать data).
- UI: убрано поле «Имя» из `LoginDialog` (регистрация) и `UserDialog` (админка), колонка «Имя» из таблицы аккаунтов `AdminWindow`; `auth.cpp` вызывает `register_user(users, login, password)`.
- Отчёт: `02-functional-design.typ` (структура users.txt и пример таблицы), `class-descriptions.typ` (поля User), `drawings/classes.typ` (бокс User), скриншот `images/results-login.png` переснят без поля имени. `typst compile main.typ` проходит.
- Проверено: сборка без предупреждений, все 13 тестов зелёные (тесты обновлены под новый формат), smoke=124, скриншот диалога входа подтверждает отсутствие поля.

## Кнопка «Закрыть» в панели администратора + актуализация под новый демо-каталог

- В `AdminWindow.ui` шапка переделана в QHBoxLayout: заголовок слева, кнопка `closeButton` «Закрыть» справа; в конструкторе `AdminWindow.cpp` подключено `connect(ui->closeButton, ..., &AdminWindow::close)`. Проверено скриншотом и клик-тестом (окно закрывается).
- Демо-каталог (`examples/catalog/SampleCatalog.cpp`, правки студента в CLion): 2 корневые категории (Ноутбуки — 12 товаров, Смартфоны — 6), новые имена картинок. Под них в `assets/products/` добавлены 7 файлов (копии подходящих фото), `ui_test5` обновлён (12 карточек, 6 спинбоксов фильтров, гарантия≥24 → 7), `init_test` (категорий 2). Все 13 тестов зелёные, сборка без предупреждений, smoke=124.

## clone() убран везде: копирование через конструкторы копирования

- `FilterCondition`: виртуальный `clone()` удалён из базы и 4 производных. В `ProductFilter.cpp` — file-local `copy_condition()` со switch по `get_definition().get_type()` и `new XxxFilterCondition(static_cast<const XxxFilterCondition&>(...))` (тот же приём, что в `PropertyOperand` для `PropertyValue`).
- Бинарный формат и поведение не менялись. `grep clone` по src/examples/typst/diagram пуст.
- Отчёт: class-descriptions.typ (убраны clone у FilterCondition и производных), drawings/classes.typ (clone/write_binary убраны из боксов). typst компилируется, все 13 тестов зелёные, smoke=124.

## Убраны лишние параметры шаблонов контейнеров в input.h

- `write_field`/`read_field` для `std::map` и `std::set` теперь `template<typename K, typename V>` / `template<typename T>` — без компаратора и аллокатора (в проекте используются только умолчальные; `std::vector` уже был упрощён). Трейты `is_map`/`is_set` оставлены с полным списком параметров — они лишь исключают контейнеры из перегрузки «запись как record».
- Сборка без предупреждений, все 13 тестов зелёные, typst компилируется, smoke=124.
