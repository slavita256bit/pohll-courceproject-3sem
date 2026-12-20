# Scope and data decisions

The student decides substantive design choices. The current report describes the chosen file groups and remains a draft.

## Implemented text-slot format (current)

- Text fields are contiguous fixed-width UTF-8 slots containing values and padding spaces only: no header, top-level record/category counter, tabs, delimiters, or extra columns. IDs use 6 code points (`0…999999`; normal domain IDs start at 1 and root parent is 0), category names 24, other text 80, property count 2 (`0…99`), property type/required flags 1, and cart quantity 10 (maximum `1 000 000 000`). Numeric slots are right-aligned; text slots are left-aligned and space-padded. Newline alone separates top-level records; nested lists store their own counts. Binary files are unchanged.
- `input::Slot<T>` provides template `>>`/`<<`; numeric and UTF-8 helpers are in `src/storage/input.*`. Input at record/field call sites uses `>>`, output uses `<<`, and formatting uses `std::format`, not `readline` or `setw`. Overlong values are rejected rather than silently truncated. `TextFile<T>` preserves significant leading spaces and rejects extra data after a record.
- `.lock` and `.tmp` are removed. Direct saving accepts two consequences: no multi-instance coordination and possible loss of the previous file after a failed direct write. Only `FileLock.h`, `FileLock.cpp`, and the existing `data/.lock` were authorized for deletion.
- Working-data replacement was performed after independent and C++ round-trip checks: 9 categories, 1 user, 1 cart item, and 42 products. Backup: `/home/slavita/Documents/typst-projects/pohll-courceproject-3sem/build/Desktop-Debug/data-backup-before-slots`.

This current section supersedes the older open encoding, locking, and concurrency questions retained below as history.

## Application and assignment

- Desktop marketplace for Windows and Linux using C++23, STL, Qt 6 Widgets, and CMake. Name Qt Creator as the development environment in the report. The student may use CLion for coding.
- Buyers browse the catalog and product pages, search, filter, and sort by criteria including rating. Their carts persist between launches. They place orders and can rate or review an ordered product.
- There is one seller in the entire application. The seller adds, edits, and deletes products, replies to reviews, and confirms each order. Confirmation marks the order as sent. Delivery is simulated.
- Administrators manage users, categories, and property definitions. Only administrators can define properties.
- Use related text and binary files, with simultaneous use by multiple application instances in the project scope. The assignment also calls for a usable interface with menus, at least three levels of class inheritance, custom containers, iterators and algorithms alongside STL, exception handling, and undo for recent additions, edits, and deletions. The main algorithms need substantive work beyond basic container operations.
- The comparison in chapter 1 uses offline access, local storage, and no advertising as the project's advantages.

## Agreed data model

- **Users.** One role per account. The earlier design lists ID, login, password hash (`string`), display name, role, phone, and address. Phone was chosen in place of email. The storage representation beyond the logical type remains open.
- **Categories.** Categories form a tree and inherit property definitions from ancestors. Products belong only to leaf categories, with no products assigned to categories that have subcategories. Products are displayed only after choosing a leaf category. Creating a subcategory is forbidden while the parent category has any product records, including inactive records kept for order history. Each definition has an ID, name, type, and required flag. Supported values are text, integer, fractional number, and boolean. At category creation both required and optional properties are allowed. Later additions must be optional. Categories cannot be deleted or hidden, including when they have no products. Treat the tree as application data. Design the C++ inheritance hierarchy around behavior.
- Report wording chosen by the student (2026-12): the paragraph before table 2.2 explains that only own properties and their count are stored, inherited definitions are collected from the category toward the root with the nearest matching ID taking priority, and loading validates parent references and cycles. The student chose to keep table 2.2 whole on the following page.
- **Products.** Each product belongs to one category and is not moved to another category. Store products in separate files by category. The draft stores ID, name, description, price, category, stock count, brand, and property values. Distinguish absent optional values from empty text, zero, and false. Keep ratings as separate records and compute the average from them. The student chose a class hierarchy for text, integer, fractional and boolean property values. Each product stores its property values in a map keyed by property ID. Category products still use BinaryTree.
- **Filtering.** Text and boolean characteristics use exact-value conditions. Integer and fractional characteristics use ranges. A buyer selects a leaf category before viewing its products. By default, a product with no value for an optional characteristic passes the condition for that characteristic. Other conditions still apply. `ProductFilter::matches()` reads `INCLUDE_PRODUCTS_WITH_MISSING_PROPERTY` from `src/model/catalog/FilterSettings.h`. The sample Qt catalog uses an integer condition for warranty.
- **Property comparisons.** Reuse the existing PropertyValue hierarchy for comparing actual values when filtering. Pass the PropertyDefinition to identify the characteristic and its type. PropertyValue overloads == and <=> to compare contents. PropertyDefinition describes the characteristic and its type. FilterCondition has four derived classes for text, integer, real and Boolean values. The text and Boolean classes store one expected value. The numeric classes store inclusive minimum and maximum values. Each owns its data by value. ProductFilter stores the four concrete condition types in a variant, and calls the common virtual matches operation. Products store PropertyOperand values by value. Do not use smart pointer types.
- **Orders.** An order contains line items and has a single state. The seller confirms the whole order. Store different buyers' orders in different files. An empty cart cannot be ordered. The user cannot select a quantity above current stock. Stock is checked again at checkout and the user is notified if it has become insufficient. An exception may be raised if reducing stock would make it negative. Coordinate the check and update when multiple instances work concurrently.
- **Reviews.** Buyers can rate an ordered product from 1 to 5 and may include review text. Each buyer has one editable rating and review per product, even after repeat purchases. The seller can answer reviews.

