#pragma once
#include "Error.h"
#include "../containers/String.h"
#include <utility>

class InputError : public Error
{
private:
    String field;                                            // Название проверенного поля

public:
    InputError(ErrorCode code, const char* message, String field) : Error(code, message), field(std::move(field)) {}

    String get_field() const;                                // Получение названия поля
};
