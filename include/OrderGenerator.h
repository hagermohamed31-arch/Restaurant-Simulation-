#ifndef ORDER_GENERATOR_H
#define ORDER_GENERATOR_H
#include "Order.h"
#include <random>
#include <vector>
class OrderGenerator {
private:
    std::mt19937 rng;
    int totalOrdersToGenerate;
    int generatedCount;
    int maxArrivalsPerStep;
    int vipPercent;
public:
    OrderGenerator(unsigned int seed, int totalOrders, int maxArrivals, int vipPercent = 20);
    std::vector<Order*> generateOrders(int currentStep);
    bool hasMoreOrders() const;
    int getGeneratedCount() const;
};
#endif