#include "Order.h"

Order::Order(const std::string& id, int arrivalStep, int dishes)
    : id(id), arrivalStep(arrivalStep), dishes(dishes), startStep(-1), finishStep(-1) {}

std::string Order::getId() const { return id; }
int Order::getArrivalStep() const { return arrivalStep; }
int Order::getDishes() const { return dishes; }
int Order::getStartStep() const { return startStep; }
int Order::getFinishStep() const { return finishStep; }

void Order::setStartStep(int step) { startStep = step; }
void Order::setFinishStep(int step) { finishStep = step; }