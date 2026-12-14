#ifndef VIP_COMPARE_H
#define VIP_COMPARE_H

#include "Order.h"
#include "VIPOrder.h"

struct VIPCompare {
    bool operator()(const Order* a, const Order* b) const {
        const auto* vipA = dynamic_cast<const VIPOrder*>(a);
        const auto* vipB = dynamic_cast<const VIPOrder*>(b);

        int valA = vipA ? vipA->getOrderValue() : 0;
        int valB = vipB ? vipB->getOrderValue() : 0;

        if (valA != valB) {
            return valA < valB;
        }
        return a->getArrivalStep() > b->getArrivalStep();
    }
};

#endif