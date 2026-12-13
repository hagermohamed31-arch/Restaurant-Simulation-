#include "VegChef.h"

VegChef::VegChef(const std::string& id, int speed)
    : Chef(id, speed) {}

std::string VegChef::typeName() const {
    return "Vegetarian";
}