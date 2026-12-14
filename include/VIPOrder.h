#ifndef VIP_ORDER_H
#define VIP_ORDER_H

#include "Order.h"

class VIPOrder : public Order {
private:
    int orderValue;

public:
    VIPOrder(const std::string& id, int arrivalStep, int dishes, int orderValue);
    int getOrderValue() const;
    std::string typeName() const override;
    void joinWaitingList(Restaurant& restaurant) override;
};

#endif