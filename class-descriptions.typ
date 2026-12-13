== Описание классов

В разделе приведены назначение, поля и основные методы классов диаграммы из приложения @app-class-diagram.

#let describe(name, purpose, parent, fields, ..operations) = {
  let inheritance = if parent != none { [. Базовый класс -- #raw(parent)] } else { [] }
  block(breakable: true, above: 9pt)[
    #block(sticky: true)[#h(1.25cm)*#name* -- #purpose#inheritance.]

    Данные класса:
    #if type(fields) == array [
      #list(..fields.map(((field, meaning, kind)) => [#raw(field) -- #meaning, тип #raw(kind)]))
    ] else [
      #text(fields)
    ]

    #if operations.pos().len() > 0 [
      Методы:
      #list(..operations.pos().map(((names, purpose)) => [#names.split(" и ").map(g => g.split(", ").map(p => raw(p)).join([, ])).join([ и ]) -- #purpose]))
    ]
  ]
}

#describe("Account", [базовая учётная запись для входа в систему], none,
  (("id", "идентификатор", "int"), ("login", "логин", "String"), ("password_hash", "хеш пароля", "String"), ("role", "роль", "Role")),
  ("check_password()", "проверка пароля"), ("set_password()", "смена пароля"), ("operator>>() и operator<<()", "чтение и запись учётной записи"))
#describe("User", [профиль пользователя с контактными данными], "Account",
  (("phone", "телефон", "String"), ("address", "адрес", "String")),
  ("operator>>() и operator<<()", "чтение и запись профиля пользователя"))
#describe("Buyer", [учетная запись покупателя с операциями оформления заказов и публикации отзывов], "User",
  (("cart", "корзина", "Cart*"), ("catalog", "каталог", "Catalog*"), ("orders", "заказы", "std::vector<Order>*"), ("reviews", "отзывы", "std::vector<Review>*"), ("history", "история", "History*")),
  ("add_to_cart(), remove_from_cart() и clear_cart()", "изменение корзины"), ("place_order()", "оформление заказа"), ("submit_review()", "отзыв на заказанный товар"))
#describe("Administrator", [управление категориями, учетными записями, товарами, заказами и отзывами], "User",
  (("catalog", "каталог", "Catalog*"), ("users", "пользователи", "std::vector<User>*"), ("orders", "заказы", "std::vector<Order>*"), ("reviews", "отзывы", "std::vector<Review>*"), ("history", "история", "History*")),
  ("add_category(), edit_category() и add_property()", "ведение категорий и характеристик"), ("add_user(), edit_user() и remove_user()", "ведение учётных записей"), ("add_product(), edit_product() и remove_product()", "изменение товаров"), ("confirm_order()", "подтверждение заказа"), ("reply_to_review()", "ответ на отзыв"))
#describe("Catalog", [каталог категорий и товаров. Каждой конечной категории соответствует объект `CategoryProducts` с бинарным деревом товаров], none,
  (("categories", "категории", "std::vector<Category>"), ("products", "деревья товаров по идентификаторам конечных категорий", "std::map<int, CategoryProducts>"), ("history", "история изменений", "History*")),
  ("load() и save()", "чтение и запись каталога"), ("find_product() и products_of()", "поиск товара и дерева категории"), ("add_product(), edit_product(), delete_product(), add_category() и edit_category()", "изменение каталога"))
#describe("Category", [раздел каталога со своим набором характеристик], none,
  (("id", "идентификатор", "int"), ("parent_id", "идентификатор родительской категории", "int"), ("name", "название", "String"), ("properties", "собственные характеристики", "std::vector<PropertyDefinition>")),
  ("add_property()", "добавление характеристики"), ("collect_properties()", "сбор характеристик от текущей категории до корневой"), ("operator>>() и operator<<()", "чтение и запись категории"))
#describe("Product", [запись товара в каталоге], none,
  (("id", "идентификатор", "int"), ("category_id", "идентификатор категории", "int"), ("price", "цена в копейках", "int"), ("quantity", "количество единиц на складе", "int"), ("name", "название", "String"), ("description", "описание", "String"), ("brand", "бренд", "String"), ("image_path", "путь к файлу изображения", "String"), ("active", "признак доступности в каталоге", "bool"), ("property_values", "значения характеристик", "std::map<int, PropertyOperand>")),
  ("get_property_value() и set_property_value()", "получение и изменение характеристики"), ("decrease_quantity()", "уменьшение остатка"), ("read_binary() и write_binary()", "чтение и запись данных в бинарном формате"))
#describe("PropertyValue", [абстрактный класс значения характеристики. Конкретные классы определяют тип, способ копирования и формат записи значения], none,
  "Собственных полей нет.",
  ("get_type()", "определение типа значения"), ("clone()", "создание отдельной копии с сохранением типа значения"), ("write_binary()", "запись значения в поток"), ("operator<=>() и operator==()", "упорядочение и проверка равенства"))
