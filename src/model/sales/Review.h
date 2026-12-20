#pragma once
#include "../../containers/String.h"
#include <fstream>
#include <vector>

class Review
{
private:
    int id = 0;                                              // Идентификатор отзыва
    int product_id = 0;                                      // Товар
    int buyer_id = 0;                                        // Покупатель
    int rating = 0;                                          // Оценка от 1 до 5
    String text;                                             // Текст отзыва
    bool replied = false;                                  // Признак ответа администратора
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
    bool has_reply() const;                                  // Есть ли ответ администратора
    const String& get_reply() const;                         // Текст ответа

    void set_review(int rating, const String& text);         // Новая или изменённая оценка с отзывом
    void set_reply(const String& text);                      // Ответ администратора

    friend std::fstream& operator>>(std::fstream& stream, Review& review);  // Чтение бинарной записи
    friend std::fstream& operator<<(std::fstream& stream, const Review& review);  // Запись бинарной записи

    // Чтение и запись списка отзывов в replies.bin
    friend void load_reviews(const String& directory, std::vector<Review>& reviews);
    friend void save_reviews(const String& directory, const std::vector<Review>& reviews);

    // Средняя оценка и отзывы заданного товара
    friend double average_rating(const std::vector<Review>& reviews, int product_id);
    friend std::vector<const Review*> reviews_of_product(const std::vector<Review>& reviews, int product_id);
};
