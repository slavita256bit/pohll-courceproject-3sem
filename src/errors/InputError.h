#pragma once
#include "Error.h"
#include "../containers/String.h"

class InputError : public Error
{
private:
    String field;                                            // Название проверенного поля

public:
    InputError(ErrorCode code, const char* message, const String& field) : Error(code, message), field(field) {}

    String get_field() const;                                // Получение названия поля
};
