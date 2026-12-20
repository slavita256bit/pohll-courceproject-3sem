# План доработок (после «Что осталось» в lab-integration.md)

СТАТУС: реализовано (сборка проходит; модельный и offscreen UI-тесты зелёные: MODEL OK, UI5 OK, STRING/STORAGE/USERS/AUTH OK, демо algorithms OK). Подробности -- в lab-integration.md, разделы «Кодстайл» и «Доработки».

Область: всё из списка «Что осталось», кроме п.7 (картинки пользователь кладёт вручную в `data/images`) и п.10 (сборка под Windows). Плюс: undo для категорий и вообще всего, баг «две карточки в ряду при запуске».

В лабах (`/home/slavita/CLionProjects/sem2lab3`, ветки lab4–lab7) своих идей по хешированию паролей и блокировкам файлов нет -- берём стандартные решения. Идеи лаб, которые используем: иерархия ошибок lab5 (`Error`/`InputError`/`ContainerError`/`ErrorFile`), `File`/`TextFile`/`BinaryFile` lab6 (атомарная запись через временный файл + `replace`), `BinaryTree` + генератор `iterate` lab5-iterators, валидация в одном месте (`validation`).

## Допущения (можно поправить -- они изолированы)

1. Пароль храним как SHA-256 hex (64 символа), самописная реализация без зависимостей. Старые plaintext-записи в `users.txt` перехешируются при загрузке.
2. Продавец подтверждает заказы во вкладке «Заказы» админки; покупатель смотрит свои заказы по кнопке «Заказы» в шапке.
3. Отзыв можно оставить на товар, который есть в любом заказе покупателя (любой статус).
4. Конкурентный доступ: блокировка `data/.lock` (flock на POSIX, LockFileEx на Windows) вокруг каждой операции чтения/записи данных.
5. Оформление заказа: адрес спрашивается при заказе (по умолчанию из профиля), остаток перепроверяется по свежему каталогу с диска, при нехватке заказ не создаётся и корзина не очищается.

## 1. Хеширование паролей

- Новый `src/model/accounts/hash.h` (header-only): `String sha256_hex(const String&)` -- стандартный SHA-256 по байтам, hex-строка.
- `Account`: конструктор сохраняет `sha256_hex(password)`, `check_password` сравнивает хеши. Метод `rehash_plaintext_password()` -- если длина сохранённого значения не 64, считаем его plaintext и заменяем хешем.
- `UserStore::load` после чтения вызывает rehash для каждого пользователя и, если были изменения, сохраняет файл обратно.

## 2. Блокировки файлов (мульти-экземпляр)

- Новый `src/storage/FileLock.{h,cpp}`: RAII, в конструкторе блокирует `<path>.lock` (POSIX `flock(LOCK_EX)`, Windows `LockFileEx`), в деструкторе снимает.
- В `MainWindow` все операции с `data/` (load/save каталога, корзины, отзывов, заказов, пользователей) оборачиваются в `with_data_lock(fn)` -- один lock-файл на весь каталог данных, берётся на время операции. Внутри одного процесса разделяемое состояние и так общее, lock защищает от второго экземпляра.

## 3. Общая история изменений (History)

- Новый `src/model/History.h`: `ProductChange`, `CategoryChange` (уже были в Catalog.h -- переносим), плюс новые `ReviewChange`, `OrderChange` (Placed -- с корзиной и прежними остатками; Confirmed -- прежний статус), `UserChange`, `CartChange` (бывший CartSnapshot). `using Change = std::variant<...>`; класс `History` со стеком, `push()` назначает seq через `next_undo_sequence()`, глубина `UNDO_DEPTH = 10`.
- `Catalog`, `ReviewStore`, `OrderStore`, `UserStore` получают `set_history(History*)` (nullptr в старых тестах -- тогда стек не пишется). `push_undo` в Catalog пишет в History.
- `MainWindow::undo_last()` -- pop из History и применение через std::visit: товар/категория → `Catalog::apply_undo`, отзыв → `ReviewStore::apply_undo`, заказ → `OrderStore::apply_undo` + восстановление остатков через `Catalog::set_product_quantity` + корзина, пользователь → `UserStore::apply_undo`, корзина → восстановление снимка. Затем сохранение затронутых файлов и обновление UI. Это чинит и undo категорий (теперь общая история, а не только история каталога).

## 4. Заказы

- Новый `src/model/sales/OrderStore.{h,cpp}`: все заказы в памяти; `load(dir)` читает все `orders/*.bin` (std::filesystem), `save(dir)` пишет `orders/<buyer_id>.bin` на каждого покупателя; `add(order)` (push OrderChange), `confirm(id)` (push OrderChange), `remove(id)`, `of_buyer(buyer_id)`, `has_ordered(buyer_id, product_id)`, `next_order_id()`.
- `Catalog::set_product_quantity(product_id, qty)` -- без записи в стек отмены (для восстановления при отмене заказа).
- `MainWindow::checkout()`: запрос адреса (QInputDialog, предзаполнен адресом профиля) → под lock: свежий `Catalog::load` во временный каталог → проверка остатков → `Order` со снимком цен → `orders.add` → `decrease_quantity` каждому товару → очистка корзины → сохранение orders/products/carts. При нехватке: сообщение, корзина не трогается. Push `OrderChange{Placed, order, прежние остатки, снимок корзины}`.
- Админка: вкладка «Заказы» (таблица: ID, покупатель, адрес, статус, сумма, состав; кнопка «Подтвердить») → `OrderStore::confirm`.
- Покупатель: кнопка «Заказы» в шапке → новое окно `OrdersDialog` со списком его заказов (номер, дата нет, статус, позиции, сумма).
- Отзыв: `ProductWindow` получает флаг «можно отзыв» (`orders.has_ordered`); форма скрыта с поясняющей надписью, если нельзя. `MainWindow::submit_review` тоже проверяет и бросает `InputError`.

