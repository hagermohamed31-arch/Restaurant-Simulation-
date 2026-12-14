#include "VIPOrder.h"
#include "Restaurant.h"
VIPOrder::VIPOrder(const std::string& id, int arrivalStep, int dishes, int orderValue)
    : Order(id, arrivalStep, dishes), orderValue(orderValue) {}
int VIPOrder::getOrderValue() const {
    return orderValue;
}
std::string VIPOrder::typeName() const {
    return "VIP";
}
void VIPOrder::joinWaitingList(Restaurant& restaurant) {
    restaurant.addVIPOrder(this);
}