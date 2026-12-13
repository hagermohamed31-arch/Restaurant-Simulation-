#include "NormalChef.h"

NormalChef::NormalChef(const std::string& id, int speed)
    : Chef(id, speed) {}

std::string NormalChef::typeName() const {
    return "Normal";
}