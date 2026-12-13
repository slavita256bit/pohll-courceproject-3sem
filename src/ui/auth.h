#pragma once
#include "LoginDialog.h"
#include "qt_convert.h"
#include "../model/accounts/User.h"
#include <vector>

// Модальный вход: приложение не используется без успешного входа.
// false -- пользователь закрыл диалог входа.
bool authenticate(std::vector<User>& users, User& current, QWidget* parent);
