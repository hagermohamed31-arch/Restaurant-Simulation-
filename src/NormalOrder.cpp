#include "NormalOrder.h"

NormalOrder::NormalOrder(const std::string& id, int arrivalStep, int dishes)
    : Order(id, arrivalStep, dishes) {}

std::string NormalOrder::typeName() const {
    return "Normal";
}

void NormalOrder::joinWaitingList(Restaurant& restaurant) {
    (void)restaurant;
}