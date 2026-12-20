#pragma once
/*
Лабораторная работа 4 | Шаблоны | Бинарное дерево

Адаптация для курсового проекта: кроме operator< дерево принимает
настраиваемый компаратор (временное дерево сортировки каталога).
Обход -- генератором iterate (лабораторная 5, итераторы).
*/
#include <functional>
#include <utility>
#include "BinaryTreeIterator.h"

template<typename T>
class BinaryTree;

template<typename T>
class BinaryTree
{
public:
    using Compare = std::function<bool(const T&, const T&)>;  // Правило порядка ключей

private:
    Compare compare;                                         // Компаратор ключей (пустой -- operator<)
    T* value = nullptr;                                      // Объект, принадлежащий дереву
    BinaryTree* left = nullptr;                              // Левое поддерево
    BinaryTree* right = nullptr;                             // Правое поддерево

    bool precedes(const T& a, const T& b) const;             // Проверка порядка a перед b
    static bool has_child(const BinaryTree* child);          // Проверка непустого потомка

    T* extract();                                            // Извлечение объекта текущего узла
    BinaryTree* find_smallest();                             // Поиск наименьшего узла
    BinaryTree*& get_target_child(const T& object);          // Выбор ветви по ключу
    BinaryTree* insertion_node(const T& object);             // Поиск места для вставки

public:
    void swap(BinaryTree& other) noexcept;                   // Поменять два поддерева местами

    BinaryTree() = default;                                  // Создание пустого дерева
    explicit BinaryTree(Compare compare) : compare(std::move(compare)) {}  // Дерево с заданным порядком ключей
    explicit BinaryTree(T* object) : value(object) {}        // Создание дерева с одним объектом

    ~BinaryTree()                                            // Очистка дерева
    {
        clear();
    }

    BinaryTree(const BinaryTree&) = delete;
    BinaryTree& operator=(const BinaryTree&) = delete;

    bool empty() const;                                      // Проверка пустого дерева
    int size() const;                                        // Получение количества объектов
    void add(T* object);                                     // Добавление объекта. После вставки его удаляет дерево.
    void add(const T& object);                               // Добавление копии объекта
    T operator[](int number);                                // Копирование объекта по номеру строки
    bool remove();                                           // Удаление элемента текущего узла
    BinaryTree* find(const T& object);                       // Поиск объекта по всем полям
    T* get_value();                                          // Указатель на объект текущего узла
    const T* get_value() const;                              // Указатель на объект текущего узла (чтение)
    void clear();                                            // Удаление объектов и поддеревьев

    friend std::generator<const T&> iterate<T>(const BinaryTree& tree);  // Обход по порядку ключа
};

#include "BinaryTree.tpp"
