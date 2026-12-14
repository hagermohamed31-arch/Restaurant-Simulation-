#ifndef VEG_ORDER_H
#define VEG_ORDER_H

#include "Order.h"

class VegOrder : public Order {
public:
    VegOrder(const std::string& id, int arrivalStep, int dishes);
    std::string typeName() const override;
    void joinWaitingList(Restaurant& restaurant) override;
};

#endif