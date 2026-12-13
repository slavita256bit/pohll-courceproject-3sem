== Описание классов

Ниже приведены назначение, наследование, данные и основные методы ключевых классов приложения. Классы в перечне не нумеруются. Остальные классы приведены на диаграмме классов и в листинге программы (приложение @app-listing).

#let describe(name, purpose, parent, fields, ..operations) = {
  let inheritance = if parent != none { [; наследуется от #raw(parent)] } else { [] }
  block(breakable: true, above: 9pt)[
    #block(sticky: true)[#h(1.25cm)Класс #raw(name) — #purpose#inheritance.]

    Данные класса: #text(fields).

    #if operations.pos().len() > 0 [
      Методы: #operations.pos().map(((name, purpose)) => [#name.split(" и ").map(g => g.split(", ").map(p => raw(p)).join([, ])).join([ и ]) -- #purpose]).join([, ]).
    ]
  ]
}

#describe("Account", [базовая учётная запись для входа в систему], none, "int id — идентификатор, String login — логин, String password_hash — хеш пароля, Role role — роль",
  ("check_password()", "проверка пароля"), ("set_password()", "смена пароля"), ("operator>>() и operator<<()", "чтение и запись учётной записи"))
#describe("User", [профиль пользователя с контактными данными], "Account", "String name — имя, String phone — телефон, String address — адрес",
  ("operator>>() и operator<<()", "чтение и запись записи профиля"))
#describe("Buyer", [действия покупателя с корзиной, заказами и отзывами], "User", "Cart* cart — корзина, Catalog* catalog — каталог, std::vector<Order>* orders — заказы, std::vector<Review>* reviews — отзывы, History* history — история",
  ("add_to_cart(), remove_from_cart() и clear_cart()", "изменение корзины"), ("place_order()", "оформление заказа"), ("submit_review()", "отзыв на заказанный товар"))
#describe("Administrator", [управление категориями, аккаунтами, товарами, заказами и отзывами], "User", "Catalog* catalog — каталог, std::vector<User>* users — пользователи, std::vector<Order>* orders — заказы, std::vector<Review>* reviews — отзывы, History* history — история",
  ("add_category(), edit_category() и add_property()", "ведение категорий и характеристик"), ("add_user(), edit_user() и remove_user()", "ведение учётных записей"), ("add_product(), edit_product() и remove_product()", "изменение товаров"), ("confirm_order()", "подтверждение заказа"), ("reply_to_review()", "ответ на отзыв"))
#describe("Catalog", [каталог категорий и товаров; товары категории хранятся в дереве `CategoryProducts`, данные — в файлах под блокировкой `FileLock`], none, "std::vector<Category> categories — категории, std::map<int, CategoryProducts> products — деревья товаров по категориям, History* history — история изменений",
  ("load() и save()", "чтение и запись каталога"), ("find_product() и products_of()", "поиск товара и дерева категории"), ("add_product(), edit_product(), delete_product(), add_category() и edit_category()", "изменение каталога"))
#describe("Category", [раздел каталога со своим набором характеристик], none, "int id — идентификатор, int parent_id — родительская категория, String name — название, std::vector<PropertyDefinition> properties — собственные характеристики",
  ("add_property()", "добавление характеристики"), ("collect_properties()", "сбор характеристик от текущей категории до корневой"), ("operator>>() и operator<<()", "чтение и запись категории"))
#describe("Product", [запись товара в каталоге], none, "int id, category_id, price, quantity — идентификаторы, цена и остаток, String name, description, brand, image_path — описание и путь к фотографии, bool active — активность, std::map<int, PropertyOperand> property_values — значения характеристик",
  ("get_property_value() и set_property_value()", "получение и изменение характеристики"), ("decrease_quantity()", "уменьшение остатка"), ("read_binary() и write_binary()", "работа с бинарной записью"))
#describe("PropertyValue", [базовый интерфейс значения характеристики; наследники `TextPropertyValue`, `IntegerPropertyValue`, `RealPropertyValue` и `BooleanPropertyValue`; в записи товара значение оборачивается в `PropertyOperand`], none, "собственных полей нет",
  ("get_type()", "определение типа значения"), ("clone()", "полиморфная копия значения"), ("write_binary()", "запись значения в поток"), ("operator<=>() и operator==()", "упорядочение и проверка равенства"))
#describe("ProductFilter", [совокупность условий отбора: одно условие на характеристику; условие — полиморфный наследник `FilterCondition`], none, "std::map<int, FilterCondition*> conditions — условия по ID характеристики (владение, копия — через clone)",
  ("add_condition() и remove_condition()", "добавление или замена условия и удаление по ID"), ("matches()", "проверка товара по всем условиям"))
#describe("Cart", [корзина одного покупателя], none, "int buyer_id — покупатель, std::vector<CartItem> items — позиции",
  ("quantity_of() и total_quantity()", "подсчёт количества"), ("add_product(), change_quantity(), remove_product() и clear()", "изменение позиций"))
#describe("Order", [заказ покупателя], none, "int id, buyer_id — заказ и покупатель, String delivery_address — адрес, OrderStatus status — состояние, std::set<OrderItem> items — позиции (по ID товара)",
  ("add_item() и set_delivery_address()", "заполнение заказа"), ("confirm()", "подтверждение заказа"), ("read_binary() и write_binary()", "работа с бинарной записью"))
#describe("Review", [оценка, отзыв и ответ администратора], none, "int id, product_id, buyer_id, rating — идентификаторы и оценка, String text, reply — текст отзыва и ответа, bool replied — наличие ответа",
  ("set_review() и set_reply()", "изменение отзыва и ответа"), ("read_binary() и write_binary()", "работа с бинарной записью"))
#describe("History", [хранение последних отменяемых действий; владеет правками — наследниками `Change`: `RecordChange<T>` и `CartChange`], none, "std::stack<Change*> stack — стек изменений",
  ("push() и pop()", "запись и извлечение действия"), ("empty() и clear()", "проверка и очистка истории"))
#describe("BinaryTree", [собственный шаблонный контейнер с упорядоченными ключами], none, "Compare compare — компаратор, T* value — объект узла, BinaryTree* left, right — поддеревья",
  ("add(), find() и remove()", "вставка, поиск и удаление"), ("clear() и size()", "очистка и подсчёт"), ("iterate()", "обход дерева в порядке ключа, дружественная функция"))
#describe("String", [собственная строка с хранением байтов UTF-8], none, "int byte_length — длина в байтах, char* data — буфер",
  ("get_length() и length()", "подсчёт байтов и символов"), ("begin() и end()", "границы буфера"), ("operator+=()", "добавление текста"))
#describe("Error", [базовый класс ошибок приложения; наследники `ContainerError`, `InputError` и `ErrorFile`], none, "int code — код, char message[] — пояснение",
  ("get_code() и message()", "получение сведений об ошибке"))
