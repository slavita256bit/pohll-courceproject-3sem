#pragma once
#include "Error.h"

class ContainerError : public Error
{
public:
    ContainerError(ErrorCode code, const char* message, int) : Error(code, message) {}
};