#describe("ProductFilter", [фильтр товаров по характеристикам. Для каждой характеристики задается не более одного условия], none,
  (("conditions", "условия фильтрации по идентификаторам характеристик. При замене или удалении условий фильтр освобождает память", "std::map<int, FilterCondition*>"),),
  ("add_condition() и remove_condition()", "добавление, замена и удаление условия по идентификатору характеристики"), ("matches()", "проверка товара по всем условиям"))
#describe("Cart", [корзина одного покупателя], none,
  (("buyer_id", "идентификатор покупателя", "int"), ("items", "позиции", "std::vector<CartItem>")),
  ("quantity_of() и total_quantity()", "подсчёт количества"), ("add_product(), change_quantity(), remove_product() и clear()", "изменение позиций"))
#describe("Order", [заказ покупателя], none,
  (("id", "идентификатор заказа", "int"), ("buyer_id", "идентификатор покупателя", "int"), ("delivery_address", "адрес", "String"), ("status", "состояние", "OrderStatus"), ("items", "позиции, упорядоченные по идентификатору товара", "std::set<OrderItem>")),
  ("add_item() и set_delivery_address()", "заполнение заказа"), ("confirm()", "подтверждение заказа"), ("read_binary() и write_binary()", "чтение и запись данных в бинарном формате"))
#describe("Review", [оценка, отзыв и ответ администратора], none,
  (("id", "идентификатор", "int"), ("product_id", "идентификатор товара", "int"), ("buyer_id", "идентификатор покупателя", "int"), ("rating", "оценка", "int"), ("text", "текст отзыва", "String"), ("reply", "ответ администратора", "String"), ("replied", "наличие ответа", "bool")),
  ("set_review() и set_reply()", "изменение отзыва и ответа"), ("read_binary() и write_binary()", "чтение и запись данных в бинарном формате"))
#describe("History", [стек записей об изменениях, доступных для отмены], none,
  (("stack", "стек изменений", "std::stack<Change*>"),),
  ("push() и pop()", "запись и извлечение действия"), ("empty() и clear()", "проверка и очистка истории"))
#describe("BinaryTree", [собственный шаблонный контейнер с упорядоченными ключами], none,
  (("compare", "компаратор", "Compare"), ("value", "объект узла", "T*"), ("left", "левое поддерево", "BinaryTree*"), ("right", "правое поддерево", "BinaryTree*")),
  ("add(), find() и remove()", "вставка, поиск и удаление"), ("clear() и size()", "очистка и подсчёт"), ("iterate()", "обход дерева в порядке ключа, дружественная функция"))
#describe("String", [собственная строка с хранением байтов UTF-8], none,
  (("byte_length", "длина в байтах", "int"), ("data", "буфер", "char*")),
  ("get_length() и length()", "подсчёт байтов и символов"), ("begin() и end()", "границы буфера"), ("operator+=()", "добавление текста"))
#describe("Error", [базовый класс исключений приложения], none,
  (("code", "код", "int"), ("text", "текст сообщения", "char[ERROR_MESSAGE_LENGTH]")),
  ("get_code() и message()", "получение сведений об ошибке"))

#describe("CategoryProducts", [товары одной конечной категории], none,
  (("products", "дерево товаров с ключом по идентификатору", "BinaryTree<Product>"),),
  ("add() и remove_product()", "вставка копии товара и удаление по идентификатору"), ("find_product() и get_all_products()", "доступ к отдельному товару и ссылкам на все товары"), ("filter()", "формирование последовательности ссылок на товары, удовлетворяющие условиям фильтрации"))

#describe("FilteredProduct", [запись временного дерева сортировки], none,
  (("product", "указатель на товар каталога", "const Product*"), ("rating", "средняя оценка", "double")),
  ("get_product() и get_rating()", "доступ к товару и оценке"), ("operator<() и operator==()", "сравнение записей по идентификатору товара"))

#describe("PropertyDefinition", [описание характеристики категории], none,
  (("id", "идентификатор характеристики", "int"), ("name", "наименование", "String"), ("type", "тип значения", "PropertyType"), ("required", "обязательность заполнения", "bool")),
  ("get_id(), get_name(), get_type() и is_required()", "чтение определения"))

#let describe-value(name, kind, value-type) = describe(name, [#kind значение характеристики], "PropertyValue",
  (("value", "значение характеристики", value-type),),
  ("get_type() и get_value()", "доступ к типу и значению"), ("clone() и write_binary()", "копирование и запись значения"))

#describe-value("TextPropertyValue", [текстовое], "String")
#describe-value("IntegerPropertyValue", [целочисленное], "int")
#describe-value("RealPropertyValue", [вещественное], "double")
#describe-value("BooleanPropertyValue", [логическое], "bool")

