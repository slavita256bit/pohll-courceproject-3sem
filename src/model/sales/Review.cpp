#include "Review.h"
#include "../validation.h"
#include "../../errors/ErrorFile.h"
#include "../../errors/InputError.h"
#include "../../storage/BinaryFile.h"
#include "../../storage/input.h"
#include <algorithm>

// Новая или изменённая оценка с необязательным отзывом
void Review::set_review(int rating, const String& text)
{
    validation::check_rating(rating);
    if (text.get_length() > 0)
        validation::check_text(text, String("текст отзыва"));

    this->rating = rating;
    this->text = text;
}

// Ответ продавца
void Review::set_reply(const String& text)
{
    if (text.get_length() > 0)
        validation::check_text(text, String("ответ продавца"));

    this->reply = text;
    this->replied = text.get_length() > 0;
}

// Загрузка отзывов из replies.bin в список (отсутствующий файл -- пустой список)
void load_reviews(const String& directory, std::vector<Review>& reviews)
{
    try
    {
        reviews = BinaryFile<Review>(directory + "/replies.bin").load();
    }
    catch (const ErrorFile& error)
    {
        if (error.get_code() != static_cast<int>(ErrorCode::FileOpen))
            throw;
        reviews.clear();
    }
}

// Средняя оценка товара; без оценок -- 0
double average_rating(const std::vector<Review>& reviews, int product_id)
{
    int sum = 0;
    int count = 0;
    for (const auto& review : reviews)
    {
        if (review.get_product_id() == product_id)
        {
            sum += review.get_rating();
            count++;
        }
    }

    return count == 0 ? 0.0 : static_cast<double>(sum) / count;
}

// Отзывы товара
std::vector<const Review*> reviews_of_product(const std::vector<Review>& reviews, int product_id)
{
    std::vector<const Review*> result;
    for (const auto& review : reviews)
    {
        if (review.get_product_id() == product_id)
            result.push_back(&review);
    }

    return result;
}

// Чтение бинарной записи: id товар покупатель оценка текст наличие_ответа ответ
std::fstream& operator>>(std::fstream& stream, Review& review)
{
    return stream >> review.id >> review.product_id >> review.buyer_id >> review.rating
                  >> review.text >> review.replied >> review.reply;
}

// Запись бинарной записи
std::fstream& operator<<(std::fstream& stream, const Review& review)
{
    return stream << review.id << review.product_id << review.buyer_id << review.rating
                  << review.text << review.replied << review.reply;
}

// Сохранение отзывов в replies.bin
void save_reviews(const String& directory, const std::vector<Review>& reviews) { BinaryFile<Review>(directory + "/replies.bin").save(reviews); }
int Review::get_id() const { return id; }
int Review::get_product_id() const { return product_id; }
int Review::get_buyer_id() const { return buyer_id; }
int Review::get_rating() const { return rating; }
const String& Review::get_text() const { return text; }
bool Review::has_reply() const { return replied; }
const String& Review::get_reply() const { return reply; }
