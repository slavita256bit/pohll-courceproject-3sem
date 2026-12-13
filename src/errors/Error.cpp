#include "Error.h"

// Получение кода ошибки
int Error::get_code() const { return this->code; }
// Текст сообщения
const char* Error::message() const noexcept { return this->text; }
