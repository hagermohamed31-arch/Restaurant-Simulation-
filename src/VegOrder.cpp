#include "VegOrder.h"

VegOrder::VegOrder(const std::string& id, int arrivalStep, int dishes)
    : Order(id, arrivalStep, dishes) {}

std::string VegOrder::typeName() const {
    return "Vegetarian";
}

void VegOrder::joinWaitingList(Restaurant& restaurant) {
    (void)restaurant;
}