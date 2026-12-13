#pragma once
#include "accounts/User.h"
#include "catalog/Product.h"
#include "sales/Cart.h"
#include "sales/Review.h"
#include <stack>
#include <utility>
#include <vector>

class Catalog;

// Коллекции приложения, участвующие в отмене (передаются одной ссылкой)
struct UndoContext
{
    Catalog& catalog;
    std::vector<Review>& reviews;
    std::vector<User>& users;
    Cart& cart;
};

// Одна отменяемая правка
class Change
{
public:
    // Затронутая коллекция: для перезагрузки с диска и сохранения после отмены
    enum class Target { Catalog, Reviews, Users, Cart };

    virtual ~Change();
    virtual Target target() const = 0;                    // Затронутая коллекция
    virtual void undo(UndoContext& context) const = 0;    // Применение отмены
};

// Затронутая коллекция для типа записи (перегрузки; определения -- в History.cpp)
Change::Target target_of(const Product& record);
Change::Target target_of(const Review& record);
Change::Target target_of(const User& record);

// Применение отмены записи конкретного типа (перегрузки; определения -- в History.cpp)
void undo_record(const Product& record, const Product& previous, bool had_previous, int category_id, UndoContext& context);
void undo_record(const Review& record, const Review& previous, bool had_previous, int category_id, UndoContext& context);
void undo_record(const User& record, const User& previous, bool had_previous, int category_id, UndoContext& context);

// Правка одной записи (товар/отзыв/аккаунт): запись после и до действия.
// had_previous=false -- добавление (отмена удаляет запись), true -- изменение или удаление (отмена восстанавливает previous)
template<typename T>
class RecordChange : public Change
{
public:
    T record;                                                // Запись после действия
    T previous;                                              // Запись до действия (значима при had_previous)
    bool had_previous = false;                               // Была ли запись до действия
    int category_id = 0;                                     // Категория товара (только для Product)

    RecordChange() = default;
    explicit RecordChange(T record, T previous = T(), bool had_previous = false, int category_id = 0);
    Target target() const override;
    void undo(UndoContext& context) const override;
};

// Снимок корзины до изменения
    class CartChange : public Change
{
public:
    std::vector<CartItem> cart;                              // Корзина до изменения

    CartChange() = default;
    explicit CartChange(std::vector<CartItem> cart);
    Target target() const override;
    void undo(UndoContext& context) const override;
};

// Единый стек отмены последних действий приложения (владеет правками)
class History
{
private:
    std::stack<Change*> stack;                               // Последние правки, последняя -- наверху

public:
    History() = default;
    ~History();
    History(const History&) = delete;                        // Стек не копируется
    History& operator=(const History&) = delete;

    void push(Change* change);                               // Запись правки (владение переходит стеку)
    Change* pop();                                           // Снятие последней правки (владение -- вызывающему)
    bool empty() const;                                      // Стек пуст
    void clear();                                            // Очистка стека
};

template<typename T>
RecordChange<T>::RecordChange(T record, T previous, bool had_previous, int category_id)
    : record(std::move(record)), previous(std::move(previous)), had_previous(had_previous), category_id(category_id)
{
}

template<typename T>
Change::Target RecordChange<T>::target() const { return target_of(record); }

template<typename T>
void RecordChange<T>::undo(UndoContext& context) const { undo_record(record, previous, had_previous, category_id, context); }
