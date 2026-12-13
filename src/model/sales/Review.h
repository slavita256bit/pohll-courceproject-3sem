#pragma once
#include "../../containers/String.h"
#include <vector>

class Review
{
private:
    int id = 0;                                              // Идентификатор отзыва
    int product_id = 0;                                      // Товар
    int buyer_id = 0;                                        // Покупатель
    int rating = 0;                                          // Оценка от 1 до 5
    String text;                                             // Текст отзыва
    bool replied = false;                                  // Признак ответа продавца
    String reply;                                            // Текст ответа

public:
    Review() = default;
    Review(int id, int product_id, int buyer_id, int rating, const String& text)
        : id(id), product_id(product_id), buyer_id(buyer_id)
    {
        set_review(rating, text);
    }

    int get_id() const;                                      // Идентификатор отзыва
    int get_product_id() const;                              // Товар
    int get_buyer_id() const;                                // Покупатель
    int get_rating() const;                                  // Оценка от 1 до 5
    const String& get_text() const;                          // Текст отзыва
    bool has_reply() const;                                  // Есть ли ответ продавца
    const String& get_reply() const;                         // Текст ответа

    void set_review(int rating, const String& text);         // Новая или изменённая оценка с отзывом
    void set_reply(const String& text);                      // Ответ продавца

    void read_binary(std::istream& stream);                  // Чтение бинарной записи
    void write_binary(std::ostream& stream) const;           // Запись бинарной записи

    // Файл replies.bin и операции со списком отзывов (определения -- в Review.cpp)
    friend void load_reviews(const String& directory, std::vector<Review>& reviews);  // Загрузка из replies.bin
    friend void save_reviews(const String& directory, const std::vector<Review>& reviews);  // Сохранение в replies.bin
    friend double average_rating(const std::vector<Review>& reviews, int product_id);  // Средняя оценка товара (0 -- нет оценок)
    friend std::vector<const Review*> reviews_of_product(const std::vector<Review>& reviews, int product_id);  // Отзывы товара
};
