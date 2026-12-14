#include "NormalOrder.h"
#include "Restaurant.h"
NormalOrder::NormalOrder(const std::string& id, int arrivalStep, int dishes)
    : Order(id, arrivalStep, dishes) {}
std::string NormalOrder::typeName() const {
    return "Normal";
}
void NormalOrder::joinWaitingList(Restaurant& restaurant) {
    restaurant.addNormalOrder(this);
}