#describe("PropertyOperand", [хранение и копирование значения характеристики], none,
  (("value", "указатель на значение характеристики", "PropertyValue*"),),
  ("as_value()", "доступ к значению"), ("read_binary() и write_binary()", "чтение и запись типа и значения"))

#describe("FilterCondition", [условие по одной характеристике], none,
  (("definition", "описание проверяемой характеристики", "PropertyDefinition"),),
  ("get_definition()", "доступ к описанию"), ("clone() и matches()", "копирование условия и проверка значения"))

#describe("TextFilterCondition", [условие равенства текстовых значений], "FilterCondition",
  (("expected", "искомое значение", "TextPropertyValue"),),
  ("clone() и matches()", "копирование условия и проверка равенства"))

#describe("IntegerFilterCondition", [условие принадлежности целочисленному диапазону], "FilterCondition",
  (("minimum", "нижняя граница", "int"), ("maximum", "верхняя граница", "int")),
  ("clone() и matches()", "копирование условия и проверка попадания в диапазон с учетом его границ"))

#describe("RealFilterCondition", [условие принадлежности вещественному диапазону], "FilterCondition",
  (("minimum", "нижняя граница", "double"), ("maximum", "верхняя граница", "double")),
  ("clone() и matches()", "копирование условия и проверка попадания в диапазон с учетом его границ"))

#describe("BooleanFilterCondition", [условие равенства логических значений], "FilterCondition",
  (("expected", "искомое значение признака", "BooleanPropertyValue"),),
  ("clone() и matches()", "копирование условия и проверка равенства"))

#describe("CartItem", [позиция корзины], none,
  (("buyer_id", "идентификатор покупателя", "int"), ("product_id", "идентификатор товара", "int"), ("quantity", "число единиц товара", "int")),
  ("get_buyer_id(), get_product_id() и get_quantity()", "чтение полей позиции"), ("operator>>() и operator<<()", "чтение и запись текстовой строки корзины"))

#describe("OrderItem", [позиция оформленного заказа], none,
  (("product_id", "идентификатор товара", "int"), ("quantity", "число единиц товара", "int"), ("unit_price", "цена единицы в копейках на момент заказа", "int")),
  ("get_product_id(), get_quantity() и get_unit_price()", "чтение полей позиции"), ("read_binary() и write_binary()", "чтение и запись позиции"), ("operator<()", "упорядочение по идентификатору товара"))

#describe("Change", [общий интерфейс отменяемого действия], none,
  "Собственных полей нет.",
  ("target()", "определение коллекции для перезагрузки и сохранения"), ("undo()", "применение отмены"))

#describe("RecordChange<T>", [запись об изменении товара, отзыва или учетной записи], "Change",
  (("record", "запись после действия", "T"), ("previous", "запись до действия", "T"), ("had_previous", "признак существования записи до действия", "bool"), ("category_id", "идентификатор категории при изменении товара", "int")),
  ("target()", "определение измененной коллекции по типу записи"), ("undo()", "восстановление прежней записи или удаление добавленной"))

#describe("CartChange", [запись об изменении корзины], "Change",
  (("cart", "позиции до изменения", "std::vector<CartItem>"),),
  ("target() и undo()", "определение коллекции для сохранения и восстановление позиций корзины"))

#describe("UndoContext", [коллекции для применения отмены], none,
  (("catalog", "каталог", "Catalog&"), ("reviews", "отзывы", "std::vector<Review>&"), ("users", "учетные записи", "std::vector<User>&"), ("cart", "корзина", "Cart&")),
)

#describe("File", [базовый класс для работы с файлом], none,
  (("path", "путь к файлу", "String"),),
  ("get_path() и open()", "получение пути и открытие потока"), ("finish_write() и replace()", "проверка закрытия потока и замена сохраненного файла"), ("create_directories()", "создание каталогов"))

#describe("TextFile<T>", [файл списка текстовых записей типа T], "File",
  "Собственных полей нет.",
  ("load() и save()", "чтение и запись списка через перегрузки потоковых операторов"))

#describe("BinaryFile<T>", [файл списка бинарных записей типа T], "File",
  "Собственных полей нет.",
  ("load() и save()", "чтение и запись списка методами бинарного ввода и вывода записей"))

#describe("FileLock", [блокировка каталога данных], none,
  (("fd", "дескриптор файла блокировки", "int"),),
  ("FileLock() и ~FileLock()", "захват блокировки при создании объекта и освобождение при уничтожении"))

#describe("InputError", [ошибка проверки данных], "Error",
  (("field", "название проверяемого поля", "String"),),
  ("get_field()", "получение названия поля"))

#describe("ContainerError", [ошибка при работе с контейнером], "Error",
  "Собственных полей нет.",
  ("ContainerError()", "передача кода и сообщения базовому классу"))

#describe("ErrorFile", [ошибка открытия, чтения или записи файла], "Error",
  "Собственных полей нет.",
  ("ErrorFile()", "унаследованный конструктор кода и сообщения"))
