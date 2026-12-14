#ifndef NORMAL_ORDER_H
#define NORMAL_ORDER_H

#include "Order.h"

class NormalOrder : public Order {
public:
    NormalOrder(const std::string& id, int arrivalStep, int dishes);
    std::string typeName() const override;
    void joinWaitingList(Restaurant& restaurant) override;
};

#endif