The Qt catalog stores one photo path per product in `Product::image_path`. The current sample paths are relative to the executable directory. An empty path, a missing file, or a decoding error displays a placeholder. The binary record encoding and location of user-supplied photos remain open.

## Current file inventory

The File hierarchy follows the lecture example. TextFile<T> uses the record’s stream operators. BinaryFile<T> uses the record’s read_binary and write_binary methods. Neither file class takes serialization callbacks. Record codecs and concurrent file updates remain open. Keep the file inventory and formats below.

| File | Format | Contents |
| --- | --- | --- |
| `users.txt` | Text | Accounts and roles (решение студента: текстовый вместо бинарного; таблицу в отчёте правит сам) |
| `categories.txt` | Text | Categories and their property definitions |
| `products/<id>.bin`, one per category | Binary | Products and property values |
| `carts.txt` | Text | Buyer cart items |
| `orders/<id>.bin`, one per buyer | Binary | Orders and line items |
| `replies.bin` | Binary | Ratings, reviews, and seller replies |

The student chose binary files named using the category or buyer ID, for example `12.bin`, in separate directories. The directory names `products` and `orders` are working choices. Earlier 11- and 7-file proposals are historical. File encoding, delimiters, record headers, byte widths, and byte order remain open. Simplicity of search and processing is the priority, while the instructor expects multiple files.

## Draft assumptions to confirm

- Integer prices in BYN kopecks, with unit price and delivery address captured at checkout. The draft retains inactive products for order and review history. Confirm these choices and the behavior of hidden products.
- When stock is decremented, order statuses and cancellation, and the number and editing rules for seller replies.
- Login, password, phone, and address validation. The student chose a limit of 80 characters for names, product/category/property/brand titles, descriptions, review and reply text, and text property values. Ratings range from 1 to 5. The earlier 100- and 255-character limits are superseded. Apply limits in the future application or user guide, not as a limits table in the explanatory note.
- Changes to categories and properties, and deletion of properties or accounts with existing references, including changes to type or required status. Decide how product IDs are resolved across category files for carts, orders, and reviews, and how related files are updated by concurrent instances.
- Undo scope and persistence, custom container and iterator choices, STL usage, and a substantive C++ class hierarchy. A dynamic array, undo stack, and STL for temporary results were early proposals.

## Account IDs: запрет повторной выдачи после удаления (предложение, без миграции данных)

Сейчас `next_user_id()` -- это max ID среди текущих записей `users.txt` + 1, поэтому после удаления аккаунта с максимальным ID его номер будет выдан повторно (а на ID завязаны `orders/<buyer_id>.bin` и корзина). Товары от этого защищены: удалённый товар остаётся в файле неактивным, и `next_product_id()` учитывает все записи.

Минимальный вариант без миграции данных: отдельный файл-счётчик `users.next` (одно целое) рядом с `users.txt`. Если файла нет, при первой записи под `FileLock` он создаётся со значением max ID + 1 по текущему `users.txt`; далее `add_user`/регистрация берут ID из счётчика и увеличивают его до сохранения. Старые `users.txt` читаются без изменений, никакого преобразования существующих данных нет; при потере `users.next` fallback -- прежнее поведение (max + 1). Альтернатива «не удалять запись, а помечать» отклонена: запись-заглушка попадала бы в таблицу пользователей и меняла бы поведение выборки, а отдельный признак в записи потребовал бы разбора старых файлов.

## Laboratory classes

The student chose `BinaryTree` and `String` from `/home/slavita/CLionProjects/sem2lab3`. Copies are in `src/` as a starting point for the diagram and later application code. The student explicitly permits partially rewriting these classes for the application. The lab `BinaryTree` is an owning binary search tree ordered by the object's comparison operator. Its `iterate` function uses `std::generator`; it is not a general category hierarchy. The student chose a separate tree of products for each category. Its console table-output methods are lab-specific. The assignment requires a custom iterator, so determine how to provide one alongside the existing generator.

The lab `String` allocates dynamically; its stream input uses an 80-byte buffer. The agreed limit is 80 characters, so input, validation, and the distinction between character count and stored bytes need attention before using it in the application. The copying constructors and other operations are preserved from the lab and require review before production use.

The student chose a temporary tree for sorting and suggested references to products. The working design has separate temporary entries referring to products in the category tree, so clearing the owning temporary tree deletes its entries rather than the original products. Their lifetime must be managed during updates. Products without ratings have a sort value of zero. Products missing the optional property used for sorting appear at the end in both directions. The demonstration constructs a second tree of FilteredProduct entries and passes a comparator. It computes keys during comparisons and uses product ID for ties. The lab tree is unbalanced, so building a temporary tree can take quadratic time in the worst case. Section 1.1.2 no longer attributes the sorting to an STL O(n log n) algorithm.

## Draft class hierarchy

The student approved a draft hierarchy: `Account` contains login and password data, `User` adds profile data, and `Buyer`, `Seller`, and `Administrator` inherit from `User`. The method signatures in `src/` are working proposals for the diagram, without implementations. Review them with the student and adapt them to the actual storage and interaction design before using them as final declarations.

The preliminary `Category`, `Cart` and `Order` declarations use `std::vector` to group their property definitions or item records in memory. This is a reversible working choice for the diagram; it does not determine the on-disk format.