## 5. Роли вместо заглушек

- `Cart` (модель) реализуем: `buyer_id`, `std::vector<CartItem>`, `add_product/change_quantity/remove_product/clear/total_quantity/find`. `MainWindow` хранит корзину как `Cart` (ID вместо указателей -- указатели протухают при перезагрузке каталога).
- `Buyer(const User&, Cart&, Catalog&, OrderStore&, ReviewStore&)`: `add_to_cart` (с ограничением остатком), `place_order(address)` (валидация, заказ, списание, очистка корзины, push OrderChange), `submit_review` (только на заказанный товар).
- `Seller(Catalog&, OrderStore&, ReviewStore&)`: `add_product/edit_product/remove_product` → Catalog, `confirm_order`, `reply_to_review` → ReviewStore (push ReviewChange).
- `Administrator(Catalog&, UserStore&)`: `add_category/edit_category/add_property` (новые свойства только optional), `add_user/edit_user/remove_user` (нельзя удалить себя; push UserChange).
- UI завязываем на фасады: checkout и корзина -- через Buyer, админка -- через Seller/Administrator.

## 6. Сортировка по рейтингу

- `CatalogSort` += `RatingDescending`, `RatingAscending`; в комбо «Сначала с высоким рейтингом» / «Сначала с низким рейтингом». Компаратор захватывает `reviews.average_rating` (товар без оценок = 0), ничья -- по ID.

## 7. Динамические фильтры по свойствам категории

- В `MainWindow.ui` вместо захардкоженной строки «Гарантия» -- контейнер `filtersContainer` с `QFormLayout`/`QVBoxLayout` `filtersLayout`.
- `rebuild_filters(leaf_properties)`: на каждое свойство (с `collect_properties`, по ID) строка: label + контрол. Text → combo («Любое» + все значения товаров категории); Boolean → combo («Любое»/«Да»/«Нет»); Integer/Real → два spinboxа (мин/макс) + чекбокс «Любое». Любое изменение → `update_catalog`.
- `build_filter()` собирает `ProductFilter` из контролов; для чисел чекбокс «Любое» = условие не добавляется. Пропуск отсутствующего необязательного значения -- как сейчас через `INCLUDE_PRODUCTS_WITH_MISSING_PROPERTY`.
- Кнопка «Сбросить» сбрасывает поиск и все фильтры в «Любое».

## 8. Админка: пользователи и свойства категорий

- Новая вкладка «Пользователи»: таблица (ID, логин, роль, имя, телефон, адрес) + добавить/редактировать/удалить → новый `UserDialog` (логин, пароль -- пустой = не менять, роль, имя, телефон, адрес). Удаление своего аккаунта запрещено.
- `CategoryDialog` дополняем списком свойств категории: добавить (только optional при редактировании существующей) / удалить свойство. Изменение категории -- через `Catalog::edit_category` (уже с отменой).

## 9. Баг «две карточки в ряду при запуске»

- При старте `arrange_cards` считает столбцы по ещё не уложенной ширине viewport. Лечим: `showEvent` + `QTimer::singleShot(0, ...)` после показа перестраивают сетку (`update_catalog`/`arrange_cards`), `resizeEvent` уже перестраивает при смене числа столбцов. Проверяем offscreen: после `show()` + `processEvents` число столбцов соответствует ширине.

## Порядок реализации

1. hash.h + Account/UserStore (хеш, миграция) → тест.
2. FileLock + оборачивание в MainWindow.
3. History + рефакторинг undo (Catalog/ReviewStore/UserStore/OrderStore set_history; MainWindow::undo_last) → тест.
4. OrderStore + checkout + подтверждение + история + отзыв-за-заказ → тест.
5. Cart/Buyer/Seller/Administrator + завязка UI.
6. Сортировка по рейтингу.
7. Динамические фильтры.
8. Админка: пользователи + свойства категорий (UserDialog, CategoryDialog).
9. Баг с двумя карточками.
10. CMake, сборка, offscreen-тесты всех сценариев, обновление lab-integration.md.

> Статус: план выполнен. После реализации проведена стилевая чистка: классы `*Store` удалены (коллекции -- `std::vector` у владельцев, ввод/вывод -- свободные функции рядом с записями поверх `TextFile<T>`/`BinaryFile<T>`), `codec` переименован в `input`, `inline` убран (определения в .cpp), SHA-256 заменён на `std::hash` для демонстрации. Подробности -- в lab-integration.md, раздел «Кодстайл».
