#include "VegOrder.h"
#include "Restaurant.h"
VegOrder::VegOrder(const std::string& id, int arrivalStep, int dishes)
    : Order(id, arrivalStep, dishes) {}
std::string VegOrder::typeName() const {
    return "Vegetarian";
}
void VegOrder::joinWaitingList(Restaurant& restaurant) {
    restaurant.addVegOrder(this);
}