#include "Chef.h"
#include <cmath>

Chef::Chef(const std::string& id, int speed)
    : id(id), speed(speed), ordersServed(0), breakEndStep(-1) {}

std::string Chef::getId() const { return id; }
int Chef::getSpeed() const { return speed; }
int Chef::getOrdersServed() const { return ordersServed; }
int Chef::getBreakEndStep() const { return breakEndStep; }

void Chef::incrementOrdersServed() { ordersServed++; }
void Chef::setBreakEndStep(int step) { breakEndStep = step; }

int Chef::calcPrepTime(int dishes) const {
    if (speed <= 0) return dishes;
    return static_cast<int>(std::ceil(static_cast<double>(dishes) / speed));
}